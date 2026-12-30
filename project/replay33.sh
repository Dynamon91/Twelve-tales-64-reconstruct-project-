#!/bin/bash
# Fixed /tmp filenames are for an isolated test environment.
set -eo pipefail
gcc -O2 crossing_replay.c -o /tmp/cr33
/tmp/cr33 >/tmp/series33
bash capture33.sh
python3 crossing_verify.py /tmp/vi.bin /tmp/fieldframes /tmp/series33 |tee crossing_verification.txt
if [[ $# -ge 1 ]]; then
 python3 crossing_map.py "$1" /tmp/vi.bin
 python3 crossing_compare.py "$1" /tmp/vi.bin
fi
gcc capture.c -o /tmp/cap
bash preview33.sh /tmp/cap /tmp/vi.bin
bash screens33.sh /tmp/cap /tmp/vi.bin
bash verify_screens33.sh /tmp/cap /tmp/vi.bin
