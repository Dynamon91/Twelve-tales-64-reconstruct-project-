#!/bin/bash
set -eo pipefail
D=/tmp/mupen64plus-core-master
export LD_LIBRARY_PATH=$D/projects/unix
gcc vi_capture.c -I"$D/src/api" -L"$LD_LIBRARY_PATH" -l:libmupen64plus.so.2 -o /tmp/check
rom=Twelve-Tales-N64-40.z64
# C-down + A + Start, forward, jump, sideways, back, reset and return.
python3 - <<'PY'
import struct
def word(t):
 if t==10:return 16|1024|128
 if 14<=t<25:return 2
 if 25<=t<80:return 8|(128 if t==30 else 64 if t==55 else 0)
 if 80<=t<104:return 1
 if 104<=t<149:return 4|2
 if t==150:return 64|1024
 if t==170:return 16
 return 0
open('/tmp/controller','wb').write(b''.join(struct.pack('<I',word(t)) for t in range(1,2101)))
PY
/tmp/check "$rom" 2030
python3 - <<'PY'
from pathlib import Path
import numpy as np,csv,hashlib
v=np.memmap('/tmp/fieldframes',dtype='<u4',mode='r').reshape(-1,28800)
gallery=Path("assets.bin").read_bytes()[60160000:60275200]
assert np.array_equal(v[11],v[151]),'reset'
assert v[-1].byteswap().tobytes()==gallery
assert len(set(hash(frame.tobytes()) for frame in v[12:150]))>75
print('Barn shortcut, controller movement, reset and return to gallery passed')
PY
# A + Start, then walk, jump and reset.
python3 - <<'PY'
import struct
def word(t):
 if t==10:return 16|128
 if 16<=t<40:return 8
 if 42<=t<62:return 128|8
 if t==77:return 64|1024
 if t==97:return 16
 return 0
open('/tmp/controller','wb').write(b''.join(struct.pack('<I',word(t)) for t in range(1,2101)))
PY
/tmp/check "$rom" 1570
python3 - <<'PY'
from pathlib import Path
import numpy as np
v=np.memmap('/tmp/fieldframes',dtype='<u4',mode='r').reshape(-1,28800)
assert np.array_equal(v[11],v[78]),'hill reset'
assert v[-1].byteswap().tobytes()==Path("assets.bin").read_bytes()[60160000:60275200]
assert len(set(hash(frame.tobytes()) for frame in v[12:77]))>32
print('Hill shortcut, movement controls, reset and return to gallery passed')
PY
# Start at the preceding cut and allow the game to cross into the new scene.
sed 's/input_sequence.inc/shoal_sequence.inc/' controls.c|gcc -x c - -o /tmp/pad
/tmp/pad >/tmp/controller
/tmp/check "$rom" 17650
python3 - <<'PY'
from pathlib import Path
import numpy as np,csv,hashlib
v=np.memmap('/tmp/fieldframes',dtype='<u4',mode='r').reshape(-1,28800)
with open("shoal_timing.csv") as f: previous=list(csv.DictReader(f))
with open("last_timing.csv") as f: new=list(csv.DictReader(f))
assert len(previous)==1763 and len(v)>11+len(previous)+24
for i,r in enumerate(previous+new[:24]):
 assert hashlib.sha256(v[i+11].byteswap()).hexdigest()==r["image_sha256_be16"],i
print("All 1763 previous lake views and first 24 pictures of the connected hill replay matched")
PY
python3 - <<'PY'
import numpy as np
v=np.memmap('/tmp/vi.bin',dtype='<u4',mode='r').reshape(-1,28800)
f=np.memmap('/tmp/fieldframes',dtype='<u4',mode='r').reshape(-1,28800)
a,b=11+1763-1,11+1763
def find(pic):
 for i in range(16950,len(v)):
  if np.array_equal(v[i],pic):return i
 raise AssertionError('missing cut')
before=find(f[a]);after=find(f[b])
print('Last lake picture at VI',before,'and hill at VI',after,'gap',after-before)
assert 2<=after-before<=3
PY
