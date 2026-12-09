// MainWindowGit.cpp — MainWindow'un git dilimi.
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

// Stage 25: staged diff'e AI kod incelemesi
void MainWindow::reviewStagedDiff() {
    if (m_root.isEmpty()) return;
    QProcess git;
    git.setWorkingDirectory(m_root);
    git.start("git", {"diff", "--cached", "--no-color"});
    if (!git.waitForFinished(8000)) { toast(3, "git diff zaman aşımı"); return; }
    const QString diff = QString::fromUtf8(git.readAllStandardOutput()).trimmed();
    if (diff.isEmpty()) { toast(0, "Staged değişiklik yok (önce Stage yapın)"); return; }
    askAiTask(int(AiTask::Review), "Titiz kod inceleme asistanı. Kısa, maddeli, Türkçe yaz.",
          "Aşağıdaki staged diff'i incele: hata riski, kenar durumları, stil. "
          "Varsa en kritik 5 madde; yoksa 'Temiz ✓'.\n```diff\n" + diff.left(12000) + "\n```",
          QJsonObject(), [this](QString reply, QString err) {
              if (!err.isEmpty()) toast(3, "AI hatası: " + err.left(120));
              else m_status->setText("İnceleme hazır — AI paneline bakın");
              Q_UNUSED(reply);
          });
}

void MainWindow::refreshGitBranch() {
    if (!m_chipGit) return;
    auto* p = new QProcess(this);
    p->setWorkingDirectory(m_root);
    // Stage 46: QPointer koruması — yıkım sırasında biten süreç asılı
    // etikete yazıyordu (m_chipGit ham gösterge, null değil dangling olur).
    QPointer<QLabel> chip = m_chipGit;
    connect(p, &QProcess::finished, this, [this, p, chip](int code, QProcess::ExitStatus) {
        p->deleteLater();
        if (!chip) return;
        QLabel* m_chipGit = chip;
        if (code != 0) {
            m_chipGit->setText("—");
            m_chipGit->setToolTip("Git deposu değil");
            return;
        }
        const QString b = QString::fromUtf8(p->readAllStandardOutput()).trimmed();
        m_chipGit->setText("⑂ " + (b.isEmpty() ? QString("detached") : b));
    });
    p->start("git", {"rev-parse", "--abbrev-ref", "HEAD"});
}

// --- Stage 6: git diff görüntüleme ---
void MainWindow::diffPath(const QString& path) {
    QProcess p(this);
    p.setWorkingDirectory(m_root);
    p.start("git", {"rev-parse", "--show-toplevel"});
    p.waitForFinished(3000);
    QString top = QString::fromUtf8(p.readAllStandardOutput()).trimmed();
    if (p.exitCode() != 0 || top.isEmpty()) {
        m_status->setText("Git deposu bulunamadı.");
        return;
    }
    QString rel = QDir(top).relativeFilePath(path);
    p.start("git", {"diff", "--no-color", "--no-ext-diff", "--", rel});
    p.waitForFinished(8000);
    QString diff = QString::fromUtf8(p.readAllStandardOutput());
    if (diff.trimmed().isEmpty()) {
        // staged'a karşı da dene, yoksa HEAD'e göre
        p.start("git", {"diff", "--no-color", "--cached", "--", rel});
        p.waitForFinished(8000);
        diff = QString::fromUtf8(p.readAllStandardOutput());
    }
    if (diff.trimmed().isEmpty()) {
        m_status->setText("Fark yok: " + rel);
        return;
    }
    DiffDialog d(this);
    d.setRepoDiff(top, diff, diff.contains("+++ b/"));
    d.exec();
    m_git->refresh();
}

void MainWindow::diffExternal(const QString& fileA, const QString& fileB, const QString& title) {
    QProcess p(this);
    p.start("git", {"diff", "--no-color", "--no-index", "--", fileA, fileB});
    p.waitForFinished(15000);
    QString diff = QString::fromUtf8(p.readAllStandardOutput());
    if (diff.trimmed().isEmpty()) {
        m_status->setText("Fark yok.");
        return;
    }
    DiffDialog d(this);
    d.setExternalDiff(diff, title);
    d.exec();
}

void MainWindow::onPathRenamed(const QString& oldPath, const QString& newPath) {
    for (CodeEditor* e : allEditors()) {
        QString p = e->filePath();
        if (p == oldPath) {
            e->setFilePath(newPath);
            // sekme metnini güncelle
            for (QTabWidget* t : {m_tabs, m_tabs2})
                for (int i = 0; i < t->count(); ++i)
                    if (t->widget(i) == e) {
                        t->setTabText(i, QFileInfo(newPath).fileName());
                        t->setTabToolTip(i, newPath);
                    }
            m_diags.remove(oldPath);
            m_spellDiags.remove(oldPath);
            refreshProblemView();
            teardownLsp(oldPath);
            if (!newPath.isEmpty()) setupLspFor(newPath, e->toPlainText());
        } else if (p.startsWith(oldPath + "/")) {
            e->setFilePath(newPath + p.mid(oldPath.length()));
        }
    }
    saveSession();
}

void MainWindow::refreshGitMarks(CodeEditor* e) {
    if (!e) return;
    const QString path = e->filePath();
    if (path.isEmpty() || e->previewMode()) {
        e->setGitMarks({});
        return;
    }
    QFileInfo fi(path);
    QProcess p(this);
    p.setWorkingDirectory(fi.absolutePath());
    p.start("git", {"diff", "HEAD", "-U0", "--no-color", "--", fi.fileName()});
    if (!p.waitForFinished(3000) || p.exitCode() != 0) {
        e->setGitMarks({});
        if (e == currentEditor()) m_minimap->setDiffMarks({});
        return;
    }
    const QMap<int, char> marks =
        DiffGutter::changedLines(QString::fromUtf8(p.readAllStandardOutput()));
    e->setGitMarks(marks);
    if (e == currentEditor()) m_minimap->setDiffMarks(marks);
}

// Stage 28: importları düzenle (source.organizeImports, doğrudan uygula)
void MainWindow::organizeImports() {
    CodeEditor* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    QString lang;
    LspClient* c = lspClientFor(QFileInfo(e->filePath()).suffix(), lang);
    if (!c || !c->isReady()) {
        m_status->setText("Sunucu hazır değil.");
        return;
    }
    QTextCursor cur = e->textCursor();
    c->requestCodeAction(e->filePath(), 0, 0,
                         e->document()->blockCount(), 0,
                         {"source.organizeImports"},
                         [this, e, c](QJsonObject res) {
                             const QList<CodeActionItem> items = CodeActionList::parse(res);
                             const CodeActionItem* pick = nullptr;
                             for (const CodeActionItem& it : items)
                                 if (it.hasEdit || it.kind == "source.organizeImports") {
                                     pick = &it;
                                     break;
                                 }
                             if (!pick) {
                                 m_status->setText("Düzenlenecek import yok.");
                                 return;
                             }
                             // Ham yanıttan WorkspaceEdit uygula
                             QJsonObject raw = pick->raw;
                             QJsonObject edit = raw["edit"].toObject();
                             bool applied = false;
                             // changes: {uri: [TextEdit]}
                             const QJsonObject changes = edit["changes"].toObject();
                             for (auto it = changes.constBegin();
                                  it != changes.constEnd() && !applied; ++it) {
                                 const QString fp = LspClient::uriToPath(it.key());
                                 QList<LspTextEdit> edits =
                                     TextEdits::parseArray(it.value().toArray(), fp);
                                 if (edits.isEmpty()) continue;
                                 if (fp == e->filePath()) {
                                     e->setPlainText(TextEdits::apply(e->toPlainText(), edits));
                                     pushDocToLsp(e);
                                 } else {
                                     QFile f(fp);
                                     if (f.open(QIODevice::ReadOnly | QIODevice::Text)) {
                                         const QString t = QString::fromUtf8(f.readAll());
                                         f.close();
                                         if (f.open(QIODevice::WriteOnly | QIODevice::Text |
                                                    QIODevice::Truncate))
                                             f.write(TextEdits::apply(t, edits).toUtf8());
                                     }
                                 }
                                 applied = true;
                             }
                             // command-only eylemse sunucuya ilet
                             if (!applied) {
                                 const QJsonObject cmd = raw["command"].toObject();
                                 if (!cmd.isEmpty() && c) {
                                     c->request("workspace/executeCommand", cmd, nullptr);
                                     applied = true;
                                 }
                             }
                             toast(applied ? 1 : 0, applied ? "Importlar düzenlendi."
                                                             : "Uygulanabilir düzenleme yok.");
                         });
}

// Stage 28: git dosya geçmişi + etiketler
void MainWindow::showGitHistory() {
    CodeEditor* e = currentEditor();
    const QString path = e ? e->filePath() : QString();
    if (path.isEmpty()) { toast(0, "Önce dosya açın"); return; }
    auto* d = new GitHistoryDialog(m_root, path, this);
    d->setAttribute(Qt::WA_DeleteOnClose);
    d->show();
}

// Stage 30: çakışmalı dosyayı birleştirme düzenleyicisinde aç
void MainWindow::openMergeEditor() {
    CodeEditor* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    if (MergeParse::find(e->toPlainText()).isEmpty()) {
        toast(0, "Çakışma işareti yok");
        return;
    }
    auto* d = new MergeEditorDialog(e->filePath(), e->toPlainText(), this);
    d->setAttribute(Qt::WA_DeleteOnClose);
    connect(d, &QDialog::accepted, this, [this, e, d]() {
        e->setPlainText(d->resolvedText());
        e->document()->setModified(true);
        pushDocToLsp(e);
        toast(1, "Birleştirme uygulandı");
    });
    d->show();
}

void MainWindow::showGitTags() {
    if (m_root.isEmpty()) return;
    auto* d = new GitTagsDialog(m_root, this);
    d->setAttribute(Qt::WA_DeleteOnClose);
    d->show();
}

void MainWindow::showWorktreeDialog() {
    if (m_root.isEmpty()) {
        toast(0, "Önce bir klasör açın");
        return;
    }
    auto* d = new WorktreeDialog(m_root, this);
    d->setAttribute(Qt::WA_DeleteOnClose);
    d->show();
}

void MainWindow::hunkMenuAtCursor() {
    auto* e = currentEditor();
    if (!e || e->filePath().isEmpty() || e->isRemote()) return;
    const int line1 = e->textCursor().blockNumber() + 1;
    const auto marks = e->gitMarks();
    if (!marks.contains(line1)) {
        m_status->setText("İmleç satırında değişiklik yok.");
        return;
    }
    QFileInfo fi(e->filePath());
    QProcess p(this);
    p.setWorkingDirectory(fi.absolutePath());
    p.start("git", {"diff", "--no-color", "-U3", "--", fi.fileName()});
    if (!p.waitForFinished(8000) || p.exitCode() != 0) return;
    const QString diff = QString::fromUtf8(p.readAllStandardOutput());
    const auto files = DiffEngine::parseUnified(diff);
    if (files.isEmpty()) return;
    const FileDiff& fd = files.first();
    int pick = -1;
    for (int i = 0; i < fd.hunks.size(); ++i) {
        const DiffHunk& h = fd.hunks[i];
        if (line1 >= h.newStart && line1 < h.newStart + qMax(1, h.newCount)) {
            pick = i;
            break;
        }
    }
    if (pick < 0) {
        m_status->setText("Hunk bulunamadı.");
        return;
    }
    QMenu m(this);
    m.addAction(QString("Farkı göster (%1 satır)").arg(fd.hunks[pick].lines.size()),
                [this, fi, diff]() {
                    DiffDialog d(this);
                    d.setRepoDiff(fi.absolutePath(), diff, false);
                    d.exec();
                    if (auto* ce = currentEditor()) refreshGitMarks(ce);
                });
    m.addAction("Hunk'u geri al", [this, e, fi, fd, pick]() {
        snapshotEditor(e);
        QProcess gp(this);
        gp.setWorkingDirectory(fi.absolutePath());
        gp.start("git", {"apply", "-R", "--unidiff-zero", "-"});
        gp.write(DiffEngine::buildPatch(fd, {pick}).toUtf8());
        gp.closeWriteChannel();
        gp.waitForFinished(8000);
        if (gp.exitCode() != 0) {
            toast(3, "Geri alma başarısız: "
                         + QString::fromUtf8(gp.readAllStandardError()).left(120));
            return;
        }
        e->reloadFromDisk();
        refreshGitMarks(e);
        toast(1, "Hunk geri alındı.");
    });
    m.addAction("Hunk'u stage'le", [this, e, fi, fd, pick]() {
        QProcess gp(this);
        gp.setWorkingDirectory(fi.absolutePath());
        gp.start("git", {"apply", "--cached", "--unidiff-zero", "-"});
        gp.write(DiffEngine::buildPatch(fd, {pick}).toUtf8());
        gp.closeWriteChannel();
        gp.waitForFinished(8000);
        if (gp.exitCode() != 0) {
            toast(3, "Stage başarısız: "
                         + QString::fromUtf8(gp.readAllStandardError()).left(120));
            return;
        }
        refreshGitMarks(e);
        toast(1, "Hunk stage'lendi.");
    });
    m.exec(QCursor::pos());
}
