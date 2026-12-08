#!/usr/bin/env bash
# Builds both sysmodules into sd/ (copy its contents to the root of the SD card).
set -euo pipefail
cd "$(dirname "$0")"
export DEVKITPRO="${DEVKITPRO:-E:/tools/devkitPro}"
CC="$DEVKITPRO/devkitA64/bin/aarch64-none-elf-gcc"
T="$DEVKITPRO/tools/bin"
ARCH="-march=armv8-a+crc+crypto -mtune=cortex-a57 -mtp=soft -fPIE"
CORE=4200000000074C00
TOGGLE=4200000000074C01

rm -rf build sd
build() { # name program_id
    mkdir -p "build/$1/exefs" "sd/atmosphere/contents/$2"
    "$CC" -Wall -Werror -O2 -ffunction-sections $ARCH -D__SWITCH__ -I"$DEVKITPRO/libnx/include" \
        -specs="$DEVKITPRO/libnx/switch.specs" -L"$DEVKITPRO/libnx/lib" \
        "src/$1.c" -lnx -o "build/$1/$1.elf"
    "$T/elf2nso" "build/$1/$1.elf" "build/$1/exefs/main"
    "$T/npdmtool" "$1.json" "build/$1/exefs/main.npdm"
    "$T/build_pfs0" "build/$1/exefs" "sd/atmosphere/contents/$2/exefs.nsp"
}
build core   $CORE
build toggle $TOGGLE

# core: always starts at boot, hidden from Ultrahand (no toolbox.json) so it can't be killed by accident
mkdir -p "sd/atmosphere/contents/$CORE/flags" && : > "sd/atmosphere/contents/$CORE/flags/boot2.flag"
# toggle: the entry Ultrahand lists; running = touch screen off
printf '{\n    "name": "Touch Screen Off",\n    "tid": "%s",\n    "requires_reboot": false\n}\n' "$TOGGLE" \
    > "sd/atmosphere/contents/$TOGGLE/toolbox.json"
find sd -type f
