// MainWindowSession.cpp — MainWindow'un session dilimi.
// Davranis degismedi: yalnizca MainWindow.cpp'den tasindi.

#include "MainWindow.h"
#include "MainWindowIncludes.h"
#include "core/SessionStore.h"


void MainWindow::saveSession() {
    DocSession d = captureSession();
    // Stage 50-debug: sekme değişiminde disk yazma atlanır (aynıysa).
    if (SessionStore::ayni(d, m_lastSavedSession)) return;
    m_lastSavedSession = d;
    SessionStore::save(d, m_sessions);
}

DocSession MainWindow::captureSession() const {
    DocSession d;
    d.root = m_root;
    // Stage 46: bekleyen (henüz gerçeklenmemiş) sekmeler de oturuma yazılır;
    // imleçleri m_pendingCursors'tan alınır. Yoksa oturum her kayıtta erirdi.
    auto collect = [this](QTabWidget* t, QStringList& files, QStringList& curs) {
        for (int i = 0; i < t->count(); ++i) {
            if (auto* e = qobject_cast<CodeEditor*>(t->widget(i))) {
                if (!e->filePath().isEmpty()) {
                    files << e->filePath();
                    curs << (e->filePath() + "\x1F" + QString::number(e->cursorOffset()));
                }
                continue;
            }
            const QString pending = t->widget(i)->property("pendingPath").toString();
            if (!pending.isEmpty()) {
                files << pending;
                const int off = m_pendingCursors.value(pending, 0);
                curs << (pending + "\x1F" + QString::number(off));
            }
        }
    };
    collect(m_tabs, d.files, d.cursors);
    collect(m_tabs2, d.files2, d.cursors2);
    for (CodeEditor* e : allEditors()) {
        QList<int> fl = e->foldedStartLines();
        if (!fl.isEmpty() && !e->filePath().isEmpty()) {
            QStringList ns;
            for (int l : fl) ns << QString::number(l);
            d.folds << (e->filePath() + "\x1F" + ns.join(','));
        }
    }
    // Stage 46: bekleyen sekmelerin katlamaları da korunur
    for (auto it = m_pendingFolds.constBegin(); it != m_pendingFolds.constEnd(); ++it) {
        if (it.value().isEmpty()) continue;
        QStringList ns;
        for (int l : it.value()) ns << QString::number(l);
        d.folds << (it.key() + "\x1F" + ns.join(','));
    }
    d.active = m_tabs->currentIndex();
    d.active2 = m_tabs2->currentIndex();
    return d;
}

void MainWindow::applyDocSession(const DocSession& s) {
    auto parseCursors = [](const QStringList& in) {
        QMap<QString, int> out;
        for (const QString& c : in) {
            int k = c.indexOf("\x1F");
            if (k > 0) out[c.left(k)] = c.mid(k + 1).toInt();
        }
        return out;
    };
    QMap<QString, QList<int>> folds;
    for (const QString& f : s.folds) {
        int k = f.indexOf("\x1F");
        if (k <= 0) continue;
        QList<int> ls;
        for (const QString& n : f.mid(k + 1).split(',', Qt::SkipEmptyParts))
            ls << n.toInt();
        folds[f.left(k)] = ls;
    }
    // Stage 46: tembel geri yükleme — yalnız etkin sekme gerçekten açılır,
    // diğerleri hafif yer tutucudur (ilk tıklamada gerçeklenir). 50 sekmelik
    // oturum açılışı böylece tek dosya maliyetine iner.
    auto openGroup = [&](const QStringList& files, const QStringList& curs, int group, int active) {
        QMap<QString, int> cm = parseCursors(curs);
        QTabWidget* t = group == 0 ? m_tabs : m_tabs2;
        const QString activePath =
            (active >= 0 && active < files.size()) ? files.at(active) : QString();
        for (int i = 0; i < files.size(); ++i) {
            const QString& f = files.at(i);
            if (!QFileInfo::exists(f)) continue;
            if (f == activePath) {
                if (auto* e = openEditorFor(f, group)) {
                    if (cm.contains(f)) e->setCursorOffset(cm[f]);
                    if (folds.contains(f)) e->setFoldedLines(folds[f]);
                }
                continue;
            }
            // Yer tutucu: imleç/katlama gerçeklenince uygulanır
            if (cm.contains(f)) m_pendingCursors[f] = cm[f];
            if (folds.contains(f)) m_pendingFolds[f] = folds[f];
            auto* ph = new QLabel("Yükleniyor…", t);
            ph->setAlignment(Qt::AlignCenter);
            ph->setProperty("pendingPath", f);
            t->addTab(ph, QFileInfo(f).fileName());
            t->setTabToolTip(t->count() - 1, f);
        }
        if (active >= 0 && active < t->count()) t->setCurrentIndex(active);
    };
    openGroup(s.files, s.cursors, 0, s.active);
    if (!s.files2.isEmpty()) {
        openGroup(s.files2, s.cursors2, 1, s.active2);
        m_tabs2->setVisible(true);
    }
}

void MainWindow::restoreSession() {
    DocSession d;
    QString neden;
    if (SessionStore::load(d, &neden)) applyDocSession(d);
    else if (!neden.isEmpty()) toast(2, neden);
}

// --- Stage 6: anlık görüntüler ---
void MainWindow::saveSnapshot() {
    bool ok = false;
    QString name = QInputDialog::getText(this, "Anlık Görüntü", "Ad:",
                                          QLineEdit::Normal, QString(), &ok);
    if (!ok || name.trimmed().isEmpty()) return;
    SessionStore::saveSnapshot(m_sessions, name.trimmed(), captureSession());
    m_status->setText("Anlık görüntü kaydedildi: " + name.trimmed());
}

void MainWindow::loadSnapshot() {
    const QStringList names = SessionStore::snapshots(m_sessions);
    if (names.isEmpty()) {
        m_status->setText("Kayıtlı anlık görüntü yok.");
        return;
    }
    bool ok = false;
    QString name = QInputDialog::getItem(this, "Anlık Görüntü Yükle", "Ad:",
                                          names, 0, false, &ok);
    if (!ok) return;
    DocSession d;
    if (SessionStore::loadSnapshot(m_sessions, name, d)) {
        applyDocSession(d);
        m_status->setText("Anlık görüntü yüklendi: " + name);
    }
}

// Stage 46: bekleyen yer tutucuyu gerçek düzenleyiciyle değiştir
void MainWindow::materializePending(QWidget* w) {
    if (!w) return;
    const QString path = w->property("pendingPath").toString();
    if (path.isEmpty()) return;
    QTabWidget* owner = nullptr;
    int idx = -1;
    for (QTabWidget* t : {m_tabs, m_tabs2}) {
        const int i = t->indexOf(w);
        if (i >= 0) {
            owner = t;
            idx = i;
            break;
        }
    }
    if (!owner) return;
    auto* e = new CodeEditor(this);
    applyEditorSettingsTo(e);
    if (!e->loadFile(path)) {
        delete e;
        owner->setTabText(idx, QFileInfo(path).fileName() + " (açılamadı)");
        w->setProperty("pendingPath", QString());
        return;
    }
    if (m_pendingCursors.contains(path)) {
        e->setCursorOffset(m_pendingCursors.take(path));
    }
    if (m_pendingFolds.contains(path)) {
        e->setFoldedLines(m_pendingFolds.take(path));
    }
    // Stage 32: büyük dosya kipi
    AppSettings cfg = SettingsManager::instance().load();
    const int mode = PerfTools::largeFileMode(QFileInfo(path).size(), cfg.largeFileMb, 8);
    if (mode == 2 && !e->isReadOnly()) {
        e->setReadOnly(true);
        toast(2, "Büyük dosya salt-okunur açıldı (8 MB+)");
    }
    // Stage 46: removeTab komşuyu otomatik seçip currentChanged ateşler;
    // araya giren gerçekleme zincirini engelle (tek sekme ilkesi).
    const bool blocked = owner->blockSignals(true);
    owner->removeTab(idx);
    owner->blockSignals(blocked);
    w->deleteLater();
    const int group = (owner == m_tabs) ? 0 : 1;
    addEditorTab(e, QFileInfo(path).fileName(), path, group);
    owner->setCurrentWidget(e);
    setupLspFor(path, e->toPlainText());
}

bool MainWindow::isPendingTab(QWidget* w) const {
    return w && !w->property("pendingPath").toString().isEmpty();
}

int MainWindow::pendingTabCount() const {
    int n = 0;
    for (QTabWidget* t : {m_tabs, m_tabs2})
        for (int i = 0; i < t->count(); ++i)
            if (!t->widget(i)->property("pendingPath").toString().isEmpty()) ++n;
    return n;
}

int MainWindow::editorTabCount() const {
    int n = 0;
    for (QTabWidget* t : {m_tabs, m_tabs2})
        for (int i = 0; i < t->count(); ++i)
            if (qobject_cast<CodeEditor*>(t->widget(i))) ++n;
    return n;
}
