// MainWindowAi.cpp — MainWindow'un ai dilimi.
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

void MainWindow::applyAiEdit(const QString& newText, bool wholeFile, int selStart, int selLen) {
    auto* e = currentEditor();
    if (!e) return;
    QTextCursor c = e->textCursor();
    int sPos = 0;
    if (wholeFile) {
        c.select(QTextCursor::Document);
    } else {
        int maxPos = e->document()->characterCount() - 1;
        sPos = qBound(0, selStart, maxPos);
        c.setPosition(sPos);
        c.setPosition(qBound(0, selStart + selLen, maxPos), QTextCursor::KeepAnchor);
    }
    const QString oldFull = wholeFile ? e->toPlainText()
        : e->document()->toPlainText().mid(sPos, selLen);
    c.insertText(newText);
    e->setTextCursor(c);
    e->setFocus();
    pushAiUndo(e->filePath(), oldFull, e, wholeFile, sPos, selLen); // Stage 28
    pushDocToLsp(e);
    m_status->setText("AI düzenlemesi uygulandı (geri almak için Ctrl+Z).");
}

// Stage 28: son AI/ajan düzenlemesini geri al
void MainWindow::undoAiEdit() {
    if (m_aiUndo.isEmpty()) {
        toast(0, "Geri alınacak AI düzenlemesi yok");
        return;
    }
    const AiUndo u = m_aiUndo.takeLast();
    if (!u.editor.isNull()) {
        QSignalBlocker b(u.editor);
        if (u.wholeFile || u.path.isEmpty()) {
            u.editor->setPlainText(u.oldText);
        } else {
            QTextCursor c(u.editor->document());
            const int maxPos = u.editor->document()->characterCount() - 1;
            c.setPosition(qBound(0, u.selStart, maxPos));
            c.setPosition(qBound(0, u.selStart + u.selLen, maxPos), QTextCursor::KeepAnchor);
            c.insertText(u.oldText);
        }
        u.editor->document()->setModified(true);
        pushDocToLsp(u.editor);
        toast(1, "AI düzenlemesi geri alındı (sekme)");
        return;
    }
    if (!u.path.isEmpty()) {
        QFile f(u.path);
        if (f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
            f.write(u.oldText.toUtf8());
            f.close();
            for (CodeEditor* ed : allEditors())
                if (QFileInfo(ed->filePath()) == QFileInfo(u.path)) {
                    QSignalBlocker b2(ed);
                    ed->setPlainText(u.oldText);
                    ed->document()->setModified(false);
                }
            toast(1, "AI düzenlemesi geri alındı: " + QFileInfo(u.path).fileName());
            return;
        }
    }
    toast(2, "Geri alınamadı");
}

void MainWindow::pushAiUndo(const QString& path, const QString& oldText,
                            CodeEditor* editor, bool whole, int selStart, int selLen) {
    AiUndo u;
    u.path = path;
    u.oldText = oldText;
    u.editor = editor;
    u.wholeFile = whole;
    u.selStart = selStart;
    u.selLen = selLen;
    m_aiUndo << u;
    while (m_aiUndo.size() > 20) m_aiUndo.removeFirst();
}

// ---------- Stage 15: AI hattı ----------

static QString aiLangFor(const QString& path) {
    const QString s = QFileInfo(path).suffix().toLower();
    if (s == "py") return "Python";
    if (s == "js" || s == "ts") return "JavaScript";
    if (s == "sh") return "Bash";
    if (s == "c" || s == "cpp" || s == "h" || s == "hpp" || s == "cc") return "C++";
    return "kod";
}

void MainWindow::askAiTask(int taskId, const QString& system, const QString& prompt,
                            const QJsonObject& opts,
                            std::function<void(QString, QString)> done) {
    // Stage 37: tüm tek seferlik AI akışları (satır içi düzeltme, belge yorumu,
    // test, commit mesajı, açıklama, inceleme) buradan geçer → sağlayıcı,
    // yönlendirme, kota, sağlık, maliyet ve failover otomatik uygulanır.
    if (m_flowBusy) {
        m_status->setText("AI meşgul, bitmesini bekleyin.");
        return;
    }
    AppSettings s = SettingsManager::instance().load();
    m_flowBusy = true;
    m_status->setText(QString("AI düşünüyor (%1)...")
                          .arg(AiProfiles::label(AiTask(qBound(0, taskId, int(AiTask::Extract))))));
    if (!m_aiRunner) {
        m_aiRunner = new AiRunner(this);
        if (m_secrets) m_aiRunner->setSecretStore(m_secrets);
    }
    AiRunner::Options o =
        AiRunner::optionsFor(AiTask(qBound(0, taskId, int(AiTask::Extract))), system);
    if (opts.contains("temperature")) o.temperature = opts.value("temperature").toDouble();
    if (opts.contains("num_predict")) o.maxTokens = opts.value("num_predict").toInt();
    // Bağlam bütçesi: model penceresinin yarısı
    if (ContextBudget::exceeds(prompt, ContextBudget::maxFor(s.contextWindow)))
        toast(2, ContextBudget::warnText(prompt, ContextBudget::maxFor(s.contextWindow)));
    const QString safe = ContextBudget::trim(prompt, ContextBudget::maxFor(s.contextWindow));

    connect(m_aiRunner, &AiRunner::finished, this,
            [this, done](const AiRunner::Result& r) {
                m_flowBusy = false;
                if (r.ok) {
                    QString note = QString("AI yanıt verdi · %1 · %2ms")
                                       .arg(AiProfiles::label(AiTask::Chat))
                                       .arg(r.ms);
                    if (r.usd > 0.0) note += QString(" · ~$%1").arg(r.usd, 0, 'f', 4);
                    m_status->setText(note);
                    done(r.text, QString());
                } else {
                    m_status->setText("AI hatası: " + r.error.left(100));
                    toast(3, "AI hatası: " + r.error.left(150));
                    done(QString(), r.error);
                }
            },
            Qt::SingleShotConnection);
    m_aiRunner->runAsync(o, safe);
}

// Stage 37: sağlayıcı çipi — ad + sağlık noktası + kalan kota
void MainWindow::updateProviderChip() {
    if (!m_chipProvider) return;
    const ProviderSpec spec = ProviderPrefs::resolve();
    const QString id = spec.id;
    const QString dot = ProviderHealth::instance().entry(id).calls == 0
                            ? QStringLiteral("⚪")
                            : (ProviderHealth::instance().isHealthy(id) ? QStringLiteral("●")
                                                                         : QStringLiteral("●"));
    const QString color = ProviderHealth::instance().entry(id).calls == 0
                              ? QStringLiteral("#858585")
                              : (ProviderHealth::instance().isHealthy(id) ? QStringLiteral("#4ec9b0")
                                                                           : QStringLiteral("#f44747"));
    QString text = QString("%1 %2").arg(dot, spec.label);
    const UsageLedger::Quota q = UsageLedger::instance().quota(id);
    if (q.limited()) {
        const UsageLedger::Day d = UsageLedger::instance().today(id);
        const QString used = q.maxCalls > 0
                                 ? QString("%1/%2 çağrı").arg(d.calls).arg(q.maxCalls)
                                 : QString("%1 token").arg(d.total());
        text += QStringLiteral(" · %1").arg(used);
    }
    // Stage 40 B10: kota %80'de sararır + günde bir kez bildirilir
    double ratio = 0.0;
    if (q.limited()) {
        const UsageLedger::Day dd = UsageLedger::instance().today(id);
        ratio = q.maxCalls > 0 ? double(dd.calls) / double(qMax(1, q.maxCalls))
                               : double(dd.total()) / double(qMax(1, q.maxTokens));
    }
    QString chipColor = color;
    if (ratio >= 0.8 && ratio < 1.0) {
        chipColor = QStringLiteral("#cca700");
        text += QStringLiteral(" · kota %1%2 dolu").arg(int(ratio * 100));
        const QString warnKey =
            QString("quota/warned_%1_%2").arg(id, QDate::currentDate().toString(Qt::ISODate));
        if (!QSettings().value(warnKey, false).toBool()) {
            QSettings().setValue(warnKey, true);
            toast(1, QString("%1 kotası %2%3 doldu — yakında istekler reddedilir.")
                           .arg(spec.label)
                           .arg(int(ratio * 100)));
        }
    }
    m_chipProvider->setText(text);
    m_chipProvider->setStyleSheet(QStringLiteral("color:%1;").arg(chipColor));
    // Stage 40 B9: RAG rozeti (yalnız ilerleme/bekleme varken görünür)
    if (m_chipRag && m_ai) {
        const QString rag = m_ai->ragBadge();
        m_chipRag->setVisible(!rag.isEmpty());
        if (!rag.isEmpty()) {
            m_chipRag->setText(rag);
            m_chipRag->setStyleSheet(QStringLiteral("color:#cca700;"));
        }
    }
    m_chipProvider->setToolTip(
        QStringLiteral("%1 · %2\nSağlık: %3\nTıkla: sağlayıcı değiştir")
            .arg(spec.id, ProviderHealth::instance().statusLine(id))
            .arg(ProviderHealth::verdict(ProviderHealth::instance().entry(id))));
}

void MainWindow::showProviderMenu() {
    QMenu menu(this);
    menu.setTitle("AI sağlayıcısı");
    SecretStore store;
    const QString active = ProviderPrefs::activeProvider();
    for (const ProviderSpec& spec : ProviderRegistry::all()) {
        const bool hasKey = !spec.requiresKey() || !store.effectiveKey(spec.id).isEmpty();
        QAction* a = menu.addAction(
            QString("%1%2  ·  %3")
                .arg(spec.id == active ? QStringLiteral("● ") : QStringLiteral("   "), spec.label,
                     hasKey ? QStringLiteral("hazır") : QStringLiteral("anahtar yok")));
        a->setEnabled(true);
        a->setCheckable(true);
        a->setChecked(spec.id == active);
        connect(a, &QAction::triggered, this, [this, spec]() {
            ProviderPrefs::setActiveProvider(spec.id);
            updateProviderChip();
            toast(0, QString("AI sağlayıcısı: %1").arg(spec.label));
        });
    }
    menu.exec(m_chipProvider->mapToGlobal(QPoint(0, -menu.sizeHint().height())));
}

void MainWindow::cancelAi() {
    if (!m_flowBusy) return;
    if (m_aiRunner && m_aiRunner->cancelActive()) {
        m_flowBusy = false;
        m_status->setText("AI isteği iptal edildi.");
        toast(1, "AI isteği iptal edildi");
    } else {
        AiRunner::cancelAll();
        m_flowBusy = false;
        m_status->setText("AI iptal edildi.");
    }
}

void MainWindow::askAi(const QString& system, const QString& prompt,
                       const QJsonObject& opts,
                       std::function<void(QString, QString)> done) {
    askAiTask(int(AiTask::Chat), system, prompt, opts, std::move(done));
}

void MainWindow::inlineEditSelection() {
    auto* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    QTextCursor c = e->textCursor();
    QString sel = c.selectedText().replace(QChar(0x2029), "\n");
    int st = c.selectionStart(), ln = c.selectionEnd() - st;
    if (sel.trimmed().isEmpty()) {
        // Seçim yoksa geçerli satır
        c.select(QTextCursor::LineUnderCursor);
        sel = c.selectedText();
        st = c.selectionStart();
        ln = sel.size();
        e->setTextCursor(c);
    }
    bool ok = false;
    const QString instruction = QInputDialog::getText(
        this, "AI ile Yeniden Yaz", "Tarif:", QLineEdit::Normal, QString(), &ok);
    if (!ok || instruction.trimmed().isEmpty()) return;
    const QString path = e->filePath();
    askAiTask(int(AiTask::Explain), "Kısa kod düzenleyici.",
              InlineEdit::buildPrompt(instruction, sel, aiLangFor(path)),
          QJsonObject(), [this, path, st, ln, sel](QString reply, QString err) {
              if (!err.isEmpty()) return;
              const QString code = InlineEdit::extractCode(reply);
              if (code.isEmpty()) return;
              ApplyEditDialog d(this);
              d.setTexts(path, sel.left(4000), code.left(8000));
              if (d.exec() == QDialog::Accepted)
                  applyAiEdit(d.newText(), false, st, ln);
          });
}

void MainWindow::fixSelectionAi() {
    auto* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    QTextCursor c = e->textCursor();
    QString sel = c.selectedText().replace(QChar(0x2029), "\n");
    int st = c.selectionStart(), ln = c.selectionEnd() - st;
    if (sel.trimmed().isEmpty()) {
        c.select(QTextCursor::LineUnderCursor);
        sel = c.selectedText();
        st = c.selectionStart();
        ln = sel.size();
        e->setTextCursor(c);
    }
    const QString path = e->filePath();
    m_status->setText("AI seçimi düzeltiyor...");
    askAiTask(int(AiTask::Explain), "Kısa kod düzenleyici.",
          InlineEdit::buildPrompt("Hataları düzelt, okunabilirliği artır, davranışı koru.",
                                  sel, aiLangFor(path)),
          QJsonObject(), [this, path, st, ln, sel](QString reply, QString err) {
              if (!err.isEmpty()) return;
              const QString code = InlineEdit::extractCode(reply);
              if (code.isEmpty() || code == sel.trimmed()) {
                  m_status->setText("AI değişiklik önermedi.");
                  return;
              }
              ApplyEditDialog d(this);
              d.setTexts(path, sel.left(4000), code.left(8000));
              if (d.exec() == QDialog::Accepted)
                  applyAiEdit(d.newText(), false, st, ln);
          });
}

void MainWindow::documentFunction() {
    auto* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    const QString text = e->toPlainText();
    const int line = e->textCursor().blockNumber();
    const int start = DocGen::findFuncStart(text, line);
    if (start < 0) {
        m_status->setText("İmleç üstünde fonksiyon bulunamadı.");
        return;
    }
    const QStringList lines = text.split('\n');
    QStringList slice;
    for (int i = start; i < qMin(start + 12, lines.size()); ++i) slice << lines[i];
    const QString path = e->filePath();
    askAiTask(int(AiTask::Doc), "Belge yorum yazarı.",
              DocGen::buildPrompt(slice.join('\n'), aiLangFor(path)),
          QJsonObject(), [this, path, start](QString reply, QString err) {
              if (!err.isEmpty()) return;
              const QString doc = InlineEdit::extractCode(reply);
              if (doc.isEmpty()) return;
              for (QTabWidget* t : {m_tabs, m_tabs2})
                  for (int i = 0; i < t->count(); ++i)
                      if (auto* ce = qobject_cast<CodeEditor*>(t->widget(i)))
                          if (ce->filePath() == path) {
                              QTextBlock b = ce->document()->findBlockByNumber(start);
                              QTextCursor cc(b);
                              // Girintiyi koru
                              QString indent;
                              for (QChar ch : b.text()) {
                                  if (ch == ' ' || ch == '\t') indent += ch;
                                  else break;
                              }
                              QStringList dl = doc.split('\n');
                              for (QString& dl1 : dl) dl1.prepend(indent);
                              cc.insertText(dl.join('\n') + "\n" + indent);
                              pushDocToLsp(ce);
                              ce->flashLine(start);
                              toast(1, "Belge yorumu eklendi.");
                              return;
                          }
          });
}

void MainWindow::genTestForCurrent() {
    auto* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    const QString path = e->filePath();
    const QString target = TestGen::targetFor(path);
    if (QFile::exists(target)) {
        auto r = QMessageBox::question(this, "Test Üret",
                                       QFileInfo(target).fileName() + " var. Üzerine yazılsın mı?");
        if (r != QMessageBox::Yes) return;
    }
    AppSettings s = SettingsManager::instance().load();
    if (ContextBudget::exceeds(e->toPlainText(), ContextBudget::maxFor(s.contextWindow) / 2))
        toast(2, ContextBudget::warnText(e->toPlainText(),
                                         ContextBudget::maxFor(s.contextWindow) / 2));
    const QString code = ContextBudget::trim(e->toPlainText(),
                                            ContextBudget::maxFor(s.contextWindow) / 2);
    askAiTask(int(AiTask::Test), "Test yazarı.",
          TestGen::buildPrompt(code, aiLangFor(path), QFileInfo(target).fileName()),
          QJsonObject(), [this, target](QString reply, QString err) {
              if (!err.isEmpty()) return;
              const QString code = InlineEdit::extractCode(reply);
              if (code.isEmpty()) return;
              QDir().mkpath(QFileInfo(target).absolutePath());
              QFile f(target);
              if (!f.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
                  toast(3, "Test dosyası yazılamadı.");
                  return;
              }
              f.write(code.toUtf8());
              f.close();
              openFileAt(target, 1);
              toast(1, "Test üretildi: " + QFileInfo(target).fileName());
          });
}

void MainWindow::commitMessageAi() {
    QProcess p(this);
    p.setWorkingDirectory(m_root);
    p.start("git", {"diff", "--cached", "--no-color"});
    if (!p.waitForFinished(8000)) return;
    const QString diff = QString::fromUtf8(p.readAllStandardOutput());
    if (diff.trimmed().isEmpty()) {
        m_status->setText("Staged değişiklik yok (önce stage'leyin).");
        toast(2, "Staged değişiklik yok.");
        return;
    }
    askAiTask(int(AiTask::Commit), "Commit mesaj yazarı.", CommitMsg::buildPrompt(diff),
              QJsonObject(),
          [this](QString reply, QString err) {
              if (!err.isEmpty()) return;
              const QString first = reply.trimmed().split('\n').first().trimmed();
              if (!CommitMsg::isValid(first)) {
                  m_status->setText("AI conventional üretmedi: " + first.left(100));
                  toast(2, "Conventional format değil — panelde düzeltin.");
                  showSidePanel(2);
                  m_git->setCommitMessage(first.left(100));
                  return;
              }
              showSidePanel(2);
              m_git->setCommitMessage(first);
              toast(1, "Commit mesajı hazır: " + first);
          });
}

void MainWindow::explainSymbol() {
    auto* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    QTextCursor c = e->textCursor();
    QTextCursor w = c;
    w.select(QTextCursor::WordUnderCursor);
    const QString sym = w.selectedText().left(60);
    if (sym.isEmpty()) {
        m_status->setText("İmleçte sembol yok.");
        return;
    }
    QTextBlock b = c.block();
    QStringList ctx;
    for (int i = qMax(0, b.blockNumber() - 10); i <= b.blockNumber() + 10; ++i) {
        QTextBlock bb = e->document()->findBlockByNumber(i);
        if (bb.isValid()) ctx << bb.text();
    }
    const QRect r = e->cursorRect(c);
    const QString title = QString("%1 — %2").arg(QFileInfo(e->filePath()).fileName(), sym);
    askAiTask(int(AiTask::Explain), "Kod açıklayıcı.",
          QString("Şu %1 sembolünü 3-4 cümleyle Türkçe açıkla (bağlamdaki rolünü vurgula). "
                  "Kod bloğu kullanma:\nSembol: %2\nBağlam:\n%3")
              .arg(sym, sym, ctx.join('\n').left(3000)),
          QJsonObject(), [this, e, r, title](QString reply, QString err) {
              if (!err.isEmpty() || !e) return;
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
                                 HoverCard::render(title, reply.left(1200), hc), e);
          });
}

void MainWindow::promptLibrary() {
    auto* d = new PromptLibraryDialog(this);
    d->setAttribute(Qt::WA_DeleteOnClose);
    connect(d, &PromptLibraryDialog::runRequested, this,
            [this, d](const QString& name, const QString& prompt, const QString& taskHint) {
                d->close();
                showSidePanel(3);
                // Stage 25: {{selection}} {{file}} {{date}} genişletme
                QString sel, fp;
                if (auto* e = currentEditor()) {
                    fp = e->filePath();
                    sel = e->textCursor().selectedText().left(4000).replace(QChar(0x2029), "\n");
                }
                // Seçim/dosya bağlamını AiPanel kendisi ekler (buildContext)
                m_ai->send(PromptVars::expand(prompt, sel, fp) + "\n[" + name + "]");
                m_status->setText("İstem çalıştı: " + name);
            });
    d->show();
}

void MainWindow::applyLastAi() {
    m_ai->applyLastCodeBlock();
}

void MainWindow::pullModel() {
    AppSettings s = SettingsManager::instance().load();
    bool ok = false;
    const QString model = QInputDialog::getText(this, "Ollama Modeli İndir", "Model:",
                                                QLineEdit::Normal, s.ollamaModel, &ok);
    if (!ok || model.trimmed().isEmpty()) return;
    // Stage 25: indirme kuyruğu — biri inerken sonrakiler sıraya girer
    if (m_pullActive) {
        if (!m_pullQueue.contains(model.trimmed())) m_pullQueue << model.trimmed();
        toast(0, QString("Kuyruğa eklendi (%1. sıra)").arg(m_pullQueue.size()));
        return;
    }
    m_pullActive = true;
    startPull(model.trimmed());
}

void MainWindow::startPull(const QString& model) {
    AppSettings s = SettingsManager::instance().load();
    auto* client = new OllamaClient(this);
    client->setHost(s.ollamaHost);
    m_status->setText("İndiriliyor: " + model.trimmed());
    connect(client, &OllamaClient::pullProgress, this,
            [this](const QString& m, qint64 done, qint64 total, const QString& st) {
                if (total > 0)
                    m_status->setText(QString("%1 %2: %%%3").arg(m, st).arg(done * 100 / total));
                else
                    m_status->setText(QString("%1: %2").arg(m, st));
            });
    connect(client, &OllamaClient::pullFinished, this,
            [this, client](const QString& m) {
                client->deleteLater();
                toast(1, "Model indirildi: " + m + " (AI panelinden seçin)");
                m_status->setText("Model hazır: " + m);
                // Stage 25: kuyruktan devam
                if (!m_pullQueue.isEmpty()) startPull(m_pullQueue.takeFirst());
                else m_pullActive = false;
            });
    connect(client, &OllamaClient::error, this, [this, client](const QString& e) {
        client->deleteLater();
        toast(3, "İndirme hatası: " + e.left(150));
        if (!m_pullQueue.isEmpty()) startPull(m_pullQueue.takeFirst());
        else m_pullActive = false;
    });
    client->pull(model.trimmed());
}

// Stage 30: sohbetlerde arama
void MainWindow::searchAiChats() {
    bool ok = false;
    const QString q = QInputDialog::getText(this, "Sohbetlerde Ara", "Metin:",
                                            QLineEdit::Normal, QString(), &ok);
    if (!ok || q.trimmed().isEmpty() || !m_ai) return;
    m_ai->searchChats(q.trimmed());
}

// Stage 30: zamanlanmış AI denetimi
void MainWindow::startAiSchedule() {
    delete m_aiTimer;
    m_aiTimer = nullptr;
    const int mins = SettingsManager::instance().load().aiScheduleMin;
    if (mins <= 0 || !m_ai) return;
    m_aiTimer = new QTimer(this);
    m_aiTimer->setInterval(mins * 60000);
    connect(m_aiTimer, &QTimer::timeout, this, [this]() {
        if (!m_ai || m_root.isEmpty()) return;
        m_ai->send("Zamanlanmış denetim: projede bitmemiş TODO "
                   "veya bariz hata var mı? Kısa maddelerle yaz.");
    });
    m_aiTimer->start();
}

void MainWindow::toggleGhost() {
    AppSettings s = SettingsManager::instance().load();
    s.aiGhost = !s.aiGhost;
    SettingsManager::instance().save(s);
    if (!s.aiGhost) {
        if (m_ghostTimer) m_ghostTimer->stop();
        for (CodeEditor* e : allEditors()) e->clearGhost();
    }
    toast(0, s.aiGhost ? "Hayalet tamamlama açık (Tab kabul, Esc vazgeç)"
                       : "Hayalet tamamlama kapalı");
}

void MainWindow::requestGhost() {
    auto* e = currentEditor();
    if (!e || e->filePath().isEmpty() || e->largeFileMode() || e->hasGhost()) return;
    AppSettings s = SettingsManager::instance().load();
    if (!s.aiGhost) return;
    QTextCursor c = e->textCursor();
    if (c.hasSelection()) return;
    const int pos = c.position();
    const QString full = e->toPlainText();
    const QString prefix = full.left(pos);
    const QString suffix = full.mid(pos);
    // Stage 37: hayalet tamamlama da sağlayıcı-duyarsız (yerel FIM / bulut önek)
    QSettings st;
    const bool cloudEnabled = st.value("ai/ghostCloud", false).toBool();
    const QString provId = ProviderPrefs::activeProvider();
    const GhostCompletion::Mode mode = GhostCompletion::modeFor(provId, cloudEnabled);
    if (mode == GhostCompletion::Mode::Off) return;
    const int req = ++m_ghostReq;
    m_ghostPrefix = prefix;
    m_ghostEditor = e;
    QPointer<CodeEditor> guard(e);
    const QString prompt = GhostCompletion::buildPrompt(mode, prefix, suffix,
                                                        aiLangFor(e->filePath()));
    if (ContextBudget::exceeds(prompt, 2048))
        m_status->setText(ContextBudget::warnText(prompt, 2048));

    // Hayalet kendi kısa ömürlü koşucusu (sohbet akışını meşgul etmez)
    if (!m_ghostRunner) {
        m_ghostRunner = new AiRunner(this);
        if (m_secrets) m_ghostRunner->setSecretStore(m_secrets);
    }
    AiRunner::Options o = AiRunner::optionsFor(AiTask::Fim,
                                              "Kısa kod tamamlama motoru. Sadece devam kodunu yaz.");
    o.allowFailover = false;  // hayalet gecikmesi kabul edilmez
    connect(m_ghostRunner, &AiRunner::finished, this,
            [this, req, guard, prefix](const AiRunner::Result& r) {
                if (req != m_ghostReq || !r.ok || !guard || guard != currentEditor()) return;
                const QString g = GhostCompletion::clean(r.text, prefix.split('\n').last());
                if (g.isEmpty()) return;
                const int p = guard->textCursor().position();
                if (guard->toPlainText().left(p) != m_ghostPrefix) return;
                guard->setGhostText(g, m_ghostPrefix);
            },
            Qt::SingleShotConnection);
    m_ghostRunner->runAsync(o, ContextBudget::trim(prompt, 2048));
}
