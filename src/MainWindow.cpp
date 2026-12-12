#include "MainWindow.h"
#include "MainWindowIncludes.h"


MainWindow::~MainWindow() {
    // Ebeveynsiz ham üyeler (testte pencere silinir; uygulamada çıkışta)
    delete m_gitIgnore;
    delete m_trash;
    delete m_sessions;
    delete m_backups;
    delete m_secrets;
}

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    AppSettings s = SettingsManager::instance().load();
    LanguageManager::instance().setLanguage(s.language);
    // Stage 49: isbirligi denetleyicisi (UI geri cagirmalari enjekte edilir)
    m_collabCtl = new CollabController(
        {[this](int t, const QString& m) { toast(t, m); },
         [this](const QString& t) { if (m_status) m_status->setText(t); },
         [this]() -> CodeEditor* { return currentEditor(); },
         [this]() -> QWidget* { return this; },
         [this]() { return m_root; },
         [this]() -> QString { CodeEditor* e = currentEditor(); return e ? e->filePath() : QString(); },
         [this](const QString& yol, const QString& icerik) -> bool {
             PathGuard koruma(m_root);
             QString tam, neden;
             if (!koruma.resolve(yol, tam, &neden)) {
                 toast(2, "İşbirliği yazma reddedildi: " + neden);
                 return false;
             }
             QFile f(tam);
             if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) return false;
             return f.write(icerik.toUtf8()) >= 0;
         }},
        this);
    // Depo işbirliği: eşin paylaştığı dosya yerelde açılır (kök içinde).
    connect(m_collabCtl, &CollabController::dosyaListesi, this,
            [this](const QStringList& ogeler, const QString& kok) {
        // Kök adı farklıysa bilgi olarak göster; yazma yine RootGuard'dan geçer.
        if (!kok.isEmpty())
            m_status->setText(QString("İşbirliği: %1 dosya paylaşıldı (kök: %2)")
                                  .arg(ogeler.size()).arg(QFileInfo(kok).fileName()));
    });
    connect(m_collabCtl, &CollabController::dosyaListesi, this,
            [this](const QStringList& ogeler, const QString& kok) {
        Q_UNUSED(kok);
        if (ogeler.isEmpty()) { toast(0, "Eş deposunda dosya yok."); return; }
        bool ok = false;
        const QString sec = QInputDialog::getItem(this, "Depo Dosyaları",
                                                  "Açılacak dosyayı seç (yol eşin deposunda):",
                                                  ogeler, 0, false, &ok);
        if (!ok || sec.isEmpty()) return;
        m_collabCtl->istekDosya(sec);
    });
    connect(m_collabCtl, &CollabController::dosyaIcerik, this,
            [this](const QString& rel, const QString& icerik) {
        PathGuard koruma(m_root);
        QString tam, neden;
        if (!koruma.resolve(rel, tam, &neden)) {
            toast(2, "İşbirliği dosyası reddedildi: " + neden);
            return;
        }
        QDir().mkpath(QFileInfo(tam).absolutePath());
        QFile f(tam);
        if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
            toast(3, "Yazılamadı: " + tam);
            return;
        }
        f.write(icerik.toUtf8());
        f.close();
        openFile(tam);
        toast(0, "Eşten alındı: " + rel);
    });
    connect(m_collabCtl, &CollabController::kilitDegisti, this,
            [this](const QString& yol, const QString& kullanici, bool acik) {
        toast(acik ? 2 : 0, (acik ? "🔒 " + kullanici + " kilitledi: " : "Kilit açıldı: ") + yol);
        const bool benim = kullanici == m_collabCtl->kullaniciAdi();
        for (CodeEditor* ed : allEditors()) {
            if (m_root.isEmpty() || ed->filePath().isEmpty()) continue;
            if (QDir(m_root).relativeFilePath(ed->filePath()) != yol) continue;
            if (acik && !benim && !ed->isReadOnly()) {
                ed->setReadOnly(true);
                m_kilitSaltOkunur.insert(yol);
            } else if (!acik && m_kilitSaltOkunur.contains(yol)) {
                ed->setReadOnly(false);
                m_kilitSaltOkunur.remove(yol);
            }
        }
    });
    connect(m_collabCtl, &CollabController::cakismaUyarisi, this, [this](const QString& dosya) {
        toast(2, "Çakışma: uzak düzenleme uygulandı; yerel kopya .yerel-yedek olarak saklandı — " +
                     QFileInfo(dosya).fileName());
    });
    connect(m_collabCtl, &CollabController::dosyaGeldi, this, [this](const QString& rel) {
        if (rel.isEmpty() || m_root.isEmpty()) return;
        PathGuard koruma(m_root);
        QString tam, neden;
        if (!koruma.resolve(rel, tam, &neden)) {
            toast(2, "İşbirliği dosyası reddedildi: " + neden);
            return;
        }
        if (!QFileInfo::exists(tam)) { toast(2, "Dosya yok: " + rel); return; }
        CodeEditor* e = currentEditor();
        if (e && QDir(m_root).relativeFilePath(e->filePath()) == rel) return;
        openFile(tam);
        toast(0, "İşbirliği dosyası: " + rel);
    });
    // Stage 9: tipografi + accent → token hattı
    TypographySettings typo;
    typo.uiFamily = s.uiFontFamily;
    typo.editorFamily = s.editorFontFamily;
    typo.uiSize = s.uiFontSize;
    typo.lineHeight = s.lineHeight;
    typo.letterSpacing = s.letterSpacing;
    typo.ligatures = s.ligatures;
    ThemeManager::instance().setTypography(typo);
    ThemeManager::instance().setSelectionOpacity(s.selectionOpacity);
    ThemeManager::instance().setAccent(s.accentColor.isEmpty() ? QColor() : QColor(s.accentColor));
    ThemeManager::instance().apply(s.theme);
    // Stage 21: ilk-çalıştırma sihirbazı
    if (s.m_firstRun) {
        FirstRunDialog wiz(this);
        if (wiz.exec() == QDialog::Accepted) s = SettingsManager::instance().load();
        else { s.m_firstRun = false; SettingsManager::instance().save(s); }
        LanguageManager::instance().setLanguage(s.language);
        ThemeManager::instance().apply(s.theme);
    }
    m_root = s.lastRoot.isEmpty() ? QDir::homePath() : s.lastRoot;

    // Stage 6 servisleri: .gitignore, çöp kutusu, proje oturumları
    m_gitIgnore = new GitIgnore();
    m_trash = new TrashManager();
    m_sessionStore = new QSettings("Verso", "VersoCoderSessions", this);
    m_sessions = new ProjectSessions(m_sessionStore);
    // Stage 8: zaman damgalı yedekler
    m_backups = new BackupManager(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/backups");
    m_marks.load(); // Stage 28: yer imleri

    resize(1280, 800);
    setWindowTitle("Verso Coder");

    m_lspCpp = new LspClient(this);
    m_lspPy = new LspClient(this);
    m_lspRs = new LspClient(this);  // Stage 27
    m_lspGo = new LspClient(this);  // Stage 27
    m_lspJs = new LspClient(this);  // Stage 27
    m_lspRemote = new LspClient(this); // Stage 16: ssh köprülü uzak LSP
    // Stage 27: çökme kurtarma + ilerleme
    for (LspClient* c : {m_lspCpp, m_lspPy, m_lspRs, m_lspGo, m_lspJs}) {
        connect(c, &LspClient::progressUpdate, this, &MainWindow::onLspProgress);
        connect(c, &LspClient::serverError, this, [this, c](const QString& e) {
            onLspCrashed(c, e);
        });
    }
    connect(m_lspCpp, &LspClient::diagnosticsReady, this, &MainWindow::onDiagnostics);
    connect(m_lspPy, &LspClient::diagnosticsReady, this, &MainWindow::onDiagnostics);
    // Stage 16: uzak tanılar ssh:// URI'ye çevrilip aynı havuza girer
    connect(m_lspRemote, &LspClient::diagnosticsReady, this,
            [this](const QString& path, const QList<LspDiag>& diags) {
                onDiagnostics(m_remoteProfile.toUri(path), diags);
            });

    // --- Komut eylemleri (kısayollar ayarlardan uygulanır) ---
    auto mkAct = [this](const QString& id, const QString& title, auto&& fn) {
        QAction* a = new QAction(title, this);
        a->setObjectName(id); // Stage 38: testler/eklenti erişimi için kimlik
        connect(a, &QAction::triggered, this, std::forward<decltype(fn)>(fn));
        addAction(a); // pencere genelinde kısayol
        m_actions[id] = a;
        return a;
    };
    mkAct("file.openFolder", "Klasör Aç...", [this]() { openFolderDialog(); });
    mkAct("file.new", "Yeni Dosya", [this]() { newUntitledFile(); });
    mkAct("file.language", "Dosya Dilini Değiştir", [this]() { changeFileLanguage(); });
    mkAct("file.encodingInfo", "Dosya Kodlama Bilgisi", [this]() { showEncodingInfo(); });
    mkAct("edit.toggleEol", "Satır Sonu Değiştir", [this]() { toggleEol(); });
    mkAct("edit.pasteCycle", "Önceki Panoyu Yapıştır", [this]() { pasteCyclePrevious(); });
    mkAct("edit.multiCaretLineEnds", "Satır Sonlarına İmleç", [this]() { multiCaretLineEnds(); });
    mkAct("ai.exportChat", "Sohbeti Markdown Dışa Aktar", [this]() { if (m_ai) m_ai->exportChatMarkdown(); });
    mkAct("view.font", "Editör Yazı Tipi...", [this]() { chooseEditorFont(); });
    // Stage 24-25
    mkAct("nav.symbol", "Sembol Ara", [this]() { runCommand("nav.symbol"); });
    mkAct("view.radar", "Proje Radarı", [this]() { runCommand("view.radar"); });
    mkAct("file.projectNotes", "Proje Notları", [this]() { runCommand("file.projectNotes"); });
    mkAct("file.bulkRename", "Toplu Yeniden Adlandır", [this]() { runCommand("file.bulkRename"); });
    mkAct("ai.compare", "AI Karşılaştırma", [this]() { runCommand("ai.compare"); });
    mkAct("ai.undoAnswer", "Son Yanıtı Geri Al", [this]() { runCommand("ai.undoAnswer"); });
    // Stage 28
    mkAct("edit.toggleComment", "Satırı Yoruma Al/Çıkar", [this]() { runCommand("edit.toggleComment"); });
    mkAct("edit.bookmarkToggle", "Yer İmi Aç/Kapa", [this]() { runCommand("edit.bookmarkToggle"); });
    mkAct("edit.bookmarkNext", "Sonraki Yer İmi", [this]() { runCommand("edit.bookmarkNext"); });
    mkAct("edit.bookmarkPrev", "Önceki Yer İmi", [this]() { runCommand("edit.bookmarkPrev"); });
    mkAct("view.bookmarks", "Yer İmleri", [this]() { runCommand("view.bookmarks"); });
    mkAct("view.markdownPreview", "Markdown Önizleme", [this]() { runCommand("view.markdownPreview"); });
    mkAct("file.openHex", "Hex Görünümü", [this]() { runCommand("file.openHex"); });
    mkAct("file.copyPath", "Tam Yolu Kopyala", [this]() { runCommand("file.copyPath"); });
    mkAct("file.copyRelativePath", "Göreli Yolu Kopyala", [this]() { runCommand("file.copyRelativePath"); });
    mkAct("file.copyFileName", "Dosya Adını Kopyala", [this]() { runCommand("file.copyFileName"); });
    mkAct("edit.organizeImports", "Importları Düzenle", [this]() { runCommand("edit.organizeImports"); });
    mkAct("git.history", "Dosya Geçmişi", [this]() { runCommand("git.history"); });
    // Stage 49: birlikte çalışma (yerel ağ, salt-davet; LAN güveni varsayılır)
    mkAct("collab.host", "Birlikte Çalış: Oturum Barındır", [this]() { m_collabCtl->host(); });
    mkAct("collab.join", "Birlikte Çalış: Oturuma Katıl", [this]() { m_collabCtl->join(); });
    mkAct("collab.leave", "Birlikte Çalış: Ayrıl", [this]() { m_collabCtl->leave(); });
    mkAct("collab.files", "Birlikte Çalış: Depo Dosyaları", [this]() { m_collabCtl->istekListe(); });
    mkAct("collab.kilit", "Birlikte Çalış: Dosya Kilidi (aç/kapa)", [this]() { m_collabCtl->kilitDegistir(); });
    mkAct("git.tags", "Etiketler", [this]() { runCommand("git.tags"); });
    mkAct("git.worktree", "Çalışma Ağaçları...", [this]() { runCommand("git.worktree"); });
    mkAct("term.find", "Terminalde Bul", [this]() { runCommand("term.find"); });
    mkAct("term.findNext", "Sonraki Eşleşme (terminal)", [this]() { runCommand("term.findNext"); });
    mkAct("term.findPrev", "Önceki Eşleşme (terminal)", [this]() { runCommand("term.findPrev"); });
    mkAct("view.notifications", "Bildirimler", [this]() { runCommand("view.notifications"); });
    mkAct("file.projectNotes", "Proje Notları", [this]() { runCommand("file.projectNotes"); });
    mkAct("file.bulkRename", "Toplu Yeniden Adlandır", [this]() { runCommand("file.bulkRename"); });
    mkAct("debug.runFile", "Dosyayı Hata Ayıklayıcıda Çalıştır", [this]() { runCommand("debug.runFile"); });
    mkAct("ai.undoEdit", "AI Düzenlemesini Geri Al", [this]() { runCommand("ai.undoEdit"); });
    mkAct("workspace.trust", "Çalışma Alanı Güveni...", [this]() { runCommand("workspace.trust"); });
    // Stage 30
    mkAct("edit.merge", "Birleştirme Düzenleyicisi", [this]() { runCommand("edit.merge"); });
    mkAct("search.editor", "Arama Düzenleyicisi", [this]() { runCommand("search.editor"); });
    mkAct("file.newProject", "Yeni Proje...", [this]() { runCommand("file.newProject"); });
    mkAct("file.newFromTemplate", "Şablondan Yeni Dosya", [this]() { runCommand("file.newFromTemplate"); });
    mkAct("term.newTab", "Yeni Terminal Sekmesi", [this]() { runCommand("term.newTab"); });
    mkAct("remote.importSsh", "SSH Config İçe Aktar", [this]() { runCommand("remote.importSsh"); });
    mkAct("view.clipboard", "Pano Geçmişi", [this]() { runCommand("view.clipboard"); });
    mkAct("view.clipboardRecent", "Son Kopyalananlar", [this]() { runCommand("view.clipboardRecent"); });
    mkAct("task.chain", "Görev Zincirini Çalıştır", [this]() { runCommand("task.chain"); });
    mkAct("remote.reconnect", "Yeniden Bağlan", [this]() { runCommand("remote.reconnect"); });
    mkAct("ai.searchChats", "Sohbetlerde Ara", [this]() { runCommand("ai.searchChats"); });
    mkAct("ai.reviewStaged", "AI Kod İncelemesi", [this]() { runCommand("ai.reviewStaged"); });
    mkAct("test.runRelated", "İlgili Testi Çalıştır", [this]() { runCommand("test.runRelated"); });
    mkAct("macro.record", "Makro Kaydet/Durdur", [this]() { runCommand("macro.record"); });
    mkAct("macro.play", "Makroyu Oynat", [this]() { runCommand("macro.play"); });
    mkAct("macro.clear", "Makroyu Temizle", [this]() { runCommand("macro.clear"); });
    mkAct("file.save", "Kaydet", [this]() { saveCurrent(); });
    mkAct("file.saveAll", "Tümünü Kaydet", [this]() { saveAll(); });
    mkAct("nav.quickOpen", "Hızlı Aç", [this]() { showQuickOpen(); });
    mkAct("nav.palette", "Komut Paleti", [this]() { showPalette(); });
    mkAct("nav.search", "Projede Ara", [this]() { runCommand("nav.search.focus"); });
    mkAct("nav.gotoLine", "Satıra Git", [this]() { gotoLineDialog(); });
    mkAct("nav.revealInExplorer", "Gezginde Göster", [this]() { runCommand("nav.revealInExplorer"); });
    mkAct("view.minimap", "Minimap Aç/Kapa", [this]() { m_actMinimap->toggle(); });
    mkAct("view.terminal", "Terminal Aç/Kapa", [this]() { m_termDock->setVisible(!m_termDock->isVisible()); });
    mkAct("run.build", "Derle & Çalıştır", [this]() { runBuildForCurrent(); });
    mkAct("lsp.definition", "Tanıma Git", [this]() { lspDefinition(); });
    mkAct("lsp.hover", "Sembol Bilgisi", [this]() { lspHover(); });
    mkAct("nav.splitRight", "Editörü Böl", [this]() { splitActiveToOther(); });
    mkAct("nav.moveTab", "Sekmeyi Diğer Gruba Taşı", [this]() { moveActiveTab(); });
    mkAct("edit.moveUp", "Satırı Yukarı Taşı", [this]() {
        if (auto* e = currentEditor()) e->moveLineOrSelection(-1); });
    mkAct("edit.moveDown", "Satırı Aşağı Taşı", [this]() {
        if (auto* e = currentEditor()) e->moveLineOrSelection(1); });
    mkAct("edit.duplicate", "Satırı Çoğalt", [this]() {
        if (auto* e = currentEditor()) e->duplicateLineOrSelection(); });
    mkAct("edit.sort", "Satırları Sırala", [this]() {
        if (auto* e = currentEditor()) e->sortSelectedLines(); });
    mkAct("edit.trim", "Sondaki Boşlukları Temizle", [this]() {
        if (auto* e = currentEditor()) e->trimTrailingWhitespace(); });
    mkAct("edit.fold", "Katla", [this]() {
        if (auto* e = currentEditor()) e->foldAtCursor(); });
    mkAct("edit.unfold", "Aç", [this]() {
        if (auto* e = currentEditor()) e->unfoldAtCursor(); });
    mkAct("edit.foldAll", "Tümünü Katla", [this]() {
        if (auto* e = currentEditor()) e->foldAll(); });
    mkAct("edit.unfoldAll", "Tümünü Aç", [this]() {
        if (auto* e = currentEditor()) e->unfoldAll(); });
    mkAct("edit.addNext", "Sonraki Eşleşmeyi Seç", [this]() {
        if (auto* e = currentEditor()) e->selectNextOccurrence(); });
    mkAct("edit.spell", "Yazımı Denetle", [this]() { checkSpelling(); });
    mkAct("large.loadFull", "Tamamını Yükle", [this]() { loadFullCurrent(); });
    // Stage 11: editör-içi bulma + akıllı seçim
    mkAct("edit.find", "Bul (editör içi)", [this]() { showFindBar(); });
    mkAct("edit.findNext", "Sonraki Eşleşme", [this]() { findNavigate(+1); });
    mkAct("edit.findPrev", "Önceki Eşleşme", [this]() { findNavigate(-1); });
    mkAct("edit.expandSel", "Akıllı Seçimi Genişlet", [this]() { expandSelectionSmart(); });
    // Stage 12: uyarlanabilir arayüz
    mkAct("view.themeEditor", "Tema Düzenleyici...", [this]() { openThemeEditor(); });
    mkAct("view.cycleDensity", "Yoğunluk Değiştir", [this]() { cycleDensity(); });
    mkAct("view.focusMode", "Odak Modu (geçiş)", [this]() { toggleFocusMode(); });
    mkAct("view.titleBar", "Özel Başlık Çubuğu (geçiş)", [this]() { toggleTitleBar(); });
    mkAct("view.highContrast", "Yüksek Kontrast Teması", [this]() {
        AppSettings s = SettingsManager::instance().load();
        s.theme = "high-contrast";
        SettingsManager::instance().save(s);
        ThemeManager::instance().apply("high-contrast");
        toast(1, "Yüksek kontrast teması uygulandı");
    });
    mkAct("ui.exportPng", "Pencereyi PNG Olarak Kaydet...", [this]() { exportPng(); });
    mkAct("ui.profiles", "Görünüm Profilleri", [this]() { showProfileMenu(); });
    mkAct("ui.saveProfile", "Geçerli Görünümü Profil Olarak Kaydet...", [this]() { saveProfileAs(); });
    // Palet-komutları: QAction da alır (kısayol atanabilir + menüde görünür)
    mkAct("proj.compare", "Klasör Karşılaştır...", [this]() { runCommand("proj.compare"); });
    mkAct("session.saveSnapshot", "Anlık Görüntü Kaydet", [this]() { runCommand("session.saveSnapshot"); });
    mkAct("session.loadSnapshot", "Anlık Görüntü Yükle", [this]() { runCommand("session.loadSnapshot"); });
    mkAct("view.tasks", "Görevler (TODO) Paneli", [this]() { runCommand("view.tasks"); });
    mkAct("ai.agent", "AI Ajan Modu Aç/Kapa", [this]() { runCommand("ai.agent"); });
    mkAct("help.about", "Sistem Teşhisi / Hakkında", [this]() { runCommand("help.about"); });
    mkAct("help.shortcuts", "Klavye Kısayolları", [this]() { showShortcutDialog(); });
    mkAct("file.pluginsDir", "Eklentiler Klasörünü Aç", [this]() { openPluginsDir(); });
    mkAct("view.plugins", "Eklenti Paneli", [this]() { runCommand("view.plugins"); });
    mkAct("view.perfReport", "Performans Raporu", [this]() { runCommand("view.perfReport"); });
    mkAct("file.factoryReset", "Fabrika Ayarlarına Dön...", [this]() { factoryReset(); });
    mkAct("task.run", "Görevi Çalıştır (tasks.json)", [this]() { runCommand("task.run"); });
    mkAct("task.panel", "Görev Panelini Aç", [this]() { runCommand("task.panel"); });
    mkAct("view.theme", "Tema Galerisi", [this]() { runCommand("view.theme"); });
    mkAct("view.git", "Git Panelini Aç", [this]() { runCommand("view.git"); });
    mkAct("view.problems", "Sorunlar Panelini Aç", [this]() { runCommand("view.problems"); });
    mkAct("file.settings", "Ayarlar", [this]() { runCommand("file.settings"); });
    mkAct("view.zen", "Zen Modu (geçiş)", [this]() { runCommand("view.zen"); });
    mkAct("view.compactStatus", "Sade Durum Çubuğu (geçiş)",
          [this]() { runCommand("view.compactStatus"); });
    mkAct("view.zoomIn", "Yakınlaştır", [this]() { runCommand("view.zoomIn"); });
    mkAct("view.zoomOut", "Uzaklaştır", [this]() { runCommand("view.zoomOut"); });
    mkAct("view.zoomReset", "Yakınlaştırmayı Sıfırla", [this]() { runCommand("view.zoomReset"); });
    mkAct("ui.exportProfile", "Görünüm Profilini Dışa Aktar...", [this]() { runCommand("ui.exportProfile"); });
    mkAct("ui.importProfile", "Görünüm Profili İçe Aktar...", [this]() { runCommand("ui.importProfile"); });
    // Stage 13: dil zekâsı
    mkAct("edit.complete", "Tamamlamayı Öner", [this]() { requestCompletion(false); });
    mkAct("lsp.references", "Tüm Referanslar", [this]() { showReferences(); });
    mkAct("lsp.rename", "Sembolü Yeniden Adlandır", [this]() { renameSymbol(); });
    mkAct("lsp.codeAction", "Hızlı Düzeltme...", [this]() { showCodeActions(); });
    mkAct("lsp.signature", "İmza Yardımı", [this]() { showSignatureHelp(false); });
    mkAct("lsp.sigNext", "Sonraki İmza", [this]() { runCommand("lsp.sigNext"); });
    mkAct("lsp.sigPrev", "Önceki İmza", [this]() { runCommand("lsp.sigPrev"); });
    mkAct("lsp.docSymbols", "Belge Simgeleri", [this]() { showDocSymbols(); });
    mkAct("lsp.wsSymbols", "Çalışma Alanı Simgesi", [this]() { showWorkspaceSymbols(); });
    mkAct("format.document", "Belgeyi Biçimlendir", [this]() { formatDocument(); });
    mkAct("lsp.calls", "Çağrı Hiyerarşisi", [this]() { showCallHierarchy(); });
    // Stage 27
    mkAct("lsp.openLink", "Bağlantıyı Aç (include/import)", [this]() { runCommand("lsp.openLink"); });
    mkAct("lsp.typeHierarchy", "Tip Hiyerarşisi", [this]() { runCommand("lsp.typeHierarchy"); });
    mkAct("lsp.pullDiagnostics", "Tanıları Yenile (çek)", [this]() { runCommand("lsp.pullDiagnostics"); });
    mkAct("format.selection", "Seçimi Biçimlendir", [this]() { runCommand("format.selection"); });
    mkAct("lsp.log", "LSP Trafiğini Göster", [this]() { runCommand("lsp.log"); });
    mkAct("lsp.servers", "Dil Sunucuları...", [this]() { runCommand("lsp.servers"); });
    mkAct("view.inlayHints", "Satır İçi İpuçları (aç/kapa)", [this]() { toggleInlayHints(); });
    mkAct("view.semantic", "Semantik Renklendirme (aç/kapa)", [this]() { toggleSemantic(); });
    // Stage 14: hata ayıklama & test
    mkAct("debug.start", "Hata Ayıklamayı Başlat", [this]() { debugStart(); });
    mkAct("debug.stop", "Hata Ayıklamayı Durdur", [this]() { debugStop(); });
    mkAct("debug.continue", "Devam Et", [this]() { debugContinue(); });
    mkAct("debug.stepOver", "Adım Üstü", [this]() { debugNext(); });
    mkAct("debug.stepInto", "Adım İçi", [this]() { debugStep(); });
    mkAct("debug.stepOut", "Bitir", [this]() { debugFinish(); });
    mkAct("debug.toggleBp", "Kesme Noktası Aç/Kapa", [this]() { toggleBreakpointAtCursor(); });
    mkAct("debug.runToCursor", "İmlece Kadar Çalıştır", [this]() { runCommand("debug.runToCursor"); });
    // Stage 26
    mkAct("debug.smartStep", "Akıllı Adım", [this]() { runCommand("debug.smartStep"); });
    mkAct("debug.functionBp", "Fonksiyon Kesmesi", [this]() { runCommand("debug.functionBp"); });
    mkAct("debug.watchpoint", "İzleme Noktası", [this]() { runCommand("debug.watchpoint"); });
    mkAct("debug.attach", "Sürece Bağlan", [this]() { runCommand("debug.attach"); });
    mkAct("debug.core", "Core ile Aç", [this]() { runCommand("debug.core"); });
    mkAct("debug.substitutePath", "Kaynak Yolu Eşle", [this]() { runCommand("debug.substitutePath"); });
    mkAct("debug.editBp", "Kesme Düzenle", [this]() { runCommand("debug.editBp"); });
    mkAct("debug.toggleSkipped", "Lib Frame Gizle/Göster", [this]() { runCommand("debug.toggleSkipped"); });
    mkAct("debug.setVariable", "Değeri Değiştir", [this]() { runCommand("debug.setVariable"); });
    mkAct("test.discover", "Testleri Keşfet", [this]() { discoverTests(); });
    mkAct("test.runAll", "Tüm Testleri Çalıştır", [this]() { runAllTests(); });
    mkAct("test.coverage", "Kapsama Çalıştır", [this]() { runCoverage(); });
    mkAct("debug.launch", "launch.json Düzenle", [this]() { editLaunchConfig(); });
    // Stage 15: AI hattı
    mkAct("ai.ghost", "Hayalet Tamamlama (aç/kapa)", [this]() { toggleGhost(); });
    mkAct("ai.inlineEdit", "AI ile Yeniden Yaz", [this]() { inlineEditSelection(); });
    mkAct("ai.fixSel", "AI ile Düzelt", [this]() { fixSelectionAi(); });
    mkAct("ai.document", "Fonksiyona Belge Yorumu", [this]() { documentFunction(); });
    mkAct("ai.genTest", "Test Üret", [this]() { genTestForCurrent(); });
    mkAct("ai.commit", "AI Commit Mesajı", [this]() { commitMessageAi(); });
    mkAct("ai.explain", "Sembolü Açıkla", [this]() { explainSymbol(); });
    mkAct("ai.prompts", "İstem Kitaplığı", [this]() { promptLibrary(); });
    // Stage 34: ajan paneli + otonom denetim
    mkAct("ai.agentPanel", "Ajan Paneli", [this]() { runCommand("ai.agentPanel"); });
    mkAct("ai.autonomousAudit", "Projeyi Otonom Denetle", [this]() { runCommand("ai.autonomousAudit"); });
    mkAct("ai.applyLast", "Son AI Kodunu Uygula", [this]() { applyLastAi(); });
    mkAct("ai.pullModel", "Ollama Modeli İndir", [this]() { pullModel(); });
    mkAct("ai.startServer", "Ollama Sunucusunu Başlat", [this]() { runCommand("ai.startServer"); });
    // Stage 16: uzaktan geliştirme
    mkAct("remote.connect", "Uzağa Bağlan", [this]() { remoteConnectDialog(); });
    mkAct("remote.disconnect", "Uzak Bağlantıyı Kes", [this]() { remoteDisconnect(); });
    mkAct("remote.explorer", "Uzak Gezgin", [this]() { showSidePanel(5); });
    mkAct("remote.open", "Uzak Dosya Aç", [this]() { remoteOpenDialog(); });
    mkAct("remote.terminal", "Uzak Terminal", [this]() { remoteTerminalShow(); });
    mkAct("remote.lsp", "Uzak LSP Başlat", [this]() { remoteLspStart(); });
    mkAct("remote.build", "Uzakta Derle", [this]() { remoteBuild(); });
    mkAct("remote.git", "Uzak Git Durumu", [this]() { remoteGitStatus(); });
    mkAct("remote.debug", "Uzak Hedefte Hata Ayıkla", [this]() { remoteDebugStart(); });
    mkAct("remote.forward", "Port Yönlendirme", [this]() { remoteForwardShow(); });
    // Stage 17: editör deneyimi
    mkAct("snippet.insert", "Snippet Ekle", [this]() { snippetPalette(false); });
    mkAct("snippet.new", "Yeni Snippet", [this]() { snippetPalette(true); });
    mkAct("edit.pasteAs", "Özel Yapıştır", [this]() { pasteAs(); });
    mkAct("edit.wordComplete", "Kelime Tamamla", [this]() { wordComplete(); });
    mkAct("outline.show", "Outline Paneli", [this]() { outlineShow(); });
    mkAct("fold.refreshLsp", "Katlamayı Tazele (LSP)", [this]() { foldingRefreshLsp(); });
    mkAct("history.timeline", "Zaman Çizelgesi", [this]() { timelineShow(); });
    mkAct("history.restorePrev", "Önceki Sürüme Dön", [this]() { timelineRestorePrev(); });
    mkAct("search.exclude", "Hariç Tut", [this]() { searchExcludeFocus(); });
    mkAct("git.hunk", "Hunk Menüsü", [this]() { hunkMenuAtCursor(); });

    // --- Menü ---
    auto* fileMenu = menuBar()->addMenu("Dosya");
    // Stage 37: AI isteğini iptal
    {
        QAction* a = new QAction("AI İsteğini İptal Et", this);
        a->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_Period));
        connect(a, &QAction::triggered, this, &MainWindow::cancelAi);
        addAction(a);
        fileMenu->addSeparator();
        fileMenu->addAction(a);
    }
    fileMenu->addAction(m_actions["file.new"]);
    fileMenu->addAction(m_actions["file.openFolder"]);
    fileMenu->addAction(m_actions["file.save"]);
    fileMenu->addAction(m_actions["file.saveAll"]);
    fileMenu->addAction(m_actions["nav.quickOpen"]);
    fileMenu->addSeparator();
    fileMenu->addAction(m_actions["file.pluginsDir"]);
    fileMenu->addAction(m_actions["file.factoryReset"]);

    auto* helpMenu = menuBar()->addMenu("Yardım");
    helpMenu->addAction(m_actions["help.shortcuts"]);
    helpMenu->addAction(m_actions["help.about"]);

    auto* viewMenu = menuBar()->addMenu("Görünüm");
    m_actMinimap = viewMenu->addAction("Minimap");
    m_actMinimap->setCheckable(true);
    m_actMinimap->setChecked(true);
    auto* actCrumb = viewMenu->addAction("Breadcrumb");
    m_actCrumb = actCrumb;
    actCrumb->setCheckable(true);
    actCrumb->setChecked(true);
    m_actTerminal = viewMenu->addAction("Terminal");
    m_actTerminal->setCheckable(true);
    m_actTerminal->setChecked(true);
    viewMenu->addAction(m_actions["nav.palette"]);

    auto* goMenu = menuBar()->addMenu("Kod");
    goMenu->addAction(m_actions["lsp.definition"]);
    goMenu->addAction(m_actions["lsp.hover"]);
    goMenu->addAction(m_actions["run.build"]);
    // Stage 13: dil zekâsı menüsü
    auto* codeMenu = menuBar()->addMenu("Dil");
    codeMenu->addAction(m_actions["edit.complete"]);
    codeMenu->addAction(m_actions["lsp.references"]);
    codeMenu->addAction(m_actions["lsp.rename"]);
    codeMenu->addAction(m_actions["lsp.codeAction"]);
    codeMenu->addAction(m_actions["lsp.signature"]);
    codeMenu->addAction(m_actions["lsp.docSymbols"]);
    codeMenu->addAction(m_actions["lsp.wsSymbols"]);
    codeMenu->addAction(m_actions["format.document"]);
    codeMenu->addAction(m_actions["lsp.calls"]);
    // Stage 17: snippet + outline menüsü
    auto* snipMenu = menuBar()->addMenu("Parça");
    snipMenu->addAction(m_actions["snippet.insert"]);
    snipMenu->addAction(m_actions["snippet.new"]);
    snipMenu->addSeparator();
    snipMenu->addAction(m_actions["edit.pasteAs"]);
    snipMenu->addAction(m_actions["edit.wordComplete"]);
    snipMenu->addSeparator();
    snipMenu->addAction(m_actions["outline.show"]);
    snipMenu->addAction(m_actions["fold.refreshLsp"]);
    snipMenu->addSeparator();
    snipMenu->addAction(m_actions["history.timeline"]);
    snipMenu->addAction(m_actions["history.restorePrev"]);
    snipMenu->addSeparator();
    snipMenu->addAction(m_actions["search.exclude"]);
    snipMenu->addAction(m_actions["git.hunk"]);
    // Stage 14: hata ayıklama & test menüsü
    auto* dbgMenu = menuBar()->addMenu("Hata Ayıkla");
    dbgMenu->addAction(m_actions["debug.start"]);
    dbgMenu->addAction(m_actions["debug.stop"]);
    dbgMenu->addAction(m_actions["debug.continue"]);
    dbgMenu->addAction(m_actions["debug.stepOver"]);
    dbgMenu->addAction(m_actions["debug.stepInto"]);
    dbgMenu->addAction(m_actions["debug.stepOut"]);
    dbgMenu->addAction(m_actions["debug.toggleBp"]);
    dbgMenu->addAction(m_actions["debug.runToCursor"]);
    dbgMenu->addSeparator();
    dbgMenu->addAction(m_actions["test.discover"]);
    dbgMenu->addAction(m_actions["test.runAll"]);
    dbgMenu->addAction(m_actions["test.coverage"]);
    dbgMenu->addAction(m_actions["debug.launch"]);
    // Stage 15: AI menüsü
    auto* aiMenu = menuBar()->addMenu("YZ");
    aiMenu->addAction(m_actions["ai.ghost"]);
    aiMenu->addAction(m_actions["ai.inlineEdit"]);
    aiMenu->addAction(m_actions["ai.fixSel"]);
    aiMenu->addAction(m_actions["ai.document"]);
    aiMenu->addAction(m_actions["ai.genTest"]);
    aiMenu->addAction(m_actions["ai.commit"]);
    aiMenu->addAction(m_actions["ai.explain"]);
    aiMenu->addAction(m_actions["ai.prompts"]);
    aiMenu->addAction(m_actions["ai.agentPanel"]);
    aiMenu->addAction(m_actions["ai.autonomousAudit"]);
    aiMenu->addAction(m_actions["ai.applyLast"]);
    aiMenu->addAction(m_actions["ai.pullModel"]);
    // Stage 16: uzak menüsü
    auto* remoteMenu = menuBar()->addMenu("Uzak");
    remoteMenu->addAction(m_actions["remote.connect"]);
    remoteMenu->addAction(m_actions["remote.disconnect"]);
    remoteMenu->addSeparator();
    remoteMenu->addAction(m_actions["remote.explorer"]);
    remoteMenu->addAction(m_actions["remote.open"]);
    remoteMenu->addAction(m_actions["remote.terminal"]);
    remoteMenu->addSeparator();
    remoteMenu->addAction(m_actions["remote.lsp"]);
    remoteMenu->addAction(m_actions["remote.build"]);
    remoteMenu->addAction(m_actions["remote.git"]);
    remoteMenu->addAction(m_actions["remote.debug"]);
    remoteMenu->addAction(m_actions["remote.forward"]);

    // --- ActivityBar: Gezgin / Ara / Git / AI / Sorunlar + bağımsız ⚙ ---
    m_activity = new QWidget(this);
    auto* actLay = new QVBoxLayout(m_activity);
    actLay->setContentsMargins(4, 4, 4, 4);
    actLay->setSpacing(4);
    // Stage 9: SVG ikonlu aktivite çubuğu (renkler temadan)
    const ThemeTokens tk0 = ThemeManager::instance().tokens();
    auto mkSideBtn = [this, &tk0](const QString& iconName) {
        auto* b = new QPushButton(m_activity);
        b->setFixedSize(40, 40);
        b->setCheckable(true);
        b->setIconSize(QSize(20, 20));
        b->setIcon(IconTheme::icon(iconName, tk0.textDim, 20));
        return b;
    };
    m_btnExplorer = mkSideBtn("explorer");
    m_btnSearch = mkSideBtn("search");
    m_btnGit = mkSideBtn("git");
    m_btnAi = mkSideBtn("ai");
    m_btnProblems = mkSideBtn("problems");
    m_btnExplorer->setToolTip("Dosya Gezgini");
    m_btnSearch->setToolTip("Projede Ara");
    m_btnGit->setToolTip("Git");
    m_btnAi->setToolTip("AI");
    m_btnProblems->setToolTip("Sorunlar (LSP)");
    // Stage 16: uzak gezgin düğmesi (tema ikonu yoksa metin yedeği)
    m_btnRemote = mkSideBtn("remote");
    m_btnRemote->setToolTip("Uzak Gezgin (SSH)");
    if (m_btnRemote->icon().isNull()) {
        m_btnRemote->setText("⇄");
        m_btnRemote->setIcon(QIcon());
    }
    m_btnExplorer->setChecked(true);
    m_btnSettings = mkSideBtn("settings");
    m_btnSettings->setCheckable(false);
    m_btnSettings->setToolTip("Ayarlar");
    actLay->addWidget(m_btnExplorer);
    actLay->addWidget(m_btnSearch);
    actLay->addWidget(m_btnGit);
    actLay->addWidget(m_btnAi);
    actLay->addWidget(m_btnProblems);
    actLay->addWidget(m_btnRemote);
    // Stage 17: outline düğmesi
    m_btnOutline = mkSideBtn("outline");
    m_btnOutline->setToolTip("Outline (semboller)");
    if (m_btnOutline->icon().isNull()) {
        m_btnOutline->setText("Ω");
        m_btnOutline->setIcon(QIcon());
    }
    actLay->addWidget(m_btnOutline);
    // Eklenti yan sayfası (VS Code uzantılar görünümü)
    m_btnPlugins = mkSideBtn("plugins");
    m_btnPlugins->setToolTip("Eklentiler");
    if (m_btnPlugins->icon().isNull()) {
        m_btnPlugins->setText("🧩");
        m_btnPlugins->setIcon(QIcon());
    }
    actLay->addWidget(m_btnPlugins);
    actLay->addStretch(1);
    actLay->addWidget(m_btnSettings);

    // --- Yan panel: 0=Gezgin 1=Ara 2=Git 3=AI 4=Sorunlar 5=Uzak ---
    m_sideWrap = new QWidget(this);
    auto* sideLay = new QVBoxLayout(m_sideWrap);
    sideLay->setContentsMargins(0, 0, 0, 0);
    m_sideTitle = new QLabel("GEZGİN", m_sideWrap);
    m_sideTitle->setStyleSheet("font-weight:bold;padding:8px;font-size:11px;");
    m_side = new QStackedWidget(m_sideWrap);
    m_explorer = new ExplorerPanel(m_side);
    m_search = new SearchPanel(m_side);
    m_git = new GitPanel(m_side);
    m_ai = new AiPanel(m_side);
    // Stage 25: AI çevrimdışı rozeti
    connect(m_ai, &AiPanel::aiModelsChanged, this, [this](bool on) {
        if (m_chipAi) m_chipAi->setText(on ? "AI ✓" : "AI ✗");
    });
    m_problems = new ProblemsPanel(m_side);
    // Stage 16: uzak gezgin (SSH)
    m_ssh = new SshSession(this);
    m_fwd = new PortForwarder(this);
    m_remoteExplorer = new RemoteExplorer(m_side);
    // Alt panel bileşenleri (dock sekmesi oluşturulmadan önce: bağlantılar için)
    m_todo = new TodoPanel(this);
    m_history = new HistoryTab(this);
    m_stashTab = new StashTab(this);
    m_remoteTab = new RemoteTab(this);
    m_side->addWidget(m_explorer);
    m_side->addWidget(m_search);
    m_side->addWidget(m_git);
    m_side->addWidget(m_ai);
    m_side->addWidget(m_problems);
    m_side->addWidget(m_remoteExplorer); // Stage 16: dizin 5 = Uzak
    m_outline = new OutlinePanel(m_side); // Stage 17: dizin 6 = Outline
    m_side->addWidget(m_outline);
    m_pluginPanel = new PluginSidePanel(m_side); // dizin 7 = Eklentiler
    m_side->addWidget(m_pluginPanel);
    connect(m_outline, &OutlinePanel::symbolClicked, this, [this](int line0) {
        if (auto* ce = currentEditor()) {
            ce->gotoLine(line0 + 1);
            ce->flashLine(line0);
            ce->setFocus();
        }
    });
    connect(m_outline, &OutlinePanel::refreshRequested, this,
            &MainWindow::refreshOutline);
    sideLay->addWidget(m_sideTitle);
    sideLay->addWidget(m_side, 1);
    m_sideWrap->setMinimumWidth(280);
    m_sideWrap->setMaximumWidth(340);

    auto switchTo = [this](int i) { showSidePanel(i); };
    connect(m_btnExplorer, &QPushButton::clicked, this, [switchTo]() { switchTo(0); });
    connect(m_btnSearch, &QPushButton::clicked, this, [switchTo]() { switchTo(1); });
    connect(m_btnGit, &QPushButton::clicked, this, [switchTo]() { switchTo(2); });
    connect(m_btnAi, &QPushButton::clicked, this, [switchTo]() { switchTo(3); });
    connect(m_btnProblems, &QPushButton::clicked, this, [switchTo]() { switchTo(4); });
    connect(m_btnRemote, &QPushButton::clicked, this, [switchTo]() { switchTo(5); });
    connect(m_btnOutline, &QPushButton::clicked, this,
            [switchTo]() { switchTo(6); }); // Stage 17
    connect(m_btnPlugins, &QPushButton::clicked, this, [this, switchTo]() {
        switchTo(7);
        if (m_pluginPanel) m_pluginPanel->refresh();
    });
    connect(m_btnSettings, &QPushButton::clicked, this, &MainWindow::openSettings);
    // --- Editör alanı: breadcrumb + (grup1 + grup2 + minimap) ---
    m_crumb = new BreadcrumbBar(this);
    m_tabs = makeTabWidget(0);
    m_tabs2 = makeTabWidget(1);
    m_tabs2->setVisible(false);
    m_minimap = new Minimap(this);
    m_minimap->hide(); // ilk editör açılınca viewport üstüne yerleşir
    connect(m_actMinimap, &QAction::toggled, m_minimap, &Minimap::setUserVisible);
    connect(actCrumb, &QAction::toggled, m_crumb, &QWidget::setVisible);
    connect(m_crumb, &BreadcrumbBar::crumbClicked, this, [this](const QString& path) {
        if (QFileInfo(path).isFile()) openFile(path);
    });
    connect(m_crumb, &BreadcrumbBar::symbolActivated, this, [this](int line) {
        if (auto* e = currentEditor()) e->gotoLine(line);
    });

    connect(m_tabs, &QTabWidget::tabCloseRequested, this, [this](int i) {
        closeTabIn(m_tabs, i);
    });
    connect(m_tabs2, &QTabWidget::tabCloseRequested, this, [this](int i) {
        closeTabIn(m_tabs2, i);
    });
    connect(m_tabs, &QTabWidget::currentChanged, this, [this]() { onGroupCurrentChanged(0); });
    connect(m_tabs2, &QTabWidget::currentChanged, this, [this]() { onGroupCurrentChanged(1); });

    connect(m_explorer, &ExplorerPanel::fileOpened, this, &MainWindow::openFile);
    connect(m_explorer, &ExplorerPanel::filePreviewRequested, this,
            &MainWindow::openPreview); // Stage 24
    connect(m_explorer, &ExplorerPanel::compareRequested, this, &MainWindow::diffPath);
    connect(m_explorer, &ExplorerPanel::pathRenamed, this, &MainWindow::onPathRenamed);
    connect(m_search, &SearchPanel::fileOpened, this, &MainWindow::openFileAt);
    connect(m_git, &GitPanel::fileOpenRequested, this, &MainWindow::openFile);
    connect(m_problems, &ProblemsPanel::fileOpened, this, &MainWindow::openFileAt);
    connect(m_todo, &TodoPanel::fileOpened, this, &MainWindow::openFileAt);
    connect(m_history, &HistoryTab::fileOpenRequested, this, &MainWindow::openFile);
    connect(m_ai, &AiPanel::currentFileRequested, this, [this](QString& path, QString& content) {
        if (auto* e = currentEditor()) { path = e->filePath(); content = e->toPlainText(); }
    });
    connect(m_ai, &AiPanel::selectionRequested, this, [this](QString& sel, int& st, int& ln) {
        if (auto* e = currentEditor()) {
            QTextCursor c = e->textCursor();
            st = c.selectionStart();
            ln = c.selectionEnd() - st;
            sel = c.selectedText().replace(QChar(0x2029), "\n");
        }
    });
    connect(m_ai, &AiPanel::projectRootRequested, this, [this](QString& root) { root = m_root; });
    connect(m_ai, &AiPanel::stagedDiffRequested, this, [this](QString& diff) {
        QProcess p(this);
        p.setWorkingDirectory(m_root);
        p.start("git", {"diff", "--cached", "--no-color"});
        p.waitForFinished(8000);
        diff = QString::fromUtf8(p.readAllStandardOutput()).left(8000);
    });
    connect(m_ai, &AiPanel::applyToEditorRequested, this,
            [this](const QString& t, bool whole, int st, int ln) { applyAiEdit(t, whole, st, ln); });
    connect(m_ai, &AiPanel::problemsTextRequested, this, [this](QString& text) {
        QStringList out;
        auto add = [&](const QMap<QString, QList<LspDiag>>& m, const QString& tag) {
            for (auto it = m.begin(); it != m.end(); ++it)
                for (const auto& d : it.value())
                    out << QString("%1:%2:%3 [%4] %5").arg(it.key()).arg(d.line + 1)
                               .arg(d.col + 1).arg(tag).arg(d.message);
        };
        add(m_diags, "LSP");
        add(m_spellDiags, "yazım");
        text = out.join('\n').left(6000);
    });
    connect(m_ai, &AiPanel::applyFileContentRequested, this,
            [this](const QString& path, const QString& content) {
        QFile f(path); // Stage 28: önce eskiyi yedekle (geri alma)
        QString old;
        if (f.open(QIODevice::ReadOnly | QIODevice::Text)) {
            old = QString::fromUtf8(f.readAll());
            f.close();
        }
        pushAiUndo(path, old, nullptr);
        if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
            m_status->setText("Ajan yazımı başarısız: " + path);
            return;
        }
        f.write(content.toUtf8());
        f.close();
        for (CodeEditor* e : allEditors())
            if (QFileInfo(e->filePath()) == QFileInfo(path)) {
                QSignalBlocker b(e);
                e->setPlainText(content);
                e->document()->setModified(false);
            }
        m_status->setText("Ajan düzenlemesi yazıldı: " + QFileInfo(path).fileName());
    });
    connect(m_problems, &ProblemsPanel::fixWithAiRequested, this,
            [this](const QString& path, int line, const QString& message) {
        QString code;
        QFile f(path);
        if (f.open(QIODevice::ReadOnly | QIODevice::Text)) {
            const QStringList lines = QString::fromUtf8(f.readAll()).split('\n');
            const int a = qMax(0, line - 4);
            const int b = qMin(lines.size(), line + 6);
            for (int i = a; i < b; ++i) code += QString("%1: %2\n").arg(i + 1).arg(lines[i]);
        }
        m_side->setCurrentIndex(3);
        m_btnAi->setChecked(true);
        m_sideTitle->setText(sideTitleFor(3));
        m_ai->fixProblem(path, line, message, code);
    });

    auto* left = new QWidget(this);
    auto* leftLay = new QHBoxLayout(left);
    leftLay->setContentsMargins(0, 0, 0, 0);
    leftLay->addWidget(m_activity);
    leftLay->addWidget(m_sideWrap, 1);

    auto* editorRow = new QWidget(this);
    m_minimap->setHost(editorRow); // yüzen minimap bu alanin ustunde kalir
    auto* editorRowLay = new QHBoxLayout(editorRow);
    editorRowLay->setContentsMargins(0, 0, 0, 0);
    editorRowLay->addWidget(m_tabs, 1);
    editorRowLay->addWidget(m_tabs2, 1);

    auto* editorCol = new QWidget(this);
    auto* editorColLay = new QVBoxLayout(editorCol);
    editorColLay->setContentsMargins(0, 0, 0, 0);
    editorColLay->addWidget(m_crumb);
    // Stage 11: editör-içi bulma çubuğu (varsayılan gizli)
    m_findBar = new EditorFindBar(this);
    m_findBar->hide();
    editorColLay->addWidget(m_findBar);
    editorColLay->addWidget(editorRow, 1);
    connect(m_findBar, &EditorFindBar::queryChanged, this, &MainWindow::applyFindToEditor);
    connect(m_findBar, &EditorFindBar::navigate, this, &MainWindow::findNavigate);
    connect(m_findBar, &EditorFindBar::closed, this, [this]() {
        m_findBar->hide();
        if (auto* e = currentEditor()) {
            e->clearFindHits();
            e->setFocus();
        }
        m_minimap->setSearchMarks({}, -1);
    });

    auto* split = new QSplitter(Qt::Horizontal, this);
    split->addWidget(left);
    split->addWidget(editorCol);
    split->setStretchFactor(1, 1);
    split->setSizes({320, 960});
    // Stage 12: özel başlık çubuğu en üstte (varsayılan gizli)
    auto* central = new QWidget(this);
    auto* centralLay = new QVBoxLayout(central);
    centralLay->setContentsMargins(0, 0, 0, 0);
    centralLay->setSpacing(0);
    m_titleBar = new TitleBar(this, central);
    m_titleBar->hide();
    centralLay->addWidget(m_titleBar);
    centralLay->addWidget(split, 1);
    setCentralWidget(central);
    connect(m_titleBar, &TitleBar::minimizeRequested, this, &QWidget::showMinimized);
    connect(m_titleBar, &TitleBar::maximizeRequested, this, [this]() {
        isMaximized() ? showNormal() : showMaximized();
    });
    connect(m_titleBar, &TitleBar::closeRequested, this, &QWidget::close);

    // --- Alt dock: Terminal / Görevler / Geçmiş / Stash / Uzak ---
    m_terminal = new TerminalPanel(this);
    m_terminal->setWorkdir(m_root);
    m_terminal->setShell(s.terminalShell);
    if (m_minimap) m_minimap->setFixedWidth(qBound(40, s.minimapWidth, 220)); // Stage 23
    // Stage 24: sekme grubu renkleri — 2. grup yeşilimsi seçili çizgisi
    if (m_tabs2)
        m_tabs2->tabBar()->setStyleSheet(
            "QTabBar::tab:selected { border-bottom: 2px solid #4ec9b0; }");
    connect(m_terminal, &TerminalPanel::buildRequested, this, [this]() { runCommand("run.build"); });
    m_bottomTabs = new QTabWidget(this);
    m_bottomTabs->setDocumentMode(true);
    m_taskPanel = new TaskPanel(this);
    m_bottomTabs->addTab(m_terminal, tr("Terminal"));
    m_bottomTabs->addTab(m_taskPanel, tr("Tasks"));
    m_bottomTabs->addTab(m_todo, tr("Görevler"));
    m_bottomTabs->addTab(m_history, tr("Geçmiş"));
    m_bottomTabs->addTab(m_stashTab, tr("Stash"));
    m_bottomTabs->addTab(m_remoteTab, tr("Uzak"));
    m_debug = new DebugPanel(this);
    m_tests = new TestExplorer(this);
    m_bottomTabs->addTab(m_debug, tr("Hata Ayıklama"));
    m_bottomTabs->addTab(m_tests, tr("Testler"));
    // Stage 16: uzak terminal + port yönlendirme
    m_remoteTerm = new RemoteTerminal(this);
    m_fwdPanel = new PortForwardPanel(this);
    m_fwdPanel->setForwarder(m_fwd);
    m_bottomTabs->addTab(m_remoteTerm, tr("Uzak Kabuk"));
    m_bottomTabs->addTab(m_fwdPanel, tr("Tüneller"));
    // Stage 17: zaman çizelgesi sekmesi
    m_timeline = new TimelinePanel(m_backups ? m_backups->dir() : QString(), this);
    m_bottomTabs->addTab(m_timeline, tr("Zaman Çizelgesi"));
    connect(m_timeline, &TimelinePanel::restoreRequested, this,
            [this](const QString& file, const QString& content) {
                if (auto* e = openEditorFor(file)) {
                    const int pos = e->textCursor().position();
                    e->setPlainText(content);
                    QTextCursor c(e->document());
                    c.setPosition(qMin(pos, e->document()->characterCount() - 1));
                    e->setTextCursor(c);
                    e->document()->setModified(true);
                    pushDocToLsp(e);
                    m_status->setText("Sürüm geri yüklendi (kaydetmeyi unutmayın).");
                }
            });
    connect(m_timeline, &TimelinePanel::statusMessage, this,
            [this](const QString& m) { m_status->setText(m); });
    connect(m_remoteExplorer, &RemoteExplorer::fileOpenRequested, this,
            &MainWindow::remoteOpenFile);
    connect(m_remoteExplorer, &RemoteExplorer::statusMessage, this,
            [this](const QString& m) { m_status->setText(m); });
    connect(m_remoteTerm, &RemoteTerminal::statusMessage, this,
            [this](const QString& m) { m_status->setText(m); });
    connect(m_fwdPanel, &PortForwardPanel::statusMessage, this,
            [this](const QString& m) { m_status->setText(m); });
    connect(m_debug, &DebugPanel::startRequested, this, &MainWindow::debugStart);
    connect(m_debug, &DebugPanel::stopRequested, this, &MainWindow::debugStop);
    connect(m_debug, &DebugPanel::continueRequested, this, &MainWindow::debugContinue);
    connect(m_debug, &DebugPanel::nextRequested, this, &MainWindow::debugNext);
    connect(m_debug, &DebugPanel::stepRequested, this, &MainWindow::debugStep);
    connect(m_debug, &DebugPanel::finishRequested, this, &MainWindow::debugFinish);
    connect(m_debug, &DebugPanel::breakpointToggled, this, &MainWindow::toggleBreakpoint);
    connect(m_debug, &DebugPanel::evaluateRequested, this, &MainWindow::debugEvaluate);
    // Stage 26: izleme + bellek + thread + değişken düzenleme
    connect(m_debug, &DebugPanel::watchAddRequested, this, &MainWindow::debugAddWatch);
    connect(m_debug, &DebugPanel::watchRemoveRequested, this, &MainWindow::debugRemoveWatch);
    connect(m_debug, &DebugPanel::memoryReadRequested, this, &MainWindow::debugReadMemory);
    connect(m_debug, &DebugPanel::threadSelected, this, &MainWindow::debugSelectThread);
    connect(m_debug, &DebugPanel::variableEditRequested, this, &MainWindow::debugSetVariable);
    connect(m_debug, &DebugPanel::consoleRequested, this, &MainWindow::debugConsole);
    connect(m_debug, &DebugPanel::frameSelected, this, [this](int f) { refreshDebugVars(f); });
    connect(m_tests, &TestExplorer::discoverRequested, this, &MainWindow::discoverTests);
    connect(m_tests, &TestExplorer::runAllRequested, this, &MainWindow::runAllTests);
    connect(m_tests, &TestExplorer::runOneRequested, this, &MainWindow::runOneTest);
    connect(m_tests, &TestExplorer::runFailedRequested, this,
            &MainWindow::runFailedTests);
    connect(m_tests, &TestExplorer::stopRequested, this, &MainWindow::stopTests);
    // Stage 14: GDB sürücüsü
    m_gdb = new GdbDriver(this);
    connect(m_gdb, &GdbDriver::stopped, this, &MainWindow::onDebugStopped);
    connect(m_gdb, &GdbDriver::exited, this, &MainWindow::onDebugExited);
    connect(m_gdb, &GdbDriver::output, this, [this](const QString& t) {
        m_debug->appendOutput(t);
    });
    connect(m_gdb, &GdbDriver::consoleMsg, this, [this](const QString& t) {
        m_debug->appendOutput(t);
    });
    connect(m_gdb, &GdbDriver::driverError, this, [this](const QString& e) {
        m_status->setText(e);
        m_debug->appendOutput(e + "\n", true);
    });
    m_bottomTabs->setMovable(true); // Stage 12: sürükle-bırak sekme sırası
    connect(m_bottomTabs->tabBar(), &QTabBar::tabMoved, this, &MainWindow::saveBottomOrder);
    m_termDock = new QDockWidget(tr("Alt Panel"), this);
    m_termDock->setWidget(m_bottomTabs);
    addDockWidget(Qt::BottomDockWidgetArea, m_termDock);
    connect(m_termDock, &QDockWidget::visibilityChanged, m_actTerminal, &QAction::setChecked);
    connect(m_actTerminal, &QAction::toggled, m_termDock, &QWidget::setVisible);

    m_status = new QLabel(this);
    // Stage 9: tıklanabilir durum çipleri
    m_chipGit = makeChip("Git dalı — Git panelini açar", "view.git");
    m_chipProblems = makeChip("Sorunlar — paneli açar", "view.problems");
    m_cursorLabel = makeChip("Satır:sütun — satıra git", "nav.gotoLine");
    m_chipLang = makeChip("Dil — değiştirmek için tıkla", "file.language");
    m_chipGrid = makeChip("Izgara: harf hizalaması durumu", QString()); // Stage 23
    m_chipEol = makeChip("Satır sonu — değiştirmek için tıkla", "edit.toggleEol");
    m_chipEnc = makeChip("Kodlama bilgisi — tıklayın", "file.encodingInfo");
    m_chipProfile = makeChip("Görünüm profili — değiştirmek için tıkla", "ui.profiles"); // Stage 12
    m_chipAi = makeChip("AI durumu", QString()); // Stage 25: çevrimdışı rozeti
    m_chipAi->setText("AI ?");
    // Stage 37: etkin sağlayıcı + sağlık noktası (tıklayınca hızlı değiştir)
    m_chipProvider = makeChip("Etkin AI sağlayıcısı (tıklayınca değiştir)", QString());
    m_chipProvider->setText("AI: —");
    m_chipRag = makeChip("RAG indeksleme durumu", QString()); // Stage 40
    m_chipRag->setVisible(false);
    m_chipMore = makeChip("Gizlenen durum öğeleri", QString());
    m_chipMore->setText("⋯");
    m_chipMore->setProperty("cmd", QStringLiteral("view.statusMenu"));
    m_chipMore->setVisible(false);
    m_chipProvider->setProperty("cmd", QStringLiteral("ai.provider"));
    statusBar()->addWidget(m_status, 1);
    statusBar()->addPermanentWidget(m_chipGit);
    statusBar()->addPermanentWidget(m_chipProblems);
    statusBar()->addPermanentWidget(m_cursorLabel);
    statusBar()->addPermanentWidget(m_chipLang);
    statusBar()->addPermanentWidget(m_chipGrid); // Stage 23
    statusBar()->addPermanentWidget(m_chipEol);
    statusBar()->addPermanentWidget(m_chipEnc);
    statusBar()->addPermanentWidget(m_chipProfile);
    statusBar()->addPermanentWidget(m_chipAi); // Stage 25
    statusBar()->addPermanentWidget(m_chipProvider); // Stage 37
    statusBar()->addPermanentWidget(m_chipRag); // Stage 40
    statusBar()->addPermanentWidget(m_chipMore); // Sade mod: gizlenenler
    m_chipEol->setText("LF");
    m_chipEnc->setText("UTF-8");

    m_explorer->setTrash(m_trash);
    refreshProjectViews();

    applyShortcuts();

    // Stage 8: --new ile oturum geri yükleme atlanır
    const QStringList rawArgs = QCoreApplication::arguments();
    const bool newWindow = rawArgs.contains("--new") || rawArgs.contains("-n");
    if (!newWindow) restoreSession();
    // Stage 10: boş grup → yeniden tasarlanmış karşılama ekranı
    if (m_tabs->count() == 0) {
        ensureWelcome(m_tabs);
    }
    if (auto* e = currentEditor()) {
        m_minimap->setEditor(e);
    }

    // Stage 10: animasyon tercihi + kayıtlı yerleşim ön ayarı
    Animator::setReducedMotion(s.reducedMotion);
    if (LayoutPresets::isValid(s.layoutPreset)) applyLayoutPreset(s.layoutPreset);
    ToastManager::instance().attach(this);
    // Stage 21: pano halkası — kopyalanan metinleri biriktir
    connect(QApplication::clipboard(), &QClipboard::dataChanged, this,
            &MainWindow::onClipboardChanged);
    m_macro.load(); // Stage 25: kayıtlı makro
    checkCrashDumps(); // Stage 31: önceki çökme izleri
    // Stage 21: kurtarma yedekleri varsa bildir
    if (m_backups) {
        const int nb = m_backups->list().size();
        if (nb > 0)
            toast(2, QString("%1 kurtarma yedeği bulundu — Zaman Çizelgesi'nden geri yüklenebilir").arg(nb));
    }

    // Stage 12: özel başlık + panel sırası + otomatik tema
    setCustomTitleBar(s.customTitleBar);
    applyBottomOrder();
    applyChips();
    applySidePages();
    m_autoTimer = new QTimer(this);
    connect(m_autoTimer, &QTimer::timeout, this, &MainWindow::evaluateAutoTheme);
    m_autoTimer->start(60000);
#if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
    connect(QGuiApplication::styleHints(), &QStyleHints::colorSchemeChanged,
            this, &MainWindow::evaluateAutoTheme);
#endif
    evaluateAutoTheme();

    m_autosave = new QTimer(this);
    connect(m_autosave, &QTimer::timeout, this, &MainWindow::autoSaveTick);
    m_autosave->start(s.autoSaveIntervalMs);

    // Stage 13: dil zekâsı — tamamlama popup + debounce zamanlayıcıları
    m_completion = new CompletionPopup(this);
    m_completion->hide();
    connect(m_completion, &CompletionPopup::chosen, this, &MainWindow::onCompletionChosen);
    // Stage 27: vurgulanan öğenin dokümantasyonu (completionItem/resolve)
    connect(m_completion, &CompletionPopup::highlighted, this,
            [this](const CompletionItem& item) {
                auto* e = currentEditor();
                if (!e || item.raw.isEmpty()) return;
                QString lang;
                LspClient* c = lspClientFor(QFileInfo(e->filePath()).suffix(), lang);
                if (!c || !c->isReady()) return;
                c->request("completionItem/resolve", item.raw, [this](QJsonObject res) {
                    if (!m_completion->isVisible()) return;
                    QJsonObject r = res.contains("result") ? res["result"].toObject() : res;
                    QString doc = r["documentation"].isObject()
                        ? r["documentation"].toObject()["value"].toString()
                        : r["documentation"].toString();
                    doc = doc.trimmed().left(600);
                    if (doc.isEmpty()) return;
                    const QPoint p = m_completion->mapToGlobal(
                        QPoint(m_completion->width(), 0));
                    QToolTip::showText(p, doc, m_completion);
                });
            });
    m_completeTimer = new QTimer(this);
    m_completeTimer->setSingleShot(true);
    m_completeTimer->setInterval(350);
    connect(m_completeTimer, &QTimer::timeout, this, [this]() { requestCompletion(true); });
    m_sigTimer = new QTimer(this);
    m_sigTimer->setSingleShot(true);
    m_sigTimer->setInterval(400);
    connect(m_sigTimer, &QTimer::timeout, this, [this]() { showSignatureHelp(true); });
    m_inlayTimer = new QTimer(this);
    m_inlayTimer->setSingleShot(true);
    m_inlayTimer->setInterval(800);
    // Stage 27: lens + renk kutuları (yavaş devir, 8 sn)
    m_lensTimer = new QTimer(this);
    connect(m_lensTimer, &QTimer::timeout, this, [this]() {
        if (auto* e = currentEditor()) {
            refreshCodeLens(e);
            refreshDocColors(e);
        }
    });
    m_lensTimer->start(8000);
    connect(m_inlayTimer, &QTimer::timeout, this, [this]() {
        if (auto* e = currentEditor()) {
            refreshInlayHints(e);
            refreshSemantic(e);
        }
    });
    // Stage 15: hayalet tamamlama istemcileri + debounce
    m_ghostAi = new OllamaClient(this);
    m_flowAi = new OllamaClient(this);
    // Stage 37: tek AI cephesi + API anahtarı kasası
    m_secrets = new SecretStore();
    m_aiRunner = new AiRunner(this);
    m_aiRunner->setSecretStore(m_secrets);
    connect(m_ghostAi, &OllamaClient::error, this, [this](const QString& e) {
        // Hayalet hataları sessiz (durum çubuğunda kısa bilgi)
        if (m_ghostReq > 0) m_status->setText("Hayalet: " + e.left(80));
    });
    m_ghostTimer = new QTimer(this);
    m_ghostTimer->setSingleShot(true);
    m_ghostTimer->setInterval(800);
    connect(m_ghostTimer, &QTimer::timeout, this, &MainWindow::requestGhost);
    // Stage 17: outline debounce (yazarken bayatlamasın)
    m_outlineTimer = new QTimer(this);
    m_outlineTimer->setSingleShot(true);
    m_outlineTimer->setInterval(1500);
    connect(m_outlineTimer, &QTimer::timeout, this, [this]() {
        if (m_side && m_side->currentIndex() == 6) refreshOutline();
    });

    retranslate();
    updateCursorStatus();
    updateBreadcrumb();
    PerfMonitor::instance().mark("UI hazır");
    // Stage 22: eklentiler ilk kareden sonra (başlangıcı yavaşlatmaz)
    QTimer::singleShot(800, this, &MainWindow::loadPluginsDeferred);
    // Ollama kapalıysa bir kez sessizce başlatmayı dene (sonuç toast).
    // Stage 46: ayarlanabilir (testler ve elle yönetenler kapatabilir).
    QTimer::singleShot(2500, this, [this]() {
        AppSettings s = SettingsManager::instance().load();
        if (!s.ollamaAutoStart) return;
        const QString host = s.ollamaHost;
        QFutureWatcher<bool>* w = new QFutureWatcher<bool>(this);
        connect(w, &QFutureWatcher<bool>::finished, this, [this, w]() {
            const bool ok = w->result();
            w->deleteLater();
            if (ok && m_ai) {
                m_ai->refreshModels();
                toast(1, "Ollama hazır ✓");
            }
        });
        w->setFuture(QtConcurrent::run(
            [host]() { return OllamaClient::ensureServer(host, 12000); }));
    });
    // Stage 48: güncelleme denetimi (her açılışta, ayarlanabilir) +
    // AppImage ise tek tıkla indir-kur (ağ eşzamansız, arayüz donmaz)
    QTimer::singleShot(30000, this, [this]() {
        if (!UpdateChecker::shouldCheck()) return;
        auto *uc = new UpdateChecker(this);
        uc->setCurrentVersion(AboutInfo::version());
        connect(uc, &UpdateChecker::ready, this, [this, uc](const UpdateChecker::Result &r) {
            uc->deleteLater();
            if (!r.checked || !r.newer) return;
            onUpdateAvailable(r);
        });
        uc->check();
    });
    // Eklenti güncellemeleri (açılışta bir kez, arka planda; arayüz donmaz)
    QTimer::singleShot(45000, this, [this]() {
        if (!QSettings("Verso", "VersoCoder")
                 .value("plugin/checkUpdates", true)
                 .toBool())
            return;
        if (!m_plugins) return;
        const QString dir = m_plugins->pluginDir();
        using Liste = QList<PluginStore::Entry>;
        auto* w = new QFutureWatcher<Liste>(this);
        connect(w, &QFutureWatcher<Liste>::finished, this, [this, w, dir]() {
            const Liste uzak = w->result();
            w->deleteLater();
            if (uzak.isEmpty()) return;
            const int n = PluginStore::updatesAvailable(uzak, dir).size();
            if (n > 0)
                toast(0, QString("%1 eklenti güncellemesi var (Eklentiler sayfası)").arg(n));
        });
        w->setFuture(QtConcurrent::run([]() -> Liste {
            QString err;
            return PluginStore::fetchIndex(&err);
        }));
    });
    // Stage 9: tema/accent değişince tüm görselleri tazele
    ThemeManager::instance().onApplied([this]() {
        refreshActivityIcons();
        for (CodeEditor* e : allEditors()) e->refreshTheme();
        updateTabMarks();
    });
    refreshActivityIcons();
    refreshGitBranch();
}

QString MainWindow::sideTitleFor(int i) const {
    auto& L = LanguageManager::instance();
    switch (i) {
    case 0: return L.t("explorer");
    case 1: return L.lang() == "tr" ? "ARAMA" : "SEARCH";
    case 2: return L.t("source_control");
    case 3: return L.t("ai_assistant");
    case 5: return L.lang() == "tr" ? "UZAK (SSH)" : "REMOTE (SSH)";
    case 6: return "OUTLINE";
    case 7: return L.lang() == "tr" ? "EKLENTİLER" : "EXTENSIONS";
    default: return L.lang() == "tr" ? "SORUNLAR" : "PROBLEMS";
    }
}

void MainWindow::closeEvent(QCloseEvent* e) {
    saveSession();
    saveAll();
    QMainWindow::closeEvent(e);
}

// Stage 21: pano değişince halkaya ekle
void MainWindow::onClipboardChanged() {
    const QMimeData* md = QApplication::clipboard()->mimeData();
    if (md && md->hasText()) m_clipRing.push(md->text().left(100000));
}

// Stage 23: piksel-hizalı ızgara garantisi — font monospace değilse geri dön
void MainWindow::checkEditorGrid(CodeEditor* e) {
    if (!e) return;
    if (GridCheck::isMonospace(e->font())) {
        m_gridOk = true;
        return;
    }
    m_gridOk = false;
    QFont f(GridCheck::systemMonospace());
    f.setPointSize(e->font().pointSize());
    e->setFont(f);
    e->setTabStopDistance(4 * e->fontMetrics().horizontalAdvance(' '));
    static bool warned = false;
    if (!warned) {
        warned = true;
        toast(2, "Seçili font tek aralıklı değil — ızgara için monospace'e dönüldü");
    }
    m_gridOk = GridCheck::isMonospace(e->font());
}

// Stage 23: yazı tipi seçim diyaloğu (editör ailesi + boyut)
void MainWindow::chooseEditorFont() {
    AppSettings s = SettingsManager::instance().load();
    QFont cur = ThemeManager::instance().typography().editorFamily.isEmpty()
        ? QFont(GridCheck::systemMonospace())
        : QFont(s.editorFontFamily);
    cur.setPointSize(s.fontSize);
    bool ok = false;
    const QFont f = QFontDialog::getFont(&ok, cur, this, "Editör Yazı Tipi");
    if (!ok) return;
    // Izgara şartı: monospace değilse uyar, yine de uygula + denetim yakalar
    if (!GridCheck::isMonospace(f))
        toast(2, "Bu font tek aralıklı değil — ızgara bozulabilir");
    s.editorFontFamily = QFontInfo(f).family();
    s.fontSize = f.pointSize() > 0 ? f.pointSize() : s.fontSize;
    SettingsManager::instance().save(s);
    TypographySettings typo = ThemeManager::instance().typography();
    typo.editorFamily = s.editorFontFamily;
    ThemeManager::instance().setTypography(typo);
    applyEditorSettingsToAll();
    updateCursorStatus();
}

// İsimsiz yeni dosya: önce dil sorulur, iskelet konur; ilk Kaydet'te
// dile uygun ad + filtre önerilir.
// Stage 30: dosya şablon dizini
QString MainWindow::fileTemplateDir() const {
    return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/templates";
}

QStringList MainWindow::fileTemplateNames() const {
    QDir d(fileTemplateDir());
    if (!d.exists()) return {};
    QStringList out;
    for (const QFileInfo& fi : d.entryInfoList({"*.tpl"}, QDir::Files, QDir::Name))
        out << fi.completeBaseName();
    return out;
}

// Stage 27: ertelenmiş didChange'leri boşalt
void MainWindow::flushLspDocs() {
    const auto dirty = m_lspDirty;
    m_lspDirty.clear();
    for (const QPointer<CodeEditor>& e : dirty)
        if (!e.isNull()) pushDocToLsp(e, true);
}

// Stage 27: derleme veritabanı değişince sunucuya bildir
void MainWindow::watchLspConfig() {
    if (!m_lspWatcher) {
        m_lspWatcher = new QFileSystemWatcher(this);
        m_lspBurstCount = 0;
        m_lspBurstMs = 0;
        connect(m_lspWatcher, &QFileSystemWatcher::fileChanged, this,
                [this](const QString& path) {
                    // Stage 31: taşmada sakinleş (10 sn içinde 5+)
                    const qint64 now = QDateTime::currentMSecsSinceEpoch();
                    if (now - m_lspBurstMs > 10000) m_lspBurstCount = 0;
                    m_lspBurstMs = now;
                    if (++m_lspBurstCount > 5) return;
                    if (m_lspCpp && m_lspCpp->isReady())
                        m_lspCpp->didChangeConfiguration(QJsonObject());
                    toast(0, "Derleme yapılandırması değişti: " +
                                 QFileInfo(path).fileName() + " (LSP bilgilendirildi)");
                    // Tek seferlik tetiklenir; yeniden izle
                    if (QFile::exists(path)) m_lspWatcher->addPath(path);
                });
    } else {
        for (const QString& p : m_lspWatcher->files()) m_lspWatcher->removePath(p);
    }
    if (m_root.isEmpty()) return;
    for (const QString& f : {".clangd", "compile_commands.json"}) {
        const QString p = QDir(m_root).absoluteFilePath(f);
        if (QFile::exists(p)) m_lspWatcher->addPath(p);
    }
}

// Stage 27: (yeniden) başlatılan sunucuya açık belgeleri geri bildir
void MainWindow::reopenLspDocs(LspClient* c, const QString& lang, const QStringList& suffixes) {
    if (!c) return;
    for (CodeEditor* e : allEditors()) {
        if (e->filePath().isEmpty() || e->largeFileMode() || e->isRemote()) continue;
        const QString suf = QFileInfo(e->filePath()).suffix().toLower();
        if (!suffixes.contains(suf)) continue;
        c->didOpen(e->filePath(), lang, e->toPlainText());
    }
}

// Stage 27: çökme kurtarma — bildir + sonraki kullanımda otomatik başlar
void MainWindow::onLspCrashed(LspClient* c, const QString& msg) {
    Q_UNUSED(c);
    m_status->setText(msg);
    toast(2, "LSP sunucusu kapandı — sonraki istekte yeniden başlatılacak");
}

// Stage 27: indeksleme ilerlemesi durum çubuğunda
void MainWindow::onLspProgress(const QString& kind, const QString& title, int percent) {
    if (kind == "end" || percent >= 100) {
        if (m_status->text().startsWith("LSP: ")) m_status->setText("");
        return;
    }
    QString t = title.isEmpty() ? "LSP çalışıyor" : title;
    m_status->setText(QString("LSP: %1%2").arg(t).arg(percent >= 0 ? QString(" %%%1").arg(percent) : ""));
}

void MainWindow::setupLspFor(const QString& path, const QString& text) {
    QString lang;
    if (LspClient* c = lspClientFor(QFileInfo(path).suffix(), lang))
        c->didOpen(path, lang, text);
}

void MainWindow::pushDocToLsp(CodeEditor* editor, bool immediate) {
    if (!editor || editor->filePath().isEmpty() || editor->largeFileMode()) return;
    // Stage 27: yazarken ertele (400 ms), istek öncesi anında gönder
    if (!immediate) {
        if (!m_lspFlushTimer) {
            m_lspFlushTimer = new QTimer(this);
            m_lspFlushTimer->setSingleShot(true);
            connect(m_lspFlushTimer, &QTimer::timeout, this, &MainWindow::flushLspDocs);
        }
        m_lspDirty.removeAll(QPointer<CodeEditor>());
        QPointer<CodeEditor> guard(editor);
        if (!m_lspDirty.contains(guard)) m_lspDirty << guard;
        m_lspFlushTimer->start(400);
        if (editor == currentEditor() && m_inlayTimer) m_inlayTimer->start();
        return;
    }
    // Stage 16: uzak belge → uzak LSP (şeritli uzak yol ile)
    if (editor->isRemote()) {
        if (m_lspRemote && m_lspRemote->isReady()) {
            const auto u = RemoteFileSystem::parseUri(editor->filePath());
            const QString suf = QFileInfo(u.path).suffix().toLower();
            const QString lang = (suf == "py") ? "python" : "cpp";
            if (u.ok && (lang == "python" || QString("cpp,h,hpp,c,cc,cxx").split(',').contains(suf)))
                m_lspRemote->didChange(u.path, editor->toPlainText());
        }
        return;
    }
    QString lang;
    if (LspClient* c = lspClientFor(QFileInfo(editor->filePath()).suffix(), lang))
        c->didChange(editor->filePath(), editor->toPlainText());
    // Stage 13: semantik/inlay'i periyodik tazele (debounce)
    if (editor == currentEditor() && m_inlayTimer) m_inlayTimer->start();
}

void MainWindow::teardownLsp(const QString& path) {
    if (path.isEmpty()) return;
    QString lang;
    // Hangi istemcide açıksa kapat (ucuz: ikisine de gönder)
    m_lspCpp->didClose(path);
    m_lspPy->didClose(path);
    Q_UNUSED(lang);
}

void MainWindow::checkSpelling() {
    auto* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    SpellChecker* sc = e->spellChecker();
    if (!sc) { m_status->setText("Yazım denetimi kapalı ya da sözlük yok (⚙ → Yazım dili)."); return; }
    QList<LspDiag> out;
    for (const SpellHit& h : Spelling::checkText(e->toPlainText(), *sc)) {
        LspDiag d;
        d.path = e->filePath();
        QTextBlock b = e->document()->findBlock(h.pos);
        d.line = b.blockNumber();
        d.col = h.pos - b.position();
        d.endLine = d.line;
        d.endCol = d.col + h.len;
        d.severity = 4; // Hint
        d.source = "yazım";
        d.message = "“" + h.word + "”" +
                    (h.suggestions.isEmpty() ? "" : (" → " + h.suggestions.join(", ")));
        out << d;
    }
    m_spellDiags[e->filePath()] = out;
    refreshProblemView();
    e->setDiagnostics(mergedDiags3(m_diags, m_spellDiags, m_buildDiags, e->filePath()));
    m_status->setText(out.isEmpty() ? "Yazım denetimi temiz ✓"
                                    : QString("%1 yazım önerisi (⚠ panelinde)").arg(out.size()));
}

// --- Komutlar ---
void MainWindow::openFolderDialog() {
    QString d = QFileDialog::getExistingDirectory(this, "Klasör Aç", m_root);
    if (d.isEmpty()) return;
    m_root = d;
    refreshProjectViews();
    checkWorkspaceTrust();   // Stage 28
    pushRecentProject(d);    // Stage 28
    AppSettings cur = SettingsManager::instance().load();
    cur.lastRoot = d;
    SettingsManager::instance().save(cur);
}

void MainWindow::refreshProjectViews() {
    m_gitIgnore->load(m_root);
    m_explorer->setRoot(m_root);
    m_explorer->setGitIgnore(m_gitIgnore);
    m_search->setRoot(m_root);
    m_git->setWorkdir(m_root);
    m_terminal->setWorkdir(m_root);
    m_todo->setRoot(m_root);
    m_history->setWorkdir(m_root);
    m_stashTab->setWorkdir(m_root);
    m_remoteTab->setWorkdir(m_root);
    if (m_taskPanel) m_taskPanel->setRoot(m_root);
    startScheduledTasks(); // Stage 25
    loadExternalTools();   // Stage 25
    watchLspConfig();      // Stage 27: .clangd izleme
    if (m_plugins) m_plugins->setWorkspaceRoot(m_root); // Stage 29
    startAiSchedule(); // Stage 30
    if (m_chipGit) refreshGitBranch();
    // Stage 8: .verso/workspace.json geçersiz kılmaları (font/tab)
    if (!m_root.isEmpty()) {
        const WorkspaceSettings w = WorkspaceConfig::load(m_root);
        if (w.fontSize > 0 || w.tabWidth > 0) {
            AppSettings base = SettingsManager::instance().load();
            const int fs = w.fontSize > 0 ? w.fontSize : base.fontSize;
            const int tw = w.tabWidth > 0 ? w.tabWidth : base.tabWidth;
            for (CodeEditor* e : allEditors()) e->applyEditorSettings(fs, tw);
        }
    }
    if (!m_root.isEmpty()) m_sessions->touchRoot(m_root);
}

bool MainWindow::dispatchCmd1(const QString& id) {
    if (id == "file.openFolder") openFolderDialog();
    else if (id == "file.new") newUntitledFile();
    else if (id == "file.language") changeFileLanguage();
    else if (id == "file.encodingInfo") showEncodingInfo();
    else if (id == "edit.toggleEol") toggleEol();
    else if (id == "edit.pasteCycle") pasteCyclePrevious();
    else if (id == "edit.multiCaretLineEnds") multiCaretLineEnds();
    else if (id == "ai.exportChat") { if (m_ai) m_ai->exportChatMarkdown(); }
    else if (id == "ai.compare") { if (m_ai) m_ai->sendCompare(); }
    else if (id == "ai.undoAnswer") { if (m_ai) m_ai->undoLastAnswer(); }
    else if (id == "ai.undoEdit") undoAiEdit();
    else if (id == "edit.toggleComment") toggleComment();
    else if (id == "edit.bookmarkToggle") toggleBookmark();
    else if (id == "edit.bookmarkNext") jumpBookmark(1);
    else if (id == "edit.bookmarkPrev") jumpBookmark(-1);
    else if (id == "view.bookmarks") showBookmarks();
    else if (id == "view.markdownPreview") showMarkdownPreview();
    else if (id == "file.openHex") showHexView();
    else if (id == "file.copyPath") copyPath(0);
    else if (id == "file.copyRelativePath") copyPath(1);
    else if (id == "file.copyFileName") copyPath(2);
    else if (id == "edit.organizeImports") organizeImports();
    else if (id == "git.history") showGitHistory();
    else if (id == "git.tags") showGitTags();
    else if (id == "git.worktree") showWorktreeDialog();
    else if (id == "term.find") terminalFind(true);
    else if (id == "term.findNext") { if (m_terminal && !m_terminal->findNext(true)) toast(0, "Eşleşme yok"); }
    else if (id == "term.findPrev") { if (m_terminal && !m_terminal->findNext(false)) toast(0, "Eşleşme yok"); }
    else if (id == "view.notifications") showNotifications();
    else if (id == "file.projectNotes") openProjectNotes();
    else if (id == "file.bulkRename") bulkRenameHere();
    else if (id == "debug.runFile") debugRunFile();
    else if (id == "edit.merge") openMergeEditor();
    else if (id == "search.editor") { if (m_search) m_search->openInEditor(); }
    else if (id == "file.newProject") newProjectWizard();
    else if (id == "file.newFromTemplate") newFileFromTemplate();
    else if (id == "term.newTab") { if (m_terminal) m_terminal->newSession(); }
    else if (id == "remote.importSsh") importSshConfig();
    else if (id == "view.clipboard") showClipboardManager();
    else if (id == "view.clipboardRecent") showRecentClipboard();
    else if (id == "task.chain") runTaskChain();
    else if (id == "remote.reconnect") remoteReconnect();
    else if (id == "ai.searchChats") searchAiChats();
    else if (id == "ai.agentPanel") { if (m_ai) m_ai->openAgentPanel(); }
    else if (id == "ai.autonomousAudit") { if (m_ai) m_ai->runAutonomousAudit(); }
    else if (id == "workspace.trust") {
        QSettings q("Verso", "VersoCoder");
        q.remove("trust/roots");
        q.remove("trust/denied");
        checkWorkspaceTrust();
    }
    else if (id == "ai.reviewStaged") reviewStagedDiff();
    else if (id == "nav.symbol") showSymbolSearch();
    else return false;
    return true;
}

bool MainWindow::dispatchCmd2(const QString& id) {
    if (id == "view.radar") showMetricsRadar();
    else if (id == "file.projectNotes") openProjectNotes();
    else if (id == "file.bulkRename") bulkRenameHere();
    else if (id == "test.runRelated") { if (auto* e = currentEditor()) runRelatedTest(e->filePath()); }
    else if (id == "macro.record") toggleMacroRecord();
    else if (id == "macro.play") playMacro();
    else if (id == "macro.clear") { m_macro.clear(); m_macro.save(); toast(0, "Makro temizlendi"); }
    else if (id == "view.font") chooseEditorFont();
    else if (id == "file.save") saveCurrent();
    else if (id == "file.saveAll") saveAll();
    else if (id == "nav.quickOpen") showQuickOpen();
    else if (id == "nav.palette") showPalette();
    else if (id == "nav.search" || id == "nav.search.focus") {
        m_side->setCurrentIndex(1);
        m_btnExplorer->setChecked(false);
        m_btnSearch->setChecked(true);
        m_btnGit->setChecked(false);
        m_btnAi->setChecked(false);
        m_btnProblems->setChecked(false);
        m_sideTitle->setText(sideTitleFor(1));
        m_search->focusSearch();
    } else if (id == "nav.gotoLine") gotoLineDialog();
    else if (id == "nav.revealInExplorer") revealInExplorer();
    else if (id == "nav.splitRight") splitActiveToOther();
    else if (id == "nav.moveTab") moveActiveTab();
    else if (id == "edit.moveUp") m_actions["edit.moveUp"]->trigger();
    else if (id == "edit.moveDown") m_actions["edit.moveDown"]->trigger();
    else if (id == "edit.duplicate") m_actions["edit.duplicate"]->trigger();
    else if (id == "edit.sort") m_actions["edit.sort"]->trigger();
    else if (id == "edit.trim") m_actions["edit.trim"]->trigger();
    else if (id == "edit.fold") m_actions["edit.fold"]->trigger();
    else if (id == "edit.unfold") m_actions["edit.unfold"]->trigger();
    else if (id == "edit.foldAll") m_actions["edit.foldAll"]->trigger();
    else if (id == "edit.unfoldAll") m_actions["edit.unfoldAll"]->trigger();
    else if (id == "edit.addNext") m_actions["edit.addNext"]->trigger();
    else if (id == "edit.spell") checkSpelling();
    else if (id == "large.loadFull") loadFullCurrent();
    else if (id == "view.minimap") m_actMinimap->toggle();
    else if (id == "view.terminal") m_termDock->setVisible(!m_termDock->isVisible());
    else if (id == "view.tasks") {
        m_termDock->setVisible(true);
        m_bottomTabs->setCurrentWidget(m_todo);
    } else if (id == "proj.compare") {
        CompareDialog d(this);
        d.setDirA(m_root);
        connect(&d, &CompareDialog::diffRequested, this, &MainWindow::diffExternal);
        d.exec();
    } else if (id == "session.saveSnapshot") saveSnapshot();
    else if (id == "session.loadSnapshot") loadSnapshot();
    else if (id == "ai.agent") {
        m_side->setCurrentIndex(3);
        m_btnAi->setChecked(true);
        m_sideTitle->setText(sideTitleFor(3));
        const bool on = !m_ai->agentMode();
        m_ai->setAgentMode(on);
        m_status->setText(on ? "AI ajan modu açık (araç kullanımı etkin)."
                             : "AI ajan modu kapalı.");
    }
    else if (id == "help.about" || id == "tool.diagnostics") showDiagnostics();
    else if (id == "help.shortcuts") showShortcutDialog();
    else if (id == "file.pluginsDir") openPluginsDir();
    else if (id == "view.plugins") showSidePanel(7);
    else if (id == "view.perfReport") showPerfReport();
    else if (id == "collab.kilit") m_collabCtl->kilitDegistir();
    else if (id == "file.factoryReset") factoryReset();
    else if (id.startsWith("plugin.")) {
        if (m_pluginViews.contains(id)) showPluginView(id);
        else runPluginCommand(id);
    }
    else if (id.startsWith("tool.")) runExternalTool(id);
    else if (id == "view.theme") openThemeGallery();
    else if (id == "view.git") showSidePanel(2);
    else if (id == "view.problems") showSidePanel(4);
    else if (id == "file.settings") openSettings();
    // Stage 10: mikro-etkileşim
    else if (id == "view.zen") toggleZen();
    else if (id == "view.compactStatus") toggleCompactStatus();
    else if (id == "view.zoomIn") zoom(+1);
    else if (id == "view.zoomOut") zoom(-1);
    else if (id == "view.zoomReset") zoom(0);
    else return false;
    return true;
}

bool MainWindow::dispatchCmd3(const QString& id) {
    if (id == "ui.exportProfile") exportUiProfile();
    else if (id == "ui.importProfile") importUiProfile();
    // Stage 11: editör görsel derinliği
    else if (id == "edit.find") showFindBar();
    else if (id == "edit.findNext") findNavigate(+1);
    else if (id == "edit.findPrev") findNavigate(-1);
    else if (id == "edit.expandSel") expandSelectionSmart();
    // Stage 12: uyarlanabilir arayüz
    else if (id == "view.themeEditor") openThemeEditor();
    else if (id == "view.cycleDensity") cycleDensity();
    else if (id == "view.focusMode") toggleFocusMode();
    else if (id == "view.titleBar") toggleTitleBar();
    else if (id == "view.highContrast") m_actions["view.highContrast"]->trigger();
    else if (id == "ui.exportPng") exportPng();
    else if (id == "ui.profiles") showProfileMenu();
    else if (id == "ui.saveProfile") saveProfileAs();
    // Stage 13: dil zekâsı
    else if (id == "edit.complete") requestCompletion(false);
    else if (id == "lsp.references") showReferences();
    else if (id == "lsp.rename") renameSymbol();
    else if (id == "lsp.codeAction") showCodeActions();
    else if (id == "lsp.signature") showSignatureHelp(false);
    else if (id == "lsp.docSymbols") showDocSymbols();
    else if (id == "lsp.wsSymbols") showWorkspaceSymbols();
    else if (id == "format.document") formatDocument();
    else if (id == "lsp.calls") showCallHierarchy();
    else if (id == "lsp.openLink") openDocLink();
    else if (id == "lsp.typeHierarchy") showTypeHierarchy();
    else if (id == "lsp.pullDiagnostics") pullDiagnostics();
    else if (id == "format.selection") formatSelection();
    else if (id == "lsp.log") showLspLog();
    else if (id == "lsp.servers") showLspServers();
    else if (id == "lsp.sigNext") cycleSignature(1);
    else if (id == "lsp.sigPrev") cycleSignature(-1);
    else if (id == "view.inlayHints") toggleInlayHints();
    else if (id == "view.semantic") toggleSemantic();
    // Stage 14: hata ayıklama & test
    else if (id == "debug.start") debugStart();
    else if (id == "debug.stop") debugStop();
    else if (id == "debug.continue") debugContinue();
    else if (id == "debug.stepOver") debugNext();
    else if (id == "debug.stepInto") debugStep();
    else if (id == "debug.stepOut") debugFinish();
    else if (id == "debug.toggleBp") toggleBreakpointAtCursor();
    else if (id == "debug.runToCursor") debugRunToCursor();
    else if (id == "debug.smartStep") debugSmartStep();
    else if (id == "debug.functionBp") debugFunctionBp();
    else if (id == "debug.watchpoint") debugWatchpoint();
    else if (id == "debug.attach") debugAttach();
    else if (id == "debug.core") debugOpenCore();
    else if (id == "debug.substitutePath") debugSubstitutePath();
    else return false;
    return true;
}

bool MainWindow::dispatchCmd4(const QString& id) {
    if (id == "debug.editBp") {
        if (auto* e = currentEditor())
            editBreakpoint(e->filePath(), e->textCursor().blockNumber() + 1);
    } else if (id == "debug.toggleSkipped") {
        m_debugSkipLib = !m_debugSkipLib;
        toast(0, m_debugSkipLib ? "Lib frame'leri gizli" : "Lib frame'leri görünür");
    } else if (id == "debug.setVariable") {
        bool ok = false;
        const QString ex = QInputDialog::getText(this, "Değeri Değiştir", "İfade:",
                                                 QLineEdit::Normal, QString(), &ok);
        if (ok && !ex.trimmed().isEmpty()) debugSetVariable(ex.trimmed());
    }
    else if (id == "test.discover") discoverTests();
    else if (id == "test.runAll") runAllTests();
    else if (id == "test.coverage") runCoverage();
    else if (id == "debug.launch") editLaunchConfig();
    // Stage 15: AI hattı
    else if (id == "ai.ghost") toggleGhost();
    else if (id == "ai.inlineEdit") inlineEditSelection();
    else if (id == "ai.fixSel") fixSelectionAi();
    else if (id == "ai.document") documentFunction();
    else if (id == "ai.genTest") genTestForCurrent();
    else if (id == "ai.commit") commitMessageAi();
    else if (id == "ai.explain") explainSymbol();
    else if (id == "ai.prompts") promptLibrary();
    else if (id == "ai.applyLast") applyLastAi();
    else if (id == "ai.pullModel") pullModel();
    else if (id == "ai.startServer") {
        toast(0, "Ollama başlatılıyor...");
        if (m_ai) m_ai->ensureServerAsync();
    }
    // Stage 16: uzaktan geliştirme
    else if (id == "remote.connect") remoteConnectDialog();
    else if (id == "remote.disconnect") remoteDisconnect();
    else if (id == "remote.explorer") showSidePanel(5);
    else if (id == "remote.open") remoteOpenDialog();
    else if (id == "remote.terminal") remoteTerminalShow();
    else if (id == "remote.lsp") remoteLspStart();
    else if (id == "remote.build") remoteBuild();
    else if (id == "remote.git") remoteGitStatus();
    else if (id == "remote.debug") remoteDebugStart();
    else if (id == "remote.forward") remoteForwardShow();
    // Stage 17: editör deneyimi
    else if (id == "snippet.insert") snippetPalette(false);
    else if (id == "snippet.new") snippetPalette(true);
    else if (id == "edit.pasteAs") pasteAs();
    else if (id == "edit.wordComplete") wordComplete();
    else if (id == "outline.show") outlineShow();
    else if (id == "fold.refreshLsp") foldingRefreshLsp();
    else if (id == "history.timeline") timelineShow();
    else if (id == "history.restorePrev") timelineRestorePrev();
    else if (id == "search.exclude") searchExcludeFocus();
    else if (id == "git.hunk") hunkMenuAtCursor();
    else if (id == "task.panel") {
        m_termDock->setVisible(true);
        m_bottomTabs->setCurrentWidget(m_taskPanel);
    }
    else if (id == "task.run") {
        if (!requireTrusted("Görev çalıştırma")) return true; // Stage 28
        m_termDock->setVisible(true);
        m_bottomTabs->setCurrentWidget(m_taskPanel);
        m_taskPanel->runSelected();
    }
    else if (id == "run.build") runBuildForCurrent();
    else if (id == "lsp.definition") lspDefinition();
    else if (id == "lsp.hover") lspHover();
    else return false;
    return true;
}

void MainWindow::runCommand(const QString& id) {
    if (!m_macroPlaying) m_macro.push(id); // Stage 25: makro kaydı
    // Stage 28: güvenilmez alanda tehlikeli komutlar kapalı
    if (!m_trusted && (id.startsWith("ai.") || id.startsWith("plugin.") || id == "task.run")) {
        if (!requireTrusted("Bu işlem")) return;
    }
    if (dispatchCmd1(id)) return;
    if (dispatchCmd2(id)) return;
    if (dispatchCmd3(id)) return;
    dispatchCmd4(id);
}

void MainWindow::showPalette() {
    CommandPalette pal(this);
    AppSettings s = SettingsManager::instance().load();
    QList<PaletteCommand> cmds;
    for (const auto& c : defaultCommands())
        cmds << PaletteCommand{c.id, c.title, c.id, effectiveKeys(s.shortcuts, c)};
    for (auto it = m_pluginCmds.constBegin(); it != m_pluginCmds.constEnd(); ++it)
        cmds << PaletteCommand{it.key(), it.value(), it.key(), QString()}; // Stage 22
    for (auto it = m_toolCmds.constBegin(); it != m_toolCmds.constEnd(); ++it)
        cmds << PaletteCommand{it.key(), it.value().label, it.key(), QString()}; // Stage 25
    pal.setCommands(cmds);
    if (pal.exec() == QDialog::Accepted && !pal.selectedId().isEmpty()) {
        CommandPalette::pushRecent(pal.selectedId()); // Stage 10: son kullanılanlar
        CommandPalette::recordUse(pal.selectedId());  // Stage 30: sıklık
        runCommand(pal.selectedId());
    }
}

void MainWindow::revealInExplorer() {
    CodeEditor* e = currentEditor();
    if (!e || e->filePath().isEmpty()) {
        toast(0, "Önce bir dosya açın");
        return;
    }
    showSidePanel(0);
    if (m_explorer) {
        m_explorer->revealFile(e->filePath());
        m_explorer->setFocus();
    }
}

void MainWindow::gotoLineDialog() {
    auto* e = currentEditor();
    if (!e) return;
    bool ok = false;
    int n = QInputDialog::getInt(this, "Satıra Git", "Satır:",
                                 e->textCursor().blockNumber() + 1, 1, e->blockCount(), 1, &ok);
    if (ok) e->gotoLine(n);
}

void MainWindow::applyShortcuts() {
    AppSettings s = SettingsManager::instance().load();
    for (const auto& c : defaultCommands()) {
        auto it = m_actions.find(c.id);
        if (it == m_actions.end()) continue;
        QString keys = effectiveKeys(s.shortcuts, c);
        (*it)->setShortcut(keys.isEmpty() ? QKeySequence() : QKeySequence(keys));
        (*it)->setText(c.title + (keys.isEmpty() ? "" : "  [" + keys + "]"));
    }
}

// Stage 24: tam açış önizlemeyi kalıcılaştırır
// (openEditorFor içinde ele alınır — önizleme sekmesi aynı yola dönüşür)

// Stage 24: Proje Radarı (metrik/kopya/kullanılmayan/bağımlılık)
void MainWindow::showMetricsRadar() {
    CodeEditor* e = currentEditor();
    auto* d = new MetricsDialog(m_root, e ? e->filePath() : QString(), this);
    d->setAttribute(Qt::WA_DeleteOnClose);
    connect(d, &MetricsDialog::fileJumpRequested, this,
            [this, d](const QString& path, int line) {
                d->close();
                openFileAt(path, line);
            });
    d->show();
}

// Stage 25: toplu yeniden adlandırma (etkin dosya dizini)
void MainWindow::bulkRenameHere() {
    CodeEditor* e = currentEditor();
    QString dir = m_root;
    if (e && !e->filePath().isEmpty() && !e->isRemote())
        dir = QFileInfo(e->filePath()).absolutePath();
    if (dir.isEmpty()) { toast(0, "Önce klasör açın"); return; }
    BulkRenameDialog d(dir, this);
    d.exec();
    // QFileSystemModel dosya değişimlerini kendisi izler; ek tazeleme gerekmez
}

// Stage 25: zamanlanmış görevler (tasks.json scheduleMin)
void MainWindow::startScheduledTasks() {
    qDeleteAll(m_schedTimers);
    m_schedTimers.clear();
    if (!m_schedRunner) {
        m_schedRunner = new TaskRunner(this);
        connect(m_schedRunner, &TaskRunner::finished, this,
                [this](const QString& label, int code) {
                    toast(code == 0 ? 1 : 2,
                          QString("Zamanlanmış '%1': çıkış %2").arg(label).arg(code));
                });
    }
    if (m_root.isEmpty() || !m_schedRunner->loadForRoot(m_root)) return;
    for (const TaskDef& t : m_schedRunner->tasks()) {
        if (t.scheduleMin <= 0) continue;
        auto* timer = new QTimer(this);
        timer->setInterval(t.scheduleMin * 60000);
        const QString label = t.label;
        connect(timer, &QTimer::timeout, this, [this, label]() {
            if (!m_schedRunner->isRunning()) m_schedRunner->runLabel(label, m_root);
        });
        timer->start();
        m_schedTimers << timer;
    }
    if (!m_schedTimers.isEmpty())
        m_status->setText(QString("%1 zamanlanmış görev").arg(m_schedTimers.size()));
}

// Stage 25: harici araçlar (.verso/tools.json → tool.* komutları)
void MainWindow::loadExternalTools() {
    m_toolCmds.clear();
    if (m_root.isEmpty()) return;
    QFile f(ExternalTools::configPathForRoot(m_root));
    if (!f.open(QIODevice::ReadOnly)) return;
    QString err;
    for (const ToolDef& t : ExternalTools::parse(QString::fromUtf8(f.readAll()), &err))
        m_toolCmds[ExternalTools::commandId(t.label)] = t;
    if (!m_toolCmds.isEmpty())
        m_status->setText(QString("%1 harici araç").arg(m_toolCmds.size()));
}

void MainWindow::runExternalTool(const QString& id) {
    if (!m_toolCmds.contains(id)) return;
    if (m_toolProc && m_toolProc->state() != QProcess::NotRunning) {
        toast(0, "Bir araç zaten çalışıyor");
        return;
    }
    const ToolDef t = m_toolCmds[id];
    m_toolProc = new QProcess(this);
    const QString dir = t.cwd.isEmpty() ? m_root : QDir(m_root).absoluteFilePath(t.cwd);
    m_toolProc->setWorkingDirectory(dir);
    connect(m_toolProc, &QProcess::readyReadStandardOutput, this, [this]() {
        if (m_terminal)
            m_terminal->appendOut(QString::fromUtf8(m_toolProc->readAllStandardOutput()));
    });
    connect(m_toolProc, &QProcess::readyReadStandardError, this, [this]() {
        if (m_terminal)
            m_terminal->appendOut(QString::fromUtf8(m_toolProc->readAllStandardError()),
                                  QColor("#f44747"));
    });
    connect(m_toolProc, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this,
            [this, id](int code, QProcess::ExitStatus) {
                toast(code == 0 ? 1 : 2, QString("%1: çıkış %2").arg(id).arg(code));
                m_toolProc->deleteLater();
                m_toolProc = nullptr;
            });
    if (m_terminal) m_terminal->appendOut("$ " + t.command + "\n", QColor("#569cd6"));
    m_toolProc->start("bash", {"-lc", t.command});
}

// Stage 25: kaydetmede ilgili testi koştur (ayarlıysa)
void MainWindow::runRelatedTest(const QString& sourcePath) {
    if (sourcePath.isEmpty() || sourcePath.startsWith("ssh://")) return;
    const QString target = TestGen::targetFor(sourcePath);
    if (target.isEmpty() || !QFile::exists(target)) return;
    const QString suf = QFileInfo(target).suffix().toLower();
    QStringList args;
    QString prog;
    if (suf == "py") {
        prog = "python3";
        args = {"-m", "pytest", target, "-q"};
    } else {
        const QString buildDir = QDir(m_root).absoluteFilePath("build");
        if (!QFileInfo::exists(buildDir + "/CTestTestfile.cmake")) return;
        prog = "ctest";
        args = {"--test-dir", buildDir, "-R",
                QFileInfo(target).completeBaseName(), "--output-on-failure"};
    }
    auto* p = new QProcess(this);
    p->setWorkingDirectory(QFileInfo(target).absolutePath());
    connect(p, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this,
            [this, target, p](int code, QProcess::ExitStatus) {
                toast(code == 0 ? 1 : 2,
                      QString("%1: %2").arg(QFileInfo(target).fileName(),
                                            code == 0 ? "testler geçti ✓" : "test BAŞARISIZ"));
                p->deleteLater();
            });
    m_status->setText("Test koşuyor: " + QFileInfo(target).fileName());
    p->start(prog, args);
}

// Stage 24: proje notları (.verso/notes.md)
void MainWindow::openProjectNotes() {
    if (m_root.isEmpty()) { toast(0, "Önce klasör açın"); return; }
    QDir().mkpath(m_root + "/.verso");
    const QString p = m_root + "/.verso/notes.md";
    if (!QFile::exists(p)) {
        QFile f(p);
        if (f.open(QIODevice::WriteOnly | QIODevice::Truncate))
            f.write("# Proje Notları\n\n- \n");
    }
    openFile(p);
}

// Stage 24: çalışma alanı sembol araması (Ctrl+T)
void MainWindow::showSymbolSearch() {
    if (m_root.isEmpty()) { toast(0, "Önce klasör açın"); return; }
    QMap<QString, QString> texts;
    QDirIterator it(m_root, QDir::Files | QDir::NoDotAndDotDot,
                    QDirIterator::Subdirectories);
    int n = 0;
    static const QStringList exts = {"c",  "h",  "cpp", "hpp", "cc", "py", "js",
                                     "ts", "java", "go", "rs"};
    while (it.hasNext() && n < 1200) {
        const QString f = it.next();
        if (f.contains("/.git/") || f.contains("/build/") || f.contains("/node_modules/"))
            continue;
        if (!exts.contains(QFileInfo(f).suffix().toLower())) continue;
        QFile qf(f);
        if (!qf.open(QIODevice::ReadOnly)) continue;
        const QByteArray raw = qf.read(256 * 1024);
        if (raw.contains('\0')) continue;
        texts[f] = QString::fromUtf8(raw);
        ++n;
    }
    SymbolSearchDialog d(WorkspaceSymbols::scanFiles(texts), this);
    if (d.exec() == QDialog::Accepted && d.hasSelection())
        openFileAt(d.selected().file, d.selected().line);
}

void MainWindow::showQuickOpen() {
    QuickOpenDialog d(this);
    d.setFiles(collectProjectFiles());
    if (d.exec() == QDialog::Accepted && !d.selected().isEmpty())
        openFile(d.selected());
}

void MainWindow::runBuildForCurrent() {
    if (auto* e = currentEditor()) {
        if (e->filePath().isEmpty()) saveCurrent();
        if (!e->filePath().isEmpty()) {
            m_termDock->show();
            m_terminal->runBuildFor(e->filePath());
        }
    }
}

QStringList MainWindow::collectProjectFiles() const {
    QStringList out;
    QDirIterator it(m_root, QDir::Files | QDir::NoDotAndDotDot, QDirIterator::Subdirectories);
    int n = 0;
    while (it.hasNext() && n < 5000) {
        QString p = it.next();
        if (p.contains("/.git/") || p.contains("/build/") || p.contains("/node_modules/")) continue;
        out << p;
        ++n;
    }
    return out;
}

// --- Stage 8: Platform & Dağıtım ---
// Stage 22: kısayol hile sayfası
void MainWindow::showShortcutDialog() {
    ShortcutDialog d(this);
    d.exec();
}

// Yeni sürüm bulundu: AppImage ise indir-kur, değilse sayfaya yönlendir
void MainWindow::onUpdateAvailable(const UpdateChecker::Result& r) {
    m_status->setText(QString("Güncelleme: %1").arg(r.latest));
    const bool appImage = qEnvironmentVariableIsSet("APPIMAGE");
    if (appImage && !r.appImageUrl.isEmpty()) {
        auto a = QMessageBox::question(
            this, "Güncelleme",
            QString("Yeni sürüm %1 hazır (~38 MB). İndirilsin mi?\n"
                    "Bitince uygulamayı kapatıp yeni dosyayı açman yeterli.")
                .arg(r.latest),
            QMessageBox::Yes | QMessageBox::Cancel);
        if (a == QMessageBox::Yes) downloadUpdate(r);
        return;
    }
    auto a = QMessageBox::question(
        this, "Güncelleme",
        QString("Yeni sürüm mevcut: %1.\nRelease sayfası açılsın mı?").arg(r.latest),
        QMessageBox::Yes | QMessageBox::Cancel);
    if (a == QMessageBox::Yes) QDesktopServices::openUrl(QUrl(r.url));
}

void MainWindow::downloadUpdate(const UpdateChecker::Result& r) {
    const QString fileName = QUrl(r.appImageUrl).fileName();
    auto* prog = new QProgressDialog("İndiriliyor...", "İptal", 0, 100, this);
    prog->setWindowModality(Qt::WindowModal);
    prog->setMinimumDuration(500);
    auto* up = new AppUpdater(this);
    up->setSourceUrl(r.appImageUrl);
    up->setFileName(fileName.isEmpty() ? "VersoCoder-guncelleme.AppImage" : fileName);
    connect(up, &AppUpdater::progress, prog,
            [prog](qint64 a, qint64 b) {
                if (b > 0) {
                    prog->setMaximum(100);
                    prog->setValue(int(a * 100 / b));
                }
            });
    connect(prog, &QProgressDialog::canceled, up, &AppUpdater::cancel);
    connect(up, &AppUpdater::finished, this,
            [this, up, prog, r](const QString& path) {
                prog->close();
                prog->deleteLater();
                // Boyut doğrulaması: kayıt API'sindeki boyutla uyuşmalı
                if (r.appImageSize > 0 && QFile(path).size() != r.appImageSize) {
                    QFile::remove(path);
                    QMessageBox::warning(this, "Güncelleme",
                        "İnen dosya bozuk (boyut uyuşmadı), silindi.\n"
                        "Bağlantını denetleyip tekrar dene.");
                    up->deleteLater();
                    return;
                }
                prog->close();
                prog->deleteLater();
                QFile::setPermissions(path, QFile::permissions(path) | QFile::ExeOwner |
                                                  QFile::ExeGroup | QFile::ExeOther);
                QMessageBox::information(
                    this, "Güncelleme",
                    QString("İndirildi:\n%1\n\nUygulamayı kapatıp bu dosyayı aç.").arg(path));
                up->deleteLater();
            });
    connect(up, &AppUpdater::failed, this,
            [this, up, prog](const QString& e) {
                prog->close();
                prog->deleteLater();
                QMessageBox::warning(this, "Güncelleme", "İndirilemedi:\n" + e);
                up->deleteLater();
            });
    up->start();
}

// Stage 22: fabrika ayarları — önce JSON yedeği, sonra sıfırla
void MainWindow::factoryReset() {
    auto r = QMessageBox::question(this, "Fabrika Ayarlarına Dön",
        "Tüm ayarlar sıfırlanacak. Önce JSON yedeği alınsın mı?",
        QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
    if (r == QMessageBox::Cancel) return;
    if (r == QMessageBox::Yes) {
        QSettings q("Verso", "VersoCoder");
        const QString bak = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
            + "/ayar-yedegi.json";
        QString err;
        if (!SettingsIO::writeFile(bak, q, &err)) {
            toast(3, "Yedek alınamadı: " + err);
            return;
        }
        toast(1, "Yedek alındı: " + bak);
    }
    QSettings("Verso", "VersoCoder").clear();
    QSettings("Verso", "VersoCoderSessions").clear();
    toast(1, "Ayarlar sıfırlandı — yeniden başlatın");
}

void MainWindow::showDiagnostics() {
    DiagnosticsDialog d(this);
    d.setBackupManager(m_backups);
    d.setPluginEngine(m_plugins); // Stage 29
    connect(&d, &DiagnosticsDialog::backupRestored, this, [this](const QString& path) {
        for (CodeEditor* e : allEditors())
            if (QFileInfo(e->filePath()) == QFileInfo(path)) {
                QFile f(path);
                if (f.open(QIODevice::ReadOnly | QIODevice::Text)) {
                    QSignalBlocker b(e);
                    e->setPlainText(QString::fromUtf8(f.readAll()));
                    e->document()->setModified(false);
                }
            }
        m_status->setText("Yedek geri yüklendi: " + QFileInfo(path).fileName());
    });
    d.exec();
}

void MainWindow::backupEditor(CodeEditor* e) {
    if (!m_backups || !e || e->filePath().isEmpty()) return;
    QFile f(e->filePath());
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) return;
    m_backups->save(e->filePath(), QString::fromUtf8(f.readAll()));
    m_backups->prune(30);
    m_backups->pruneByQuota(qint64(50) * 1024 * 1024, 90); // Stage 31: 50MB/90gün
}

void MainWindow::applyStartupOptions(const StartupOptions& opts) {
    if (!opts.paths.isEmpty()) {
        for (const QString& p : opts.paths) {
            QFileInfo fi(p);
            if (!fi.exists()) {
                m_status->setText("Bulunamadı: " + p);
                continue;
            }
            if (fi.isDir()) {
                m_root = fi.absoluteFilePath();
                refreshProjectViews();
                AppSettings cur = SettingsManager::instance().load();
                cur.lastRoot = m_root;
                SettingsManager::instance().save(cur);
            } else {
                openFileAt(fi.absoluteFilePath(), opts.line > 0 ? opts.line : 1);
            }
        }
    }
    if (!opts.command.isEmpty()) runCommand(opts.command);
    PerfMonitor::instance().mark("CLI argümanları uygulandı");
}

// --- Stage 9: görünüm / tasarım sistemi ---
QLabel* MainWindow::makeChip(const QString& toolTip, const QString& cmd) {
    auto* l = new QLabel(this);
    l->setObjectName("chip");
    l->setToolTip(toolTip);
    l->setProperty("cmd", cmd);
    // Stage 47: tıklanabilir çipler ekran okuyucuya adını söyler
    l->setAccessibleName(toolTip);
    l->setAccessibleDescription(cmd.isEmpty() ? QString("durum göstergesi")
                                              : QString("etkinleştir: ") + cmd);
    l->installEventFilter(this);
    return l;
}

bool MainWindow::eventFilter(QObject* o, QEvent* e) {
    if (e->type() == QEvent::MouseButtonPress)
        if (auto* l = qobject_cast<QLabel*>(o)) {
            const QString cmd = l->property("cmd").toString();
            if (cmd == QLatin1String("ai.provider")) { showProviderMenu(); return true; }
            if (cmd == QLatin1String("view.statusMenu")) { showStatusMenu(); return true; }
            if (!cmd.isEmpty()) { runCommand(cmd); return true; }
        }
    // Stage 26: hata ayıklamada değişken hover balonu
    if (e->type() == QEvent::ToolTip) {
        for (CodeEditor* ed : allEditors()) {
            if (o == ed->viewport() && m_gdb && m_gdb->isDebugging() && m_hasFrame) {
                QTextCursor tc = ed->cursorForPosition(
                    static_cast<QHelpEvent*>(e)->pos());
                tc.select(QTextCursor::WordUnderCursor);
                const QString w = tc.selectedText().trimmed();
                if (!w.isEmpty() && w[0].isLetter()) {
                    m_hoverWord = w;
                    m_hoverPos = static_cast<QHelpEvent*>(e)->globalPos();
                    m_gdb->evaluate(w, [this, w](QString v) {
                        if (w == m_hoverWord && !v.isEmpty())
                            QToolTip::showText(m_hoverPos, w + " = " + v.left(300));
                    });
                    return true;
                }
            }
        }
    }
    // Stage 21: sekme çubuğu — orta-tık kapat, çift-tık sabitle
    if (auto* bar = qobject_cast<QTabBar*>(o)) {
        QTabWidget* tabs = (bar == m_tabs->tabBar()) ? m_tabs
                           : (bar == m_tabs2->tabBar() ? m_tabs2 : nullptr);
        if (tabs) {
            if (e->type() == QEvent::MouseButtonPress) {
                auto* m = static_cast<QMouseEvent*>(e);
                if (m->button() == Qt::MiddleButton) {
                    const int i = bar->tabAt(m->pos());
                    if (i >= 0) closeTabIn(tabs, i);
                    return true;
                }
            } else if (e->type() == QEvent::MouseButtonDblClick) {
                auto* m = static_cast<QMouseEvent*>(e);
                const int i = bar->tabAt(m->pos());
                if (i >= 0) togglePinTab(tabs, i);
                else newUntitledFile(); // bos alan: yeni sekme
                return true;
            }
        }
    }
    return QMainWindow::eventFilter(o, e);
}

// Stage 21: sekme sabitleme (tabData="pinned", başlıkta ◆)
bool MainWindow::isPinnedTab(QTabWidget* tabs, int i) const {
    return tabs->tabBar()->tabData(i).toString() == "pinned";
}

void MainWindow::togglePinTab(QTabWidget* tabs, int i) {
    tabs->tabBar()->setTabData(i, isPinnedTab(tabs, i) ? QVariant() : "pinned");
    updateTabMarks();
    toast(0, isPinnedTab(tabs, i) ? "Sekme sabitlendi (orta-tıkla kapanmaz)"
                                  : "Sekme sabiti kaldırıldı");
}

void MainWindow::showSidePanel(int index) {
    m_side->setCurrentIndex(index);
    m_btnExplorer->setChecked(index == 0);
    m_btnSearch->setChecked(index == 1);
    m_btnGit->setChecked(index == 2);
    m_btnAi->setChecked(index == 3);
    m_btnProblems->setChecked(index == 4);
    if (m_btnRemote) m_btnRemote->setChecked(index == 5);
    if (m_btnOutline) m_btnOutline->setChecked(index == 6);
    if (m_btnPlugins) m_btnPlugins->setChecked(index == 7);
    m_sideTitle->setText(sideTitleFor(index));
    refreshActivityIcons();
}

void MainWindow::refreshActivityIcons() {
    const ThemeTokens tk = ThemeManager::instance().tokens();
    struct { QPushButton* b; const char* icon; } btns[] = {
        {m_btnExplorer, "explorer"}, {m_btnSearch, "search"}, {m_btnGit, "git"},
        {m_btnAi, "ai"}, {m_btnProblems, "problems"}, {m_btnSettings, "settings"}};
    for (auto& x : btns) {
        if (!x.b) continue;
        const QColor c = x.b->isChecked() ? tk.textStrong : tk.textDim;
        x.b->setIcon(IconTheme::icon(x.icon, c, 20));
    }
}

void MainWindow::updateTabMarks() {
    for (QTabWidget* t : {m_tabs, m_tabs2}) {
        if (!t) continue;
        for (int i = 0; i < t->count(); ++i) {
            auto* e = qobject_cast<CodeEditor*>(t->widget(i));
            if (!e) continue;
            QString base = t->tabText(i);
            if (base.startsWith("◆ ")) base = base.mid(2);
            if (base.startsWith("● ")) base = base.mid(2);
            QString pre;
            if (isPinnedTab(t, i)) pre += "◆ ";
            if (e->document()->isModified()) pre += "● ";
            t->setTabText(i, pre + base);
        }
    }
}

void MainWindow::openThemeGallery() {
    AppSettings s = SettingsManager::instance().load();
    ThemeGalleryDialog d(s.theme, s.accentColor.isEmpty() ? QColor() : QColor(s.accentColor), this);
    connect(&d, &ThemeGalleryDialog::themeSelected, this, [this](const QString& name) {
        AppSettings cur = SettingsManager::instance().load();
        cur.theme = name;
        SettingsManager::instance().save(cur);
        ThemeManager::instance().apply(name);
        toast(1, "Tema: " + name); // Stage 10
    });
    connect(&d, &ThemeGalleryDialog::accentSelected, this, [this](const QColor& c) {
        AppSettings cur = SettingsManager::instance().load();
        cur.accentColor = c.isValid() ? c.name() : QString();
        SettingsManager::instance().save(cur);
        ThemeManager::instance().setAccent(c);
        toast(1, "Vurgu rengi: " + (c.isValid() ? c.name() : QString("tema varsayılanı"))); // Stage 10
    });
    d.exec();
}

void MainWindow::openSettings() {
    SettingsDialog d(this);
    connect(&d, &SettingsDialog::applied, this, &MainWindow::applySettings);
    connect(&d, &SettingsDialog::themeGalleryRequested, this, &MainWindow::openThemeGallery);
    d.exec();
}

void MainWindow::applySettings() {
    AppSettings s = SettingsManager::instance().load();
    LanguageManager::instance().setLanguage(s.language);
    // Stage 9: tipografi + accent + tema (Stage 12: yoğunluk font farkı eklenir)
    TypographySettings typo;
    typo.uiFamily = s.uiFontFamily;
    typo.editorFamily = s.editorFontFamily; // Stage 23
    typo.uiSize = qBound(8, s.uiFontSize + Density::fontDelta(Density::fromName(s.density)), 22);
    typo.lineHeight = s.lineHeight;
    typo.letterSpacing = s.letterSpacing;
    typo.ligatures = s.ligatures;
    ThemeManager::instance().setTypography(typo);
    ThemeManager::instance().setSelectionOpacity(s.selectionOpacity); // Stage 23
    ThemeManager::instance().setAccent(s.accentColor.isEmpty() ? QColor() : QColor(s.accentColor));
    ThemeManager::instance().setVisionMode(s.colorVision); // Stage 12 (apply öncesi)
    ThemeManager::instance().apply(s.theme);
    m_ai->reloadSettings();
    applyEditorSettingsToAll();
    applyShortcuts();
    m_terminal->setShell(s.terminalShell);
    if (m_autosave) m_autosave->setInterval(s.autoSaveIntervalMs);
    if (!s.lspEnabled) {
        m_lspCpp->stop();
        m_lspPy->stop();
        m_diags.clear();
        m_spellDiags.clear();
        refreshProblemView();
        if (auto* e = currentEditor()) e->clearDiagnostics();
    } else if (auto* e = currentEditor()) {
        if (!e->filePath().isEmpty()) setupLspFor(e->filePath(), e->toPlainText());
    }
    retranslate();
    updateCursorStatus();
    updateBreadcrumb();
    // Stage 10: animasyon tercihi + yerleşim ön ayarı uygulanmış kabul et
    Animator::setReducedMotion(s.reducedMotion);
    // Stage 12: yoğunluk + görme modu + çip/panel + başlık + otomatik tema
    const Density::Level dl = Density::fromName(s.density);
    UiMetrics::setScale(Density::metricsScale(dl));
    ThemeManager::instance().setVisionMode(s.colorVision);
    applyChips();
    applySidePages();
    applyTabBarSettings();
    setCustomTitleBar(s.customTitleBar);
    evaluateAutoTheme();
    updateProfileChip();
    toast(1, "Ayarlar uygulandı");
}

void MainWindow::retranslate() {
    m_sideTitle->setText(sideTitleFor(m_side->currentIndex()));
    m_btnSettings->setToolTip(LanguageManager::instance().t("settings"));
    m_status->setText(LanguageManager::instance().t("statusbar_ready"));
}

// ---------- Stage 10: mikro-etkileşim & cila ----------

void MainWindow::toast(int type, const QString& msg) {
    ToastType t = (type == 1) ? ToastType::Success
                : (type == 2) ? ToastType::Warning
                : (type == 3) ? ToastType::Error
                : ToastType::Info;
    ToastManager::instance().show(t, msg);
}

void MainWindow::applyLayoutPreset(const QString& name) {
    if (!LayoutPresets::isValid(name)) return;
    const LayoutState st = LayoutPresets::preset(name);
    m_activity->setVisible(st.activityBar);
    m_sideWrap->setVisible(st.sidePanel);
    statusBar()->setVisible(st.statusBar);
    m_termDock->setVisible(st.bottomPanel);
    if (m_actMinimap->isChecked() != st.minimap) m_actMinimap->toggle();
    if (m_actCrumb && m_actCrumb->isChecked() != st.breadcrumb) m_actCrumb->toggle();
    menuBar()->setVisible(st.menuBar);

    AppSettings s = SettingsManager::instance().load();
    if (s.layoutPreset != name) {
        s.layoutPreset = name;
        SettingsManager::instance().save(s);
    }
}

void MainWindow::toggleZen() {
    AppSettings s = SettingsManager::instance().load();
    if (s.layoutPreset == "zen") {
        applyLayoutPreset(m_lastLayout);
        toast(0, "Zen modu kapalı — " + LayoutPresets::presetTitle(m_lastLayout));
    } else {
        m_lastLayout = s.layoutPreset;
        applyLayoutPreset("zen");
        toast(0, "Zen modu açık (F11 ile kapat)");
    }
}

void MainWindow::zoom(int delta) {
    AppSettings s = SettingsManager::instance().load();
    if (delta == 0) {
        s.uiFontSize = 13;
        s.fontSize = 11;
    } else {
        s.uiFontSize = qBound(9, s.uiFontSize + delta, 20);
        s.fontSize = qBound(8, s.fontSize + delta, 24);
    }
    SettingsManager::instance().save(s);
    applySettings();
    toast(0, QString("Yakınlaştırma: arayüz %1 px • editör %2 px")
                  .arg(QString::number(s.uiFontSize), QString::number(s.fontSize)));
}

void MainWindow::exportUiProfile() {
    AppSettings s = SettingsManager::instance().load();
    QString suggested = QDir::homePath() + "/verso-gorunum-profili.json";
    QString path = QFileDialog::getSaveFileName(this, "Görünüm Profilini Dışa Aktar",
                                                suggested, "JSON (*.json)");
    if (path.isEmpty()) return;
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) {
        toast(3, "Profil yazılamadı: " + path);
        return;
    }
    f.write(UiProfile::exportJson(s).toUtf8());
    f.close();
    toast(1, "Görünüm profili dışa aktarıldı: " + QFileInfo(path).fileName());
}

void MainWindow::importUiProfile() {
    QString path = QFileDialog::getOpenFileName(this, "Görünüm Profili İçe Aktar",
                                                QDir::homePath(), "JSON (*.json)");
    if (path.isEmpty()) return;
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        toast(3, "Profil okunamadı: " + path);
        return;
    }
    const QString json = QString::fromUtf8(f.readAll());
    f.close();
    AppSettings s = SettingsManager::instance().load();
    if (!UiProfile::applyJson(s, json)) {
        toast(3, "Geçersiz profil dosyası (verso-ui-profile değil)");
        return;
    }
    SettingsManager::instance().save(s);
    if (LayoutPresets::isValid(s.layoutPreset)) applyLayoutPreset(s.layoutPreset);
    applySettings();
    toast(1, "Görünüm profili içe aktarıldı");
}

void MainWindow::ensureWelcome(QTabWidget* tabs) {
    if (!tabs || tabs->count() > 0) return;
    WelcomeView*& w = m_welcomeViews[tabs];
    if (!w) {
        w = new WelcomeView(this);
        connect(w, &WelcomeView::commandRequested, this, &MainWindow::runCommand);
        connect(w, &WelcomeView::fileRequested, this, [this](const QString& p) {
            openEditorFor(p);
        });
    // Stage 28: son projeler
    connect(w, &WelcomeView::projectRequested, this, [this](const QString& d) {
        openRoot(d);
    });
    }
    // Son dosyalar: her iki oturum listesinden, var olanlardan
    AppSettings s = SettingsManager::instance().load();
    QStringList recents;
    if (s.restoreSession) {
        recents << s.sessionFiles << s.sessionFiles2;
    }
    w->setRecentFiles(recents);
    w->setRecentProjects(QSettings("Verso", "VersoCoder")
                             .value("session/recentRoots")
                             .toStringList()); // Stage 28
    tabs->addTab(w, "Hoş geldin");
    tabs->setTabToolTip(0, "Verso Coder");
}

void MainWindow::removeWelcome(QTabWidget* tabs) {
    if (!tabs) return;
    for (int i = 0; i < tabs->count(); ++i)
        if (qobject_cast<WelcomeView*>(tabs->widget(i))) {
            tabs->removeTab(i);
            return;
        }
}

// ---------- Stage 11: editör-içi bulma + git gutter ----------

void MainWindow::showFindBar() {
    auto* e = currentEditor();
    if (!e || !m_findBar) return;
    // Seçili metni sorgu yap
    QTextCursor c = e->textCursor();
    if (c.hasSelection()) {
        const QString sel = c.selectedText().replace(QChar(0x2029), "\n").left(120);
        if (!sel.contains('\n')) m_findBar->setNeedle(sel);
    } else if (!m_lastFind.isEmpty()) {
        m_findBar->setNeedle(m_lastFind);
    }
    m_findBar->focusNeedle();
    applyFindToEditor();
}

void MainWindow::applyFindToEditor() {
    auto* e = currentEditor();
    if (!e || !m_findBar || !m_findBar->isVisible()) return;
    const QString needle = m_findBar->needle();
    if (!needle.isEmpty()) m_lastFind = needle;
    if (needle.isEmpty()) {
        e->clearFindHits();
        m_minimap->setSearchMarks({}, -1);
        m_findBar->setCountText("");
        m_findHits.clear();
        m_findCur = -1;
        return;
    }
    m_findHits = SearchMarks::findAll(e->toPlainText(), needle,
                                      m_findBar->caseSensitive(),
                                      m_findBar->wholeWord());
    // İmleçten sonraki ilk isabet aktif olsun
    m_findCur = -1;
    if (!m_findHits.isEmpty()) {
        const int pos = e->textCursor().position();
        m_findCur = 0;
        for (int i = 0; i < m_findHits.size(); ++i)
            if (m_findHits[i].start >= pos) { m_findCur = i; break; }
    }
    e->setFindHits(m_findHits, m_findCur);
    QList<int> lines;
    for (const auto& h : m_findHits) lines << h.line0;
    m_minimap->setSearchMarks(lines, m_findCur >= 0 ? m_findHits[m_findCur].line0 : -1);
    m_findBar->setCountText(m_findHits.isEmpty()
        ? "0 sonuç"
        : QString("%1/%2").arg(m_findCur + 1).arg(m_findHits.size()));
}

// ---------- Stage 12: uyarlanabilir arayüz ----------

void MainWindow::openThemeEditor() {
    ThemeEditorDialog d(ThemeManager::instance().current(), this);
    if (d.exec() == QDialog::Accepted && !d.savedName().isEmpty()) {
        AppSettings s = SettingsManager::instance().load();
        s.theme = d.savedName();
        SettingsManager::instance().save(s);
        ThemeManager::instance().apply(d.savedName());
        toast(1, "Tema kaydedildi ve uygulandı: " + d.savedName());
    } else {
        ThemeManager::instance().clearPreview();
    }
}

void MainWindow::cycleDensity() {
    static const QStringList order = {"compact", "comfortable", "spacious"};
    AppSettings s = SettingsManager::instance().load();
    const int i = order.indexOf(s.density);
    s.density = order[(i + 1) % order.size()]; // bilinmeyense (-1+1)%3=0 → compact
    SettingsManager::instance().save(s);
    applySettings();
    toast(0, "Yoğunluk: " + Density::title(s.density));
}

void MainWindow::toggleFocusMode() {
    AppSettings s = SettingsManager::instance().load();
    s.focusMode = !s.focusMode;
    SettingsManager::instance().save(s);
    applyEditorSettingsToAll();
    toast(0, s.focusMode ? "Odak modu açık (imleç ortalanır)" : "Odak modu kapalı");
}

void MainWindow::toggleTitleBar() {
    AppSettings s = SettingsManager::instance().load();
    s.customTitleBar = !s.customTitleBar;
    SettingsManager::instance().save(s);
    setCustomTitleBar(s.customTitleBar);
    toast(0, s.customTitleBar ? "Özel başlık açık (sorun olursa ayarlardan kapatın)"
                              : "Yerel başlık çubuğuna dönüldü");
}

void MainWindow::setCustomTitleBar(bool on) {
    if (!m_titleBar) return;
    Qt::WindowFlags f = windowFlags();
    if (on) f |= Qt::FramelessWindowHint;
    else f &= ~Qt::FramelessWindowHint;
    if (f != windowFlags()) {
        setWindowFlags(f);
        if (isVisible()) show(); // bayrak değişimi yeniden göstermeyi gerektirir
    }
    m_titleBar->setVisible(on);
}

void MainWindow::exportPng() {
    const QString path = QFileDialog::getSaveFileName(
        this, "Pencereyi PNG Olarak Kaydet",
        QDir::homePath() + "/verso-pencere.png", "PNG (*.png)");
    if (path.isEmpty()) return;
    if (grab().save(path))
        toast(1, "PNG kaydedildi: " + QFileInfo(path).fileName());
    else
        toast(3, "PNG yazılamadı: " + path);
}

void MainWindow::showProfileMenu() {
    QMenu menu(this);
    AppSettings s = SettingsManager::instance().load();
    const QStringList names = ProfileStore::names();
    if (names.isEmpty())
        menu.addAction("(kayıtlı profil yok)")->setEnabled(false);
    for (const QString& n : names) {
        QAction* a = menu.addAction((n == s.activeUiProfile ? "● " : "○ ") + n);
        connect(a, &QAction::triggered, this, [this, n]() { applyProfile(n); });
    }
    menu.addSeparator();
    menu.addAction("Geçerli görünümü kaydet...", [this]() { saveProfileAs(); });
    if (!s.activeUiProfile.isEmpty()) {
        const QString cur = s.activeUiProfile;
        menu.addAction("Etkin profili sil (" + cur + ")", [this, cur]() {
            ProfileStore::remove(cur);
            AppSettings st = SettingsManager::instance().load();
            if (st.activeUiProfile == cur) {
                st.activeUiProfile.clear();
                SettingsManager::instance().save(st);
            }
            updateProfileChip();
            toast(0, "Profil silindi: " + cur);
        });
    }
    menu.exec(QCursor::pos());
}

void MainWindow::applyProfile(const QString& name) {
    const QString json = ProfileStore::load(name);
    AppSettings s = SettingsManager::instance().load();
    if (json.isEmpty() || !UiProfile::applyJson(s, json)) {
        toast(3, "Profil uygulanamadı: " + name);
        return;
    }
    s.activeUiProfile = name;
    SettingsManager::instance().save(s);
    if (LayoutPresets::isValid(s.layoutPreset)) applyLayoutPreset(s.layoutPreset);
    applySettings();
    toast(1, "Profil uygulandı: " + name);
}

void MainWindow::updateProfileChip() {
    if (!m_chipProfile) return;
    AppSettings s = SettingsManager::instance().load();
    m_chipProfile->setText(s.activeUiProfile.isEmpty() ? "Profil: —"
                                                     : "Profil: " + s.activeUiProfile);
}

void MainWindow::evaluateAutoTheme() {
    AppSettings s = SettingsManager::instance().load();
    if (s.autoThemeMode == "off") return;
    bool systemDark = true;
#if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
    systemDark = QGuiApplication::styleHints()->colorScheme() == Qt::ColorScheme::Dark;
#endif
    const int hour = QTime::currentTime().hour();
    const QString want = AutoTheme::pick(s.autoThemeMode, systemDark, hour,
                                         s.dayTheme, s.nightTheme, s.theme);
    if (want != s.theme && ThemeStore::instance().hasTheme(want)) {
        s.theme = want;
        SettingsManager::instance().save(s);
        ThemeManager::instance().apply(want);
        m_status->setText("Otomatik tema: " + want);
    }
}

void MainWindow::applyChips() {
    AppSettings s = SettingsManager::instance().load();
    const bool c = s.compactStatus;
    if (m_chipGit) m_chipGit->setVisible(s.chipGit);
    if (m_chipProblems) m_chipProblems->setVisible(s.chipProblems);
    if (m_cursorLabel) m_cursorLabel->setVisible(s.chipCursor);
    if (m_chipLang) m_chipLang->setVisible(s.chipLang);
    if (m_chipEol) m_chipEol->setVisible(!c && s.chipEol);
    if (m_chipEnc) m_chipEnc->setVisible(!c && s.chipEnc);
    // Sade mod: ikincil çipler gizlenir, hepsi "⋯" menüsünde erişilebilir kalır.
    if (m_chipGrid) m_chipGrid->setVisible(!c);
    if (m_chipProfile) m_chipProfile->setVisible(!c);
    if (m_chipAi) m_chipAi->setVisible(!c);
    if (m_chipProvider) m_chipProvider->setVisible(!c);
    if (m_chipMore) m_chipMore->setVisible(c);
    updateProfileChip();
}

void MainWindow::toggleCompactStatus() {
    AppSettings s = SettingsManager::instance().load();
    s.compactStatus = !s.compactStatus;
    SettingsManager::instance().save(s);
    applyChips();
    toast(0, s.compactStatus ? "Sade durum çubuğu açık — ayrıntılar ⋯ menüsünde"
                            : "Sade durum çubuğu kapalı");
}

void MainWindow::showStatusMenu() {
    QMenu menu(this);
    menu.addAction(QString("Satır sonu: %1").arg(m_chipEol ? m_chipEol->text() : "?"),
                   [this]() { toggleEol(); });
    menu.addAction(QString("Kodlama: %1").arg(m_chipEnc ? m_chipEnc->text() : "?"),
                   [this]() { showEncodingInfo(); });
    if (m_chipGrid) {
        QAction* g = menu.addAction("Izgara: " + m_chipGrid->text());
        g->setEnabled(false);
    }
    menu.addAction("Görünüm profili...", [this]() { showProfileMenu(); });
    menu.addAction("AI sağlayıcı...", [this]() { showProviderMenu(); });
    menu.addSeparator();
    menu.addAction("Sade durum çubuğunu kapat", [this]() { toggleCompactStatus(); });
    menu.exec(QCursor::pos());
}

void MainWindow::applySidePages() {
    AppSettings s = SettingsManager::instance().load();
    const QStringList ids = {"explorer", "search", "git", "ai", "problems"};
    QPushButton* btns[5] = {m_btnExplorer, m_btnSearch, m_btnGit, m_btnAi, m_btnProblems};
    for (int i = 0; i < 5; ++i)
        if (btns[i]) btns[i]->setVisible(s.sidePages.contains(ids[i]));
    if (s.sidePages.isEmpty()) {
        if (m_sideWrap) m_sideWrap->setVisible(false);
        return;
    }
    if (m_sideWrap) m_sideWrap->setVisible(true);
    // ids yalnız ilk 5 sayfayı kapsar (uzak/outline/eklenti her zaman görünür)
    const int cur = m_side ? m_side->currentIndex() : 0;
    if (cur < 0 || cur >= ids.size() || !s.sidePages.contains(ids[cur])) {
        for (int i = 0; i < 5; ++i)
            if (s.sidePages.contains(ids[i])) { showSidePanel(i); break; }
    }
}

void MainWindow::applyBottomOrder() {
    AppSettings s = SettingsManager::instance().load();
    if (s.bottomOrder.isEmpty() || !m_bottomTabs) return;
    auto* bar = m_bottomTabs->tabBar();
    bar->blockSignals(true);
    for (int target = 0; target < s.bottomOrder.size(); ++target) {
        for (int i = target; i < m_bottomTabs->count(); ++i) {
            if (m_bottomTabs->tabText(i) == s.bottomOrder[target]) {
                bar->moveTab(i, target);
                break;
            }
        }
    }
    bar->blockSignals(false);
}

// ============ Stage 28 ============

// Çalışma alanı güveni: bilinmeyen kökte sor, kısıtlı modda tehlikelileri kapat
void MainWindow::checkWorkspaceTrust() {
    m_trusted = true;
    if (m_root.isEmpty()) return;
    QSettings q("Verso", "VersoCoder");
    QStringList trusted = q.value("trust/roots").toStringList();
    QStringList denied = q.value("trust/denied").toStringList();
    if (trusted.contains(m_root)) return;
    if (denied.contains(m_root)) {
        m_trusted = false;
        toast(2, "Güvenilmez çalışma alanı — görev/eklenti/ajan kapalı");
        return;
    }
    auto r = QMessageBox::question(
        this, "Çalışma Alanı Güveni",
        "Bu klasöre güveniyor musunuz?\n" + m_root +
            "\n\nGüvenilmeyen alanda görev, eklenti ve AI ajanı çalışmaz.",
        QMessageBox::Yes | QMessageBox::No, QMessageBox::Yes);
    if (r == QMessageBox::Yes) {
        trusted << m_root;
        q.setValue("trust/roots", trusted);
        return;
    }
    auto r2 = QMessageBox::question(
        this, "Çalışma Alanı Güveni", "Tek seferlik mi açılsın, hep mi kısıtlansın?",
        QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
    // Yes = tek seferlik güven, No = hep kısıtla, Cancel = şimdi kısıtla
    if (r2 == QMessageBox::Yes) return;
    if (r2 == QMessageBox::No) {
        denied << m_root;
        q.setValue("trust/denied", denied);
    }
    m_trusted = false;
    toast(2, "Güvenilmez çalışma alanı — görev/eklenti/ajan kapalı");
}

bool MainWindow::requireTrusted(const QString& what) {
    if (m_trusted) return true;
    toast(2, what + " güvenilmez alanda kapalı (paletten güven verin)");
    return false;
}

// Yer imleri
void MainWindow::applyBmMarks(CodeEditor* e) {
    if (e) e->setBookmarks(m_marks.lines(e->filePath()));
}

void MainWindow::toggleBookmark() {
    CodeEditor* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    m_marks.toggle(e->filePath(), e->textCursor().blockNumber() + 1);
    m_marks.save();
    applyBmMarks(e);
}

void MainWindow::jumpBookmark(int dir) {
    CodeEditor* e = currentEditor();
    if (!e || e->filePath().isEmpty()) return;
    const int cur = e->textCursor().blockNumber() + 1;
    const int ln = dir > 0 ? m_marks.next(e->filePath(), cur)
                           : m_marks.prev(e->filePath(), cur);
    if (ln < 0) {
        toast(0, "Başka yer imi yok");
        return;
    }
    e->gotoLine(ln);
    e->setFocus();
}

void MainWindow::showBookmarks() {
    auto* d = new BookmarkDialog(&m_marks, this);
    d->setAttribute(Qt::WA_DeleteOnClose);
    connect(d, &BookmarkDialog::jumpRequested, this,
            [this, d](const QString& path, int line) {
                d->close();
                openFileAt(path, line);
            });
    d->show();
}

// Uzun QProcess işlerini arayüzü dondurmadan çalıştırır (tek seferlik geri çağırma).
void MainWindow::runProcessAsync(const QString& program, const QStringList& args,
                                 const QString& workDir,
                                 std::function<void(int, const QString&, const QString&)> done,
                                 const QByteArray& girdi) {
    auto* p = new QProcess(this);
    if (!workDir.isEmpty()) p->setWorkingDirectory(workDir);
    connect(p, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this,
            [p, done](int code, QProcess::ExitStatus) {
                const QString out = QString::fromUtf8(p->readAllStandardOutput());
                const QString err = QString::fromUtf8(p->readAllStandardError());
                p->deleteLater();
                done(code, out, err);
            });
    connect(p, &QProcess::errorOccurred, this, [p, done](QProcess::ProcessError e) {
        if (e != QProcess::FailedToStart) return; // çökmede finished zaten gelir
        const QString err = p->errorString();
        p->deleteLater();
        done(-1, QString(), err);
    });
    p->start(program, args);
    if (!girdi.isEmpty()) {
        p->write(girdi);
        p->closeWriteChannel();
    }
}

// Stage 30: clang-format yedeği (LSP biçimlendirme yoksa)
void MainWindow::formatWithClangFormat(CodeEditor* e) {
    if (!e || e->filePath().isEmpty()) return;
    const QString bin = QStandardPaths::findExecutable("clang-format");
    if (bin.isEmpty()) {
        m_status->setText("Biçimlendirme yok: ne LSP ne clang-format bulundu.");
        return;
    }
    QPointer<CodeEditor> ed = e;
    const QString eski = e->toPlainText();
    runProcessAsync(bin, {"--style=file", "--assume-filename=" + e->filePath()},
                    QFileInfo(e->filePath()).absolutePath(),
                    [this, ed, eski](int code, const QString& out, const QString& err) {
                        if (!ed) return;
                        if (code != 0) {
                            toast(2, "clang-format başarısız" +
                                         (err.isEmpty() ? QString() : ": " + err.left(120)));
                            return;
                        }
                        if (!out.isEmpty() && out != eski) {
                            ed->setPlainText(out);
                            pushDocToLsp(ed);
                            toast(1, "clang-format ile biçimlendirildi.");
                        } else {
                            m_status->setText("Biçimlendirme değişikliği yok.");
                        }
                    },
                    eski.toUtf8());
}

// Stage 28: bildirim geçmişi
void MainWindow::showNotifications() {
    auto* d = new QDialog(this);
    d->setWindowTitle("Bildirimler");
    d->resize(520, 380);
    auto* lay = new QVBoxLayout(d);
    auto* list = new QListWidget(d);
    list->addItems(ToastManager::instance().history());
    if (list->count() == 0) list->addItem("(bildirim yok)");
    lay->addWidget(list, 1);
    auto* box = new QDialogButtonBox(QDialogButtonBox::Close, d);
    connect(box, &QDialogButtonBox::rejected, d, &QDialog::reject);
    lay->addWidget(box);
    d->setAttribute(Qt::WA_DeleteOnClose);
    d->show();
}

// Stage 30: dependsOn zincirini sırayla koştur
void MainWindow::runTaskChain() {
    if (m_root.isEmpty()) return;
    TaskRunner runner;
    if (!runner.loadForRoot(m_root)) {
        toast(0, "tasks.json yok");
        return;
    }
    QString err;
    const QList<QString> order =
        TaskChain::order(TaskChain::depsFrom(runner.tasksJsonArray()), err);
    if (!err.isEmpty()) {
        toast(2, err);
        return;
    }
    if (order.isEmpty()) {
        toast(0, "Çalıştırılacak görev yok");
        return;
    }
    m_termDock->setVisible(true);
    m_bottomTabs->setCurrentWidget(m_taskPanel);
    m_chainQueue = order;
    m_chainActive = true;
    connect(m_taskPanel, &TaskPanel::taskDone, this, &MainWindow::runNextChainTask,
            Qt::UniqueConnection);
    runNextChainTask();
}

void MainWindow::runNextChainTask() {
    if (!m_chainActive) return; // elle koşturmalarda zincir ilerlemez
    if (m_chainQueue.isEmpty() || !m_taskPanel) {
        if (m_chainQueue.isEmpty()) {
            m_chainActive = false;
            toast(1, "Zincir tamamlandı ✓");
        }
        return;
    }
    const QString label = m_chainQueue.takeFirst();
    m_taskPanel->runTask(label);
    // Devamı taskDone sinyalinden gelir (her iki çalıştırma yolunda da yayılır)
}

// Stage 30: pano yöneticisi
void MainWindow::showClipboardManager() {
    auto* d = new ClipboardDialog(&m_clipRing, this);
    d->setAttribute(Qt::WA_DeleteOnClose);
    connect(d, &ClipboardDialog::pasteRequested, this, [this, d](const QString& t) {
        d->close();
        pasteClipboardText(t);
    });
    d->show();
}

// Son 5 pano kaydı: hızlı menüden tek tıkla yapıştır
void MainWindow::showRecentClipboard() {
    const QStringList items = m_clipRing.items();
    if (items.isEmpty()) {
        toast(0, "Pano boş");
        return;
    }
    QMenu menu(this);
    const int n = qMin(5, items.size());
    for (int i = 0; i < n; ++i) {
        QString label = items[i];
        label.replace('\n', ' ');
        if (label.size() > 60) label = label.left(60) + "…";
        QAction* a = menu.addAction(QString("%1. %2").arg(i + 1).arg(label));
        const QString full = items[i];
        connect(a, &QAction::triggered, this, [this, full]() { pasteClipboardText(full); });
    }
    menu.exec(QCursor::pos());
}

// Stage 30: yeni proje sihirbazı
void MainWindow::newProjectWizard() {
    NewProjectDialog d(this);
    if (d.exec() != QDialog::Accepted || d.createdRoot().isEmpty()) return;
    openRoot(d.createdRoot());
}

// Stage 31: bekleyen çökme izleri
void MainWindow::checkCrashDumps() {
    const QStringList dumps = CrashHandler::pendingDumps();
    if (dumps.isEmpty()) return;
    auto r = QMessageBox::question(
        this, "Çökme İzi",
        QString("Önceki çalışmada %1 çökme izi bulundu.\nTeşhis → Tanı Raporu'na ekleyebilirsiniz.\nŞimdi silinsin mi?")
            .arg(dumps.size()),
        QMessageBox::Yes | QMessageBox::No);
    if (r == QMessageBox::Yes) CrashHandler::clearDumps();
}

// Stage 32: başlangıç süresini bütçeyle karşılaştır
void MainWindow::checkStartupBudget(int budgetMs) {
    const qint64 e = PerfMonitor::instance().sinceStartMs();
    if (e > budgetMs)
        toast(3, QString("Başlangıç %1 ms — bütçe %2 ms aşıldı (Tanı → Perf)")
                      .arg(e)
                      .arg(budgetMs));
    else
        m_status->setText(QString("Hazır — başlangıç %1 ms").arg(e));
}

void MainWindow::refreshDebugVars(int frame) {
    if (!m_gdb || !m_gdb->isDebugging()) return;
    m_gdb->stackVariables(frame, [this](QList<DebugVar> vars) {
        m_debug->setVariables(vars);
    });
}

void MainWindow::refreshDebugVars() {
    refreshDebugVars(0);
}

// ---------- Stage 17: editör deneyimi ----------

void MainWindow::snapshotEditor(CodeEditor* e) {
    if (!e || e->isRemote() || e->filePath().isEmpty() || e->previewMode()) return;
    if (!m_localHist) {
        const QString dir = m_backups ? m_backups->dir()
            : QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
        m_localHist = new LocalHistory(dir);
    }
    AppSettings s = SettingsManager::instance().load();
    m_localHist->snapshot(e->filePath(), e->toPlainText(), s.historyKeep);
}

void MainWindow::insertSnippetDef(const SnippetDef& s) {
    auto* e = currentEditor();
    if (!e) return;
    // Önek kelime insertSnippet içinde temizlenir
    e->insertSnippet(s.body);
    m_status->setText("Snippet: " + s.prefix);
}

void MainWindow::refreshOutline() {
    auto* e = currentEditor();
    if (!e || !m_outline) return;
    if (e->filePath().isEmpty()) { m_outline->clear(); return; }
    QString lang;
    LspClient* c = lspClientFor(QFileInfo(e->filePath()).suffix(), lang);
    if (!c || e->isRemote()) {
        // Yedek: regex taraması
        m_outline->setFallbackText(e->toPlainText(),
                                   QFileInfo(e->filePath()).suffix());
        return;
    }
    const QString path = e->filePath();
    withLspReady(c, [this, c, path, e]() {
        if (!e || e->filePath() != path) return;
        c->requestDocSymbols(path, [this, e, path](QJsonObject res) {
            if (!e || e->filePath() != path || !m_outline) return;
            QList<SymbolNode> roots = SymbolTree::parseDocument(res);
            if (roots.isEmpty())
                m_outline->setFallbackText(e->toPlainText(),
                                           QFileInfo(path).suffix());
            else
                m_outline->setLspSymbols(roots);
        });
    });
    // Anında yedek göster (LSP gecikirse boş kalmasın)
    m_outline->setFallbackText(e->toPlainText(), QFileInfo(e->filePath()).suffix());
}

void MainWindow::searchExcludeFocus() {
    showSidePanel(1);
    m_search->focusExclude();
}
