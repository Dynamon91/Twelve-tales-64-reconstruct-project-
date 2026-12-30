#!/bin/bash
# Fixed /tmp filenames are for an isolated test environment.
set -eo pipefail
gcc -O2 shoal_replay.c -o /tmp/cr34
/tmp/cr34 >/tmp/series34
bash capture34.sh
python3 shoal_verify.py /tmp/vi.bin /tmp/fieldframes /tmp/series34 |tee shoal_verification.txt
if [[ $# -ge 1 ]]; then
 python3 shoal_map.py "$1" /tmp/vi.bin
 python3 shoal_compare.py "$1" /tmp/vi.bin
fi
if [[ $# -ge 1 ]]; then python3 shoal_report.py; fi
gcc capture.c -o /tmp/cap
bash preview34.sh /tmp/cap /tmp/vi.bin
bash screens34.sh /tmp/cap /tmp/vi.bin
bash verify_screens34.sh /tmp/cap /tmp/vi.bin
