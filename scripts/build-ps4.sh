#!/usr/bin/env bash
# Builds eboot.bin and a PKG with the OpenOrbis toolchain (Linux).
set -euo pipefail
cd "$(dirname "$0")/.."
ROOT="$PWD"
: "${OO_PS4_TOOLCHAIN:?set OO_PS4_TOOLCHAIN to the OpenOrbis SDK directory}"
OO="$OO_PS4_TOOLCHAIN"
BIN="$OO/bin/linux"
tool() { command -v "$1" || find "$OO" /usr /opt -type f -name "$1*" -perm -u+x -print -quit | grep . || { echo "Tool $1 tidak ditemukan" >&2; ls -R "$OO/bin" >&2; return 1; }; }
export DOTNET_SYSTEM_GLOBALIZATION_INVARIANT=1

TITLE="OrbisRoblox Stage 1"
TITLE_ID="ORBX00001"
CONTENT_ID="IV0000-${TITLE_ID}_00-ORBISROBLOX00000"

OUT="$ROOT/build-ps4"
rm -rf "$OUT" "$ROOT/dist"
mkdir -p "$OUT/obj" "$OUT/sce_sys/about" "$OUT/sce_module" "$ROOT/dist"

CXXFLAGS=(--target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -std=gnu++20 -D_BSD_SOURCE
    -O2 -Wall -Wextra -isysroot "$OO"
    -isystem "$OO/include/c++/v1" -isystem "$OO/include"
    -I"$ROOT/include" -I"$ROOT/platform/orbis")

OBJS=()
for src in platform/orbis/main.cpp platform/orbis/log.cpp src/telemetry.cpp; do
    obj="$OUT/obj/$(basename "${src%.cpp}").o"
    [[ "$src" == platform/* ]] && obj="$OUT/obj/orbis_$(basename "${src%.cpp}").o"
    clang++ "${CXXFLAGS[@]}" -c "$src" -o "$obj"
    OBJS+=("$obj")
done

ld.lld -m elf_x86_64 -pie --eh-frame-hdr --script "$OO/link.x" -L"$OO/lib" \
    "$OO/lib/crt1.o" "${OBJS[@]}" -lc -lkernel -lc++ -o "$OUT/orbisroblox.elf"

cd "$OUT"
"$(tool create-fself)" -in=orbisroblox.elf -out=orbisroblox.oelf \
    --eboot eboot.bin --paid 0x3800000000000011

# Runtime modules required inside the PKG, taken from the SDK samples.
copy_from_sdk() {
    local found
    found="$(find "$OO" -type f -name "$1" -print -quit)"
    [[ -n "$found" ]] || { echo "Missing $1 in $OO" >&2; exit 1; }
    cp "$found" "$2"
}
copy_from_sdk right.sprx sce_sys/about/right.sprx
copy_from_sdk libc.prx sce_module/libc.prx
copy_from_sdk libSceFios2.prx sce_module/libSceFios2.prx
copy_from_sdk icon0.png sce_sys/icon0.png

SFO=sce_sys/param.sfo
"$(tool PkgTool.Core)" sfo_new "$SFO"
set_sfo() { "$(tool PkgTool.Core)" sfo_setentry "$SFO" "$1" --type "$2" --maxsize "$3" --value "$4"; }
set_sfo APP_TYPE Integer 4 1
set_sfo APP_VER Utf8 8 "01.00"
set_sfo ATTRIBUTE Integer 4 0
set_sfo CATEGORY Utf8 4 "gd"
set_sfo CONTENT_ID Utf8 48 "$CONTENT_ID"
set_sfo DOWNLOAD_DATA_SIZE Integer 4 0
set_sfo SYSTEM_VER Integer 4 0
set_sfo TITLE Utf8 128 "$TITLE"
set_sfo TITLE_ID Utf8 12 "$TITLE_ID"
set_sfo VERSION Utf8 8 "01.00"

"$(tool create-gp4)" -out pkg.gp4 --content-id="$CONTENT_ID" --files \
    "eboot.bin sce_sys/about/right.sprx sce_sys/param.sfo sce_sys/icon0.png sce_module/libc.prx sce_module/libSceFios2.prx"
"$(tool PkgTool.Core)" pkg_build pkg.gp4 "$ROOT/dist"

cp eboot.bin "$ROOT/dist/"
echo "Done:"; ls -l "$ROOT/dist"
