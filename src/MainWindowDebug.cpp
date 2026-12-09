// MainWindowDebug.cpp — MainWindow'un debug dilimi.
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

// Stage 28: çalıştırılabilir dosyayı hata ayıklayıcıda çalıştır
void MainWindow::debugRunFile() {
    CodeEditor* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    const QString prog = e->filePath();
    QFileInfo fi(prog);
    if (!fi.isExecutable() && !fi.suffix().isEmpty()) {
        toast(0, "Çalıştırılabilir değil — önce derleyin (F5), sonra tekrar deneyin");
        return;
    }
    m_debugOverride = true;
    m_overrideLc = LaunchConfig();
    m_overrideLc.program = prog;
    m_overrideLc.cwd = fi.absolutePath();
    debugStart();
}

// ---------- Stage 14: hata ayıklama & test ----------

void MainWindow::debugStart() {
    AppSettings s = SettingsManager::instance().load();
    LaunchConfig lc = LaunchConfig::load(m_root);
    // Stage 28: tek seferlik geçersiz kılma (çalıştırılabilir dosyayı çalıştır)
    const bool ovr = m_debugOverride;
    if (ovr) {
        lc = m_overrideLc;
        m_debugOverride = false;
    }
    if (!ovr && (lc.program.trimmed().isEmpty()
                 || !QFile::exists(lc.resolvedProgram(m_root)))) {
        // launch.json yoksa/bozuksa oluşturup aç
        LaunchConfig d = LaunchConfig::defaults(m_root);
        if (lc.program.trimmed().isEmpty()) lc = d;
        lc.save(m_root);
        openFileAt(LaunchConfig::configPath(m_root), 1);
        toast(2, "launch.json düzenleyin (program yolu), sonra tekrar başlatın.");
        return;
    }
    if (!lc.preBuild.trimmed().isEmpty() && !m_preBuildDone) {
        // Stage 26: ön derleme bitmeden başlama; hatalıysa dur
        m_termDock->setVisible(true);
        m_bottomTabs->setCurrentWidget(m_taskPanel);
        auto* runner = new TaskRunner(this);
        if (!runner->loadForRoot(m_root)) {
            toast(2, "Ön derleme görevi bulunamadı: " + lc.preBuild);
            runner->deleteLater();
            return;
        }
        connect(runner, &TaskRunner::finished, this,
                [this, runner, pre = lc.preBuild](const QString&, int code) {
                    runner->deleteLater();
                    if (code != 0) {
                        toast(2, QString("Ön derleme başarısız (%1) — başlatılmadı").arg(code));
                        return;
                    }
                    m_preBuildDone = true;
                    debugStart();
                    m_preBuildDone = false;
                });
        toast(0, "Ön derleme çalışıyor: " + lc.preBuild);
        runner->runLabel(lc.preBuild, m_root);
        return;
    }
    m_termDock->setVisible(true);
    m_bottomTabs->setCurrentWidget(m_debug);
    m_debug->clearOutput();
    m_debug->setRunning(true, false);
    m_status->setText("Hata ayıklama başlıyor: " + lc.program);
    // GDB'yi başlat (gerekirse) → programı yükle
    if (!m_gdb->isRunning() && !m_gdb->start(s.gdbPath)) {
        m_debug->setRunning(false, false);
        return;
    }
    m_gdbBpNums.clear();
    // Stage 26: şema dışı anahtar uyarısı
    const QStringList unk = LaunchConfig::unknownKeys(m_root);
    if (!unk.isEmpty())
        toast(2, "launch.json: bilinmeyen anahtar (" + unk.join(", ") + ") yoksayıldı");
    const QString curFile = currentEditor() ? currentEditor()->filePath() : QString();
    m_gdb->launch(lc.resolvedProgram(m_root), lc.resolvedArgs(m_root, curFile),
                  lc.resolvedCwd(m_root), lc.stopAtEntry, [this](bool ok) {
                      if (!ok) {
                          m_debug->setRunning(false, false);
                          return;
                      }
                      syncBreakpointsToGdb();
                      // Stage 26: kayıtlı fonksiyon kesmeleri
                      for (const QString& fn :
                           QSettings("Verso", "VersoCoder").value("debug/funcBps").toStringList())
                          m_gdb->breakFunction(fn, nullptr);
                      m_debugT0.start(); // Stage 26: çıkış özeti
                      m_status->setText("Program çalışıyor (gdb).");
                  });
}

void MainWindow::syncBreakpointsToGdb() {
    if (!m_gdb || !m_gdb->isReady()) return;
    BreakpointStore store;
    for (const Breakpoint& b : store.all()) {
        if (!b.enabled || b.isLogPoint()) continue;
        const QString key = QString("%1:%2").arg(b.file).arg(b.line);
        if (m_gdbBpNums.contains(key)) continue;
        const int hits = b.hitCount;
        m_gdb->breakInsert(b.file, b.line, b.condition, [this, key, hits](QString num) {
            if (num.isEmpty()) return;
            m_gdbBpNums[key] = num;
            if (hits > 0 && m_gdb) m_gdb->breakAfter(num, hits); // Stage 26
        });
    }
    if (auto* e = currentEditor())
        m_debug->setBreakpoints(BreakpointStore().forFile(e->filePath()), e->filePath());
}

void MainWindow::debugStop() {
    clearFrameMarks();
    if (m_gdb) m_gdb->quit();
    m_debug->setRunning(false, false);
    m_status->setText("Hata ayıklama durduruldu.");
}

void MainWindow::debugContinue() {
    if (m_gdb && m_gdb->isDebugging()) {
        clearFrameMarks();
        m_gdb->execContinue();
        m_debug->setRunning(true, false);
    }
}

void MainWindow::debugNext() {
    if (m_gdb && m_gdb->isDebugging()) {
        clearFrameMarks();
        m_gdb->execNext();
    }
}

void MainWindow::debugStep() {
    if (m_gdb && m_gdb->isDebugging()) {
        clearFrameMarks();
        m_gdb->execStep();
    }
}

void MainWindow::debugFinish() {
    if (m_gdb && m_gdb->isDebugging()) {
        clearFrameMarks();
        m_gdb->execFinish();
    }
}

void MainWindow::toggleBreakpoint(const QString& file, int line) {
    const QString path = file.isEmpty() ? (currentEditor() ? currentEditor()->filePath() : QString())
                                        : file;
    if (path.isEmpty() || line <= 0) return;
    BreakpointStore store;
    const bool removed = store.toggle(path, line);
    const QString key = QString("%1:%2").arg(path).arg(line);
    // Çalışan oturumla eşitle
    if (m_gdb && m_gdb->isDebugging() && m_gdb->isReady()) {
        if (removed) {
            if (m_gdbBpNums.contains(key)) {
                m_gdb->breakDelete(m_gdbBpNums[key]);
                m_gdbBpNums.remove(key);
            }
        } else {
            m_gdb->breakInsert(path, line, QString(), [this, key](QString num) {
                if (!num.isEmpty()) m_gdbBpNums[key] = num;
            });
        }
    }
    applyBpMarksAll();
    if (auto* e = currentEditor())
        m_debug->setBreakpoints(store.forFile(e->filePath()), e->filePath());
    m_status->setText(removed ? QString("Kesme kaldırıldı: %1:%2").arg(path).arg(line)
                              : QString("Kesme eklendi: %1:%2").arg(path).arg(line));
}

void MainWindow::toggleBreakpointAtCursor() {
    if (auto* e = currentEditor())
        toggleBreakpoint(e->filePath(), e->textCursor().blockNumber() + 1);
}

// İmleç satırına kadar çalıştır (duraklatılmış oturumda)
void MainWindow::debugRunToCursor() {
    if (!m_gdb || !m_gdb->isDebugging()) {
        toast(0, "Önce hata ayıklamayı başlatın");
        return;
    }
    CodeEditor* e = currentEditor();
    if (!e || e->filePath().isEmpty()) {
        toast(0, "Önce bir dosya açın");
        return;
    }
    const int line = e->textCursor().blockNumber() + 1;
    m_gdb->execUntil(e->filePath(), line);
    toast(0, QString("İmlece kadar çalışıyor: %1:%2")
                  .arg(QFileInfo(e->filePath()).fileName())
                  .arg(line));
}

void MainWindow::applyBpMarks(CodeEditor* e) {
    if (!e || e->filePath().isEmpty()) return;
    QSet<int> lines;
    for (const Breakpoint& b : BreakpointStore().forFile(e->filePath()))
        if (b.enabled) lines << b.line;
    e->setBreakpoints(lines);
}

void MainWindow::applyBpMarksAll() {
    for (CodeEditor* e : allEditors()) applyBpMarks(e);
}

void MainWindow::applyCoverageMarks(CodeEditor* e) {
    if (!e || e->filePath().isEmpty()) return;
    if (m_coverage.contains(e->filePath())) e->setCoverage(m_coverage[e->filePath()]);
}

void MainWindow::clearFrameMarks() {
    m_hasFrame = false;
    for (CodeEditor* e : allEditors()) e->setFrameLine(-1);
}

void MainWindow::onDebugStopped(const QString& reason, const DebugFrame& frame) {
    m_curFrame = frame;
    m_hasFrame = !frame.file.isEmpty() && frame.line >= 0;
    m_debug->setRunning(true, true);
    m_termDock->setVisible(true);
    m_bottomTabs->setCurrentWidget(m_debug);
    if (m_hasFrame) {
        openFileAt(frame.file, frame.line + 1);
        if (auto* e = currentEditor()) {
            // Doğru dosya mı? (inline/başka dosya olabilir)
            bool same = QFileInfo(e->filePath()) == QFileInfo(frame.file);
            for (CodeEditor* ed : allEditors()) {
                if (QFileInfo(ed->filePath()) == QFileInfo(frame.file))
                    ed->setFrameLine(frame.line);
                else ed->setFrameLine(-1);
            }
            Q_UNUSED(same);
            e->flashLine(frame.line);
        }
        m_status->setText(QString("Durdu (%1): %2:%3").arg(reason, frame.func)
                              .arg(frame.line + 1));
    } else {
        m_status->setText("Durdu (" + reason + ")");
    }
    onDebugSmartCheck(); // Stage 26: std:: içindeyse otomatik üstten
    // Yığın + değişkenleri tazele (Stage 26: lib filtreli + tüm sekmeler)
    if (m_gdb) {
        m_gdb->stackFrames([this](QList<DebugFrame> frames) {
            if (m_debugSkipLib) {
                frames.erase(std::remove_if(frames.begin(), frames.end(),
                                            [](const DebugFrame& f) {
                                                return f.func.startsWith("std::") ||
                                                       f.file.contains("/usr/include/");
                                            }),
                             frames.end());
            }
            m_debug->setFrames(frames);
        });
        refreshDebugVars(0);
        refreshWatches();
        m_gdb->registers([this](QList<QPair<QString, QString>> regs) {
            m_debug->setRegisters(regs);
        });
        m_gdb->threadList([this](QList<GdbDriver::ThreadInfo> ts) {
            QList<QPair<QString, QString>> items;
            QString cur;
            for (const auto& t : ts) {
                items << qMakePair(t.id, QString("%1: %2 %3").arg(t.id, t.target, t.name));
                Q_UNUSED(cur);
            }
            m_debug->setThreads(items, m_curThread);
        });
        // Disas: geçerli kare dosya+satırındaysa
        if (m_hasFrame && !m_curFrame.file.isEmpty())
            m_gdb->disassemble(m_curFrame.file, m_curFrame.line + 1, 30,
                               [this](QList<QMap<QString, QString>> rows) {
                                   m_debug->setDisas(rows);
                               });
    }
}

void MainWindow::onDebugExited(int code) {
    clearFrameMarks();
    m_debug->setRunning(false, false);
    m_gdbBpNums.clear();
    m_watchNames.clear();
    // Stage 26: çıkış özeti (kod + süre)
    const qint64 ms = m_debugT0.isValid() ? m_debugT0.elapsed() : -1;
    const QString dur = ms < 0 ? "" : QString(" • %1 sn").arg(ms / 1000.0, 0, 'f', 1);
    m_status->setText(code == 0 ? "Program normal çıktı (0)." + dur
                                : QString("Program çıktı (%1).").arg(code) + dur);
    toast(code == 0 ? 1 : 2, m_status->text());
}

// Stage 26: akıllı adım — std:: içine girerse otomatik üstten devam (max 30)
void MainWindow::debugSmartStep() {
    if (!m_gdb || !m_gdb->isDebugging()) return;
    m_smartDepth = 0;
    m_gdb->execStep();
}

void MainWindow::onDebugSmartCheck() {
    if (m_smartDepth < 0 || !m_gdb) return;
    const bool inLib = m_curFrame.func.startsWith("std::") ||
                       m_curFrame.file.contains("/usr/include/") ||
                       m_curFrame.func.startsWith("__");
    if (inLib && m_smartDepth < 30) {
        ++m_smartDepth;
        m_gdb->execNext();
    } else {
        m_smartDepth = -1;
    }
}

// Stage 26: izleme panelini tazele (varobj güncelle + değerleri oku)
void MainWindow::refreshWatches() {
    if (!m_gdb || !m_gdb->isDebugging()) return;
    if (m_watchNames.isEmpty()) {
        m_debug->setWatches({});
        return;
    }
    m_gdb->watchUpdateAll([this](QVariantList) {
        const QStringList exprs = m_watchNames.keys();
        auto* pending = new int(exprs.size());
        auto* vals = new QMap<QString, QString>();
        if (exprs.isEmpty()) {
            delete pending;
            delete vals;
            m_debug->setWatches({});
            return;
        }
        for (const QString& ex : exprs) {
            m_gdb->watchEvaluate(m_watchNames[ex], [this, ex, pending, vals](QString v) {
                (*vals)[ex] = v;
                if (--(*pending) == 0) {
                    QList<QPair<QString, QString>> items;
                    for (auto it = vals->constBegin(); it != vals->constEnd(); ++it)
                        items << qMakePair(it.key(), it.value());
                    m_debug->setWatches(items);
                    delete pending;
                    delete vals;
                }
            });
        }
    });
}

void MainWindow::debugAddWatch(const QString& expr) {
    if (!m_gdb || !m_gdb->isDebugging()) {
        toast(0, "Önce hata ayıklamayı başlatın");
        return;
    }
    m_gdb->watchCreate(expr, [this, expr](QString name) {
        if (name.isEmpty()) {
            toast(2, "İzleme eklenemedi: " + expr.left(60));
            return;
        }
        m_watchNames[expr] = name;
        refreshWatches();
    });
}

void MainWindow::debugRemoveWatch(const QString& expr) {
    if (m_watchNames.contains(expr) && m_gdb) m_gdb->watchDelete(m_watchNames[expr]);
    m_watchNames.remove(expr);
    refreshWatches();
}

void MainWindow::debugReadMemory(const QString& addr) {
    if (!m_gdb || !m_gdb->isDebugging()) return;
    m_gdb->memoryRead(addr, 64, [this, addr](QString dump) {
        m_debug->setMemory(addr, dump.isEmpty() ? "(okunamadı)" : dump);
    });
}

void MainWindow::debugSelectThread(const QString& id) {
    if (!m_gdb || !m_gdb->isDebugging() || id.isEmpty()) return;
    m_curThread = id;
    m_gdb->threadSelect(id);
    refreshDebugVars(0);
}

void MainWindow::debugSetVariable(const QString& expr) {
    if (!m_gdb || !m_gdb->isDebugging()) return;
    bool ok = false;
    const QString v = QInputDialog::getText(this, "Değeri Değiştir",
                                            expr + " =", QLineEdit::Normal, QString(), &ok);
    if (!ok) return;
    m_gdb->setVariable(expr, v, [this, expr](bool good) {
        toast(good ? 1 : 2, good ? "Atandı: " + expr : "Atama başarısız");
        refreshDebugVars(0);
        refreshWatches();
    });
}

// Stage 26: koşullu kesme düzenleyici (koşul + hit-count)
void MainWindow::editBreakpoint(const QString& file, int line) {
    BreakpointStore store;
    const QString path = file.isEmpty() && currentEditor() ? currentEditor()->filePath() : file;
    if (path.isEmpty() || line <= 0) return;
    if (!store.has(path, line)) {
        toggleBreakpoint(path, line);
        if (!store.has(path, line)) return;
    }
    bool ok = false;
    QString cond;
    for (const Breakpoint& b : store.forFile(path))
        if (b.line == line) cond = b.condition;
    cond = QInputDialog::getText(this, "Koşullu Kesme", "Koşul (boşsa her zaman):",
                                 QLineEdit::Normal, cond, &ok);
    if (!ok) return;
    const QString key = QString("%1:%2").arg(path).arg(line);
    store.setCondition(path, line, cond.trimmed());
    // gdb tarafını güncelle (numara biliniyorsa koşulu işlet)
    if (m_gdb && m_gdb->isDebugging() && m_gdbBpNums.contains(key))
        m_gdb->breakCondition(m_gdbBpNums[key], cond.trimmed());
    int hits = 0;
    for (const Breakpoint& b : store.forFile(path))
        if (b.line == line) hits = b.hitCount;
    hits = QInputDialog::getInt(this, "Koşullu Kesme", "Kaç vuruşta bir dur (0=her sefer):",
                                hits, 0, 1000000, 1, &ok);
    if (!ok) return;
    store.setHitCount(path, line, hits);
    if (m_gdb && m_gdb->isDebugging() && m_gdbBpNums.contains(key) && hits > 0)
        m_gdb->breakAfter(m_gdbBpNums[key], hits);
    applyBpMarksAll();
    if (auto* e = currentEditor()) m_debug->setBreakpoints(store.forFile(e->filePath()), e->filePath());
    toast(1, "Kesme noktası güncellendi");
}

// Stage 26: fonksiyon kesme noktası (kalıcı liste)
void MainWindow::debugFunctionBp() {
    bool ok = false;
    const QString fn = QInputDialog::getText(this, "Fonksiyon Kesmesi", "Fonksiyon adı:",
                                             QLineEdit::Normal, QString(), &ok);
    if (!ok || fn.trimmed().isEmpty()) return;
    QSettings q("Verso", "VersoCoder");
    QStringList fns = q.value("debug/funcBps").toStringList();
    if (!fns.contains(fn.trimmed())) {
        fns << fn.trimmed();
        q.setValue("debug/funcBps", fns);
    }
    if (m_gdb && m_gdb->isDebugging())
        m_gdb->breakFunction(fn.trimmed(), [this, fn](QString num) {
            toast(num.isEmpty() ? 2 : 1, num.isEmpty() ? "Kesme konulamadı"
                                                       : "Fonksiyon kesmesi #" + num + ": " + fn);
        });
    else toast(0, "Kaydedildi — sonraki oturumda kurulacak: " + fn.trimmed());
}

// Stage 26: izleme noktası (watchpoint)
void MainWindow::debugWatchpoint() {
    bool ok = false;
    const QString ex = QInputDialog::getText(this, "İzleme Noktası", "İfade:",
                                             QLineEdit::Normal, QString(), &ok);
    if (!ok || ex.trimmed().isEmpty()) return;
    const QString acc = QInputDialog::getItem(this, "İzleme Noktası", "Erişim:",
                                              {"yazma", "okuma", "okuma+yazma"}, 0,
                                              false, &ok);
    if (!ok) return;
    const QString mode = acc.startsWith("okuma+y") ? "rw" : (acc.startsWith("okuma") ? "r" : "");
    if (!m_gdb || !m_gdb->isDebugging()) {
        toast(0, "Önce hata ayıklamayı başlatın");
        return;
    }
    m_gdb->breakWatch(ex.trimmed(), mode, [this, ex](QString num) {
        toast(num.isEmpty() ? 2 : 1, num.isEmpty() ? "İzleme konulamadı"
                                                   : "İzleme #" + num + ": " + ex);
    });
}

// Stage 26: çalışan sürece bağlan (pid listesi)
void MainWindow::debugAttach() {
    QProcess ps;
    ps.start("ps", {"-eo", "pid,comm", "--sort=pid"});
    if (!ps.waitForFinished(5000)) { toast(3, "ps çalışmadı"); return; }
    QStringList items;
    for (const QString& ln : QString::fromUtf8(ps.readAllStandardOutput()).split('\n')) {
        const QString t = ln.trimmed();
        if (!t.isEmpty() && t[0].isDigit()) items << t;
    }
    if (items.isEmpty()) { toast(0, "Süreç listelenemedi"); return; }
    bool ok = false;
    const QString sel = QInputDialog::getItem(this, "Sürece Bağlan", "PID:", items, 0,
                                              true, &ok);
    if (!ok) return;
    const int pid = sel.section(' ', 0, 0).toInt();
    if (pid <= 0) return;
    AppSettings s = SettingsManager::instance().load();
    if (!m_gdb->isRunning() && !m_gdb->start(s.gdbPath)) return;
    m_termDock->setVisible(true);
    m_bottomTabs->setCurrentWidget(m_debug);
    m_debug->setRunning(true, false);
    m_gdb->attach(pid, [this, pid](bool good) {
        if (!good) {
            toast(3, "Bağlanılamadı (yetki? ptrace_scope?)");
            m_debug->setRunning(false, false);
            return;
        }
        m_debugT0.start();
        m_status->setText(QString("Bağlanıldı: pid %1").arg(pid));
    });
}

// Stage 26: core dump ile aç
void MainWindow::debugOpenCore() {
    const QString prog = QFileDialog::getOpenFileName(this, "Çalıştırılabilir dosya", m_root);
    if (prog.isEmpty()) return;
    const QString core = QFileDialog::getOpenFileName(this, "Core dosyası",
                                                      QFileInfo(prog).absolutePath(),
                                                      "Core (*)");
    if (core.isEmpty()) return;
    AppSettings s = SettingsManager::instance().load();
    if (!m_gdb->isRunning() && !m_gdb->start(s.gdbPath)) return;
    m_termDock->setVisible(true);
    m_bottomTabs->setCurrentWidget(m_debug);
    m_debug->setRunning(true, false);
    m_gdb->openCore(prog, core, [this](bool good) {
        if (!good) {
            toast(3, "Core açılamadı");
            m_debug->setRunning(false, false);
            return;
        }
        m_debugT0.start();
        m_gdb->stackFrames([this](QList<DebugFrame> frames) {
            m_debug->setFrames(frames);
            if (!frames.isEmpty() && !frames.first().file.isEmpty()) {
                openFileAt(frames.first().file, frames.first().line + 1);
                m_status->setText("Core: " + frames.first().func);
            }
        });
        refreshDebugVars(0);
    });
}

// Stage 26: kaynak eşleme (substitute-path)
void MainWindow::debugSubstitutePath() {
    bool ok = false;
    const QString from = QInputDialog::getText(this, "Kaynak Eşleme", "Derlemedeki yol:",
                                               QLineEdit::Normal, QString(), &ok);
    if (!ok || from.trimmed().isEmpty()) return;
    const QString to = QInputDialog::getText(this, "Kaynak Eşleme", "Gerçek yol:",
                                             QLineEdit::Normal, m_root, &ok);
    if (!ok) return;
    if (m_gdb && m_gdb->isRunning()) {
        m_gdb->substitutePath(from, to);
        toast(1, "Eşlendi: " + from + " → " + to);
    } else toast(0, "Önce gdb başlatın (oturumda uygulanır)");
}

void MainWindow::debugEvaluate(const QString& expr) {
    if (!m_gdb || !m_gdb->isDebugging()) {
        m_debug->appendOutput("(hata ayıklama yok)\n", true);
        return;
    }
    m_gdb->evaluate(expr, [this, expr](QString v) {
        m_debug->appendOutput(QString("%1 = %2\n").arg(expr, v.isEmpty() ? "?" : v));
    });
}

void MainWindow::debugConsole(const QString& cmd) {
    if (!m_gdb || !m_gdb->isRunning()) {
        m_debug->appendOutput("(gdb çalışmıyor)\n", true);
        return;
    }
    m_debug->appendOutput("(gdb) " + cmd + "\n");
    if (cmd.startsWith('-')) {
        m_gdb->command(cmd, [this](QVariantMap r) {
            m_debug->appendOutput(QJsonDocument::fromVariant(r).toJson(QJsonDocument::Compact)
                                  + "\n");
        });
    } else {
        QString c = cmd;
        m_gdb->command("-interpreter-exec console \"" + c.replace('"', "\\\"") + "\"",
                       [this](QVariantMap) {});
    }
}

// ---------- Stage 14: test gezgini ----------

void MainWindow::discoverTests() {
    const QList<TestRunner> runners = TestDiscovery::findRunners(m_root);
    if (runners.isEmpty()) {
        m_status->setText("Test çalıştırıcı bulunamadı (ctest/gtest/pytest/unittest).");
        toast(2, "Test çalıştırıcı bulunamadı.");
        return;
    }
    m_testRunner = runners.first();
    m_hasRunner = true;
    m_termDock->setVisible(true);
    m_bottomTabs->setCurrentWidget(m_tests);
    m_status->setText(QString("Testler listeleniyor (%1)...").arg(m_testRunner.kind));
    QProcess* p = new QProcess(this);
    const QStringList cmd = TestDiscovery::listCommand(m_testRunner);
    p->setWorkingDirectory(m_testRunner.kind == "ctest" ? m_testRunner.path : m_root);
    connect(p, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this,
            [this, p](int, QProcess::ExitStatus) {
                const QString out = QString::fromUtf8(p->readAllStandardOutput())
                    + QString::fromUtf8(p->readAllStandardError());
                p->deleteLater();
                if (m_testRunner.kind == "unittest") {
                    // unittest listesi statik taramadan (işlem çıktısı kullanılmaz)
                    m_testCases = TestDiscovery::parseList(m_testRunner, QString());
                } else {
                    m_testCases = TestDiscovery::parseList(m_testRunner, out);
                }
                m_tests->setTests(m_testCases);
                m_status->setText(QString("%1 test bulundu (%2).")
                                      .arg(m_testCases.size())
                                      .arg(m_testRunner.kind));
            });
    p->start(cmd.first(), cmd.mid(1));
}

static QList<TestCase> parseTestOutput(const TestRunner& r, const QString& out) {
    if (r.kind == "gtest") return TestParser::parseGtest(out);
    if (r.kind == "pytest" || r.kind == "unittest") return TestParser::parsePytest(out);
    return TestParser::parseCtest(out);
}

void MainWindow::runAllTests() {
    if (!m_hasRunner) { discoverTests(); return; }
    m_testQueue.clear();
    runOneTest(QString());
}

void MainWindow::runFailedTests() {
    if (!m_hasRunner) { discoverTests(); return; }
    const QStringList ids = m_tests ? m_tests->failedIds() : QStringList();
    if (ids.isEmpty()) {
        toast(0, "Başarısız test yok");
        return;
    }
    m_testQueue = ids;
    m_status->setText(QString("%1 başarısız test koşturuluyor...").arg(ids.size()));
    runOneTest(m_testQueue.takeFirst());
}

void MainWindow::runOneTest(const QString& testId) {
    if (!m_hasRunner) { discoverTests(); return; }
    if (m_testProc && m_testProc->state() != QProcess::NotRunning) {
        m_status->setText("Test çalışıyor, önce durdurun.");
        return;
    }
    m_termDock->setVisible(true);
    m_bottomTabs->setCurrentWidget(m_tests);
    m_tests->setRunning(true);
    m_tests->clearLog();
    m_tests->appendLog(QString("\n$ %1\n")
                           .arg(TestDiscovery::runCommand(m_testRunner, m_root, testId)
                                    .join(' ')));
    m_testProc = new QProcess(this);
    const QStringList cmd = TestDiscovery::runCommand(m_testRunner, m_root, testId);
    m_testProc->setWorkingDirectory(m_testRunner.kind == "ctest" ? m_testRunner.path : m_root);
    connect(m_testProc, &QProcess::readyReadStandardOutput, this, [this]() {
        m_tests->appendLog(QString::fromUtf8(m_testProc->readAllStandardOutput()));
    });
    connect(m_testProc, &QProcess::readyReadStandardError, this, [this]() {
        m_tests->appendLog(QString::fromUtf8(m_testProc->readAllStandardError()));
    });
    connect(m_testProc, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this,
            [this, testId](int code, QProcess::ExitStatus) {
                m_tests->setRunning(false);
                const QString log = m_tests->logText();
                const QList<TestCase> res = parseTestOutput(m_testRunner, log);
                if (!res.isEmpty()) m_tests->setResults(res);
                int pass = 0, fail = 0;
                for (const TestCase& t : res) {
                    if (t.status == "pass") ++pass;
                    else if (t.status == "fail") ++fail;
                }
                m_tests->appendLog(QString("\n[test bitti: çıkış %1]\n").arg(code));
                applyBuildProblems(log, "test");
                m_status->setText(testId.isEmpty()
                    ? QString("Testler: %1 geçti, %2 kaldı.").arg(pass).arg(fail)
                    : QString("%1: %2").arg(testId, fail ? "KALDI" : "GEÇTİ"));
                m_testProc->deleteLater();
                m_testProc = nullptr;
                if (!m_testQueue.isEmpty() && !testId.isEmpty())
                    runOneTest(m_testQueue.takeFirst()); // başarısız kuyruğu
            });
    m_testProc->start(cmd.first(), cmd.mid(1));
}

QString MainWindow::testLog() const {
    return m_tests ? m_tests->logText() : QString();
}

void MainWindow::stopTests() {
    m_testQueue.clear(); // kuyruk da durur (bitişte devam etmez)
    if (m_testProc && m_testProc->state() != QProcess::NotRunning) {
        m_testProc->kill();
        m_tests->setRunning(false);
        m_status->setText("Test durduruldu.");
    }
}

// ---------- Stage 14: kapsama (gcov) ----------

void MainWindow::runCoverage() {
    // .gcda dosyalarını bul (önce programı çalıştırarak üret)
    LaunchConfig lc = LaunchConfig::load(m_root);
    const QString prog = lc.resolvedProgram(m_root);
    if (!QFile::exists(prog)) {
        toast(2, "Program bulunamadı (launch.json → program). Önce derleyin.");
        return;
    }
    m_status->setText("Kapsama için program çalıştırılıyor...");
    QProcess* run = new QProcess(this);
    run->setWorkingDirectory(lc.resolvedCwd(m_root));
    connect(run, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this,
            [this, run](int, QProcess::ExitStatus) {
                run->deleteLater();
                collectCoverage();
            });
    run->start(prog, lc.args);
    if (!run->waitForStarted(5000)) {
        run->deleteLater();
        toast(3, "Program başlatılamadı: " + prog);
    }
}

void MainWindow::collectCoverage() {
    // Kök altındaki .gcda'lar → gcov --stdout → ısı haritası
    QStringList gcdas;
    QDirIterator it(m_root, {"*.gcda"}, QDir::Files, QDirIterator::Subdirectories);
    int guard = 0;
    while (it.hasNext() && guard++ < 60) gcdas << it.next();
    if (gcdas.isEmpty()) {
        toast(2, "Kapsama verisi yok (.gcda bulunamadı). --coverage ile derleyin.");
        return;
    }
    m_coverage.clear();
    int files = 0;
    double sum = 0;
    QSet<QString> seenSrc;
    for (const QString& gcda : std::as_const(gcdas)) {
        const QDir objDir = QFileInfo(gcda).dir();
        const QString stem = QFileInfo(gcda).completeBaseName();
        // Kaynağı bul (aynı dizin + kök taraması)
        QString src;
        for (const QString& ext : {".cpp", ".c", ".cc", ".cxx"}) {
            if (QFile::exists(objDir.absoluteFilePath(stem + ext))) {
                src = objDir.absoluteFilePath(stem + ext);
                break;
            }
        }
        if (src.isEmpty()) {
            QDirIterator sit(m_root, {stem + ".cpp", stem + ".c", stem + ".cc"},
                             QDir::Files, QDirIterator::Subdirectories);
            if (sit.hasNext()) src = sit.next();
        }
        if (src.isEmpty() || seenSrc.contains(src)) continue;
        seenSrc << src;
        QProcess gcov;
        gcov.setWorkingDirectory(QDir::tempPath());
        gcov.start("gcov", {"--stdout", "-o", objDir.absolutePath(), src});
        if (!gcov.waitForFinished(15000)) continue;
        const GcovFile gf = GcovParser::parse(
            QString::fromUtf8(gcov.readAllStandardOutput()));
        if (gf.coverable() == 0) continue;
        // Editör dosyasıyla eşleştir (tam yol ya da dosya adı)
        QString key = gf.source.isEmpty() ? src : gf.source;
        if (!QFile::exists(key)) {
            // gcov Source: satırı göreli olabilir — dosya adıyla eşleştir
            key = src;
        }
        QMap<int, int>& m = m_coverage[key];
        for (const GcovLine& l : gf.lines)
            if (l.hits >= 0) {
                if (!m.contains(l.line)) m[l.line] = (int)l.hits;
                else m[l.line] = qMax(m[l.line], (int)l.hits);
            }
        sum += gf.percent();
        ++files;
    }
    // Açık editörlere uygula (tam yol + dosya adı eşleşmesi)
    for (CodeEditor* e : allEditors()) {
        if (m_coverage.contains(e->filePath())) { applyCoverageMarks(e); continue; }
        for (auto it = m_coverage.begin(); it != m_coverage.end(); ++it) {
            if (QFileInfo(it.key()).fileName() == QFileInfo(e->filePath()).fileName()) {
                e->setCoverage(it.value());
                break;
            }
        }
    }
    if (files == 0) {
        toast(2, "Kapsama ayrıştırılamadı (gcov çıktısı boş).");
        return;
    }
    toast(1, QString("Kapsama: %%%1 (%2 dosya)").arg(sum / files, 0, 'f', 1).arg(files));
    m_status->setText(QString("Kapsama %%%1 — yeşil=çalıştı, kırmızı=kapsanmıyor.")
                          .arg(sum / files, 0, 'f', 1));
}

void MainWindow::editLaunchConfig() {
    const QString p = LaunchConfig::configPath(m_root);
    if (!QFile::exists(p)) {
        LaunchConfig d = LaunchConfig::defaults(m_root);
        d.save(m_root);
    }
    openFileAt(p, 1);
}

// ---------- Stage 14: derleme/test sorunları → Sorunlar ----------

void MainWindow::applyBuildProblems(const QString& output, const QString& source) {
    m_buildDiags.clear();
    for (const LspDiag& d : ProblemMatcher::match(output, source)) {
        QString path = d.path;
        if (!QDir::isAbsolutePath(path))
            path = QDir(m_root).absoluteFilePath(path);
        if (!QFile::exists(path)) {
            // Kök altında aynı adlı dosya ara (derleyiciler göreli yazar)
            QDirIterator it(m_root, {QFileInfo(path).fileName()}, QDir::Files,
                            QDirIterator::Subdirectories);
            if (it.hasNext()) path = it.next();
            else continue;
        }
        LspDiag dd = d;
        dd.path = QFileInfo(path).absoluteFilePath();
        m_buildDiags[dd.path] << dd;
    }
    // Boş olmayanları koru, diğer dosyaların eski girdilerini temizle
    refreshProblemView();
    if (auto* e = currentEditor())
        if (m_buildDiags.contains(e->filePath()))
            e->setDiagnostics(mergedDiags3(m_diags, m_spellDiags, m_buildDiags,
                                           e->filePath()));
    int n = 0;
    for (auto it = m_buildDiags.begin(); it != m_buildDiags.end(); ++it) n += it.value().size();
    if (n > 0) {
        m_termDock->setVisible(true);
        m_status->setText(QString("%1 derleme/test sorunu (Sorunlar panelinde)").arg(n));
    }
}
