#!/bin/bash
# Direct entry into the reward, then cancel from the long clean book hold.
set -eo pipefail
D=/tmp/mupen64plus-core-master
export LD_LIBRARY_PATH=$D/projects/unix
gcc vi_capture.c -I"$D/src/api" -L"$LD_LIBRARY_PATH" -l:libmupen64plus.so.2 -o /tmp/check
python3 - <<'PY'
import struct
from pathlib import Path
Path('/tmp/controller').write_bytes(b''.join(struct.pack('<I',{10:16|64|256,900:64}.get(i,0)) for i in range(1,3001)))
PY
/tmp/check Twelve-Tales-N64-50.z64 3400
python3 - <<'PY'
import csv,hashlib,numpy as np
from pathlib import Path
v=np.memmap('/tmp/fieldframes',dtype='<u4',mode='r').reshape(-1,28800)
with open('last_timing.csv') as f: rows=[r for r in csv.DictReader(f) if 93984<=int(r['frame'])<=94998]
assert len(v)==len(rows)+11,(len(v),len(rows))
for n,r in enumerate(rows):
 assert hashlib.sha256(v[n+11].byteswap()).hexdigest()==r["image_sha256_be16"],n
# Cancelling a pending draw keeps the VI pointer unchanged. Read display memory.
end=np.memmap('/tmp/vi.bin',dtype='<u4',mode='r').reshape(-1,28800)[-1]
assert end.byteswap().tobytes()==Path("assets.bin").read_bytes()[60160000:60275200]
print(len(rows),'reward and book pictures matched. The B button returned from the clean hold to the gallery.')
PY
