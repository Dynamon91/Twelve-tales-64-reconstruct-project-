#!/bin/bash
# Use a disposable working environment as in replay31.sh.
set -eu
D=/tmp/mupen64plus-core-master
export LD_LIBRARY_PATH=$D/projects/unix
gcc vi_capture.c -I"$D/src/api" -L"$LD_LIBRARY_PATH" -l:libmupen64plus.so.2 -o /tmp/check
rom=Twelve-Tales-N64-45.z64
for pair in shore:2 stomp:8 duo:1 canal:4 brook:16 basin:64 lesson3:128;do
 bank=${pair%:*}
 key=${pair#*:}
 python3 - "$key" <<'PY'
import struct,sys
# C and D-pad mapping in the host emulator. Shore uses D-left.
buttons={2:2,8:2048,1:256,4:512,16:1024,64:64,128:128}
open('/tmp/controller','wb').write(b'\0'*36+struct.pack('<I',32|4096|8192|buttons[int(sys.argv[1])])+bytes(4000))
PY
 BANK_CHECK=1 /tmp/check "$rom" 170
 python3 - "$bank" <<'PY'
import numpy as np,sys
from pathlib import Path
d=np.fromfile('/tmp/decoded30','<u4').byteswap().tobytes()
for name,off in [('field',0),(sys.argv[1],972800)]:
 raw=Path(name+'.bin').read_bytes()
 assert d[off:off+len(raw)]==raw,name
 print(name,len(raw),'bytes match RDRAM')
PY
done
python3 - <<'PY'
import struct
open('/tmp/controller','wb').write(b''.join(struct.pack('<I', (128 if i<575 else 1) if 525<=i<625 and i%2 else {626:64,628:2,630:16}.get(i,0)) for i in range(1,800)))
PY
/tmp/check "$rom" 1600
python3 verify_buffers.py /tmp/fieldframes /tmp/audioTest
gcc pursuit_controls.c -o /tmp/pad
/tmp/pad >/tmp/controller
/tmp/check "$rom" 2600
python3 verify_pool.py /tmp/vi.bin >pool_vi.txt
python3 verify_pool.py /tmp/fieldframes >pool_checks.txt
tail -1 pool_vi.txt
