// MainWindowLsp.cpp — MainWindow'un lsp dilimi.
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

void MainWindow::refreshProblemView() {
    QMap<QString, QList<LspDiag>> all = m_diags;
    for (auto it = m_spellDiags.begin(); it != m_spellDiags.end(); ++it)
        all[it.key()].append(it.value());
    for (auto it = m_buildDiags.begin(); it != m_buildDiags.end(); ++it)
        all[it.key()].append(it.value());
    m_problems->setDiagnostics(all);
    // Stage 9: sorun sayısı çipi
    int total = 0, errors = 0;
    for (auto it = all.begin(); it != all.end(); ++it) {
        total += it.value().size();
        for (const LspDiag& d : it.value())
            if (d.severity == 1) ++errors;
    }
    if (m_chipProblems) {
        m_chipProblems->setText(total > 0 ? QString("⚠ %1 sorun").arg(total) : "✓ 0 sorun");
        const char* objName = errors > 0 ? "chipErr" : (total > 0 ? "chipWarn" : "chipOk");
        if (m_chipProblems->objectName() != objName) {
            m_chipProblems->setObjectName(objName);
            m_chipProblems->style()->unpolish(m_chipProblems);
            m_chipProblems->style()->polish(m_chipProblems);
        }
    }
}

// Stage 17: geçerli editörün tanılarını minimap sağ şeridine yansıt
void MainWindow::refreshDiagMinimap() {
    auto* e = currentEditor();
    if (!e || !m_minimap) return;
    QMap<int, int> marks; // 1-based satır → en kötü severity
    for (const LspDiag& d :
         mergedDiags3(m_diags, m_spellDiags, m_buildDiags, e->filePath())) {
        const int ln = d.line + 1;
        auto it = marks.find(ln);
        if (it == marks.end() || d.severity < it.value()) marks[ln] = d.severity;
    }
    m_minimap->setDiagMarks(marks);
}

// --- LSP ---
LspClient* MainWindow::lspClientFor(const QString& suffix, QString& langId) {
    AppSettings s = SettingsManager::instance().load();
    if (!s.lspEnabled) return nullptr;
    const LspServerDef* def = LspServers::forSuffix(suffix);
    if (!def) return nullptr;
    langId = def->lang;
    LspClient* c = nullptr;
    if (def->lang == "cpp") c = m_lspCpp;
    else if (def->lang == "python") c = m_lspPy;
    else if (def->lang == "rust") c = m_lspRs;
    else if (def->lang == "go") c = m_lspGo;
    else c = m_lspJs;
    if (!c) return nullptr;
    if (!c->isRunning() && !m_lspWarned) {
        // Stage 31: 60 sn içinde 3+ çökme → 5 dk bekleme (fırtına koruması)
        {
            QList<qint64>& hist = m_lspRestarts[c];
            const qint64 now = QDateTime::currentMSecsSinceEpoch();
            while (!hist.isEmpty() && now - hist.first() > 60000) hist.removeFirst();
            if (hist.size() >= 3) {
                const qint64 wait = 300000 - (now - hist.first());
                if (wait > 0) {
                    m_status->setText(
                        QString("LSP beklemede (çökme fırtınası) — %1 sn").arg(wait / 1000));
                    return nullptr;
                }
                hist.clear();
            }
        }
        QString prog;
        QStringList args = def->args;
        if (def->lang == "python") {
            // Stage 27: proje venv'i öncelikli
            prog = LspServers::pythonExe(m_root);
            if (!LspServers::pythonVenvs(m_root).isEmpty())
                m_status->setText("venv pylsp: " + prog);
        } else {
            prog = LspServers::findProgram(def->program);
        }
        if (prog.isEmpty()) {
            m_status->setText(def->program + " bulunamadı — " + def->installHint);
            return nullptr;
        }
        if (!c->start(prog, args, m_root)) return nullptr;
        m_lspRestarts[c] << QDateTime::currentMSecsSinceEpoch(); // Stage 31
        reopenLspDocs(c, def->lang, def->suffixes); // Stage 27: çökme sonrası belgeleri geri aç
    }
    return c->isRunning() ? c : nullptr;
}

void MainWindow::onDiagnostics(const QString& path, const QList<LspDiag>& diags) {
    m_diags[path] = diags;
    refreshProblemView();
    if (auto* e = currentEditor())
        if (e->filePath() == path) {
            e->setDiagnostics(mergedDiags3(m_diags, m_spellDiags, m_buildDiags, path));
            refreshDiagMinimap(); // Stage 17
        }
    int total = 0;
    for (auto it = m_diags.begin(); it != m_diags.end(); ++it) total += it.value().size();
    for (auto it = m_spellDiags.begin(); it != m_spellDiags.end(); ++it) total += it.value().size();
    for (auto it = m_buildDiags.begin(); it != m_buildDiags.end(); ++it) total += it.value().size();
    if (total > 0) m_status->setText(QString("%1 sorun (⚠ panelinde)").arg(total));
    // Stage 9: aktivite çubuğu ikon butonunda sayı rozeti
    m_btnProblems->setText(total > 0 ? QString::number(total) : QString());
    refreshActivityIcons();
}

void MainWindow::lspDefinition() {
    auto* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    QString lang;
    LspClient* c = lspClientFor(QFileInfo(e->filePath()).suffix(), lang);
    if (!c) { m_status->setText("Bu dil için LSP yok."); return; }
    if (!c->isReady()) { withLspReady(c, [this]() { lspDefinition(); }); return; }
    QTextCursor cur = e->textCursor();
    c->requestDefinition(e->filePath(), cur.blockNumber(), cur.columnNumber(),
        [this](QJsonObject res) {
            // Yanıt: tek Location | Location[] | LocationLink[] (clangd dizi döner)
            const QList<LspLocation> locs = LocationSet::parse(res);
            if (locs.isEmpty()) { m_status->setText("Tanım bulunamadı."); return; }
            const LspLocation& l = locs.first();
            openFileAt(l.path, l.line + 1);
            if (auto* ne = currentEditor()) ne->flashLine(l.line);
        });
}

void MainWindow::lspHover() {
    auto* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    QString lang;
    LspClient* c = lspClientFor(QFileInfo(e->filePath()).suffix(), lang);
    if (!c) { m_status->setText("Bu dil için LSP yok."); return; }
    if (!c->isReady()) { withLspReady(c, [this]() { lspHover(); }); return; }
    QTextCursor cur = e->textCursor();
    QRect r = e->cursorRect(cur);
    // Sembol adı: imleçteki kelime
    QString sym = cur.hasSelection() ? cur.selectedText().left(80) : QString();
    if (sym.isEmpty()) {
        QTextCursor w = cur;
        w.select(QTextCursor::WordUnderCursor);
        sym = w.selectedText().left(80);
    }
    const QString title = QString("%1 — %2").arg(QFileInfo(e->filePath()).fileName(), sym);
    c->requestHover(e->filePath(), cur.blockNumber(), cur.columnNumber(),
        [this, e, r, title](QJsonObject res) {
            QString text;
            QJsonValue cv = res["contents"];
            if (cv.isString()) text = cv.toString();
            else if (cv.isObject()) text = cv.toObject()["value"].toString();
            else if (cv.isArray() && !cv.toArray().isEmpty()) {
                QJsonValue v0 = cv.toArray().first();
                text = v0.isString() ? v0.toString() : v0.toObject()["value"].toString();
            }
            if (text.isEmpty()) text = "(bilgi yok)";
            // Stage 11: düz tooltip yerine temalı zengin kart
            const ThemeTokens tk = ThemeManager::instance().tokens();
            HoverCard::Colors hc;
            hc.bg = tk.surface.name();
            hc.border = tk.border.name();
            hc.title = tk.accent.name();
            hc.text = tk.text.name();
            hc.code = tk.synString.name();
            hc.codeBg = tk.bg.name();
            hc.dim = tk.textDim.name();
            QToolTip::showText(e->mapToGlobal(r.bottomRight()),
                               HoverCard::render(title, text.left(1500), hc), e);
        });
}

// ---------- Stage 13: dil zekâsı ----------

void MainWindow::withLspReady(LspClient* c, std::function<void()> fn) {
    if (!c) return;
    if (c->isReady()) { fn(); return; }
    m_status->setText("LSP hazırlanıyor — hazır olunca çalışacak...");
    connect(c, &LspClient::started, this, [fn]() { fn(); }, Qt::SingleShotConnection);
}

static QString lspWordUnderCursor(CodeEditor* e) {
    QTextCursor c = e->textCursor();
    if (c.hasSelection()) return c.selectedText().left(80);
    QTextCursor w = c;
    w.select(QTextCursor::WordUnderCursor);
    return w.selectedText().left(80);
}

void MainWindow::requestCompletion(bool autoTrigger) {
    auto* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    AppSettings s = SettingsManager::instance().load();
    if (autoTrigger && !s.autoComplete) return;
    QString lang;
    LspClient* c = lspClientFor(QFileInfo(e->filePath()).suffix(), lang);
    if (!c) {
        if (!autoTrigger) m_status->setText("Bu dil için LSP yok.");
        return;
    }
    if (!c->hasCap("completionProvider")) {
        if (!autoTrigger) m_status->setText("Sunucu tamamlama desteklemiyor.");
        return;
    }
    if (!c->isReady()) {
        if (!autoTrigger) withLspReady(c, [this]() { requestCompletion(false); });
        else withLspReady(c, [this]() { requestCompletion(true); });
        return;
    }
    QTextCursor cur = e->textCursor();
    const QString prefix = e->completionPrefix();
    if (autoTrigger && prefix.size() < 2) return; // gürültüyü azalt
    pushDocToLsp(e);
    if (m_pendingCompleteId >= 0) c->cancelRequest(m_pendingCompleteId);
    m_pendingCompleteId = c->request("textDocument/completion",
        QJsonObject{{"textDocument", QJsonObject{{"uri", LspClient::pathToUri(e->filePath())}}},
                    {"position", QJsonObject{{"line", cur.blockNumber()},
                                             {"character", cur.columnNumber()}}},
                    {"context", QJsonObject{{"triggerKind", autoTrigger ? 2 : 1}}}},
        [this, e, prefix, autoTrigger](QJsonObject res) {
            m_pendingCompleteId = -1;
            if (e != currentEditor()) return;
            QList<CompletionItem> items = CompletionList::parse(res);
            items = CompletionList::filter(items, autoTrigger ? prefix : e->completionPrefix());
            if (items.isEmpty()) {
                if (!autoTrigger) m_status->setText("Öneri yok.");
                return;
            }
            QRect r = e->cursorRect(e->textCursor());
            m_completion->showItems(items, e->mapToGlobal(r.bottomRight()));
        });
}

void MainWindow::onCompletionChosen(const CompletionItem& item) {
    auto* e = currentEditor();
    if (!e || item.label.isEmpty()) return;
    // Öneki sil + insertText yaz
    QTextCursor c = e->textCursor();
    const QString prefix = e->completionPrefix();
    if (!prefix.isEmpty()) {
        c.movePosition(QTextCursor::Left, QTextCursor::KeepAnchor, prefix.size());
        c.removeSelectedText();
    }
    c.insertText(item.insertText.isEmpty() ? item.label : item.insertText);
    e->setTextCursor(c);
    pushDocToLsp(e);
}

void MainWindow::showReferences() {
    auto* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    QString lang;
    LspClient* c = lspClientFor(QFileInfo(e->filePath()).suffix(), lang);
    if (!c) { m_status->setText("Bu dil için LSP yok."); return; }
    const QString sym = lspWordUnderCursor(e);
    if (sym.isEmpty()) { m_status->setText("İmleçte sembol yok."); return; }
    if (!c->isReady()) { withLspReady(c, [this]() { showReferences(); }); return; }
    QTextCursor cur = e->textCursor();
    m_status->setText("Referanslar aranıyor: " + sym);
    c->requestReferences(e->filePath(), cur.blockNumber(), cur.columnNumber(),
        [this, sym](QJsonObject res) {
            QList<LspLocation> locs = LocationSet::parse(res);
            if (locs.isEmpty()) { m_status->setText("Referans bulunamadı."); return; }
            ReferencesDialog d(sym, locs, this);
            if (d.exec() == QDialog::Accepted && !d.selected().path.isEmpty()) {
                const LspLocation l = d.selected();
                openFileAt(l.path, l.line + 1);
                if (auto* ne = currentEditor()) ne->flashLine(l.line);
            }
        });
}

void MainWindow::renameSymbol() {
    auto* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    QString lang;
    LspClient* c = lspClientFor(QFileInfo(e->filePath()).suffix(), lang);
    if (!c) { m_status->setText("Bu dil için LSP yok."); return; }
    const QString sym = lspWordUnderCursor(e);
    if (sym.isEmpty()) { m_status->setText("İmleçte sembol yok."); return; }
    if (!c->isReady()) { withLspReady(c, [this]() { renameSymbol(); }); return; }
    bool ok = false;
    const QString name = QInputDialog::getText(this, "Yeniden Adlandır",
        QString("Yeni ad (%1):").arg(sym), QLineEdit::Normal, sym, &ok);
    if (!ok || name.trimmed().isEmpty() || name == sym) return;
    QTextCursor cur = e->textCursor();
    const QString path = e->filePath();
    const QString oldText = e->toPlainText();
    c->requestRename(path, cur.blockNumber(), cur.columnNumber(), name.trimmed(),
        [this, path, oldText, sym, name](QJsonObject res) {
            QList<LspTextEdit> edits = TextEdits::parseWorkspace(res);
            if (edits.isEmpty()) edits = TextEdits::parse(res);
            if (edits.isEmpty()) { m_status->setText("Yeniden adlandırma desteklenmiyor."); return; }
            // Dosyalar arası mı?
            bool multi = false;
            for (const LspTextEdit& ed : edits)
                if (!ed.file.isEmpty() && ed.file != path) { multi = true; break; }
            if (multi) {
                // Stage 24: proje geneli önizleme + dosya dışlama
                QMap<QString, QList<LspTextEdit>> byFile;
                for (const LspTextEdit& ed : edits)
                    byFile[ed.file.isEmpty() ? path : ed.file] << ed;
                RenamePreviewDialog md(sym, edits, oldText, this);
                md.setFileList(byFile.keys());
                if (md.exec() != QDialog::Accepted) return;
                const QSet<QString> excl(md.excludedFiles().begin(),
                                         md.excludedFiles().end());
                QList<LspTextEdit> sim = edits;
                for (LspTextEdit& ed : sim) ed.newText = md.newName();
                QMap<QString, QList<LspTextEdit>> keep;
                for (const LspTextEdit& ed : sim) {
                    const QString f = ed.file.isEmpty() ? path : ed.file;
                    if (!excl.contains(f)) keep[f] << ed;
                }
                int n = 0;
                for (auto it = keep.begin(); it != keep.end(); ++it) {
                    if (it.key() == path) {
                        if (auto* ce = currentEditor()) {
                            ce->setPlainText(TextEdits::apply(oldText, it.value()));
                            pushDocToLsp(ce);
                        }
                    } else {
                        QFile f(it.key());
                        if (f.open(QIODevice::ReadOnly | QIODevice::Text)) {
                            QString t = QString::fromUtf8(f.readAll());
                            f.close();
                            if (f.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
                                f.write(TextEdits::apply(t, it.value()).toUtf8());
                                f.close();
                            }
                        }
                    }
                    n += it.value().size();
                }
                toast(1, QString("%1 yerde yeniden adlandırıldı").arg(n));
                return;
            }
            RenamePreviewDialog d(sym, edits, oldText, this);
            if (d.exec() == QDialog::Accepted) {
                QList<LspTextEdit> sim = edits;
                for (LspTextEdit& ed : sim) ed.newText = d.newName();
                if (auto* ce = currentEditor())
                    if (ce->filePath() == path) {
                        ce->setPlainText(TextEdits::apply(oldText, sim));
                        pushDocToLsp(ce);
                        toast(1, QString("%1 yerde uygulandı").arg(sim.size()));
                    }
            }
        });
}

void MainWindow::showCodeActions() {
    auto* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    QString lang;
    LspClient* c = lspClientFor(QFileInfo(e->filePath()).suffix(), lang);
    if (!c) { m_status->setText("Bu dil için LSP yok."); return; }
    if (!c->isReady()) { withLspReady(c, [this]() { showCodeActions(); }); return; }
    QTextCursor cur = e->textCursor();
    QTextCursor c1(e->document());
    c1.setPosition(cur.selectionStart());
    QTextCursor c2(e->document());
    c2.setPosition(cur.selectionEnd());
    const int sln = c1.blockNumber(), slc = c1.columnNumber();
    const int eln = c2.blockNumber(), elc = c2.columnNumber();
    c->requestCodeAction(e->filePath(), sln, slc, eln, elc, {},
        [this, e](QJsonObject res) {
            QList<CodeActionItem> items = CodeActionList::parse(res);
            if (items.isEmpty()) { m_status->setText("Önerilen düzeltme yok."); return; }
            QMenu menu(this);
            for (const CodeActionItem& it : items) {
                QString label = it.title;
                if (!it.kind.isEmpty()) label += QString("  [%1]").arg(it.kind);
                QAction* act = menu.addAction(label);
                connect(act, &QAction::triggered, this, [this, e, it]() {
                    applyCodeAction(e, it);
                });
            }
            menu.exec(QCursor::pos());
        });
}

// Yardımcı: CodeAction uygula (edit → metne, command → sunucuya ilet)
void MainWindow::applyCodeAction(CodeEditor* e, const CodeActionItem& it) {
    QString lang;
    LspClient* c = lspClientFor(QFileInfo(e->filePath()).suffix(), lang);
    if (!c) return;
    const QJsonObject o = it.raw;
    if (o.contains("edit") && o["edit"].isObject()) {
        QList<LspTextEdit> edits = TextEdits::parseWorkspace(
            QJsonObject{{"result", o["edit"].toObject()}});
        if (edits.isEmpty()) edits = TextEdits::parse(
            QJsonObject{{"result", o["edit"].toObject()["changes"]}});
        // changes doğrudan uri-> [] ise:
        if (edits.isEmpty() && o["edit"].toObject().contains("changes")) {
            QJsonObject ch = o["edit"].toObject()["changes"].toObject();
            for (auto k = ch.begin(); k != ch.end(); ++k)
                edits << TextEdits::parseArray(k.value().toArray(), LspClient::uriToPath(k.key()));
        }
        if (!edits.isEmpty()) {
            // Yalnızca geçerli dosya desteklenir (çok dosyalı rename yolunu kullanır)
            QList<LspTextEdit> mine;
            for (const LspTextEdit& ed : edits)
                if (ed.file.isEmpty() || ed.file == e->filePath()) mine << ed;
            if (!mine.isEmpty()) {
                e->setPlainText(TextEdits::apply(e->toPlainText(), mine));
                pushDocToLsp(e);
                toast(1, "Düzeltme uygulandı: " + it.title);
                return;
            }
        }
    }
    if (o.contains("command")) {
        QJsonObject cmd = o["command"].isObject() ? o["command"].toObject() : o;
        QJsonArray args = cmd["arguments"].toArray();
        c->request("workspace/executeCommand",
                   QJsonObject{{"command", cmd["command"].toString()}, {"arguments", args}},
                   [this, e](QJsonObject) {
                       pushDocToLsp(e);
                       toast(1, "Komut çalıştırıldı.");
                   });
        return;
    }
    m_status->setText("Bu eylem uygulanamadı.");
}

void MainWindow::showSignatureHelp(bool autoTrigger) {
    auto* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    QString lang;
    LspClient* c = lspClientFor(QFileInfo(e->filePath()).suffix(), lang);
    if (!c) {
        if (!autoTrigger) m_status->setText("Bu dil için LSP yok.");
        return;
    }
    if (!c->hasCap("signatureHelpProvider")) {
        if (!autoTrigger) m_status->setText("Sunucu imza yardımı vermiyor.");
        return;
    }
    if (!c->isReady()) {
        if (!autoTrigger) withLspReady(c, [this]() { showSignatureHelp(false); });
        return;
    }
    QTextCursor cur = e->textCursor();
    c->requestSignature(e->filePath(), cur.blockNumber(), cur.columnNumber(),
        [this, e](QJsonObject res) {
            SignatureHelpData d = SignatureHelp::parse(res);
            if (d.empty()) return;
            if (e != currentEditor()) return;
            // Stage 27: overload döngüsü için sakla
            m_lastSig = d;
            m_lastSigEditor = e;
            showSigTooltip();
        });
}

// ============ Stage 27: LSP derinliği ============

// Akıllı seçim: önce sunucu aralığı, yoksa yerel büyütme
void MainWindow::expandSelectionSmart() {
    CodeEditor* e = currentEditor();
    if (!e) return;
    QString lang;
    LspClient* c = !e->filePath().isEmpty()
        ? lspClientFor(QFileInfo(e->filePath()).suffix(), lang)
        : nullptr;
    QTextCursor cur = e->textCursor();
    if (!c || !c->isReady() || !c->hasCap("selectionRangeProvider")) {
        e->expandSelection();
        return;
    }
    const QList<QPair<int, int>> pos = {
        qMakePair(cur.blockNumber(), cur.columnNumber())};
    c->requestSelectionRange(e->filePath(), pos, [this, e](QJsonObject res) {
        if (e != currentEditor()) return;
        QJsonArray arr = res["result"].toArray();
        if (arr.isEmpty()) { e->expandSelection(); return; }
        // İlk aralığın ebeveynine genişlet (mevcut seçimi kapsayan üst aralık)
        QTextCursor cur = e->textCursor();
        const int s0 = cur.selectionStart(), e0 = cur.selectionEnd();
        QJsonObject node = arr[0].toObject();
        QJsonObject best = node["range"].toObject();
        while (node.contains("parent")) {
            node = node["parent"].toObject();
            QJsonObject r = node["range"].toObject();
            const int rs = e->document()->findBlockByNumber(r["start"].toObject()["line"].toInt()).position()
                + r["start"].toObject()["character"].toInt();
            const int re = e->document()->findBlockByNumber(r["end"].toObject()["line"].toInt()).position()
                + r["end"].toObject()["character"].toInt();
            if (rs <= s0 && re >= e0 && (rs < s0 || re > e0)) { best = r; break; }
        }
        const int bs = e->document()->findBlockByNumber(best["start"].toObject()["line"].toInt()).position()
            + best["start"].toObject()["character"].toInt();
        const int be = e->document()->findBlockByNumber(best["end"].toObject()["line"].toInt()).position()
            + best["end"].toObject()["character"].toInt();
        if (bs == s0 && be == e0) { e->expandSelection(); return; }
        QTextCursor nc(e->document());
        nc.setPosition(bs);
        nc.setPosition(be, QTextCursor::KeepAnchor);
        e->setTextCursor(nc);
    });
}

// Belge bağlantısı: imleç satırındaki include/import hedefini aç
void MainWindow::openDocLink() {
    CodeEditor* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    QString lang;
    LspClient* c = lspClientFor(QFileInfo(e->filePath()).suffix(), lang);
    if (!c || !c->isReady() || !c->hasCap("documentLinkProvider")) {
        m_status->setText("Sunucu belge bağlantısı vermiyor.");
        return;
    }
    pushDocToLsp(e);
    const int line = e->textCursor().blockNumber();
    c->requestDocumentLink(e->filePath(), [this, e, line](QJsonObject res) {
        QJsonArray arr = res["result"].toArray();
        QString best;
        int bestDist = INT_MAX;
        for (const QJsonValue& v : arr) {
            const QJsonObject o = v.toObject();
            const int l0 = o["range"].toObject()["start"].toObject()["line"].toInt();
            const int l1 = o["range"].toObject()["end"].toObject()["line"].toInt();
            if (line < l0 || line > l1) continue;
            const int d = qAbs(line - l0);
            if (d < bestDist) {
                bestDist = d;
                best = o["target"].toString();
            }
        }
        if (best.isEmpty()) { m_status->setText("Bu satırda bağlantı yok."); return; }
        const QString p = best.startsWith("file:") ? LspClient::uriToPath(best) : best;
        if (QFileInfo(p).isFile()) openFile(p);
        else m_status->setText("Hedef dosya değil: " + best.left(80));
    });
}

// Renk kutularını tazele (açık dosya için)
void MainWindow::refreshDocColors(CodeEditor* e) {
    if (!e || e->filePath().isEmpty()) return;
    QString lang;
    LspClient* c = lspClientFor(QFileInfo(e->filePath()).suffix(), lang);
    if (!c || !c->isReady() || !c->hasCap("colorProvider")) {
        e->setColorBoxes({});
        return;
    }
    pushDocToLsp(e);
    c->requestDocumentColor(e->filePath(), [e](QJsonObject res) {
        QList<CodeEditor::ColorBox> boxes;
        for (const QJsonValue& v : res["result"].toArray()) {
            const QJsonObject o = v.toObject();
            const QJsonObject r = o["range"].toObject();
            const int l0 = r["start"].toObject()["line"].toInt();
            if (l0 != r["end"].toObject()["line"].toInt()) continue; // tek satırlık
            QTextBlock b = e->document()->findBlockByNumber(l0);
            if (!b.isValid()) continue;
            const int s = b.position() + r["start"].toObject()["character"].toInt();
            const int en = b.position() + r["end"].toObject()["character"].toInt();
            const QJsonObject col = o["color"].toObject();
            QColor c(col["red"].toDouble() * 255, col["green"].toDouble() * 255,
                     col["blue"].toDouble() * 255,
                     col["alpha"].toDouble() * 255);
            CodeEditor::ColorBox cb;
            cb.line0 = l0;
            cb.start = s;
            cb.end = en;
            cb.color = c;
            boxes << cb;
            if (boxes.size() >= 200) break;
        }
        e->setColorBoxes(boxes);
    });
}

// Renk kutusu tıklaması → renk seç + metni değiştir
void MainWindow::editColorBox(CodeEditor* e, int line0) {
    if (!e) return;
    // Kutuyu bul (satırda ilk)
    // (kutular editörde; aralık için güncel listeyi iste)
    QString lang;
    LspClient* c = lspClientFor(QFileInfo(e->filePath()).suffix(), lang);
    Q_UNUSED(c);
    // Basit yol: kutunun metnini oku, diyaloğu aç, geri yaz
    // (aralık bilgisi için belgeyi yeniden tara)
    const QTextBlock b = e->document()->findBlockByNumber(line0);
    if (!b.isValid()) return;
    static QRegularExpression hexRe("#([0-9a-fA-F]{8}|[0-9a-fA-F]{6}|[0-9a-fA-F]{3})\b");
    auto m = hexRe.match(b.text());
    if (!m.hasMatch()) {
        m_status->setText("Bu satırda düzenlenebilir renk yok.");
        return;
    }
    const QColor cur(m.captured(0));
    const QColor picked = QColorDialog::getColor(cur, this, "Renk Seç");
    if (!picked.isValid()) return;
    QString rep = picked.name(QColor::HexRgb);
    if (m.captured(0).size() == 4) { // #rgb kısaltması
        const QString n = picked.name(QColor::HexRgb);
        rep = QString("#%1%2%3").arg(n[1]).arg(n[3]).arg(n[5]);
    }
    QTextCursor cur2(e->document());
    const int pos = b.position() + m.capturedStart();
    cur2.setPosition(pos);
    cur2.setPosition(pos + m.capturedLength(), QTextCursor::KeepAnchor);
    cur2.beginEditBlock();
    cur2.removeSelectedText();
    cur2.insertText(rep);
    cur2.endEditBlock();
    e->setTextCursor(cur2);
    pushDocToLsp(e);
    refreshDocColors(e);
}

// Code lens: gönderme sayılarını satır içi etiket yap
void MainWindow::refreshCodeLens(CodeEditor* e) {
    if (!e || e->filePath().isEmpty()) {
        if (e) e->setCodeLens({});
        return;
    }
    QString lang;
    LspClient* c = lspClientFor(QFileInfo(e->filePath()).suffix(), lang);
    if (!c || !c->isReady() || !c->hasCap("codeLensProvider")) {
        e->setCodeLens({});
        return;
    }
    pushDocToLsp(e);
    c->requestCodeLens(e->filePath(), [e](QJsonObject res) {
        QList<InlayHint> lens;
        // command.title "N references" kalıbı
        static QRegularExpression refRe(R"((\d+)\s+references?)");
        for (const QJsonValue& v : res["result"].toArray()) {
            const QJsonObject o = v.toObject();
            const QString title = o["command"].toObject()["title"].toString();
            auto m = refRe.match(title);
            if (!m.hasMatch()) continue;
            InlayHint h;
            h.line = o["range"].toObject()["start"].toObject()["line"].toInt();
            h.label = m.captured(1) + " gönderme";
            lens << h;
            if (lens.size() >= 100) break;
        }
        e->setCodeLens(lens);
    });
}

// Tip hiyerarşisi (çağrı diyaloğu yeniden kullanılır: üst/alt türler)
void MainWindow::showTypeHierarchy() {
    CodeEditor* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    QString lang;
    LspClient* c = lspClientFor(QFileInfo(e->filePath()).suffix(), lang);
    if (!c || !c->isReady() || !c->hasCap("typeHierarchyProvider")) {
        m_status->setText("Sunucu tip hiyerarşisi vermiyor.");
        return;
    }
    QTextCursor cur = e->textCursor();
    const QString sym = cur.selectedText().isEmpty() ? lspWordUnderCursor(e)
                                                     : cur.selectedText();
    c->requestTypePrepare(e->filePath(), cur.blockNumber(), cur.columnNumber(),
                          [this, sym, c](QJsonObject res) {
                              QJsonArray arr = res["result"].toArray();
                              if (arr.isEmpty()) {
                                  m_status->setText("Tip bulunamadı.");
                                  return;
                              }
                              const QJsonObject item = arr[0].toObject();
                              auto* d = new CallHierarchyDialog(sym, this);
                              d->setAttribute(Qt::WA_DeleteOnClose);
                              c->requestTypeSupertypes(item, [d](QJsonObject r) {
                                  QList<CallNode> ns;
                                  for (const QJsonValue& v : r["result"].toArray()) {
                                      const QJsonObject o = v.toObject();
                                      CallNode n;
                                      n.name = o["name"].toString();
                                      n.uri = o["uri"].toString();
                                      const QJsonObject rng =
                                          o["range"].toObject()["start"].toObject();
                                      n.line = rng["line"].toInt();
                                      ns << n;
                                  }
                                  d->setIncoming(ns);
                              });
                              c->requestTypeSubtypes(item, [d](QJsonObject r) {
                                  QList<CallNode> ns;
                                  for (const QJsonValue& v : r["result"].toArray()) {
                                      const QJsonObject o = v.toObject();
                                      CallNode n;
                                      n.name = o["name"].toString();
                                      n.uri = o["uri"].toString();
                                      const QJsonObject rng =
                                          o["range"].toObject()["start"].toObject();
                                      n.line = rng["line"].toInt();
                                      ns << n;
                                  }
                                  d->setOutgoing(ns);
                              });
                              if (d) d->show();
                          });
}

// Çekme tanılama (isteğe bağlı yenileme)
void MainWindow::pullDiagnostics() {
    CodeEditor* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    QString lang;
    LspClient* c = lspClientFor(QFileInfo(e->filePath()).suffix(), lang);
    if (!c || !c->isReady() || !c->hasCap("diagnosticProvider")) {
        m_status->setText("Sunucu çekme tanılama vermiyor.");
        return;
    }
    pushDocToLsp(e);
    c->requestPullDiagnostics(e->filePath(), [this, e](QJsonObject res) {
        QJsonObject r = res["result"].toObject();
        const QString path = e->filePath();
        QList<LspDiag> diags;
        for (const QJsonValue& v : r["items"].toArray()) {
            const QJsonObject d = v.toObject();
            const QJsonObject rng = d["range"].toObject();
            LspDiag dg;
            dg.path = path;
            dg.line = rng["start"].toObject()["line"].toInt();
            dg.col = rng["start"].toObject()["character"].toInt();
            dg.endLine = rng["end"].toObject()["line"].toInt();
            dg.endCol = rng["end"].toObject()["character"].toInt();
            dg.severity = d["severity"].toInt(1);
            dg.message = d["message"].toString();
            // Stage 27: ilişkili bilgi satıra eklenir
            QStringList rel;
            for (const QJsonValue& rv : d["relatedInformation"].toArray()) {
                const QJsonObject ro = rv.toObject();
                const QJsonObject rl = ro["location"].toObject();
                rel << QString("%1:%2").arg(
                    QFileInfo(LspClient::uriToPath(rl["uri"].toString())).fileName(),
                    QString::number(
                        rl["range"].toObject()["start"].toObject()["line"].toInt() + 1));
            }
            if (!rel.isEmpty()) dg.message += "  →  " + rel.join(", ");
            diags << dg;
        }
        onDiagnostics(path, diags);
        m_status->setText(QString("%1 tanı çekildi").arg(diags.size()));
    });
}

// Seçim biçimlendirme
void MainWindow::formatSelection() {
    CodeEditor* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    QTextCursor cur = e->textCursor();
    if (!cur.hasSelection()) { formatDocument(); return; }
    QString lang;
    LspClient* c = lspClientFor(QFileInfo(e->filePath()).suffix(), lang);
    if (!c || !c->isReady() || !c->hasCap("documentRangeFormattingProvider")) {
        m_status->setText("Sunucu aralık biçimlendirme vermiyor.");
        return;
    }
    if (!c->isReady()) return;
    pushDocToLsp(e);
    QTextCursor s(e->document()), en(e->document());
    s.setPosition(cur.selectionStart());
    en.setPosition(cur.selectionEnd());
    c->requestRangeFormat(e->filePath(), s.blockNumber(), s.columnNumber(),
                          en.blockNumber(), en.columnNumber(),
                          [this, e](QJsonObject res) {
                              QList<LspTextEdit> edits = TextEdits::parse(res);
                              if (edits.isEmpty()) {
                                  m_status->setText("Değişiklik yok.");
                                  return;
                              }
                              e->setPlainText(TextEdits::apply(e->toPlainText(), edits));
                              pushDocToLsp(e);
                              toast(1, "Seçim biçimlendirildi.");
                          });
}

// Sunucu günlüğü görüntüleyici
void MainWindow::showLspLog() {
    QString out = "== C++ (clangd) ==\n";
    if (m_lspCpp) out += m_lspCpp->messageLog().join("\n");
    out += "\n\n== Python (pylsp) ==\n";
    if (m_lspPy) out += m_lspPy->messageLog().join("\n");
    out += "\n\n== Rust ==\n";
    if (m_lspRs) out += m_lspRs->messageLog().join("\n");
    out += "\n\n== Go ==\n";
    if (m_lspGo) out += m_lspGo->messageLog().join("\n");
    out += "\n\n== JS/TS ==\n";
    if (m_lspJs) out += m_lspJs->messageLog().join("\n");
    if (out.trimmed().endsWith("==")) out += "(ileti yok — sunucu çalışmadı)";
    auto* d = new QDialog(this);
    d->setWindowTitle("LSP Trafiği");
    d->resize(640, 440);
    auto* lay = new QVBoxLayout(d);
    auto* t = new QTextEdit(d);
    t->setReadOnly(true);
    t->setFontFamily("monospace");
    t->setPlainText(out);
    lay->addWidget(t, 1);
    auto* row = new QHBoxLayout();
    auto* bClear = new QPushButton("Temizle", d);
    connect(bClear, &QPushButton::clicked, this, [this]() {
        for (LspClient* c : {m_lspCpp, m_lspPy, m_lspRs, m_lspGo, m_lspJs})
            if (c) c->clearLog();
    });
    row->addStretch(1);
    row->addWidget(bClear);
    lay->addLayout(row);
    d->setAttribute(Qt::WA_DeleteOnClose);
    d->show();
}

// Sunucu yöneticisi: kurulu sürümler + kurulum yönergeleri
void MainWindow::showLspServers() {
    QStringList rows;
    for (const LspServerDef& d : LspServers::table()) {
        QString prog = (d.lang == "python") ? LspServers::pythonExe(m_root)
                                            : LspServers::findProgram(d.program);
        QString ver;
        if (!prog.isEmpty()) {
            QProcess p;
            p.start(prog, {"--version"});
            if (p.waitForFinished(5000))
                ver = QString::fromUtf8(p.readAllStandardOutput() +
                                        p.readAllStandardError())
                          .split('\n')
                          .first()
                          .trimmed()
                          .left(80);
        }
        rows << QString("%1: %2%3").arg(
            d.lang, prog.isEmpty() ? ("YOK — " + d.installHint) : prog,
            ver.isEmpty() ? "" : ("  (" + ver + ")"));
    }
    QMessageBox::information(this, "Dil Sunucuları", rows.join("\n\n"));
}

// Stage 27: kayıtlı imza yardımını (aktif overload ile) yeniden göster
void MainWindow::showSigTooltip() {
    CodeEditor* e = m_lastSigEditor.data();
    if (!e || m_lastSig.empty()) return;
    QRect r = e->cursorRect(e->textCursor());
    QToolTip::showText(e->mapToGlobal(r.bottomRight()),
                       SignatureHelp::render(m_lastSig).left(800), e);
}

void MainWindow::cycleSignature(int dir) {
    if (m_lastSig.sigs.size() < 2) return;
    CodeEditor* e = m_lastSigEditor.data();
    if (!e || e != currentEditor()) return;
    const int n = m_lastSig.sigs.size();
    m_lastSig.activeSig = (m_lastSig.activeSig + dir + n) % n;
    m_lastSig.activeParam = 0;
    showSigTooltip();
}

void MainWindow::showDocSymbols() {
    auto* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    QString lang;
    LspClient* c = lspClientFor(QFileInfo(e->filePath()).suffix(), lang);
    if (!c) { m_status->setText("Bu dil için LSP yok."); return; }
    if (!c->isReady()) { withLspReady(c, [this]() { showDocSymbols(); }); return; }
    c->requestDocSymbols(e->filePath(), [this, e](QJsonObject res) {
        // parseDocument result dizisi bekler
        QJsonArray arr = res["result"].toArray();
        QList<SymbolNode> roots = SymbolTree::parseDocumentArray(arr);
        if (roots.isEmpty()) { m_status->setText("Sembol yok."); return; }
        SymbolPickerDialog d(QString("Outline — %1").arg(QFileInfo(e->filePath()).fileName()),
                             roots, this);
        if (d.exec() == QDialog::Accepted && !d.selected().name.isEmpty()) {
            e->gotoLine(d.selected().line + 1);
            e->flashLine(d.selected().line);
        }
    });
}

void MainWindow::showWorkspaceSymbols() {
    auto* e = currentEditor();
    QString lang;
    LspClient* c = nullptr;
    if (e && !e->filePath().isEmpty()) c = lspClientFor(QFileInfo(e->filePath()).suffix(), lang);
    if (!c) c = m_lspCpp && m_lspCpp->isRunning() ? m_lspCpp : m_lspPy;
    if (!c || !c->isRunning()) { m_status->setText("LSP çalışmıyor."); return; }
    bool ok = false;
    const QString q = QInputDialog::getText(this, "Çalışma Alanı Simgesi",
                                            "Sembol:", QLineEdit::Normal, m_lastSymbol, &ok);
    if (!ok) return;
    m_lastSymbol = q;
    c->requestWorkspaceSymbols(q, [this](QJsonObject res) {
        QList<SymbolNode> roots = SymbolTree::parseWorkspace(res);
        if (roots.isEmpty()) { m_status->setText("Sembol bulunamadı."); return; }
        SymbolPickerDialog d("Çalışma Alanı Simgeleri", roots, this);
        if (d.exec() == QDialog::Accepted && !d.selected().name.isEmpty()) {
            const SymbolNode n = d.selected();
            if (!n.path.isEmpty()) {
                openFileAt(n.path, n.line + 1);
                if (auto* ne = currentEditor()) ne->flashLine(n.line);
            } else if (auto* ce = currentEditor()) {
                ce->gotoLine(n.line + 1);
                ce->flashLine(n.line);
            }
        }
    });
}

void MainWindow::formatDocument() {
    auto* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    QString lang;
    LspClient* c = lspClientFor(QFileInfo(e->filePath()).suffix(), lang);
    if (!c || !c->hasCap("documentFormattingProvider")) {
        formatWithClangFormat(e); // Stage 30: harici yedek
        return;
    }
    if (!c->isReady()) { withLspReady(c, [this]() { formatDocument(); }); return; }
    pushDocToLsp(e);
    const QString path = e->filePath();
    const QString old = e->toPlainText();
    c->requestFormat(path, [this, path, old](QJsonObject res) {
        QList<LspTextEdit> edits = TextEdits::parse(res);
        if (edits.isEmpty()) { m_status->setText("Biçimlendirme değişikliği yok."); return; }
        for (QTabWidget* t : {m_tabs, m_tabs2})
            for (int i = 0; i < t->count(); ++i)
                if (auto* ce = qobject_cast<CodeEditor*>(t->widget(i)))
                    if (ce->filePath() == path) {
                        ce->setPlainText(TextEdits::apply(ce->toPlainText(), edits));
                        pushDocToLsp(ce);
                        toast(1, "Biçimlendirildi.");
                        return;
                    }
        Q_UNUSED(old);
    });
}

bool MainWindow::formatOnSaveIfEnabled(CodeEditor* e) {
    AppSettings s = SettingsManager::instance().load();
    if (!s.formatOnSave || !e || e->filePath().isEmpty() || e->largeFileMode()) return false;
    if (e->property("fmtGuard").toBool()) { e->setProperty("fmtGuard", false); return false; }
    QString lang;
    LspClient* c = lspClientFor(QFileInfo(e->filePath()).suffix(), lang);
    if (!c || !c->hasCap("documentFormattingProvider")) return false;
    if (!c->isReady()) return false; // sunucu ısınıyor: bu seferlik formatsız kaydet
    e->setProperty("fmtGuard", true);
    pushDocToLsp(e);
    const QString path = e->filePath();
    c->requestFormat(path, [this, path](QJsonObject res) {
        QList<LspTextEdit> edits = TextEdits::parse(res);
        for (QTabWidget* t : {m_tabs, m_tabs2})
            for (int i = 0; i < t->count(); ++i)
                if (auto* ce = qobject_cast<CodeEditor*>(t->widget(i)))
                    if (ce->filePath() == path) {
                        if (!edits.isEmpty()) {
                            ce->setPlainText(TextEdits::apply(ce->toPlainText(), edits));
                        }
                        ce->setProperty("fmtGuard", false);
                        saveCurrent(); // biçimlendirilmiş hali kaydet
                        return;
                    }
    });
    return true; // kaydetme yanıt sonrası yapılacak
}

void MainWindow::toggleInlayHints() {
    AppSettings s = SettingsManager::instance().load();
    s.inlayHints = !s.inlayHints;
    SettingsManager::instance().save(s);
    if (auto* e = currentEditor()) refreshInlayHints(e);
    toast(0, s.inlayHints ? "Satır içi ipuçları açık" : "Satır içi ipuçları kapalı");
}

void MainWindow::toggleSemantic() {
    AppSettings s = SettingsManager::instance().load();
    s.semanticHighlight = !s.semanticHighlight;
    SettingsManager::instance().save(s);
    if (auto* e = currentEditor()) refreshSemantic(e);
    toast(0, s.semanticHighlight ? "Semantik renklendirme açık" : "Semantik renklendirme kapalı");
}

void MainWindow::refreshInlayHints(CodeEditor* e) {
    AppSettings s = SettingsManager::instance().load();
    if (!s.inlayHints || !e || e->filePath().isEmpty() || e->largeFileMode()) {
        if (e) e->clearInlayHints();
        return;
    }
    QString lang;
    LspClient* c = lspClientFor(QFileInfo(e->filePath()).suffix(), lang);
    if (!c || !c->hasCap("inlayHintProvider")) { e->clearInlayHints(); return; }
    if (!c->isReady()) return; // bir sonraki didChange/debounce döngüsünde tazelenir
    const QString path = e->filePath();
    const int endLine = e->blockCount() + 5;
    c->requestInlay(path, 0, endLine, [this, path](QJsonObject res) {
        QList<InlayHint> hints = InlayHintList::parse(res);
        for (QTabWidget* t : {m_tabs, m_tabs2})
            for (int i = 0; i < t->count(); ++i)
                if (auto* ce = qobject_cast<CodeEditor*>(t->widget(i)))
                    if (ce->filePath() == path) { ce->setInlayHints(hints); return; }
    });
}

void MainWindow::refreshSemantic(CodeEditor* e) {
    AppSettings s = SettingsManager::instance().load();
    if (!s.semanticHighlight || !e || e->filePath().isEmpty() || e->largeFileMode()) {
        if (e) e->clearSemanticTokens();
        return;
    }
    QString lang;
    LspClient* c = lspClientFor(QFileInfo(e->filePath()).suffix(), lang);
    if (!c || !c->hasCap("semanticTokensProvider")) { e->clearSemanticTokens(); return; }
    if (!c->isReady()) return; // bir sonraki didChange/debounce döngüsünde tazelenir
    const QString path = e->filePath();
    c->requestSemantic(path, [this, path, c](QJsonObject res) {
        QList<SemanticToken> toks = SemanticTokens::decode(res);
        // Legend: sunucu bilgisinden (yoksa clangd varsayılan sırası)
        QStringList legend;
        const QJsonObject caps = c->serverCaps();
        QJsonArray arr = caps["semanticTokensProvider"].toObject()["legend"]
                             .toObject()["tokenTypes"].toArray();
        for (const QJsonValue& v : arr) legend << v.toString();
        if (legend.isEmpty())
            legend = QStringList{"namespace","type","class","enum","interface","struct",
                "typeParameter","parameter","variable","property","enumMember","function",
                "method","macro","keyword","comment","string","number","operator"};
        for (QTabWidget* t : {m_tabs, m_tabs2})
            for (int i = 0; i < t->count(); ++i)
                if (auto* ce = qobject_cast<CodeEditor*>(t->widget(i)))
                    if (ce->filePath() == path) { ce->setSemanticTokens(toks, legend); return; }
    });
}

void MainWindow::showCallHierarchy() {
    auto* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    QString lang;
    LspClient* c = lspClientFor(QFileInfo(e->filePath()).suffix(), lang);
    if (!c) { m_status->setText("Bu dil için LSP yok."); return; }
    if (!c->hasCap("callHierarchyProvider")) {
        m_status->setText("Sunucu çağrı hiyerarşisi vermiyor.");
        return;
    }
    if (!c->isReady()) { withLspReady(c, [this]() { showCallHierarchy(); }); return; }
    const QString sym = lspWordUnderCursor(e);
    QTextCursor cur = e->textCursor();
    const QString path = e->filePath();
    const int line = cur.blockNumber(), col = cur.columnNumber();
    c->requestCallPrepare(path, line, col, [this, sym, c](QJsonObject res) {
        QList<CallNode> roots = CallHierarchyTree::parsePrepare(res);
        if (roots.isEmpty()) { m_status->setText("Çağrı öğesi bulunamadı."); return; }
        auto* d = new CallHierarchyDialog(sym, this);
        d->setAttribute(Qt::WA_DeleteOnClose);
        const QJsonObject item = CallHierarchyTree::itemParams(roots.first());
        c->requestCallIncoming(item, [d](QJsonObject r) {
            d->setIncoming(CallHierarchyTree::parseCalls(r, true));
        });
        c->requestCallOutgoing(item, [d](QJsonObject r) {
            d->setOutgoing(CallHierarchyTree::parseCalls(r, false));
        });
        connect(d, &CallHierarchyDialog::jumpRequested, this, [this](const CallNode& n) {
            QString p = n.uri.startsWith("file:") ? LspClient::uriToPath(n.uri) : n.uri;
            if (!p.isEmpty()) {
                openFileAt(p, n.line + 1);
                if (auto* ne = currentEditor()) ne->flashLine(n.line);
            } else if (auto* ce = currentEditor()) {
                ce->gotoLine(n.line + 1);
                ce->flashLine(n.line);
            }
        });
        connect(d, &CallHierarchyDialog::expandIncoming, this,
                [c](const CallNode& n, QTreeWidgetItem* item) {
                    c->requestCallIncoming(CallHierarchyTree::itemParams(n),
                        [item](QJsonObject r) {
                            const int depth = item->data(0, Qt::UserRole + 4).toInt() + 1;
                            for (const CallNode& ch : CallHierarchyTree::parseCalls(r, true)) {
                                auto* it = new QTreeWidgetItem(item);
                                it->setText(0, ch.name);
                                it->setData(0, Qt::UserRole, ch.name);
                                it->setData(0, Qt::UserRole + 1, ch.uri);
                                it->setData(0, Qt::UserRole + 2, ch.line);
                                it->setData(0, Qt::UserRole + 4, depth); // Stage 24
                                it->addChild(new QTreeWidgetItem(it, QStringList("…")));
                            }
                            if (item->childCount() > 0
                                && item->child(0)->text(0) == "…")
                                delete item->takeChild(0);
                            if (item->childCount() == 0) // Stage 24: boş sonuç işareti
                                item->addChild(new QTreeWidgetItem(item, QStringList("(yok)")));
                        });
                });
        connect(d, &CallHierarchyDialog::expandOutgoing, this,
                [c](const CallNode& n, QTreeWidgetItem* item) {
                    c->requestCallOutgoing(CallHierarchyTree::itemParams(n),
                        [item](QJsonObject r) {
                            const int depth = item->data(0, Qt::UserRole + 4).toInt() + 1;
                            for (const CallNode& ch : CallHierarchyTree::parseCalls(r, false)) {
                                auto* it = new QTreeWidgetItem(item);
                                it->setText(0, ch.name);
                                it->setData(0, Qt::UserRole, ch.name);
                                it->setData(0, Qt::UserRole + 1, ch.uri);
                                it->setData(0, Qt::UserRole + 2, ch.line);
                                it->setData(0, Qt::UserRole + 4, depth); // Stage 24
                                it->addChild(new QTreeWidgetItem(it, QStringList("…")));
                            }
                            if (item->childCount() > 0
                                && item->child(0)->text(0) == "…")
                                delete item->takeChild(0);
                            if (item->childCount() == 0) // Stage 24: boş sonuç işareti
                                item->addChild(new QTreeWidgetItem(item, QStringList("(yok)")));
                        });
                });
        d->show();
    });
}

void MainWindow::foldingRefreshLsp() {
    auto* e = currentEditor();
    if (!e || e->filePath().isEmpty() || e->isRemote()) {
        m_status->setText("LSP katlaması için yerel dosya gerekir.");
        return;
    }
    QString lang;
    LspClient* c = lspClientFor(QFileInfo(e->filePath()).suffix(), lang);
    if (!c) return;
    const QString path = e->filePath();
    const int lines = e->blockCount();
    withLspReady(c, [this, c, path, e, lines]() {
        if (!e || e->filePath() != path) return;
        c->request("textDocument/foldingRange",
                   QJsonObject{{"textDocument",
                                QJsonObject{{"uri", LspClient::pathToUri(path)}}}},
                   [this, e, path, lines](QJsonObject res) {
                       if (!e || e->filePath() != path) return;
                       QList<QPair<int, int>> ranges;
                       for (const FoldRangeLsp& r :
                            FoldingRanges::parseResult(res, lines))
                           ranges << qMakePair(r.startLine, r.endLine);
                       e->applyServerFolds(ranges);
                       m_status->setText(
                           QString("%1 katlama aralığı (LSP+girinti).").arg(ranges.size()));
                   });
    });
}
