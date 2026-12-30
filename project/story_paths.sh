#!/bin/bash
set -eu
D=/tmp/mupen64plus-core-master
export LD_LIBRARY_PATH=$D/projects/unix
gcc vi_capture.c -I"$D/src/api" -L"$LD_LIBRARY_PATH" -l:libmupen64plus.so.2 -o /tmp/check
rom=Twelve-Tales-N64-38.z64
# Confirm that the original Lesson 3 quit reaches the extended opening.
sed 's/input_sequence.inc/lesson3_sequence.inc/' controls.c |gcc -x c - -o /tmp/lesson3pad
/tmp/lesson3pad >/tmp/controller
/tmp/check "$rom" 2680
python3 restart_check.py /tmp/vi.bin
# Cycle to Berri, back to Conker, then cancel to the first gallery item.
python3 - <<'PY'
import struct
open('/tmp/controller','wb').write(b''.join(struct.pack('<I',{10:8192|16,19:1,39:2,51:64}.get(i,0)) for i in range(1,1000)))
PY
/tmp/check "$rom" 230
python3 - <<'PY'
import numpy as np
from pathlib import Path
v=np.fromfile('/tmp/fieldframes','<u4').byteswap().reshape(-1,28800)
book=Path('arrival.bin').read_bytes()[115200:230400]
assert v[12].tobytes()==book
assert np.array_equal(v[11],v[13])
assert v[14].tobytes()==Path("assets.bin").read_bytes()[60160000:60275200]
print("Book right, left, B to gallery passed")
PY
python3 - <<'PY'
import struct
open('/tmp/controller','wb').write(b''.join(struct.pack('<I',{10:8192|16,19:1,26:128}.get(i,0)) for i in range(1,1000)))
PY
/tmp/check "$rom" 2520
python3 - <<'PY'
import numpy as np
from pathlib import Path
v=np.fromfile('/tmp/fieldframes','<u4').byteswap().reshape(-1,28800)
b=Path("arrival.bin").read_bytes()
assert v[12].tobytes()==b[115200:230400]
for i in range(160):
 off=230400+i*19648
 pal=np.frombuffer(b,dtype='>u2',offset=off,count=256)
 pix=np.frombuffer(b,dtype='u1',offset=off+512,count=19136).reshape(104,184)
 frame=pal[pix[(np.arange(180)*104//180)[:,None],(np.arange(320)*23//40)[None,:]]].astype('>u2').tobytes()
 assert v[i+13].tobytes()==frame,i
assert len(v)>173 and not np.array_equal(v[172],v[173])
print("Right and A entered Berri’s earlier introduction, 160/160 matched, followed by field display")
PY
