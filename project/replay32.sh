#!/bin/bash
# Replay in a disposable Linux environment. Overwrites the listed /tmp files.
set -eo pipefail
D=/tmp/mupen64plus-core-master
export LD_LIBRARY_PATH=$D/projects/unix
gcc vi_capture.c -I"$D/src/api" -L"$LD_LIBRARY_PATH" -l:libmupen64plus.so.2 -o /tmp/check
sed 's/input_sequence.inc/glen_sequence.inc/' controls.c|gcc -x c - -o /tmp/pad
/tmp/pad >/tmp/controller
LESSON3_LOG=1 /tmp/check Twelve-Tales-N64-39.z64 9972 >/tmp/glen_capture.csv 2>glen_capture.txt
gcc capture.c -o /tmp/cap
gcc -O2 glen_replay.c -o /tmp/glenrep
/tmp/glenrep >/tmp/glenraw 2>glen_schedule.csv
python3 glen_verify.py /tmp/vi.bin /tmp/fieldframes /tmp/glenraw
if [[ $# -ge 1 ]]; then
 python3 glen_map.py "$1" /tmp/vi.bin
 python3 glen_compare.py "$1" /tmp/vi.bin
fi
bash preview32.sh /tmp/cap /tmp/vi.bin
bash screens.sh /tmp/cap /tmp/vi.bin
bash verify_screens32.sh /tmp/cap /tmp/vi.bin
