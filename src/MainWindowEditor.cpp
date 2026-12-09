// MainWindowEditor.cpp — MainWindow'un editor dilimi.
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

QTabWidget* MainWindow::makeTabWidget(int group) {
    Q_UNUSED(group);
    auto* t = new QTabWidget(this);
    // Stage 47: ekran okuyucu sekme kümelerini ayırt eder
    t->setAccessibleName(group == 0 ? "Düzenleyici sekmeleri" : "İkinci grup sekmeleri");
    t->setTabsClosable(true);
    t->setMovable(true);
    t->setDocumentMode(true);
    // Stage 9: sekme çubuğu taşma menüsü — sağ tıkla açık sekmeler listesi
    t->tabBar()->setContextMenuPolicy(Qt::CustomContextMenu);
    t->tabBar()->installEventFilter(this); // Stage 21: orta-tık + çift-tık
    connect(t->tabBar(), &QWidget::customContextMenuRequested, this, [this, t](const QPoint& pos) {
        if (t->count() == 0) return;
        QMenu menu;
        for (int i = 0; i < t->count(); ++i) {
            QAction* a = menu.addAction(t->tabText(i));
            connect(a, &QAction::triggered, this, [t, i]() {
                t->setCurrentIndex(i);
                t->widget(i)->setFocus();
            });
        }
        menu.exec(t->tabBar()->mapToGlobal(pos));
    });
    return t;
}

QTabWidget* MainWindow::activeTabs() const {
    return m_activeGroup == 0 ? m_tabs : m_tabs2;
}

// Stage 21: seçimdeki metni halkanın sonraki girdisiyle değiştir (döner)
void MainWindow::pasteCyclePrevious() {
    CodeEditor* e = currentEditor();
    if (!e) return;
    if (m_clipRing.size() == 0) { toast(0, "Pano halkası boş — önce bir şey kopyalayın"); return; }
    QTextCursor c = e->textCursor();
    if (!c.hasSelection()) {
        c.select(QTextCursor::WordUnderCursor);
        if (!c.hasSelection()) { toast(0, "Önce değiştirilecek metni seçin"); return; }
        e->setTextCursor(c);
    }
    c = e->textCursor();
    c.beginEditBlock();
    c.removeSelectedText();
    c.insertText(m_clipRing.next());
    c.endEditBlock();
}

// Stage 21: seçili satırların (yoksa tüm belgenin) sonlarına ek imleç
void MainWindow::multiCaretLineEnds() {
    CodeEditor* e = currentEditor();
    if (!e) return;
    QTextCursor cur = e->textCursor();
    QTextDocument* doc = e->document();
    int a, b;
    if (cur.hasSelection()) {
        a = doc->findBlock(cur.selectionStart()).blockNumber();
        b = doc->findBlock(cur.selectionEnd()).blockNumber();
    } else {
        a = 0;
        b = doc->blockCount() - 1;
    }
    int added = 0;
    for (int ln = a; ln <= b && added < 300; ++ln) {
        QTextBlock blk = doc->findBlockByNumber(ln);
        if (!blk.isValid() || blk.text().isEmpty()) continue;
        const int pos = blk.position() + blk.length();
        if (pos == cur.position()) continue;
        e->addCursorAt(pos);
        ++added;
    }
    m_status->setText(added > 0 ? QString("%1 ek imleç").arg(added)
                                : "Ek imleç konulacak satır yok");
}

// Stage 21: satır sonunu çevir (LF ↔ CRLF)
void MainWindow::toggleEol() {
    CodeEditor* e = currentEditor();
    if (!e) return;
    e->setCrlf(e->lineEnding() == "LF");
    updateCursorStatus();
    toast(1, "Satır sonu: " + e->lineEnding());
}

// Stage 21: dosya kodlama bilgisi
void MainWindow::showEncodingInfo() {
    CodeEditor* e = currentEditor();
    if (!e) return;
    QString bom = "yok";
    qint64 size = -1;
    if (!e->filePath().isEmpty()) {
        QFile f(e->filePath());
        size = f.size();
        if (f.open(QIODevice::ReadOnly)) {
            const QByteArray head = f.read(4);
            if (head.startsWith("\xef\xbb\xbf")) bom = "UTF-8 BOM";
            else if (head.startsWith("\xff\xfe") || head.startsWith("\xfe\xff"))
                bom = "UTF-16 BOM";
        }
    }
    QMessageBox::information(this, "Kodlama Bilgisi",
        QString("Dosya: %1\nBoyut: %2\nKodlama: UTF-8 (varsayılan)\nBOM: %3\nSatır sonu: %4")
            .arg(e->filePath().isEmpty() ? "(henüz kaydedilmedi)" : e->filePath())
            .arg(size < 0 ? "?" : QString::number(size))
            .arg(bom, e->lineEnding()));
}

void MainWindow::closeTabIn(QTabWidget* tabs, int i) {
    if (isPinnedTab(tabs, i)) {
        toast(0, "Sabit sekme — kapatmak için çift tıklayıp sabiti kaldırın");
        return;
    }
    if (auto* e = qobject_cast<CodeEditor*>(tabs->widget(i))) {
        // Stage 20: içi boş sekme (Adsız + yazısız) sessiz kapanır
        if (e->document()->isModified() && !e->toPlainText().trimmed().isEmpty()) {
            auto r = QMessageBox::question(this, "Kaydet?",
                "Kaydedilmemiş değişiklik var. Kapatmadan önce kaydedilsin mi?",
                QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
            if (r == QMessageBox::Cancel) return;
            if (r == QMessageBox::Save) {
                tabs->setCurrentIndex(i);
                saveCurrent();
                if (e->document()->isModified()) return;
            }
        }
        teardownLsp(e->filePath());
        m_diags.remove(e->filePath());
        m_spellDiags.remove(e->filePath());
        refreshProblemView();
    }
    QWidget* w = tabs->widget(i);
    // Stage 46: bekleyen sekme kapanırsa kayıtları da düşer (yetim girdi yok)
    if (const QString pp = w->property("pendingPath").toString(); !pp.isEmpty()) {
        m_pendingCursors.remove(pp);
        m_pendingFolds.remove(pp);
    }
    tabs->removeTab(i);
    delete w;
    // Minimap kapanan editörde asılı kalmasın (boya çökmesi)
    if (m_minimap) {
        CodeEditor* cur = qobject_cast<CodeEditor*>(tabs->currentWidget());
        m_minimap->setEditor(cur);
    }
    // Stage 10: son sekme kapandıysa karşılama ekranı göster
    if (tabs->count() == 0) ensureWelcome(tabs);
    saveSession();
}

void MainWindow::onGroupCurrentChanged(int group) {
    m_activeGroup = group;
    // Stage 46: tembel sekme — bekleyen yer tutucu ilk aktivasyonda gerçeklenir
    if (QWidget* w = activeTabs()->currentWidget()) materializePending(w);
    updateCursorStatus();
    updateBreadcrumb();
    if (auto* e = qobject_cast<CodeEditor*>(activeTabs()->currentWidget())) {
        m_minimap->setEditor(e);
        e->setDiagnostics(mergedDiags3(m_diags, m_spellDiags, m_buildDiags, e->filePath()));
        refreshGitMarks(e); // Stage 11
        refreshDiagMinimap(); // Stage 17: tanı çizgileri
        if (!e->filePath().isEmpty() && m_explorer) m_explorer->revealFile(e->filePath());
        if (m_side && m_side->currentIndex() == 6) refreshOutline(); // Stage 17
        if (m_findBar && m_findBar->isVisible()) applyFindToEditor();
        else m_minimap->setSearchMarks({}, -1);
    }
    saveSession();
}

CodeEditor* MainWindow::currentEditor() const {
    return qobject_cast<CodeEditor*>(activeTabs()->currentWidget());
}

CodeEditor* MainWindow::openEditorFor(const QString& path, int group) {
    if (group < 0) group = m_activeGroup;
    // Önce iki grupta da ara
    for (QTabWidget* t : {m_tabs, m_tabs2})
        for (int i = 0; i < t->count(); ++i)
            if (auto* e = qobject_cast<CodeEditor*>(t->widget(i)))
                if (e->filePath() == path) {
                    m_activeGroup = (t == m_tabs) ? 0 : 1;
                    t->setCurrentIndex(i);
                    // Stage 24: önizleme sekmesi tam açılır
                    if (e->previewMode() && e->loadFullPreview()) {
                        t->setTabText(i, QFileInfo(path).fileName());
                        t->setTabToolTip(i, path);
                        setupLspFor(path, e->toPlainText());
                        updateCursorStatus();
                    }
                    return e;
                }
    // Stage 46: aynı yolun bekleyen yer tutucusu varsa onu gerçekle
    for (QTabWidget* t : {m_tabs, m_tabs2})
        for (int i = 0; i < t->count(); ++i)
            if (t->widget(i)->property("pendingPath").toString() == path
                && !path.isEmpty()) {
                materializePending(t->widget(i));
                if (auto* done = qobject_cast<CodeEditor*>(t->widget(i))) return done;
            }
    auto* e = new CodeEditor(this);
    applyEditorSettingsTo(e);
    // Stage 16: ssh:// belgelerde içerik çağrıcı tarafından konur (setContent)
    if (path.startsWith("ssh://")) e->setFilePath(path);
    else if (!e->loadFile(path)) { delete e; return nullptr; }
    return addEditorTab(e, QFileInfo(path).fileName(), path, group);
}

// Ortak sekme kablolama: sekmeye ekle + sinyaller + LSP + durum çubuğu
CodeEditor* MainWindow::addEditorTab(CodeEditor* e, const QString& title,
                                     const QString& tip, int group) {
    if (group < 0) group = m_activeGroup;
    QTabWidget* target = (group == 0) ? m_tabs : m_tabs2;
    if (group == 1) m_tabs2->setVisible(true);
    removeWelcome(target); // Stage 10: dosya açılınca karşılama ekranı kalkar
    connect(e, &QPlainTextEdit::cursorPositionChanged, this, &MainWindow::updateCursorStatus);
    // Stage 49: birlikte çalışma yayını (imleç kısık, metin anında)
    connect(e, &QPlainTextEdit::textChanged, this, &MainWindow::publishCollabEdit);
    connect(e, &QPlainTextEdit::cursorPositionChanged, this, [this]() {
        if (!m_collabCursorTimer) {
            m_collabCursorTimer = new QTimer(this);
            m_collabCursorTimer->setSingleShot(true);
            m_collabCursorTimer->setInterval(500);
            connect(m_collabCursorTimer, &QTimer::timeout, this,
                    &MainWindow::publishCollabCursor);
        }
        if (m_collab && m_collab->isActive() && !m_collabCursorTimer->isActive())
            m_collabCursorTimer->start();
    });
    connect(e, &QPlainTextEdit::textChanged, this, &MainWindow::updateCursorStatus);
    connect(e, &QPlainTextEdit::textChanged, this, &MainWindow::updateBreadcrumb);
    connect(e, &QPlainTextEdit::textChanged, this, [this, e]() { pushDocToLsp(e, false); });
    // Stage 15: hayalet — yazınca eskiyi temizle + yeniden kolla
    connect(e, &QPlainTextEdit::textChanged, this, [this, e]() {
        if (e != currentEditor()) return;
        e->clearGhost();
        AppSettings s = SettingsManager::instance().load();
        if (!s.aiGhost || e->largeFileMode()) return;
        QTextCursor c = e->textCursor();
        const QString line = c.block().text();
        const int i = c.positionInBlock() - 1;
        const QChar before = (i >= 0 && i < line.size()) ? line[i] : QChar();
        const QChar before2 = (i - 1 >= 0) ? line[i - 1] : QChar();
        if (GhostCompletion::shouldTrigger(before, before2) && m_ghostTimer)
            m_ghostTimer->start();
    });
    connect(e, &QPlainTextEdit::cursorPositionChanged, this, [this, e]() {
        // İmleç oynayınca geçersiz hayaleti temizle
        if (e->hasGhost() && e == currentEditor()) {
            QTextCursor c = e->textCursor();
            const QString prefix = e->document()->toPlainText().left(c.position());
            if (!GhostCompletion::stillValid(prefix, e->ghostPrefix()))
                e->clearGhost();
        }
    });
    // Stage 13: yazarken otomatik tamamlama + imza tetikleme (debounce)
    connect(e, &QPlainTextEdit::textChanged, this, [this, e]() {
        if (e != currentEditor()) return;
        AppSettings s = SettingsManager::instance().load();
        if (s.autoComplete && m_completeTimer && !m_completion->isVisible())
            m_completeTimer->start();
        if (m_sigTimer) {
            const QString t = e->textCursor().block().text()
                                  .left(e->textCursor().positionInBlock());
            if (t.contains('(') && !t.contains(')')) m_sigTimer->start();
        }
        if (m_inlayTimer) m_inlayTimer->start();
    });
    connect(e, &CodeEditor::externalChangeDetected, this, &MainWindow::onExternalChange);
    connect(e, &CodeEditor::breakpointToggleRequested, this,
            [this, e](int line1) { toggleBreakpoint(e->filePath(), line1); });
    connect(e, &CodeEditor::colorBoxClicked, this,
            [this, e](int line0) { editColorBox(e, line0); }); // Stage 27
    // Stage 17: outline görünürken yazıldıkça tazele (debounce)
    connect(e, &QPlainTextEdit::textChanged, this, [this, e]() {
        if (e != currentEditor() || !m_outlineTimer) return;
        if (m_side && m_side->currentIndex() == 6) m_outlineTimer->start();
    });
    applyBpMarks(e);
    applyBmMarks(e); // Stage 28
    applyCoverageMarks(e);
    target->addTab(e, title);
    target->setTabToolTip(target->count() - 1, tip);
    m_activeGroup = group;
    target->setCurrentWidget(e);
    m_minimap->setEditor(e);
    e->viewport()->installEventFilter(this); // Stage 26: debug hover
    // Stage 21: büyük dosyada LSP ertelenir (tamamı yüklenince başlar)
    if (!e->filePath().isEmpty() && !e->largeFileMode())
        setupLspFor(e->filePath(), e->toPlainText());
    // Stage 27: lens + renk (sunucu hazırsa; sekme kapanmış olabilir)
    QPointer<CodeEditor> lensEd = e;
    QTimer::singleShot(2500, this, [this, lensEd]() {
        if (lensEd.isNull() || lensEd->isRemote()) return;
        refreshCodeLens(lensEd);
        refreshDocColors(lensEd);
    });
    refreshGitMarks(e); // Stage 11: gutter + minimap diff işaretleri
    updateCursorStatus();
    updateBreadcrumb();
    saveSession();
    enforceTabLimit(target);
    if (m_plugins && !e->filePath().isEmpty())
        m_plugins->fireEvent("open", e->filePath()); // Stage 29
    return e;
}

void MainWindow::newFileFromTemplate() {
    const QStringList names = fileTemplateNames();
    if (names.isEmpty()) {
        toast(0, "Şablon yok — örnek için bir .tpl kaydedin: " + fileTemplateDir());
        QDir().mkpath(fileTemplateDir());
        return;
    }
    bool ok = false;
    const QString sel = QInputDialog::getItem(this, "Şablondan Yeni Dosya", "Şablon:",
                                              names, 0, false, &ok);
    if (!ok) return;
    QFile f(fileTemplateDir() + "/" + sel + ".tpl");
    if (!f.open(QIODevice::ReadOnly)) return;
    QString body = QString::fromUtf8(f.readAll());
    // {{filename}} {{date}} {{author}} + snippet değişkenleri
    const QString today = QDate::currentDate().toString(Qt::ISODate);
    body.replace("{{date}}", today);
    body.replace("{{filename}}", "adsiz");
    body = SnippetEngine::expandVars(body, "adsiz", QString());
    newUntitledFile();
    if (auto* e = currentEditor()) {
        e->setPlainText(body);
        e->document()->setModified(true);
    }
}

void MainWindow::newUntitledFile() {
    NewFileDialog dlg(false, this);
    if (dlg.exec() != QDialog::Accepted || dlg.selectedLang().isEmpty()) return;
    const QString lang = dlg.selectedLang();
    LanguageSupport::pushRecentLang(lang);
    auto* e = new CodeEditor(this);
    applyEditorSettingsTo(e);
    e->setLang(lang);
    static int untitledNo = 1;
    e->setUntitledNo(untitledNo);
    const QString skel = LanguageSupport::skeleton(lang);
    AppSettings s = SettingsManager::instance().load();
    if (s.newFileTemplate && !skel.isEmpty()) {
        e->setPlainText(skel);
        e->moveCursor(QTextCursor::Start);
        e->document()->setModified(false);
    }
    const QString title = LanguageSupport::untitledTitle(untitledNo++, lang);
    addEditorTab(e, title, title);
    e->setFocus();
}

// Açık sekmenin dilini sonradan değiştir (Adsız sekmelerde başlık da güncellenir)
void MainWindow::changeFileLanguage() {
    CodeEditor* e = currentEditor();
    if (!e) return;
    NewFileDialog dlg(true, this);
    if (dlg.exec() != QDialog::Accepted || dlg.selectedLang().isEmpty()) return;
    const QString lang = dlg.selectedLang();
    LanguageSupport::pushRecentLang(lang);
    e->setLang(lang);
    if (e->isUntitled() && e->untitledNo() > 0) {
        const QString title = LanguageSupport::untitledTitle(e->untitledNo(), lang);
        QTabWidget* t = activeTabs();
        const int idx = t->indexOf(e);
        if (idx >= 0) {
            t->setTabText(idx, title);
            t->setTabToolTip(idx, title);
        }
    }
    updateCursorStatus();
    saveSession();
    if (m_plugins) m_plugins->fireEvent("language", lang); // Stage 29
}

void MainWindow::splitActiveToOther() {    auto* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    int other = m_activeGroup == 0 ? 1 : 0;
    openEditorFor(e->filePath(), other); // aynı dosya diğer grupta (bölünmüş görünüm)
}

void MainWindow::moveActiveTab() {
    QTabWidget* src = activeTabs();
    auto* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    QString path = e->filePath();
    int off = e->cursorOffset();
    int idx = src->currentIndex();
    teardownLsp(path);
    src->removeTab(idx);
    e->deleteLater();
    if (auto* n = openEditorFor(path, m_activeGroup == 0 ? 1 : 0))
        n->setCursorOffset(off);
}

void MainWindow::loadFullCurrent() {
    if (auto* e = currentEditor())
        if (e->previewMode() && e->loadFullPreview()) {
            setupLspFor(e->filePath(), e->toPlainText());
            updateCursorStatus();
            updateBreadcrumb();
            m_status->setText("Tamamı yüklendi: " + e->filePath());
        }
}

QList<CodeEditor*> MainWindow::allEditors() const {
    QList<CodeEditor*> out;
    for (QTabWidget* t : {m_tabs, m_tabs2})
        for (int i = 0; i < t->count(); ++i)
            if (auto* e = qobject_cast<CodeEditor*>(t->widget(i))) out << e;
    return out;
}

void MainWindow::applyEditorSettingsTo(CodeEditor* e) {
    AppSettings s = SettingsManager::instance().load();
    e->applyEditorSettings(s.fontSize, s.tabWidth);
    // Stage 11: boşluk görünümü + cetvel + sticky
    e->setShowWhitespace(s.showWhitespace);
    e->setShowLineEnds(s.showLineEnds); // Stage 23
    // Stage 23: imleç + kaydırma + vurgular + katlama oku
    e->setCursorStyle(s.cursorStyle);
    e->setCursorBlinkMs(s.cursorBlink);
    e->setSmoothScroll(s.smoothScroll);
    e->setBracketStyle(s.bracketStyle);
    e->setFoldGutter(s.foldGutter);
    e->setLineHiOpacity(s.lineHighlightOpacity);
    checkEditorGrid(e); // Stage 23: ızgara garantisi
    e->setRulerColumn(s.rulerColumn);
    e->refreshSticky();
    e->setFocusMode(s.focusMode); // Stage 12
}

void MainWindow::applyEditorSettingsToAll() {
    for (CodeEditor* e : allEditors()) applyEditorSettingsTo(e);
}

void MainWindow::openFile(const QString& path) {
    if (openSpecial(path)) { // Stage 28: görüntü/md dışı ikililer
        m_status->setText(path);
        return;
    }
    if (auto* e = openEditorFor(path)) {
        // Stage 32: büyük dosya kipi — önizleme / salt-okunur eşikleri
        AppSettings cfg = SettingsManager::instance().load();
        const int mode = PerfTools::largeFileMode(QFileInfo(path).size(),
                                                  cfg.largeFileMb, 8);
        if (mode == 2 && !e->isReadOnly()) {
            e->setReadOnly(true);
            toast(2, "Büyük dosya salt-okunur açıldı (8 MB+)");
        } else if (mode == 1) {
            toast(2, "Büyük dosya — vurgu sınırlı (önizleme kipi)");
        }
        m_status->setText(path);
    }
}

// Stage 24: tek-tık önizleme — varsa önizleme sekmesini dönüştür, yoksa aç
void MainWindow::openPreview(const QString& path) {
    if (path.isEmpty() || !QFileInfo(path).isFile()) return;
    // Stage 46: bekleyen sekme varsa kopya önizleme açılmaz, gerçeklenir
    for (QTabWidget* t : {m_tabs, m_tabs2}) {
        for (int i = 0; i < t->count(); ++i) {
            if (t->widget(i)->property("pendingPath").toString() == path
                && !path.isEmpty()) {
                materializePending(t->widget(i));
                return;
            }
        }
    }
    for (QTabWidget* t : {m_tabs, m_tabs2}) {
        for (int i = 0; i < t->count(); ++i) {
            auto* e = qobject_cast<CodeEditor*>(t->widget(i));
            if (!e) continue;
            if (e->filePath() == path) { // zaten açık: tam yükle + odakla
                if (e->previewMode()) e->loadFullPreview();
                t->setCurrentIndex(i);
                m_minimap->setEditor(e);
                updateCursorStatus();
                return;
            }
        }
    }
    // Başka dosyanın önizlemesi varsa onu dönüştür (tek önizleme sekmesi)
    for (QTabWidget* t : {m_tabs, m_tabs2}) {
        for (int i = 0; i < t->count(); ++i) {
            auto* e = qobject_cast<CodeEditor*>(t->widget(i));
            if (e && e->previewMode()) {
                if (e->loadPreview(path)) {
                    t->setTabText(i, QFileInfo(path).fileName() + "  ~");
                    t->setTabToolTip(i, path + " (önizleme — çift tık tam açar)");
                    t->setCurrentIndex(i);
                    m_minimap->setEditor(e);
                    updateCursorStatus();
                    return;
                }
            }
        }
    }
    auto* e = new CodeEditor(this);
    applyEditorSettingsTo(e);
    if (!e->loadPreview(path)) { delete e; return; }
    addEditorTab(e, QFileInfo(path).fileName() + "  ~", path + " (önizleme)");
}

void MainWindow::openFileAt(const QString& path, int line) {
    if (auto* e = openEditorFor(path)) {
        e->gotoLine(line);
        m_status->setText(QString("%1:%2").arg(path).arg(line));
    }
}

void MainWindow::saveCurrent() {
    if (auto* e = currentEditor()) {
        // Stage 16: uzak belge ssh ile yazılır
        if (e->isRemote()) { remoteSaveEditor(e); return; }
        // Stage 13: kaydetmede biçimlendir (async: yanıt gelince kaydet)
        if (formatOnSaveIfEnabled(e)) return;
        if (e->filePath().isEmpty()) {
            // Stage 20: dile uygun ad + filtre öner
            QString suggest = m_root;
            QString filter;
            const QString ext = LanguageSupport::defaultExtension(e->lang());
            if (!ext.isEmpty()) {
                QString base = activeTabs()->tabText(activeTabs()->currentIndex());
                base.remove(QRegularExpression(" • [^ ]+$"));
                if (base.isEmpty()) base = "adsiz";
                suggest = QDir(m_root).absoluteFilePath(base + "." + ext);
                if (const LanguageSupport::LangDef* d = LanguageSupport::findLang(e->lang()))
                    filter = QString("%1 (*.%2)").arg(d->title, ext);
            }
            QString p = QFileDialog::getSaveFileName(this, "Kaydet", suggest, filter);
            if (p.isEmpty()) return;
            e->saveFile(p);
            connect(e, &QPlainTextEdit::cursorPositionChanged, this, &MainWindow::updateCursorStatus, Qt::UniqueConnection);
            connect(e, &CodeEditor::externalChangeDetected, this, &MainWindow::onExternalChange, Qt::UniqueConnection);
            activeTabs()->setTabText(activeTabs()->currentIndex(), QFileInfo(p).fileName());
            activeTabs()->setTabToolTip(activeTabs()->currentIndex(), p);
            setupLspFor(p, e->toPlainText());
            saveSession();
        } else e->saveFile();
        snapshotEditor(e); // Stage 17: yerel geçmiş
        if (m_plugins) m_plugins->fireEvent("save", e->filePath()); // Stage 29
        // Stage 25: kaydetmede ilgili test
        if (SettingsManager::instance().load().testOnSave) runRelatedTest(e->filePath());
        m_status->setText("Kaydedildi: " + e->filePath());
        toast(1, "Kaydedildi: " + QFileInfo(e->filePath()).fileName()); // Stage 10
        refreshGitMarks(e); // Stage 11: diff işaretlerini güncelle
        updateCursorStatus();
    }
}

void MainWindow::saveAll() {
    int n = 0;
    for (CodeEditor* e : allEditors())
        if (e->isRemote()) {
            // Stage 16: çakışmada sorma (toplu kip sessiz atlar)
            if (!e->document()->isModified()) continue;
            if (remoteSaveEditor(e, false)) ++n;
        } else if (!e->filePath().isEmpty() && e->document()->isModified()) {
            e->saveFile();
            snapshotEditor(e); // Stage 17
            ++n;
        }
    if (n > 0) toast(1, QString("%1 dosya kaydedildi").arg(QString::number(n))); // Stage 10
    updateCursorStatus();
}

void MainWindow::autoSaveTick() {
    AppSettings s = SettingsManager::instance().load();
    if (!s.autoSave) return;
    bool any = false;
    for (CodeEditor* e : allEditors())
        if (!e->filePath().isEmpty() && e->document()->isModified()) {
            backupEditor(e);
            // Stage 16: uzak belgeler sessiz (çakışmada atlanır)
            if (e->isRemote()) { any |= remoteSaveEditor(e, false); continue; }
            e->saveFile();
            any = true;
        }
    if (any) { m_status->setText("Otomatik kaydedildi."); updateCursorStatus(); }
    saveSession();
}

void MainWindow::updateCursorStatus() {
    auto* e = currentEditor();
    if (!e) { m_cursorLabel->setText(""); return; }
    QTextCursor c = e->textCursor();
    int line = c.blockNumber() + 1;
    int col = c.columnNumber() + 1;
    const QString sel = c.hasSelection()
        ? QString(" (%1 seçili)").arg(c.selectedText().size()) : "";
    m_cursorLabel->setText(QString("Ln %1, Col %2%3").arg(line).arg(col).arg(sel));
    // Stage 9: dil + satır sonu çipleri
    static const QMap<QString, QString> langMap = {
        {"cpp", "C++"}, {"cc", "C++"}, {"cxx", "C++"}, {"hpp", "C++"}, {"h", "C/C++"},
        {"py", "Python"}, {"js", "JavaScript"}, {"ts", "TypeScript"}, {"json", "JSON"},
        {"md", "Markdown"}, {"sh", "Shell"}, {"bash", "Shell"}, {"qss", "QSS"},
        {"cmake", "CMake"}, {"txt", "Düz metin"}, {"xml", "XML"}, {"yaml", "YAML"}};
    const QString suffix = QFileInfo(e->filePath()).suffix().toLower();
    AppSettings as = SettingsManager::instance().load();
    // Stage 20: Adsız sekmede seçili dilin adı gösterilir
    QString lang = langMap.value(suffix, suffix.isEmpty() ? "Metin" : suffix.toUpper());
    if (e->isUntitled())
        if (const LanguageSupport::LangDef* d = LanguageSupport::findLang(e->lang()))
            lang = d->chip;
    m_chipLang->setText(QString("%1  ·  Boşluk: %2").arg(lang).arg(as.tabWidth));
    m_chipEol->setText(e->lineEnding());
    m_chipEnc->setText("UTF-8");
    if (m_chipGrid) m_chipGrid->setText(m_gridOk ? "Izgara ✓" : "Izgara ✗");
    // Stage 21: terminal dizin takibi
    if (m_terminal && !e->filePath().isEmpty())
        m_terminal->syncToDir(QFileInfo(e->filePath()).absolutePath());
    updateTabMarks();
}

void MainWindow::updateBreadcrumb() {
    auto* e = currentEditor();
    if (!e) { m_crumb->setPath(m_root, "", ""); return; }
    m_crumb->setPath(m_root, e->filePath(), e->largeFileMode() ? "" : e->toPlainText());
}

void MainWindow::onExternalChange(CodeEditor* editor) {
    // Stage 28: otomatik yeniden yükleme
    if (SettingsManager::instance().load().autoReload) {
        editor->reloadFromDisk();
        pushDocToLsp(editor);
        updateCursorStatus();
        updateBreadcrumb();
        toast(0, "Otomatik yüklendi: " + QFileInfo(editor->filePath()).fileName());
        return;
    }
    auto r = QMessageBox::question(this, "Dosya değişti",
        "Dosya diskte başka bir program tarafından değiştirilmiş:\n" + editor->filePath() +
        "\nYeniden yüklensin mi? (kaydedilmemiş değişikliklerin kaybolur)",
        QMessageBox::Yes | QMessageBox::No);
    if (r == QMessageBox::Yes) {
        editor->reloadFromDisk();
        pushDocToLsp(editor);
        updateCursorStatus();
        updateBreadcrumb();
    }
}

// Stage 25: makro kaydedici (komut dizisi)
void MainWindow::toggleMacroRecord() {
    if (m_macro.recording()) {
        m_macro.stop();
        m_macro.save();
        toast(1, QString("Makro kaydedildi (%1 adım)").arg(m_macro.commands().size()));
    } else {
        m_macro.start();
        toast(0, "Makro kaydı başladı — komutları çalıştırın, bitince tekrar seçin");
    }
}

void MainWindow::playMacro() {
    const QStringList cmds = m_macro.commands();
    if (cmds.isEmpty()) { toast(0, "Kayıtlı makro yok"); return; }
    m_macroPlaying = true;
    for (const QString& c : cmds) runCommand(c);
    m_macroPlaying = false;
    toast(1, QString("Makro oynatıldı (%1 adım)").arg(cmds.size()));
}

// Sekme çubuğu genişlik sınırı (0 = doğal)
void MainWindow::applyTabBarSettings() {
    AppSettings s = SettingsManager::instance().load();
    const int w = qBound(0, s.tabBarMaxWidth, 400);
    for (QTabWidget* t : {m_tabs, m_tabs2}) {
        if (!t || !t->tabBar()) continue;
        t->tabBar()->setElideMode(w > 0 ? Qt::ElideRight : Qt::ElideNone);
        QString css = w > 0 ? QString("QTabBar::tab{max-width:%1px;}").arg(w)
                            : QString();
        if (t == m_tabs2)
            css += "QTabBar::tab:selected { border-bottom: 2px solid #4ec9b0; }";
        t->tabBar()->setStyleSheet(css);
    }
}

// Sekme üst sınırı: en eski kapatılabilir sekmeyi kapat
void MainWindow::enforceTabLimit(QTabWidget* tabs) {
    if (!tabs) return;
    AppSettings s = SettingsManager::instance().load();
    const int max = qBound(0, s.maxOpenTabs, 50);
    if (max <= 0) return;
    while (tabs->count() > max) {
        int victim = -1;
        for (int i = 0; i < tabs->count(); ++i) {
            if (i == tabs->currentIndex()) continue;
            if (isPinnedTab(tabs, i)) continue;
            auto* e = qobject_cast<CodeEditor*>(tabs->widget(i));
            if (e && e->document()->isModified()) continue;
            victim = i;
            break;
        }
        if (victim < 0) {
            toast(0, "Sekme sınırı dolu (sabit/kirli sekmeler duruyor)");
            return;
        }
        closeTabIn(tabs, victim);
    }
}

void MainWindow::findNavigate(int dir) {
    // Çubuk gizliyse son sorguyla aç
    if (!m_findBar || !m_findBar->isVisible()) {
        showFindBar();
        return;
    }
    auto* e = currentEditor();
    if (!e || m_findHits.isEmpty()) return;
    m_findCur = (m_findCur + dir + m_findHits.size()) % m_findHits.size();
    const FindHit& h = m_findHits[m_findCur];
    QTextCursor c(e->document());
    c.setPosition(h.start);
    c.setPosition(h.end, QTextCursor::KeepAnchor);
    e->setTextCursor(c);
    e->centerCursor();
    e->setFindHits(m_findHits, m_findCur);
    QList<int> lines;
    for (const auto& hh : m_findHits) lines << hh.line0;
    m_minimap->setSearchMarks(lines, h.line0);
    m_findBar->setCountText(QString("%1/%2").arg(m_findCur + 1).arg(m_findHits.size()));
}

void MainWindow::saveProfileAs() {
    AppSettings s = SettingsManager::instance().load();
    bool ok = false;
    QString name = QInputDialog::getText(this, "Görünüm Profili", "Profil adı:",
                                         QLineEdit::Normal, s.activeUiProfile, &ok);
    if (!ok) return;
    name = ProfileStore::sanitize(name);
    if (name.isEmpty()) { toast(2, "Geçersiz profil adı."); return; }
    if (!ProfileStore::save(name, UiProfile::exportJson(s))) {
        toast(3, "Profil kaydedilemedi.");
        return;
    }
    s.activeUiProfile = name;
    SettingsManager::instance().save(s);
    updateProfileChip();
    toast(1, "Profil kaydedildi: " + name);
}

void MainWindow::saveBottomOrder() {
    if (!m_bottomTabs) return;
    QStringList order;
    for (int i = 0; i < m_bottomTabs->count(); ++i)
        order << m_bottomTabs->tabText(i);
    AppSettings s = SettingsManager::instance().load();
    if (s.bottomOrder != order) {
        s.bottomOrder = order;
        SettingsManager::instance().save(s);
    }
}

// Satır yorumu (dile göre önek, seçim destekli)
void MainWindow::toggleComment() {
    CodeEditor* e = currentEditor();
    if (!e) return;
    QString prefix = LanguageSupport::commentPrefix(
        e->filePath().isEmpty() ? e->lang() : e->filePath());
    if (prefix.isEmpty()) {
        toast(0, "Bu dilde satır yorumu yok");
        return;
    }
    QTextCursor c = e->textCursor();
    QTextDocument* doc = e->document();
    // Stage 28: blok yorum dillerinde kapatma eki (örn. <!-- ... -->)
    const QString suffix = (prefix == "<!--") ? " -->" : QString();
    auto leadWs = [](const QString& t) {
        int n = 0;
        while (n < t.size() && t[n].isSpace()) ++n;
        return n;
    };
    auto trailWs = [](const QString& t) {
        int n = 0;
        while (n < t.size() && t[t.size() - 1 - n].isSpace()) ++n;
        return n;
    };
    int a = doc->findBlock(c.selectionStart()).blockNumber();
    int b = doc->findBlock(c.selectionEnd()).blockNumber();
    // İmleç satır sonundaysa son satırı hariç tut
    if (c.hasSelection() && c.columnNumber() == 0 && b > a) --b;
    bool allOn = true;
    for (int ln = a; ln <= b; ++ln) {
        const QString t = doc->findBlockByNumber(ln).text();
        const QString s = t.mid(leadWs(t));
        if (s.isEmpty()) continue;
        if (!s.startsWith(prefix)) { allOn = false; break; }
    }
    c.beginEditBlock();
    for (int ln = a; ln <= b; ++ln) {
        QTextBlock blk = doc->findBlockByNumber(ln);
        if (!blk.isValid() || blk.text().trimmed().isEmpty()) continue;
        QTextCursor lc(doc);
        lc.setPosition(blk.position() + leadWs(blk.text()));
        if (allOn) {
            lc.movePosition(QTextCursor::Right, QTextCursor::KeepAnchor, prefix.size());
            if (lc.selectedText() == prefix) {
                lc.removeSelectedText();
                // Öneki izleyen tek boşluğu da al
                QTextCursor sp(doc);
                sp.setPosition(lc.position());
                sp.movePosition(QTextCursor::Right, QTextCursor::KeepAnchor, 1);
                if (sp.selectedText() == " ") sp.removeSelectedText();
            }
            if (!suffix.isEmpty()) {
                // Satır sonundaki kapatma ekini temizle
                const QString line = blk.text();
                const QString tr = line.left(line.size() - trailWs(line));
                const QString st = suffix.trimmed();
                if (tr.endsWith(st)) {
                    QTextCursor ec(doc);
                    ec.setPosition(blk.position() + tr.size() - st.size());
                    ec.movePosition(QTextCursor::Right, QTextCursor::KeepAnchor, st.size());
                    ec.removeSelectedText();
                }
            }
        } else {
            lc.insertText(prefix + " ");
            if (!suffix.isEmpty()) {
                QTextCursor ec(doc);
                ec.setPosition(blk.position() + blk.length() - 1);
                ec.movePosition(QTextCursor::EndOfBlock);
                ec.insertText(suffix);
            }
        }
    }
    c.endEditBlock();
}

// Görüntü/md yönlendirme (dosya açılışında)
bool MainWindow::openSpecial(const QString& path) {
    const QString suf = QFileInfo(path).suffix().toLower();
    static const QStringList imgs = {"png", "jpg", "jpeg", "gif", "bmp", "svg", "webp"};
    if (imgs.contains(suf)) {
        auto* d = new ImageViewerDialog(path, this);
        d->setAttribute(Qt::WA_DeleteOnClose);
        d->show();
        return true;
    }
    return false;
}

void MainWindow::showMarkdownPreview() {
    CodeEditor* e = currentEditor();
    if (!e) return;
    auto* d = new MarkdownPreviewDialog(e, this);
    d->setAttribute(Qt::WA_DeleteOnClose);
    d->show();
}

void MainWindow::showHexView() {
    CodeEditor* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    auto* d = new HexViewDialog(e->filePath(), this);
    d->setAttribute(Qt::WA_DeleteOnClose);
    d->show();
}

// Yol kopyalama çeşitleri
void MainWindow::copyPath(int mode) {
    CodeEditor* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    const QFileInfo fi(e->filePath());
    QString out = e->filePath();
    if (mode == 1) out = QDir(m_root).relativeFilePath(e->filePath());
    else if (mode == 2) out = fi.fileName();
    QApplication::clipboard()->setText(out);
    toast(1, "Kopyalandı: " + out.left(80));
}

// Stage 28: terminalde bul
void MainWindow::terminalFind(bool forward) {
    if (!m_terminal) return;
    m_bottomTabs->setCurrentWidget(m_terminal);
    if (forward && m_terminal->findNext(true)) return;
    if (!forward && m_terminal->findNext(false)) return;
    bool ok = false;
    const QString q = QInputDialog::getText(this, "Terminalde Bul", "Metin:",
                                            QLineEdit::Normal, QString(), &ok);
    if (ok && !q.isEmpty() && !m_terminal->findFirst(q))
        toast(0, "Bulunamadı: " + q.left(40));
}

// Stage 28: son projeler (kalıcı, en çok 8)
void MainWindow::pushRecentProject(const QString& root) {
    if (root.isEmpty()) return;
    QSettings q("Verso", "VersoCoder");
    QStringList r = q.value("session/recentRoots").toStringList();
    r.removeAll(root);
    r.prepend(root);
    while (r.size() > 8) r.removeLast();
    q.setValue("session/recentRoots", r);
}

void MainWindow::openRoot(const QString& root) {
    if (root.isEmpty() || !QDir(root).exists()) return;
    m_root = root;
    refreshProjectViews();
    pushRecentProject(root);
    AppSettings cur = SettingsManager::instance().load();
    cur.lastRoot = root;
    SettingsManager::instance().save(cur);
}

void MainWindow::pasteClipboardText(const QString& t) {
    if (auto* e = currentEditor()) {
        e->insertPlainText(t);
        e->setFocus();
    } else {
        QApplication::clipboard()->setText(t);
    }
}

void MainWindow::snippetPalette(bool manage) {
    auto* e = currentEditor();
    const QString suffix = e ? QFileInfo(e->filePath()).suffix() : QString();
    auto* d = new SnippetDialog(suffix, this);
    d->setAttribute(Qt::WA_DeleteOnClose);
    connect(d, &SnippetDialog::insertRequested, this, &MainWindow::insertSnippetDef);
    if (manage) d->show();
    else d->show();
    Q_UNUSED(manage);
}

void MainWindow::outlineShow() {
    showSidePanel(6);
    refreshOutline();
}

void MainWindow::timelineShow() {
    auto* e = currentEditor();
    m_termDock->show();
    m_bottomTabs->setCurrentWidget(m_timeline);
    if (e && m_timeline) m_timeline->setFile(e->filePath(), e->toPlainText());
}

void MainWindow::timelineRestorePrev() {
    auto* e = currentEditor();
    if (!e || e->filePath().isEmpty() || e->isRemote() || !m_localHist) {
        m_status->setText("Geri dönülecek sürüm yok.");
        return;
    }
    const auto snaps = m_localHist->list(e->filePath());
    if (snaps.isEmpty()) {
        m_status->setText("Anlık görüntü yok.");
        return;
    }
    auto r = QMessageBox::question(this, "Önceki Sürüme Dön",
        QString("Son kayıtlı sürüme dönülsün mü?\n(%1)\nMevcut içerik önce anlık görüntülenir.")
            .arg(snaps.first().when.isValid()
                     ? snaps.first().when.toString("dd.MM HH:mm:ss")
                     : snaps.first().id));
    if (r != QMessageBox::Yes) return;
    m_localHist->snapshot(e->filePath(), e->toPlainText()); // günü kurtar
    const QString content = m_localHist->read(snaps.first());
    const int pos = e->textCursor().position();
    e->setPlainText(content);
    QTextCursor c(e->document());
    c.setPosition(qMin(pos, e->document()->characterCount() - 1));
    e->setTextCursor(c);
    e->document()->setModified(true);
    pushDocToLsp(e);
    toast(1, "Önceki sürüme dönüldü.");
}

void MainWindow::pasteAs() {
    auto* e = currentEditor();
    if (!e) return;
    QMenu m(this);
    for (PasteTransform::Kind k : PasteTransform::all())
        m.addAction(PasteTransform::title(k), [this, e, k]() {
            if (auto* cb = QApplication::clipboard()) {
                const QString t = PasteTransform::apply(k, cb->text());
                e->insertTextAtCursors(t);
            }
        });
    m.exec(QCursor::pos());
}

void MainWindow::wordComplete() {
    auto* e = currentEditor();
    if (!e) return;
    const QString prefix = e->completionPrefix();
    if (prefix.size() < 2) {
        m_status->setText("Tamamlanacak önek yok (en az 2 harf).");
        return;
    }
    QList<QPair<QString, int>> docs;
    const int curLine = e->textCursor().blockNumber();
    for (CodeEditor* o : allEditors())
        docs << qMakePair(o->toPlainText(), (o == e) ? curLine : 1000000);
    const auto cands = WordComplete::suggest(prefix, docs,
                                             QFileInfo(e->filePath()).suffix());
    if (cands.isEmpty()) {
        m_status->setText("Kelime önerisi yok.");
        return;
    }
    QList<CompletionItem> items;
    for (const WordCand& c : cands)
        items << CompletionItem{c.word, QString("x%1").arg(c.freq), c.word, 1, c.word,
                                c.word};
    QRect r = e->cursorRect(e->textCursor());
    m_completion->showItems(items, e->mapToGlobal(r.bottomRight()));
}
