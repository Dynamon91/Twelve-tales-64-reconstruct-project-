#!/bin/sh
set -eu
exec 9>.build.lock
flock 9
python3 layout.py
CC=${CC:-mips-linux-gnu-gcc-14}
OBJCOPY=${OBJCOPY:-mips-linux-gnu-objcopy}
"$CC" -EB -march=vr4300 -mtune=vr4300 -mabi=32 -G0 -mno-abicalls -fno-pic -fno-pie -no-pie -ffreestanding -fno-stack-protector -nostdlib -static -Os -fno-strict-aliasing -Wall -Wextra -Wl,-T,n64.ld,--build-id=none boot.S player.c -o player.elf
"$OBJCOPY" -O binary --remove-section=.loft player.elf player.bin
"$OBJCOPY" -O binary --only-section=.loft player.elf loft_materials.bin
python3 make_rom.py
