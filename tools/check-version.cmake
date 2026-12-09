# VERSION dosyasi ile belgelerdeki surumlerin tutarliligini denetler.
# Kullanim: cmake -P tools/check-version.cmake
file(READ "${CMAKE_CURRENT_LIST_DIR}/../VERSION" _raw)
string(STRIP "${_raw}" V)
if(NOT V MATCHES "^[0-9]+\\.[0-9]+\\.[0-9]+$")
    message(FATAL_ERROR "VERSION gecersiz: '${V}' (X.Y.Z olmali)")
endif()
string(REPLACE "." "\\." VR "${V}")
set(_root "${CMAKE_CURRENT_LIST_DIR}/..")

function(_b
 dosya kalip aciklama)
    if(NOT EXISTS "${_root}/${dosya}")
        message(FATAL_ERROR "${dosya} yok")
    endif()
    file(READ "${_root}/${dosya}" _s)
    if(NOT _s MATCHES "${kalip}")
        message(FATAL_ERROR "${dosya}: ${aciklama} (beklenen surum: ${V})")
    endif()
endfunction()

_b("README.md" "Sürüm ${VR}" "sürüm satiri güncel degil")
_b("CHANGELOG.md" "## ${VR}" "en ust degisiklik girdisi güncel degil")
_b("packaging/aur/PKGBUILD" "pkgver=${VR}" "pkgver güncel degil")
_b("packaging/aur/.SRCINFO" "pkgver = ${VR}" "pkgver güncel degil")
_b("packaging/verso-coder.appdata.xml" "<release version=\"${VR}\"" "en yeni sürüm girdisi yok")
_b("packaging/io.verso.Coder.appdata.xml" "<release version=\"${VR}\"" "en yeni sürüm girdisi yok")
_b("src/core/AboutInfo.cpp" "\"${VR}\\\\n\"" "Hakkinda sürüm geçmisi güncel degil")

message(STATUS "sürüm tutarli: ${V}")
