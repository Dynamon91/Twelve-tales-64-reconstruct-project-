#!/bin/bash
# Fixed /tmp filenames are for an isolated test environment.
set -eo pipefail
gcc -O2 last_replay.c -o /tmp/cr35
/tmp/cr35 >/tmp/series35
bash capture35.sh
python3 last_verify.py /tmp/vi.bin /tmp/fieldframes /tmp/series35 |tee last_verification.txt
if [[ $# -ge 1 ]]; then
 python3 last_map.py "$1" /tmp/vi.bin
 python3 last_compare.py "$1" /tmp/vi.bin
fi
if [[ $# -ge 1 ]]; then python3 last_report.py; fi
python3 last_protection.py /tmp/vi.bin
gcc capture.c -o /tmp/cap
bash preview35.sh /tmp/cap /tmp/vi.bin
bash screens35.sh /tmp/cap /tmp/vi.bin
bash verify_screens35.sh /tmp/cap /tmp/vi.bin
