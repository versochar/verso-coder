// MainWindowPlugins.cpp — MainWindow'un plugins dilimi.
// Davranis degismedi: yalnizca MainWindow.cpp'den tasindi.

#include "MainWindow.h"
#include "MainWindowIncludes.h"
#include <algorithm>


// Stage 22: eklenti dizinini dosya yöneticisinde aç
void MainWindow::openPluginsDir() {
    QDir().mkpath(pluginDir());
    QDesktopServices::openUrl(QUrl::fromLocalFile(pluginDir()));
}

QString MainWindow::pluginDir() const {
    return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/plugins";
}

// Stage 22: eklentileri gecikmeli yükle (başlangıç performansı) + örneği kopyala
void MainWindow::loadPluginsDeferred() {
    if (!m_trusted) return; // Stage 28: güvenilmez alanda eklenti yok
    QDir().mkpath(pluginDir());
    // Stage 29: örnek paketi ilk açılışta kopyala
    for (const QString& s : {"echo.js", "selam.js", "notal.js"}) {
        const QString dst = pluginDir() + "/" + s;
        if (QFile::exists(dst)) continue;
        const QString src =
            VersoPaths::subDir("plugins") + "/" + s;
        if (QFile::exists(src)) QFile::copy(src, dst);
    }
    if (!m_plugins) {
        m_plugins = new PluginEngine(this);
        connect(m_plugins, &PluginEngine::commandRegistered, this,
                [this](const QString& id, const QString& title) {
                    m_pluginCmds[id] = title;
                });
        connect(m_plugins, &PluginEngine::pluginLog, this,
                [this](const QString& id, const QString& msg) {
                    m_status->setText("[" + id + "] " + msg.left(80));
                });
        connect(m_plugins, &PluginEngine::permissionDenied, this,
                [this](const QString& id, const QString& perm) {
                    toast(2, "Eklenti izni reddedildi: " + id + " (" + perm + ")");
                });
        // Stage 29 v2 katkıları
        connect(m_plugins, &PluginEngine::viewRegistered, this,
                [this](const QString& id, const QString& title) {
                    m_pluginCmds[id] = title;
                    m_pluginViews[id] = title;
                    // İlk kez görülen görünümde açılış yolunu göster
                    QSettings q("Verso", "VersoCoder");
                    QStringList seen = q.value("plugin/seenViews").toStringList();
                    if (!seen.contains(id)) {
                        seen << id;
                        q.setValue("plugin/seenViews", seen);
                        toast(1, QString("Görünüm eklendi: %1 — Eklentiler panelinden çift tıkla aç").arg(title));
                    }
                    if (m_pluginPanel) {
                        m_pluginPanel->setViews(m_pluginViews);
                        m_pluginPanel->refresh();
                    }
                });
        connect(m_plugins, &PluginEngine::themeRegistered, this,
                &MainWindow::installPluginTheme);
        connect(m_plugins, &PluginEngine::keybindingRegistered, this,
                &MainWindow::installPluginKeybinding);
        connect(m_plugins, &PluginEngine::execRequested, this,
                [this](const QString& pid, const QString& cmd) {
                    m_status->setText("[" + pid + "] → " + cmd);
                    runCommand(cmd);
                });
        connect(m_plugins, &PluginEngine::statusRequested, this,
                [this](const QString&, const QString& t, int ms) {
                    m_status->setText(t);
                    if (ms > 0) {
                        QTimer::singleShot(ms, this, [this, t]() {
                            if (m_status->text() == t) m_status->setText("");
                        });
                    }
                });
        connect(m_plugins, &PluginEngine::terminalRequested, this,
                [this](const QString&, const QString& t) {
                    m_termDock->setVisible(true);
                    if (m_terminal) m_terminal->sendText(t);
                });
        connect(m_plugins, &PluginEngine::problemsReported, this,
                &MainWindow::showPluginProblems);
        connect(m_plugins, &PluginEngine::pluginQuarantined, this,
                [this](const QString& pid, const QString& reason) {
                    toast(3, "Eklenti karantinaya alındı: " + pid + " (" + reason + ")");
                });
    }
    PerfMonitor::instance().mark("eklenti-tara-önce");
    const auto pls = m_plugins->loadAll(pluginDir());
    PerfMonitor::instance().mark("eklenti-tara-sonra");
    int ok = 0;
    for (const auto& pl : pls)
        if (pl.loaded) ++ok;
    if (ok > 0) toast(1, QString("%1 eklenti yüklendi").arg(ok));
    if (m_plugins) {
        m_plugins->setWorkspaceRoot(m_root);
        // Stage 41: eklentilere açık dosya yolu (okuma yine izin+kapsam ister)
        m_plugins->setCurrentFileProvider([this]() -> QString {
            CodeEditor* e = currentEditor();
            return e ? e->filePath() : QString();
        });
        m_plugins->fireEvent("startup"); // Stage 29
    }
    if (m_pluginPanel) {
        // Yan sayfa motoru geç alır (gecikmeli yükleme): burada bağla
        m_pluginPanel->setEngine(m_plugins);
        connect(m_pluginPanel, &PluginSidePanel::manageRequested, this,
                &MainWindow::showPluginManager);
        connect(m_pluginPanel, &PluginSidePanel::folderRequested, this,
                &MainWindow::openPluginsDir);
        connect(m_pluginPanel, &PluginSidePanel::storeRequested, this,
                &MainWindow::showPluginStore);
        connect(m_pluginPanel, &PluginSidePanel::viewRequested, this,
                &MainWindow::showPluginView);
        connect(m_pluginPanel, &PluginSidePanel::pluginsChanged, this,
                &MainWindow::onPluginsChanged);
        m_pluginPanel->setViews(m_pluginViews);
        m_pluginPanel->refresh();
    }
}

// Stage 22: kayıtlı eklenti komutunu çalıştır
void MainWindow::runPluginCommand(const QString& id) {
    if (!m_plugins) return;
    QJSValue r = m_plugins->callCommand(id);
    if (r.isError()) toast(3, "Eklenti hatası: " + r.toString().left(150));
}

// Stage 29: eklenti görünümünü pencerede göster
void MainWindow::showPluginView(const QString& cmdId) {
    if (!m_plugins) return;
    const QString html = m_plugins->renderView(cmdId);
    auto* d = new QDialog(this);
    d->setWindowTitle(m_pluginViews.value(cmdId, "Eklenti görünümü"));
    d->resize(560, 420);
    auto* lay = new QVBoxLayout(d);
    auto* view = new QTextBrowser(d);
    view->setHtml(html.isEmpty() ? "<i>(boş)</i>" : html);
    lay->addWidget(view, 1);
    auto* box = new QDialogButtonBox(QDialogButtonBox::Close, d);
    connect(box, &QDialogButtonBox::rejected, d, &QDialog::reject);
    lay->addWidget(box);
    d->setAttribute(Qt::WA_DeleteOnClose);
    d->show();
}

// Stage 29: eklenti temasını içe aktar
void MainWindow::installPluginTheme(const QString& pid, const QString& name,
                                    const QString& json) {
    Q_UNUSED(pid);
    QTemporaryFile tf;
    tf.setAutoRemove(false);
    if (!tf.open()) {
        toast(3, "Tema yazılamadı");
        return;
    }
    tf.write(json.toUtf8());
    const QString path = tf.fileName();
    tf.close();
    QString key;
    if (ThemeStore::instance().importTheme(path, &key)) {
        QFile::remove(path);
        toast(1, "Tema yüklendi: " + key + " (galeriden uygulayın)");
    } else {
        QFile::remove(path);
        toast(2, "Geçersiz tema JSON: " + name.left(40));
    }
}

// Stage 29: eklenti tuş katkısı (çakışma denetimli)
void MainWindow::installPluginKeybinding(const QString& pid, const QString& cmdId,
                                         const QString& keys) {
    Q_UNUSED(pid);
    AppSettings s = SettingsManager::instance().load();
    QMap<QString, QString> m = s.shortcuts;
    m[cmdId] = keys;
    const QStringList bad = ShortcutCheck::findConflicts(m);
    bool clash = false;
    for (const QString& b : bad)
        if (b.startsWith(keys + ":")) clash = true;
    if (clash) {
        toast(2, "Tuş çakışması, atanmadı: " + keys);
        return;
    }
    s.shortcuts[cmdId] = keys;
    SettingsManager::instance().save(s);
    applyShortcuts();
    toast(1, "Tuş atandı: " + cmdId + " → " + keys);
}

// Stage 29: eklenti sorunlarını Sorunlar paneline işle
void MainWindow::showPluginProblems(const QString& pid, const QString& json) {
    const QJsonDocument d = QJsonDocument::fromJson(json.toUtf8());
    const QJsonArray arr = d.isArray() ? d.array() : d.object().value("problems").toArray();
    if (arr.isEmpty()) return;
    QMap<QString, QList<LspDiag>> byFile;
    for (const QJsonValue& v : arr) {
        const QJsonObject o = v.toObject();
        const QString file = o.value("file").toString();
        if (file.isEmpty()) continue;
        LspDiag dg;
        dg.path = file;
        dg.line = qMax(0, o.value("line").toInt(1) - 1);
        dg.col = 0;
        dg.severity = 2;
        dg.message = o.value("message").toString().left(300);
        dg.source = "eklenti:" + pid;
        byFile[file] << dg;
    }
    for (auto it = byFile.constBegin(); it != byFile.constEnd(); ++it) {
        QList<LspDiag> merged;
        for (const LspDiag& old : m_diags.value(it.key()))
            if (old.source != "eklenti:" + pid) merged << old;
        merged << it.value();
        onDiagnostics(it.key(), merged);
    }
    toast(1, "Eklenti sorunları işlendi: " + pid);
}

// Stage 29: eklenti yöneticisi
void MainWindow::showPluginManager() {
    if (!m_plugins) {
        toast(0, "Eklenti motoru henüz hazır değil");
        return;
    }
    auto* d = new PluginManagerDialog(m_plugins, this);
    d->setAttribute(Qt::WA_DeleteOnClose);
    connect(d, &QDialog::finished, this, &MainWindow::onPluginsChanged);
    d->show();
}

// Eklenti yan sayfası: mağaza penceresi
void MainWindow::showPluginStore() {
    if (!m_plugins) {
        toast(0, "Eklenti motoru henüz hazır değil");
        return;
    }
    auto* d = new PluginStoreDialog(m_plugins, this);
    d->setAttribute(Qt::WA_DeleteOnClose);
    connect(d, &PluginStoreDialog::changed, this, &MainWindow::onPluginsChanged);
    d->show();
}

// Eklenti kümesi değişti: palet + yan sayfayı tazele
void MainWindow::onPluginsChanged() {    m_pluginCmds.clear();
    m_pluginViews.clear(); // loadAll sinyalleriyle yeniden dolar
    if (m_plugins) {
        for (const auto& p : m_plugins->plugins())
            for (const QString& c : p.commands) m_pluginCmds[c] = c;
    }
    if (m_pluginPanel) {
        m_pluginPanel->setViews(m_pluginViews);
        m_pluginPanel->refresh();
    }
}

// Baslangic performansi + en yavas eklentiler (Stage: performans raporu)
void MainWindow::showPerfReport() {
    QString s = PerfMonitor::instance().summary();
    s += "\nEklentiler:\n";
    QList<PluginEngine::Plugin> liste = m_plugins ? m_plugins->plugins() : QList<PluginEngine::Plugin>();
    std::sort(liste.begin(), liste.end(), [](const PluginEngine::Plugin& a, const PluginEngine::Plugin& b) {
        return a.loadMs > b.loadMs;
    });
    qint64 toplam = 0;
    int yavas = 0;
    for (const PluginEngine::Plugin& p : liste) {
        toplam += p.loadMs;
        if (p.loadMs > 150) yavas++;
        s += QString("  %1 %2 ms\n").arg((p.loadMs > 150 ? "!" : " "), 1)
                 .arg(p.id.leftJustified(20, ' ')).arg(p.loadMs);
    }
    s += QString("\nToplam eklenti yukleme: %1 ms · yavas (>150 ms): %2\n").arg(toplam).arg(yavas);

    auto* d = new QDialog(this);
    d->setWindowTitle("Performans Raporu");
    d->resize(620, 460);
    auto* lay = new QVBoxLayout(d);
    auto* view = new QTextEdit(d);
    view->setReadOnly(true);
    view->setFont(QFont("Consolas, monospace", 10));
    view->setPlainText(s);
    lay->addWidget(view, 1);
    auto* kapat = new QDialogButtonBox(QDialogButtonBox::Close, d);
    connect(kapat, &QDialogButtonBox::rejected, d, &QDialog::reject);
    lay->addWidget(kapat);
    d->setAttribute(Qt::WA_DeleteOnClose);
    d->show();
}
