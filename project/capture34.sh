#!/bin/bash
set -eo pipefail
D=/tmp/mupen64plus-core-master
export LD_LIBRARY_PATH=$D/projects/unix
gcc vi_capture.c -I"$D/src/api" -L"$LD_LIBRARY_PATH" -l:libmupen64plus.so.2 -o /tmp/check
sed "s/input_sequence.inc/shoal_sequence.inc/" controls.c|gcc -x c - -o /tmp/pad
/tmp/pad >/tmp/controller
LESSON3_LOG=1 /tmp/check Twelve-Tales-N64-43.z64 17700 >/tmp/shoal_capture.csv 2>shoal_capture.txt
wc -c /tmp/fieldframes /tmp/vi.bin
