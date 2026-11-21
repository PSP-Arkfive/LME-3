#!/usr/bin/env bash
set -euo pipefail

root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd -P)
workdir=$(mktemp -d "${TMPDIR:-/tmp}/lme-build.XXXXXXXX")
trap 'rm -rf -- "$workdir"' EXIT

mkdir -p "$workdir/source" "$workdir/packages"
tar -C "$root" --exclude=./.git --exclude=./dist --exclude=./.usbdevice-build -cf - . |
    tar -C "$workdir/source" -xf -
cd "$workdir/source"

make libs_latest
cp .usbdevice-build/usbdevice.prx "$workdir/usbdevice.prx"
make -C PSP_TOOLS clean

for firmware in 620 639 661; do
    echo "Building LME for firmware $firmware"
    make clean
    mkdir -p .usbdevice-build
    cp "$workdir/usbdevice.prx" .usbdevice-build/usbdevice.prx
    make -o libs_latest dist "TARGET_FW=$firmware"
    test -s "dist/FLASH${firmware}.LME"
    cp "dist/FLASH${firmware}.LME" "$workdir/packages/"
done

installer=dist/PSP/GAME/LMEINSTALLER
test -s "$installer/EBOOT.PBP"
test -s "$installer/usbdevice.prx"
mkdir -p "$root/dist/PSP/GAME/LMEINSTALLER"
cp "$installer/EBOOT.PBP" "$installer/usbdevice.prx" "$root/dist/PSP/GAME/LMEINSTALLER/"
for firmware in 620 639 661; do
    package="FLASH${firmware}.LME"
    cp "$workdir/packages/$package" "$root/dist/$package"
    cp "$workdir/packages/$package" "$root/dist/PSP/GAME/LMEINSTALLER/$package"
done
echo "LME packages written to $root/dist"
