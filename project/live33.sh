#!/bin/bash
set -eo pipefail
D=/tmp/mupen64plus-core-master
export LD_LIBRARY_PATH=$D/projects/unix
gcc vi_capture.c -I"$D/src/api" -L"$LD_LIBRARY_PATH" -l:libmupen64plus.so.2 -o /tmp/check
rom=Twelve-Tales-N64-43.z64
# Controller 1. C-up + Start at the pier. Move toward the gift, allow
# the fish to cross, jump off the right edge, dive, reset and return.
python3 - <<'PY'
import struct
def word(t):
 if t==10:return 16|2048
 if 14<=t<47:return 8
 if 137<=t<182:return 1|(128 if t==139 else 0)
 if 182<=t<248:return 32|8
 if t==250:return 64|1024
 if t==269:return 16
 return 0
open('/tmp/controller','wb').write(b''.join(struct.pack('<I',word(t)) for t in range(1,2101)))
PY
/tmp/check "$rom" 3070
python3 - <<'PY'
from pathlib import Path
import numpy as np,csv,hashlib
v=np.memmap('/tmp/fieldframes',dtype='<u4',mode='r').reshape(-1,28800)
gallery=Path("assets.bin").read_bytes()[60160000:60275200]
assert np.array_equal(v[11],v[251]),'reset'
assert v[-1].byteswap().tobytes()==gallery
assert len(set(hash(frame.tobytes()) for frame in v[12:250]))>145
print('Pier shortcut, controller movement, reset and return to gallery passed')
PY
# Live entry from the first shot and cancellation into an older route.
python3 - <<'PY'
import struct
def word(t):
 if t==10:return 16|2
 if t==41:return 16
 if t==56:return 32|4096|8192|64
 return 0
open('/tmp/controller','wb').write(b''.join(struct.pack('<I',word(i)) for i in range(1,500)))
PY
sed "s/f==160/f==350/" vi_capture.c|gcc -x c - -I"$D/src/api" -L"$LD_LIBRARY_PATH" -l:libmupen64plus.so.2 -o /tmp/check
BANK_CHECK=1 /tmp/check "$rom" 420
python3 - <<'PY'
from pathlib import Path
import numpy as np
v=np.memmap('/tmp/fieldframes',dtype='<u4',mode='r').reshape(-1,28800)
assert v[11].byteswap().tobytes()==Path("reward.bin").read_bytes()[:115200]
assert v[42].byteswap().tobytes()==Path('assets.bin').read_bytes()[60160000:60275200]
d=np.fromfile('/tmp/decoded30','<u4').byteswap().tobytes()
for name,off in [('field',0),('basin',972800)]:
 raw=Path(name+'.bin').read_bytes()
 assert d[off:off+len(raw)]==raw,name
print('Live gift shortcut, abort, reloaded earlier field and basin matched RDRAM')
PY
# Start at the hilltop and check the complete earlier combat route and
# the first pictures of the transition. No second shortcut is pressed.
sed 's/input_sequence.inc/glen_sequence.inc/' controls.c|gcc -x c - -o /tmp/pad
/tmp/pad >/tmp/controller
/tmp/check "$rom" 10240
python3 - <<'PY'
from pathlib import Path
import numpy as np,csv,hashlib
v=np.memmap('/tmp/fieldframes',dtype='<u4',mode='r').reshape(-1,28800)
with open("glen_timing.csv") as f: previous=list(csv.DictReader(f))
with open("crossing_timing.csv") as f: new=list(csv.DictReader(f))
assert len(previous)==1006 and len(v)>11+len(previous)+24
for i,r in enumerate(previous+new[:24]):
 assert hashlib.sha256(v[i+11].byteswap()).hexdigest()==r["image_sha256_be16"],i
print("All 1006 previous live-rendered training views and first 24 pictures of the connected gift replay matched")
PY
