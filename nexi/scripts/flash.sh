#!/usr/bin/env bash
# Flash Debug/nexi.elf over the Nucleo's on-board ST-Link, using the
# STM32_Programmer_CLI bundled with STM32CubeIDE. Close any CubeIDE debug
# session first; only one program can use the ST-Link at a time.
set -euo pipefail

CUBEIDE="${CUBEIDE:-$HOME/tool/stm32cubeide_2.2.0}"
PROJ_DIR="$(cd "$(dirname "$0")/.." && pwd)"
ELF="$PROJ_DIR/Debug/nexi.elf"

CLI=$(ls -d "$CUBEIDE"/plugins/*cubeprogrammer.linux64*/tools/bin/STM32_Programmer_CLI 2>/dev/null | head -1)
if [ -z "$CLI" ]; then
    echo "STM32_Programmer_CLI not found inside $CUBEIDE" >&2
    exit 1
fi
if [ ! -f "$ELF" ]; then
    echo "$ELF not found, run scripts/build.sh first" >&2
    exit 1
fi

"$CLI" -c port=SWD mode=UR -w "$ELF" -v -rst
