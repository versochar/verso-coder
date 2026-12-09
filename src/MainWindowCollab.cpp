// MainWindowCollab.cpp — MainWindow'un collab dilimi.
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

// --- Stage 49: birlikte çalışma (asgari bağlantı) ---
CollabSession* MainWindow::collab() {
    if (!m_collab) {
        m_collab = new CollabSession(this);
        connect(m_collab, &CollabSession::peerJoined, this, [this](const QString& u) {
            toast(0, QString("%1 katıldı").arg(u));
            m_status->setText(QString("Birlikte: %1").arg(collabPeers().join(", ")));
        });
        connect(m_collab, &CollabSession::peerLeft, this, [this](const QString& u) {
            toast(0, QString("%1 ayrıldı").arg(u));
            renderPeerCursors();
        });
        connect(m_collab, &CollabSession::cursorsChanged, this,
                &MainWindow::renderPeerCursors);
        connect(m_collab, &CollabSession::textMerged, this,
                &MainWindow::applyCollabText);
        connect(m_collab, &CollabSession::sessionError, this, [this](const QString& m) {
            toast(2, m);
        });
        connect(m_collab, &CollabSession::activeChanged, this, [this](bool on) {
            if (!on) renderPeerCursors();
        });
    }
    return m_collab;
}

QStringList MainWindow::collabPeers() const {
    if (!m_collab || !m_collab->isActive()) return {};
    return m_collab->peers();
}

void MainWindow::collabHost() {
    CollabSession* c = collab();
    if (c->isActive()) {
        toast(1, "Zaten bir oturumdasın (önce ayrıl).");
        return;
    }
    const QString user = QInputDialog::getText(this, "Oturum Barındır", "Adın:");
    if (user.trimmed().isEmpty()) return;
    bool ok = false;
    const QString anahtar =
        QInputDialog::getText(this, "Oturum Barındır",
                              "Anahtar (boş = şifresiz; davetlilere verilir):",
                              QLineEdit::Password, QString(), &ok);
    if (!ok) return;
    const int port = c->host(user.trimmed());
    if (port <= 0) {
        toast(3, "Oturum açılamadı.");
        return;
    }
    CodeEditor* e = currentEditor();
    if (e) c->setBaseText(e->toPlainText());
    QString url = QString("ws://<bu-bilgisayar>:%1").arg(port);
    if (!anahtar.isEmpty()) {
        c->setKey(anahtar);
        url += "#" + anahtar;
    }
    QApplication::clipboard()->setText(url);
    toast(0, QString("Oturum açık (port %1%2) — adres panoda, davetlilerle paylaş.")
                  .arg(port)
                  .arg(anahtar.isEmpty() ? "" : ", 🔒 şifreli"));
    m_status->setText(QString("Birlikte (evsahibi, port %1%2)")
                          .arg(port)
                          .arg(anahtar.isEmpty() ? "" : ", 🔒"));
}

void MainWindow::collabJoin() {
    CollabSession* c = collab();
    if (c->isActive()) {
        toast(1, "Zaten bir oturumdasın (önce ayrıl).");
        return;
    }
    const QString url = QInputDialog::getText(
        this, "Oturuma Katıl", "Adres (ws://bilgisayar:port[#anahtar]):");
    if (url.trimmed().isEmpty()) return;
    const QString user = QInputDialog::getText(this, "Oturuma Katıl", "Adın:");
    if (user.trimmed().isEmpty()) return;
    if (!c->join(url.trimmed(), user.trimmed()))
        toast(3, "Katılınamadı.");
    else
        m_status->setText("Birlikte: bağlanıyor...");
}

void MainWindow::collabLeave() {
    if (!m_collab || !m_collab->isActive()) return;
    m_collab->leave();
    renderPeerCursors();
    m_status->setText("Birlikte: kapalı");
    toast(1, "Oturumdan ayrıldın.");
}

void MainWindow::renderPeerCursors() {
    CodeEditor* e = currentEditor();
    if (!e) return;
    QList<QTextEdit::ExtraSelection> sel = e->extraSelections();
    // Eski eş imleçlerini temizle (kullanıcı seçimleri korunur)
    sel.erase(std::remove_if(sel.begin(), sel.end(),
                             [](const QTextEdit::ExtraSelection& s) {
                                 return s.format.property(QTextFormat::UserProperty + 41).isValid();
                             }),
              sel.end());
    if (m_collab && m_collab->isActive()) {
        static const QStringList colors = {"#ff6b6b", "#4ec9b0", "#cca700",
                                           "#9d7bff", "#4aa8ff"};
        int i = 0;
        const auto curs = m_collab->cursors();
        for (auto it = curs.constBegin(); it != curs.constEnd(); ++it, ++i) {
            QTextCursor c(e->document());
            const int block = qBound(0, it.value().first - 1, e->blockCount() - 1);
            c.movePosition(QTextCursor::NextBlock, QTextCursor::MoveAnchor, block);
            c.movePosition(QTextCursor::Right, QTextCursor::MoveAnchor,
                           qMax(0, it.value().second - 1));
            QTextEdit::ExtraSelection xs;
            xs.cursor = c;
            xs.format.setBackground(QColor(colors.at(i % colors.size())));
            xs.format.setProperty(QTextFormat::UserProperty + 41, it.key());
            xs.format.setToolTip(it.key());
            sel << xs;
        }
    }
    e->setExtraSelections(sel);
}

void MainWindow::applyCollabText(const QString& text, const QString& from) {
    Q_UNUSED(from);
    CodeEditor* e = currentEditor();
    if (!e || m_collabApplying) return;
    // İmleci korumaya çalışarak uygula
    QTextCursor c = e->textCursor();
    const int pos = c.position();
    m_collabApplying = true;
    e->setPlainText(text);
    c = e->textCursor();
    c.setPosition(qBound(0, pos, e->document()->characterCount() - 1));
    e->setTextCursor(c);
    m_collabApplying = false;
    if (m_collab) m_collab->setBaseText(text);
}

void MainWindow::publishCollabEdit() {
    if (!m_collab || !m_collab->isActive() || m_collabApplying) return;
    if (CodeEditor* e = currentEditor()) m_collab->publishText(e->toPlainText());
}

void MainWindow::publishCollabCursor() {
    if (!m_collab || !m_collab->isActive()) return;
    if (CodeEditor* e = currentEditor()) {
        const QTextCursor c = e->textCursor();
        m_collab->publishCursor(c.blockNumber() + 1, c.columnNumber() + 1);
    }
}
