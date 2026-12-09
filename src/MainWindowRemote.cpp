// MainWindowRemote.cpp — MainWindow'un remote dilimi.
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

// Stage 30: kopan uzak bağlantıya tek tıkla dönüş
void MainWindow::remoteReconnect() {
    if (remoteConnected()) {
        toast(0, "Zaten bağlı");
        return;
    }
    if (!m_remoteProfile.isValid()) {
        toast(0, "Kayıtlı profil yok — önce bağlanın");
        return;
    }
    remoteConnect(m_remoteProfile);
}

// Stage 30: ~/.ssh/config içe aktarma
void MainWindow::importSshConfig() {
    const QString path = QDir::homePath() + "/.ssh/config";
    const QList<SshConfig::Entry> es = SshConfig::parseFile(path);
    if (es.isEmpty()) {
        toast(0, "~/.ssh/config bulunamadı ya da kayıt yok");
        return;
    }
    int n = 0;
    for (const SshConfig::Entry& e : es) {
        ConnectionProfile p = SshConfig::toProfile(e);
        if (!ConnectionProfiles::exists(p.name) && ConnectionProfiles::save(p)) ++n;
    }
    toast(1, QString("%1 profil içe aktarıldı").arg(n));
}

// ---------- Stage 16: uzaktan geliştirme ----------

bool MainWindow::remoteConnected() const {
    return m_ssh && m_ssh->isConnected();
}

void MainWindow::updateRemoteStatus() {
    if (remoteConnected())
        m_status->setText("Uzak: " + m_remoteProfile.display()
                          + " @ " + m_remoteProfile.remoteRoot);
}

void MainWindow::remoteConnectDialog() {
    auto* d = new RemoteConnectDialog(this);
    d->setAttribute(Qt::WA_DeleteOnClose);
    connect(d, &RemoteConnectDialog::connectRequested, this, &MainWindow::remoteConnect);
    connect(d, &RemoteConnectDialog::importSshRequested, this,
            &MainWindow::importSshConfig); // Stage 30
    d->show();
}

void MainWindow::remoteConnect(const ConnectionProfile& p) {
    m_remoteProfile = p;
    m_ssh->setProfile(p);
    m_fwd->setProfile(p);
    m_status->setText("Bağlanıyor: " + p.display() + "...");
    QApplication::setOverrideCursor(Qt::WaitCursor);
    const bool ok = m_ssh->testConnection(10000);
    QApplication::restoreOverrideCursor();
    if (!ok) {
        const QString e = m_ssh->lastError();
        m_status->setText("SSH bağlanamadı.");
        toast(3, "SSH bağlanamadı: " + e.left(150));
        return;
    }
    m_remoteExplorer->setSession(m_ssh, p);
    showSidePanel(5);
    updateRemoteStatus();
    toast(1, "Bağlandı: " + p.display());
}

void MainWindow::remoteDisconnect() {
    if (m_remoteTerm) m_remoteTerm->stop();
    if (m_fwd) m_fwd->stopAll();
    if (m_lspRemote) m_lspRemote->stop();
    if (m_ssh) m_ssh->disconnect();
    if (m_remoteExplorer) m_remoteExplorer->setSession(nullptr, ConnectionProfile());
    m_status->setText("Uzak bağlantı kesildi.");
    toast(1, "Uzak bağlantı kesildi.");
}

void MainWindow::remoteOpenFile(const QString& remotePath) {
    if (!remoteConnected()) {
        toast(2, "Önce uzağa bağlanın (Uzak → Bağlan).");
        remoteConnectDialog();
        return;
    }
    const QString uri = m_remoteProfile.toUri(remotePath);
    // Zaten açıksa odaklan
    for (QTabWidget* t : {m_tabs, m_tabs2})
        for (int i = 0; i < t->count(); ++i)
            if (auto* e = qobject_cast<CodeEditor*>(t->widget(i)))
                if (e->filePath() == uri) {
                    m_activeGroup = (t == m_tabs) ? 0 : 1;
                    t->setCurrentIndex(i);
                    return;
                }
    m_status->setText("Uzak dosya alınıyor: " + remotePath);
    auto r = m_ssh->readFile(remotePath);
    if (r.exit != 0) {
        toast(3, "Uzak dosya okunamadı: " + r.err.left(150));
        return;
    }
    // mtime kaydet (kaydederken çakışma denetimi için)
    QDateTime mt;
    qint64 sz = 0;
    auto st = m_ssh->exec(RemoteFileSystem::statCommand(remotePath));
    if (st.exit == 0 && RemoteFileSystem::parseStat(st.out, mt, sz))
        m_remoteMtimes[remotePath] = mt;
    if (auto* e = openEditorFor(uri)) {
        e->setContent(uri, r.out);
        m_status->setText("Uzak: " + uri);
        // Uzak LSP açıksa belgeyi tanıt
        if (m_lspRemote && m_lspRemote->isReady()) {
            const QString suf = QFileInfo(remotePath).suffix().toLower();
            m_lspRemote->didOpen(remotePath, suf == "py" ? "python" : "cpp", r.out);
        }
    }
}

bool MainWindow::remoteSaveEditor(CodeEditor* e, bool interactive) {
    if (!e || !e->isRemote()) return false;
    if (!remoteConnected()) {
        if (interactive) toast(2, "Bağlantı yok — kaydedilemedi.");
        return false;
    }
    const auto u = RemoteFileSystem::parseUri(e->filePath());
    if (!u.ok) return false;
    // Çakışma denetimi: uzaktaki bizden sonra değiştiyse sor
    QDateTime mt;
    qint64 sz = 0;
    auto st = m_ssh->exec(RemoteFileSystem::statCommand(u.path));
    if (st.exit == 0 && RemoteFileSystem::parseStat(st.out, mt, sz)) {
        const QDateTime opened = m_remoteMtimes.value(u.path);
        if (opened.isValid() && mt > opened.addMSecs(1500)) {
            if (!interactive) {
                m_status->setText("Uzak değişti, atlandı: " + u.path);
                return false;
            }
            auto ans = QMessageBox::question(
                this, "Uzak Çakışma",
                u.path + "\nuzakta daha yeni bir sürüm var. Üzerine yazılsın mı?",
                QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
            if (ans != QMessageBox::Yes) return false;
        }
    }
    auto w = m_ssh->writeFile(u.path, e->toPlainText());
    if (w.exit != 0) {
        if (interactive) toast(3, "Uzak kaydetme hatası: " + w.err.left(150));
        return false;
    }
    e->document()->setModified(false);
    auto st2 = m_ssh->exec(RemoteFileSystem::statCommand(u.path));
    if (st2.exit == 0 && RemoteFileSystem::parseStat(st2.out, mt, sz))
        m_remoteMtimes[u.path] = mt;
    m_status->setText("Kaydedildi (uzak): " + u.path);
    if (interactive) toast(1, "Kaydedildi: " + QFileInfo(u.path).fileName());
    updateCursorStatus();
    return true;
}

void MainWindow::remoteOpenDialog() {
    if (!remoteConnected()) {
        toast(2, "Önce uzağa bağlanın (Uzak → Bağlan).");
        remoteConnectDialog();
        return;
    }
    bool ok = false;
    const QString path = QInputDialog::getText(
        this, "Uzak Dosya Aç", "Uzak yol:", QLineEdit::Normal,
        m_remoteProfile.remoteRoot + "/", &ok);
    if (!ok || path.trimmed().isEmpty()) return;
    remoteOpenFile(RemoteFileSystem::normalize(path.trimmed()));
}

void MainWindow::remoteTerminalShow() {
    if (!remoteConnected()) {
        toast(2, "Önce uzağa bağlanın (Uzak → Bağlan).");
        remoteConnectDialog();
        return;
    }
    m_termDock->show();
    m_bottomTabs->setCurrentWidget(m_remoteTerm);
    if (!m_remoteTerm->isRunning()) m_remoteTerm->start(m_remoteProfile);
}

void MainWindow::remoteLspStart() {
    if (!remoteConnected()) {
        toast(2, "Önce uzağa bağlanın (Uzak → Bağlan).");
        remoteConnectDialog();
        return;
    }
    bool ok = false;
    const QString cmd = QInputDialog::getText(this, "Uzak LSP", "Uzak LSP komutu:",
                                              QLineEdit::Normal, "clangd --offset-encoding=utf-8",
                                              &ok);
    if (!ok || cmd.trimmed().isEmpty()) return;
    const QStringList parts = cmd.simplified().split(' ');
    LspTransport t = LspTransport::remote(m_remoteProfile, parts.first(), parts.mid(1));
    QString prog;
    QStringList args;
    LspTransport::toProcess(t, prog, args);
    m_status->setText("Uzak LSP başlatılıyor...");
    if (!m_lspRemote->start(prog, args, m_remoteProfile.remoteRoot)) {
        toast(3, "Uzak LSP başlatılamadı.");
        return;
    }
    // Açık uzak belgeleri tanıt
    for (CodeEditor* e : allEditors())
        if (e->isRemote()) {
            const auto u = RemoteFileSystem::parseUri(e->filePath());
            if (u.ok) {
                const QString suf = QFileInfo(u.path).suffix().toLower();
                m_lspRemote->didOpen(u.path, suf == "py" ? "python" : "cpp",
                                     e->toPlainText());
            }
        }
    toast(1, "Uzak LSP çalışıyor: " + cmd);
    m_status->setText("Uzak LSP hazır.");
}

void MainWindow::remoteBuild() {
    if (!remoteConnected()) {
        toast(2, "Önce uzağa bağlanın (Uzak → Bağlan).");
        remoteConnectDialog();
        return;
    }
    bool ok = false;
    const QString cmd = QInputDialog::getText(this, "Uzakta Derle", "Komut:",
                                              QLineEdit::Normal, "make -j$(nproc)", &ok);
    if (!ok || cmd.trimmed().isEmpty()) return;
    m_termDock->show();
    m_bottomTabs->setCurrentWidget(m_terminal);
    m_status->setText("Uzakta derleniyor: " + cmd);
    auto r = m_ssh->exec(cmd, m_remoteProfile.remoteRoot, 120000);
    const QString out = r.out + r.err;
    m_terminal->appendOut(QString("$ [uzak] %1\n%2").arg(cmd, out.left(20000)));
    // Sorunları Problems paneline akıt (uzak kök → ssh:// eşlemesiyle)
    m_buildDiags.clear();
    const auto issues = RemoteTaskRunner::parseBuildOutput(out, m_remoteProfile.remoteRoot);
    for (const auto& is : issues) {
        LspDiag d;
        d.path = m_remoteProfile.toUri(is.file);
        d.line = qMax(0, is.line1 - 1);
        d.col = qMax(0, is.col1 - 1);
        d.endLine = d.line;
        d.endCol = d.col + 1;
        d.severity = (is.kind == "warning") ? 2 : 1;
        d.message = is.message;
        d.source = "uzak-derleme";
        m_buildDiags[d.path].append(d);
    }
    refreshProblemView();
    m_status->setText(QString("Uzak derleme bitti (%1, %2 sorun).")
                          .arg(RemoteTaskRunner::describeExit(r.exit))
                          .arg(issues.size()));
    if (!issues.isEmpty()) {
        m_bottomTabs->setCurrentWidget(m_problems);
        showSidePanel(4);
    }
}

void MainWindow::remoteGitStatus() {
    if (!remoteConnected()) {
        toast(2, "Önce uzağa bağlanın (Uzak → Bağlan).");
        remoteConnectDialog();
        return;
    }
    RemoteGitRunner git(m_remoteProfile);
    auto r = git.run({"status", "--short", "--branch"});
    m_termDock->show();
    m_bottomTabs->setCurrentWidget(m_terminal);
    m_terminal->appendOut(QString("$ [uzak:%1] git status\n%2%3")
                                    .arg(m_remoteProfile.host, r.out, r.err));
    m_status->setText("Uzak git durumu alındı (" + git.label() + ").");
}

void MainWindow::remoteDebugStart() {
    if (!remoteConnected()) {
        toast(2, "Önce uzağa bağlanın (Uzak → Bağlan).");
        remoteConnectDialog();
        return;
    }
    bool ok = false;
    // "program:port" — gdbserver uzakta bu portta bekleniyor olmalı
    const QString spec = QInputDialog::getText(this, "Uzak Hata Ayıklama",
        "Uzak program ve gdbserver portu (program:port):\n"
        "Örn: /home/ali/proje/app:2345\n"
        "(Uzakta önce çalıştırın: gdbserver :2345 /home/ali/proje/app)",
        QLineEdit::Normal, m_remoteProfile.remoteRoot + "/app:2345", &ok);
    if (!ok || spec.trimmed().isEmpty()) return;
    const int colon = spec.lastIndexOf(':');
    if (colon < 0) {
        toast(2, "Biçim: program:port");
        return;
    }
    const QString program = spec.left(colon).trimmed();
    const int port = spec.mid(colon + 1).trimmed().toInt();
    if (program.isEmpty() || port <= 0) {
        toast(2, "Geçersiz program/port.");
        return;
    }
    // Sembol dosyası: aynı yolu yerelde de dene (yoksa sembolsüz devam)
    QString localSym = program;
    if (!QFile::exists(localSym)) {
        // Uzak kökü yerel aynaya eşle (aynı ada sahip yerel dosya varsa)
        const QString cand = m_root + "/" + RemoteFileSystem::fileName(program);
        if (QFile::exists(cand)) localSym = cand;
        else localSym.clear();
    }
    m_termDock->show();
    m_bottomTabs->setCurrentWidget(m_debug);
    m_status->setText(QString("Uzak hedefe bağlanılıyor: %1:%2...").arg(program).arg(port));
    // gdbserver'a doğrudan değil, SSH tüneli üzerinden yerel porta bağlan
    // (güvenlik: gdbserver protokolü şifresizdir).
    ForwardRule rule;
    rule.localPort = (port % 40000) + 10000; // çakışma olasılığı düşük yerel port
    if (rule.localPort > 60000) rule.localPort = 15999;
    rule.targetHost = "localhost";
    rule.targetPort = port;
    rule.label = "gdb-" + m_remoteProfile.host + ":" + QString::number(port);
    if (!m_fwd->isActive(rule.label) && !m_fwd->start(rule)) {
        toast(3, "SSH tüneli açılamadı — gdbserver'a doğrudan bağlanılamıyor.");
        return;
    }
    debugStartRemote(localSym, "127.0.0.1", rule.localPort);
}

void MainWindow::remoteForwardShow() {
    if (!remoteConnected()) {
        toast(2, "Önce uzağa bağlanın (Uzak → Bağlan).");
        remoteConnectDialog();
        return;
    }
    m_termDock->show();
    m_bottomTabs->setCurrentWidget(m_fwdPanel);
}

void MainWindow::debugStartRemote(const QString& localSymbols, const QString& host, int port) {
    AppSettings s = SettingsManager::instance().load();
    m_termDock->setVisible(true);
    m_bottomTabs->setCurrentWidget(m_debug);
    m_debug->clearOutput();
    m_debug->setRunning(true, false);
    m_status->setText(QString("Uzak hedef: %1:%2").arg(host).arg(port));
    if (!m_gdb->isRunning() && !m_gdb->start(s.gdbPath)) {
        m_debug->setRunning(false, false);
        return;
    }
    m_gdbBpNums.clear();
    m_gdb->launchRemote(localSymbols, host, port, [this](bool ok) {
        if (!ok) {
            m_debug->setRunning(false, false);
            return;
        }
        syncBreakpointsToGdb();
        m_status->setText("Uzak program bağlandı (gdbserver).");
    });
}
