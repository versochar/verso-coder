#!/usr/bin/env bash
# Surum yayinlama: VERSION'dan etiket uretir ve GitHub release is akisini tetikler.
# Kullanim: tools/release.sh [--dry-run]
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"
KURU=0
[[ "${1:-}" == "--dry-run" ]] && KURU=1

V="$(tr -d '[:space:]' < VERSION)"
[[ "$V" =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]] || { echo "VERSION gecersiz: '$V'"; exit 1; }
TAG="v$V"

echo "==> Surum tutarliligi ($V)"
cmake -P tools/check-version.cmake

if [[ -n "$(git status --porcelain)" ]]; then
    echo "!! Calisma agaci temiz degil; once commit et."
    git status --short
    exit 1
fi
if git rev-parse -q --verify "refs/tags/$TAG" >/dev/null; then
    echo "!! Etiket zaten var: $TAG"
    echo "   Yeniden yayinlamak icin: git tag -f $TAG && git push -f origin $TAG"
    exit 1
fi

echo "==> Etiket: $TAG ($(git rev-parse --short HEAD))"
if [[ $KURU -eq 1 ]]; then
    echo "(kuru calistirma: etiket olusturulmadi)"
    exit 0
fi
git tag -a "$TAG" -m "Verso Coder $V"
git push origin "$TAG"
echo "==> Gonderildi. GitHub Actions 'release' is akisi AppImage/Windows paketlerini uretecek."
echo "    https://github.com/versochar/verso-coder/releases/tag/$TAG"
