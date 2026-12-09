// MainWindowPlugins.cpp — MainWindow'un plugins dilimi.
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
