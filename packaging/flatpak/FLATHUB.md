# Flathub'a Gönderme

Hazır dosyalar: `io.verso.Coder.yml` ve `flathub.json`.
Manifest, `9c5f29d` commit'ine sabitlenmiştir (kaynak depo: verso-coder).

## Ön koşullar
- GitHub hesabı (versochar) ve Flathub için aynı hesap.
- App ID `io.verso.Coder` Flathub'da boş (kontrol edildi: 404).

## Adımlar
1. `flathub/flathub` deposunu çatalla (fork).
2. Varsayılan dal yerine **`new-pr`** dalından yeni bir dal aç:
   `git checkout -b io.verso.Coder origin/new-pr`
3. Bu dizindeki iki dosyayı dalın **köküne** kopyala:
   - `io.verso.Coder.yml`
   - `flathub.json`
4. Commit'le ve `flathub/flathub` deposuna `new-pr` hedefli bir PR aç.
   Başlık: `Add io.verso.Coder`.
5. Flathub botu manifesti derler. Hata gelirse aynı dalda düzeltip push et;
   PR otomatik yeniden denenir.
6. İnceleme onaylanınca uygulama Flathub'da yayınlanır ve
   `flatpak install flathub io.verso.Coder` ile kurulabilir.

## Neden bu ayarlar?
- `org.kde.Platform 6.11`: Flathub EOL runtime kabul etmez (6.7 destek dışı).
- `--filesystem=home`: editörün proje dosyalarına erişimi için.
- `only-arches: x86_64`: release hattının doğrulandığı mimari.
- Hunspell, SDK'da hazır olmadığı için modül olarak derleniyor.

## Yerel deneme
```bash
flatpak-builder --force-clean --install-deps-from=flathub build-dir io.verso.Coder.yml
flatpak-builder --run build-dir io.verso.Coder.yml sh -c 'QT_QPA_PLATFORM=offscreen verso-coder --version'
```
