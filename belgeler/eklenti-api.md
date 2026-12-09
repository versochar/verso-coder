# Verso Coder — Eklenti API v2 Kılavuzu

Eklentiler, eklenti klasöründeki (`Dosya → Eklentiler Klasörünü Aç`) `.js`
dosyalarıdır. Her dosya bir eklentidir; QJSEngine ile çalışır.

## Başlık manifesti

```js
// @name Selam Durumu
// @version 1.0.0
// @description Ne yaptığı (isteğe bağlı)
// @permission ui, fs.write
```

İzinler: `fs.read`, `fs.write`, `events`, `ui`, `net` (`fetch` için). İzinsiz çağrı engellenir ve
Teşhis → Eklentiler sekmesine düşer. İzinler yönetici diyaloğundan
kısıtlanabilir (`plugin/perms/<id>` geçersiz kılma).

## `verso` nesnesi

| Çağrı | İzin | Açıklama |
|---|---|---|
| `log(mesaj)` | — | Günlük + durum çubuğu |
| `registerCommand(id, başlık, fn)` | — | `plugin.<eklenti>.<id>` komutu (`callCommand(arg)` ile tetiklenir) |
| `readFile(yol)` / `writeFile(yol, metin)` | `fs.read` / `fs.write` | Dosya erişimi |
| `onEvent(ad, fn)` | `events` | `save`, `open`, `startup`, `language` (arg: yol) |
| `showStatus(metin, ms)` | `ui` | Durum çubuğu (ms sonra temizlenir) |
| `quickPick(dizi, ipucu)` | `ui` | Listeden seç (JS dizisi, JSON ya da satırlı metin) |
| `inputBox(soru, varsayılan)` | `ui` | Metin sor |
| `sendTerminal(metin)` | `ui` | Terminal kabuğuna gönder |
| `fetch(url, ms)` | `net` | HTTP GET (eşzamanlı, en çok 1 MB) |
| `reportProblems(json)` | `ui` | `[{file, line, message}]` → Sorunlar paneli |
| `registerView(id, başlık, fn)` | `ui` | `fn()` HTML döndürür, paletten açılır |
| `registerTheme(ad, json)` | `ui` | Tema JSON'u içe aktarılır |
| `registerKeybinding(komutId, tuş)` | `ui` | Çakışmasızsa atanır |
| `execCommand(komutId)` | `ui` | Editör komutunu çalıştır |
| `get/setGlobalState(k, v)` | — | Eklentiye özel kalıcı alan |
| `get/setWorkspaceState(k, v)` | — | Proje başına alan |
| `get/setConfig(k, v)` | — | Yönetici diyaloğundan düzenlenebilir ayar |
| `setTimeout(fn, ms)` / `setInterval(fn, ms)` → id | — | Zamanlayıcı (id ile `clearTimer(id)`); unload'da ölür |
| `copyText(metin)` / `pasteText()` | `ui` | Sistem panosu (başsız ortamda boş) |
| `listDir(yol)` | `fs.read` | Kök kapsamlı dizin listesi (JSON: `[{name, dir, size}]`) |

## Güvenlik

- İlk yüklemede dosya mühürlenir (sha256); değişirse uyarı verilir.
- Hata yapan eklenti 3 hatada **karantinaya** alınır (yönetciden kaldırılır).
- Güvenilmez çalışma alanında eklentiler hiç yüklenmez.

## Örnekler

`resources/plugins/`: `echo.js` (v1), `selam.js` (durum + giriş + sayaç),
`notal.js` (quickPick + dosya + görünüm). İlk açılışta klasöre kopyalanırlar.

## Kayıttaki eklentiler (34)

Resmi kayıt: `github.com/versochar/verso-coder-plugins`. Güncel açıklama ve
izinler kayıttaki `index.json` dosyasındadır; kısa özet (tümü 1.1.0):

| Eklenti | Kimlik | Ne yapar | İzinler |
|---|---|---|---|
| Boşluk Temizleyici | `bosluktemiz` | Sondaki boşlukları temizler; Markdown satır sonlarını korur, kaydetmede otomatik. | events, fs.read, fs.write, ui |
| Çeviri | `ceviri` | EN↔TR çeviri: uzun metni parçalar, önbellekler, kota hatasını açıklar. | net, ui |
| C Header Guard | `cheader` | Başlığa #ifndef muhafızı ya da #pragma once ekler; önizleme sunar. | fs.read, fs.write, ui |
| C++ Modernleştirici | `cppmodern` | NULL→nullptr, typedef→using, throw()→noexcept; dizgi/yorumlara dokunmaz. | fs.read, fs.write, ui |
| CSS Renk Değişkeni | `cssrenk` | CSS renklerini :root değişkenine çıkarır; yorumları ve #id seçicilerini korur. | fs.read, fs.write, ui |
| CSV Tablo | `csv` | CSV tablo: RFC 4180, otomatik ayırıcı, büyük dosya sınırı ve sayı hizalaması. | fs.read, ui |
| Echo | `echo` | En küçük örnek eklenti: mesajı biçimleyip döndürür. | ui |
| Git Hızlı Komut | `githizli` | Git komutları: durum, log, dal, stash, dosya farkı/blame; risklide onay ister. | ui |
| Gitignore Üretici | `gitignore` | Dile göre .gitignore üretir; ağ yoksa yerel yedek şablon, mevcuda ekleme seçeneği. | fs.write, net, ui, fs.read |
| Hava Durumu | `hava` | 5 günlük hava durumu: şehir listesi, 10 dk önbellek, tablo görünümü. | net, ui |
| HTML Araçları | `html` | HTML etiket denetimi (script/style atlanır) + HTML5 iskelet + rapor görünümü. | fs.read, fs.write, ui |
| Import Düzenleyici | `importlar` | Import sıralayıcı: Python stdlib/üçüncü taraf/yerel grupları, JS göreli ayrımı. | fs.read, fs.write, ui |
| Java Getter Setter | `javags` | Java getter/setter üretici: var olanı atlar, final alanlara setter yazmaz. | fs.read, fs.write, ui |
| JS Arrow Dönüştürücü | `jsarrow` | Anonim function→ok işlevi; this/arguments kullananlar korunur, önizleme sunar. | fs.read, fs.write, ui |
| JSON Bakımı | `json` | JSON doğrula/düzenle/küçült/sırala + satır-sütunlu hata ve renkli ağaç görünümü. | fs.read, fs.write, ui |
| JS var Dönüştürücü | `jsvar` | var→const/let: kapsam içinde yeniden atamayı izler, yorum/dizgileri atlar. | fs.read, fs.write, ui |
| Karmaşıklık Ölçer | `karmasiklik` | Çok dilli siklotomik karmaşıklık; işlev bazında skor, risk ve iç içe derinlik. | fs.read, ui |
| Kelime Sayacı | `kelime` | Kelime/satır/paragraf/tekil kelime/karakter ve tahmini okuma süresi. | fs.read, ui |
| Kod Sayacı | `kodsay` | Kod istatistiği: kod/yorum/boş, işlev/sınıf, blok yorum ve Python üçlü dizgi. | fs.read, ui |
| Log Avcısı | `logavcisi` | Çok dilli debug artıklarını bulur, onayla siler; yorum satırlarını saymaz. | fs.read, fs.write, ui |
| Lorem Üretici | `lorem` | Lorem üretici: klasik/Türkçe/yazılım sözlükleri, paragraf ya da cümle. | fs.read, fs.write, ui |
| Markdown Önizleme | `md` | Markdown önizleme: başlık, tablo, kod, alıntı, görev listesi, güvenli bağlantı. | fs.read, ui |
| Model Üretici | `modeluret` | JSON→C++/Python/TS/Go model; iç içe dizi/nesne/null, kaynağı ezmez. | fs.read, fs.write, ui |
| Hızlı Not | `notal` | Hızlı not: Markdown dosyasına tür+tarih ekler, yol ayarlanabilir, tablo görünümü. | fs.read, fs.write, ui |
| Çalışma Alanı Notları | `notlar` | Çalışma alanı notları: ekle/düzenle/sil/tamamla/ara/dışa aktar; JSON saklama. | ui, fs.write |
| Pastel Temalar | `pastel` | 6 pastel tema (koyu, açık, kontrast, deniz, orman, gün batımı). | ui |
| Python Docstring | `pydoc` | Python docstring: eksikleri bulur, tip ve argümanlarla Google-stili iskelet ekler. | fs.read, fs.write, ui |
| Python f-string | `pyfstring` | % ve .format() → f-string; biçim belirteçleri çevrilir, önizleme sunar. | fs.read, fs.write, ui |
| Regex Deneme | `regex` | Regex tahtası: bayraklar, vurgulu görünüm, değiştirme önizlemesi. | ui |
| REST İstemcisi | `rest` | GET isteği: JSON güzelleştirme, son yanıtı önbelleğe alıp görünümde açar. | net, ui |
| Selam Durumu | `selam` | Örnek eklenti: saate göre selam, kalıcı sayaç, sıfırlama ve görünüm. | ui |
| Snippet Kitaplığı | `snippet` | Snippet kitaplığı: kaydet/listele/ekle/sil/düzenle/ara/dışa aktar + görünüm. | fs.read, fs.write, ui |
| TODO Paneli | `todo` | TODO/FIXME/HACK/BUG/NOTE tarar; proje çapında tarama, Problems ve panel görünümü. | events, fs.read, ui |
| Web Önizleme | `webizle` | HTML önizleme: göreli CSS/JS ve @import içeriklerini özyinelemeli gömer. | fs.read, ui |

İşlevsel test: kayıt deposundaki `tools/qjs_check` (QJSEngine + sahte `verso`
API'si) her eklentiyi yükler, temel komut ve görünüm senaryolarını çalıştırır;
CI'da `tools/validate.py` ile birlikte koşar. Uygulamanın kendi örnek
eklentileri ayrıca `tests/test_plugins.cpp` ve `tests/test_plugins2.cpp` ile
denetlenir.

## Mağaza (kayıt deposu)

Resmi kayıt: `github.com/versochar/verso-coder-plugins` (git reposu).
Kökteki `index.json` listeler, `plugins/<kimlik>/plugin.js` tek dosyalık
eklentiyi verir. Uygulama içinden `Eklentiler → Mağaza`:

- Yenile → kayıt okunur (çevrimdışıysa hata verir, sessiz geçmez).
- Kur/Güncelle → izin listesi onaya sunulur, dosya iner, başlıktaki
  `@version` listedekiyle uyuşmazsa kurulum durur.
- Güncelleme rozeti: kayıt sürümü kurulu sürümden yeniyse listede görünür.
- Kayıt adresi değiştirilebilir: `plugin/registry` ayarı ya da
  `VERSO_PLUGIN_REGISTRY` ortam değişkeni (kurumsal ayna için).
- Ağ işlemleri eşzamansızdır (arayüz donmaz); son başarılı liste
  önbelleğe alınır, çevrimdışıyken önbellek gösterilir.

Eklenti ekleme: `packaging/plugins/publish.sh` (`--check` doğrular,
varsayılan yayınlar, `--unpublish` kayıttan çıkarır). Kural: `@name` +
`@version` başlığı zorunlu, yalnız bilinen izinler, en az izin ilkesi.
