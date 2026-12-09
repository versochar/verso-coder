// MainWindowSession.cpp — MainWindow'un session dilimi.
// Davranis degismedi: yalnizca MainWindow.cpp'den tasindi.

#include "MainWindow.h"
#include <QJsonObject>
#include "core/AboutInfo.h"
#include "core/BackupManager.h"
#include "core/Commands.h"
#include "core/GitIgnore.h"
#include "core/KeymapPresets.h"
#include "core/LanguageManager.h"
#include "core/LspClient.h"
#include "core/OllamaClient.h"
#include "core/ai/AiProfiles.h"
#include "core/ai/AiRunner.h"
#include "core/ai/ProviderHealth.h"
#include "core/ai/ProviderPrefs.h"
#include "core/ai/UsageLedger.h"
#include "core/ai/SecretStore.h"
#include "core/SshSession.h"
#include "core/PortForwarder.h"
#include "core/RemoteFileSystem.h"
#include "core/RemoteTaskRunner.h"
#include "core/TaskRunner.h"
#include "core/LocalHistory.h"
#include "core/FoldingRanges.h"
#include "core/PasteTransform.h"
#include "core/SnippetEngine.h"
#include "core/WordComplete.h"
#include "core/AutoPairs.h"
#include "core/LspTransport.h"
#include "core/GitRunner.h"
#include "core/LanguageSupport.h"
#include "core/ClipboardRing.h"
#include "core/PerfMonitor.h"
#include "core/ProjectSessions.h"
#include "core/SettingsManager.h"
#include "core/SettingsIO.h"
#include "core/ShortcutCheck.h"
#include "core/SpellChecker.h"
#include "core/Spelling.h"
#include "core/StartupArgs.h"
#include "core/ThemeManager.h"
#include "core/UpdateChecker.h"
#include "core/AppUpdater.h"
#include <QProgressDialog>
#include "core/ThemeStore.h"
#include "core/IconTheme.h"
#include "core/Animator.h"
#include "core/AutoTheme.h"
#include "core/Density.h"
#include "core/DiffGutter.h"
#include "core/HoverCard.h"
#include "core/LayoutPresets.h"
#include "core/ProfileStore.h"
#include "core/SearchMarks.h"
#include "core/BreakpointStore.h"
#include "core/CallHierarchyTree.h"
#include "core/ContextBudget.h"
#include "core/CommitMsg.h"
#include "core/DocGen.h"
#include "core/GhostCompletion.h"
#include "core/ai/AiRunner.h"
#include "core/InlineEdit.h"
#include "core/PromptLibrary.h"
#include "core/TestGen.h"
#include "core/CodeActionList.h"
#include "core/CompletionList.h"
#include "core/GcovParser.h"
#include "core/GdbDriver.h"
#include "core/InlayHintList.h"
#include "core/LaunchConfig.h"
#include "core/LocationSet.h"
#include "core/ProblemMatcher.h"
#include "core/SemanticTokens.h"
#include "core/SignatureHelp.h"
#include "core/SymbolTree.h"
#include "core/TestDiscovery.h"
#include "core/TestParser.h"
#include "core/TextEdits.h"
#include "core/ThemeStore.h"
#include "core/ToastManager.h"
#include "core/UiMetrics.h"
#include "core/UiProfile.h"
#include "core/TrashManager.h"
#include "core/Typography.h"
#include "core/WorkspaceConfig.h"
#include "widgets/CallHierarchyDialog.h"
#include "widgets/CompletionPopup.h"
#include "widgets/DebugPanel.h"
#include "widgets/PortForwardPanel.h"
#include "widgets/PromptLibraryDialog.h"
#include "widgets/OutlinePanel.h"
#include "widgets/RemoteConnectDialog.h"
#include "widgets/RemoteExplorer.h"
#include "widgets/RemoteTerminal.h"
#include "widgets/SnippetDialog.h"
#include "widgets/TimelinePanel.h"
#include "widgets/ReferencesDialog.h"
#include "widgets/RenamePreviewDialog.h"
#include "widgets/SymbolPickerDialog.h"
#include "widgets/TestExplorer.h"
#include "widgets/AiPanel.h"
#include "widgets/ApplyEditDialog.h"
#include "widgets/BreadcrumbBar.h"
#include "widgets/CodeEditor.h"
#include "widgets/EditorFindBar.h"
#include "widgets/ThemeEditorDialog.h"
#include "widgets/TitleBar.h"
#include "widgets/CommandPalette.h"
#include "widgets/CompareDialog.h"
#include "widgets/DiagnosticsDialog.h"
#include "widgets/DiffDialog.h"
#include "widgets/ExplorerPanel.h"
#include "widgets/GitPanel.h"
#include "widgets/GitTools.h"
#include "widgets/Minimap.h"
#include "widgets/ProblemsPanel.h"
#include "widgets/QuickOpenDialog.h"
#include "widgets/SearchPanel.h"
#include "widgets/SettingsDialog.h"
#include "widgets/TaskPanel.h"
#include "widgets/TerminalPanel.h"
#include "widgets/ThemeGalleryDialog.h"
#include "widgets/NewFileDialog.h"
#include "widgets/FirstRunDialog.h"
#include "widgets/ShortcutDialog.h"
#include "widgets/SymbolSearchDialog.h"
#include "widgets/BookmarkDialog.h"
#include "widgets/MarkdownPreviewDialog.h"
#include "widgets/ImageViewerDialog.h"
#include "widgets/HexViewDialog.h"
#include "widgets/GitHistoryDialog.h"
#include "widgets/GitTagsDialog.h"
#include "widgets/WorktreeDialog.h"
#include "widgets/PluginManagerDialog.h"
#include "widgets/PluginSidePanel.h"
#include "widgets/PluginStoreDialog.h"
#include "widgets/NewProjectDialog.h"
#include "widgets/ClipboardDialog.h"
#include "widgets/MergeEditorDialog.h"
#include "core/SshConfig.h"
#include "widgets/GitTagsDialog.h"
#include "widgets/MetricsDialog.h"
#include "widgets/BulkRenameDialog.h"
#include "core/ExternalTools.h"
#include "core/MacroRecorder.h"
#include "core/PromptVars.h"
#include "core/WorkspaceSymbols.h"
#include "core/PluginEngine.h"
#include "core/CollabSession.h"
#include "core/VersoPaths.h"
#include <QDesktopServices>
#include "widgets/WelcomeView.h"
#include "widgets/TodoPanel.h"
#include <QApplication>
#include <QClipboard>
#include <QCloseEvent>
#include <QCoreApplication>
#include <QEvent>
#include <QMenu>
#include <QDir>
#include <QDirIterator>
#include <QDockWidget>
#include <QFileDialog>
#include <QFontDialog>
#include <QFontInfo>
#include <QFutureWatcher>
#include <QHelpEvent>
#include <QtConcurrent>
#include "core/PluginStore.h"
#include <QColorDialog>
#include <QDateTime>
#include <QTemporaryFile>
#include <QTextBrowser>
#include <QFileInfo>
#include <QFile>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QJsonArray>
#include <QJsonDocument>
#include <QLabel>
#include <QMenuBar>
#include <QMessageBox>
#include <QMimeData>
#include <QMouseEvent>
#include <QProcess>
#include <QPushButton>
#include <QStandardPaths>
#include <QSplitter>
#include <QStyleHints>
#include <QTabBar>
#include <QTime>
#include <QStackedWidget>
#include <QStatusBar>
#include <QSignalBlocker>
#include <QTabWidget>
#include <QTimer>
#include <QToolTip>
#include <QVBoxLayout>
#include <utility>

#include "MainWindowShared.h"
#include "MainWindowShared.h"

void MainWindow::saveSession() {
    AppSettings s = SettingsManager::instance().load();
    s.lastRoot = m_root;
    DocSession d = captureSession();
    // Stage 50-debug: sekme değişiminde disk yazma atlanır (aynıysa).
    // QSettings eşitleme her seferinde dosya yazar; imleç oynamadan
    // sekme değiştirmek diske dokunmamalı.
    if (d.root == m_lastSavedSession.root && d.files == m_lastSavedSession.files &&
        d.cursors == m_lastSavedSession.cursors && d.files2 == m_lastSavedSession.files2 &&
        d.cursors2 == m_lastSavedSession.cursors2 && d.folds == m_lastSavedSession.folds &&
        d.active == m_lastSavedSession.active && d.active2 == m_lastSavedSession.active2)
        return;
    m_lastSavedSession = d;
    s.sessionFiles = d.files;
    s.sessionCursors = d.cursors;
    s.sessionFiles2 = d.files2;
    s.sessionCursors2 = d.cursors2;
    s.sessionFolds = d.folds;
    s.sessionActive = d.active;
    s.sessionActive2 = d.active2;
    SettingsManager::instance().save(s);
    // Stage 31: oturum bütünlük mührü
    QSettings q("Verso", "VersoCoder");
    q.setValue("session/sha", Stability::shaData(
                   (s.sessionFiles + s.sessionCursors + s.sessionFiles2 +
                    s.sessionCursors2 + s.sessionFolds)
                       .join("\n")
                       .toUtf8()));
    if (!m_root.isEmpty())
        m_sessions->save(ProjectSessions::projectKey(m_root), d);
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
    AppSettings s = SettingsManager::instance().load();
    if (!s.restoreSession) return;
    // Stage 31: mühür tutmuyorsa güvenli kip (geri yükleme yok)
    {
        QSettings q("Verso", "VersoCoder");
        const QString expect = q.value("session/sha").toString();
        const QString actual = Stability::shaData(
            (s.sessionFiles + s.sessionCursors + s.sessionFiles2 +
             s.sessionCursors2 + s.sessionFolds)
                .join("\n")
                .toUtf8());
        if (!expect.isEmpty() && expect != actual) {
            toast(2, "Oturum dosyası bozuk — güvenli kipte açıldı (sekmeler geri yüklenmedi)");
            return;
        }
    }
    DocSession d;
    d.root = s.lastRoot;
    d.files = s.sessionFiles;
    d.cursors = s.sessionCursors;
    d.active = s.sessionActive;
    d.files2 = s.sessionFiles2;
    d.cursors2 = s.sessionCursors2;
    d.active2 = s.sessionActive2;
    d.folds = s.sessionFolds;
    applyDocSession(d);
}

// --- Stage 6: anlık görüntüler ---
void MainWindow::saveSnapshot() {
    bool ok = false;
    QString name = QInputDialog::getText(this, "Anlık Görüntü", "Ad:",
                                          QLineEdit::Normal, QString(), &ok);
    if (!ok || name.trimmed().isEmpty()) return;
    m_sessions->save(ProjectSessions::snapshotKey(name.trimmed()), captureSession());
    m_status->setText("Anlık görüntü kaydedildi: " + name.trimmed());
}

void MainWindow::loadSnapshot() {
    QStringList names = m_sessions->snapshots();
    if (names.isEmpty()) {
        m_status->setText("Kayıtlı anlık görüntü yok.");
        return;
    }
    bool ok = false;
    QString name = QInputDialog::getItem(this, "Anlık Görüntü Yükle", "Ad:",
                                          names, 0, false, &ok);
    if (!ok) return;
    DocSession d;
    if (m_sessions->load(ProjectSessions::snapshotKey(name), d)) {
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
