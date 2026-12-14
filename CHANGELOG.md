# Verso Coder — Değişiklik Günlüğü

## 0.4.1 (2026-12-14)
- Minimap satır atlama düzeltmesi.
- İşbirliği: çok dosyalı tabanlar, dosya kilidi, çakışmada yerel yedek.
- Debian paketi (.deb) yayın varlığına eklendi.

## 0.4.0 (2026-12-12)
- 4 yeni dil: Zig, Lua, Elixir, Dart (iskelet, uzantı ve yorum öneki).
- Performans raporu: başlangıç işaretleri, toplam ve yavaş eklenti yükleme süreleri.
- Eklenti mağazasında arama (ad, kimlik, açıklama).

## 0.3.5 (2026-12-09)
- Sade durum çubuğu: ikincil çipler "⋯" menüsünde; tercih kalıcı.
- MainWindow 10 konu bazlı çeviri birimine bölündü; CollabController çıkarıldı.
- LeakWatch ölçümü glibc/ASan altında düzeltildi; 39/39 test (ASan+UBSan dahil).
- Uzun git/clang-format işlemleri asenkron; arayüz donmuyor.
- Include tekrarı ortak başlığa alındı, Qt başlıkları için PCH eklendi.
- Oturumun disk tarafı SessionStore'a ayrıldı.
- Eklenti deposu: 34 eklenti 1.1.0, kayıt doğrulaması ve işlevsel test.
- CI: derleme+test ve ASan/UBSan iş akışları.

## 1.4.0 — Stage 19-22 (2026-09-26)
- Canlı işbirliği (WebSocket host/peer, imleç + metin + terminal paylaşımı)
- Görev zinciri (`dependsOn` topolojik sıra, `${input:}` genişletme, problemMatcher)
- Eklenti API v1 (QJSEngine, `fs.read|fs.write` izinleri, örnek `echo.js`)
- Yeni dosya akışı (20 dil + iskelet + rozetli başlık + dile uygun kayıt)
- İlk-çalıştırma sihirbazı, pano halkası, sekme sabitleme, çoklu imleç satır sonları
- Commit şablonları + amend, AI sohbet MD dışa aktarma, bütçe uyarıları
- Erişilebilirlik (WCAG kontrast) + çeviri kapsama denetimleri
- Tanı raporu dışa aktarma, fabrika ayarları (yedekli), kısayol hile sayfası
- Kullanıcı kılavuzu (`belgeler/kullanim.md`), AppImage + AppData doğrulaması

## 1.3.0 — Stage 15-18
- AI hattı: hayalet tamamlama, satır içi düzenleme, ajan modu, RAG, Ollama pull
- Uzaktan geliştirme: SSH oturumu, uzak gezgin/terminal/LSP/git/debug/tünel
- Editör deneyimi: snippet, katlama, blok seçim, otomatik kapatma, outline,
  yerel geçmiş + zaman çizelgesi, kelime tamamlaması
- Çok köklü çalışma alanı + görünüm profilleri

## 1.0.0 — Stage 1-14
- Editör temeli: oturum, otomatik kaydetme, hızlı açma, split, minimap
- Navigasyon + Git (stage/unstage, diff, branch, stash, TODO tarama)
- AI yükseltme: streaming, bağlam modları, hazır komutlar, ajan düzenlemesi
- Hata ayıklama (GDB/MI) + test gezgini + kapsama + problem eşleştiriciler
- Proje derinliği: .gitignore, çöp kutusu, oturum anlık görüntüleri
