#!/bin/bash
set -eo pipefail
D=/tmp/mupen64plus-core-master
export LD_LIBRARY_PATH=$D/projects/unix
gcc vi_capture.c -I"$D/src/api" -L"$LD_LIBRARY_PATH" -l:libmupen64plus.so.2 -o /tmp/check
rom=Twelve-Tales-N64-45.z64
gcc -O2 glen_replay.c -o /tmp/glenrep
/tmp/glenrep >/tmp/glenraw 2>glen_schedule.csv
# D-pad up and Start shortcut, walk, jump, continue, reset and exit.
python3 - <<'PY'
import struct
open('/tmp/controller','wb').write(b''.join(struct.pack('<I',{10:16|8,35:128|8,156:64|1024,189:16}.get(i,8 if 14<=i<95 else 0)) for i in range(1,2010)))
PY
/tmp/check "$rom" 2600
python3 - <<'PY'
from pathlib import Path
import numpy as np
v=np.memmap('/tmp/fieldframes',dtype='<u4',mode='r').reshape(-1,28800)
first=np.fromfile('/tmp/glenraw','<u2',57600).astype('>u2').tobytes()
gallery=Path("assets.bin").read_bytes()[60160000:60275200]
assert v[11].byteswap().tobytes()==first
assert any(frame.byteswap().tobytes()==first for frame in v[120:])
assert v[-1].byteswap().tobytes()==gallery
assert len(set(hash(frame.tobytes()) for frame in v[12:120]))>60
print("Emulator live route, movement, reset and exit to gallery passed")
PY
# Original story path. Verify all images from the previous build before entering the glen.
sed 's/input_sequence.inc/story_sequence.inc/' controls.c|gcc -x c - -o /tmp/pad
/tmp/pad >/tmp/controller
/tmp/check "$rom" 4080
python3 - <<'PY'
import csv,hashlib
import numpy as np
v=np.memmap('/tmp/fieldframes',dtype='<u4',mode='r').reshape(-1,28800)
with open("story_timing.csv") as f: rows=list(csv.DictReader(f))
assert len(rows)==803
for i,r in enumerate(rows):
 assert hashlib.sha256(v[i+11].byteswap()).hexdigest()==r['image_sha256_be16'],i
first=np.fromfile('/tmp/glenraw','<u2',57600).astype('>u2').tobytes()
assert v[814].byteswap().tobytes()==first
print("All 803 returning intro and hill images matched, followed by glen entry")
PY
