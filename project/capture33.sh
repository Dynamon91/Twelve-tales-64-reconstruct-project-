#!/bin/bash
set -eo pipefail
D=/tmp/mupen64plus-core-master
export LD_LIBRARY_PATH=$D/projects/unix
gcc vi_capture.c -I"$D/src/api" -L"$LD_LIBRARY_PATH" -l:libmupen64plus.so.2 -o /tmp/check
gcc controls.c -o /tmp/pad
/tmp/pad >/tmp/controller
LESSON3_LOG=1 /tmp/check Twelve-Tales-N64-47.z64 8051 >/tmp/crossing_capture.csv 2>crossing_capture.txt
wc -c /tmp/fieldframes /tmp/vi.bin
