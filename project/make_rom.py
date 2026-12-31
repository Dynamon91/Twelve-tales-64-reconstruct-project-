from pathlib import Path
import struct
r=bytearray(64<<20)
def put(offset,b,size):
 assert len(b)<=size
 r[offset:offset+len(b)]=b
put(0,Path('ipl3_compat.z64').read_bytes(),4096)
put(0x20,b'TWELVE TALES TEST   ',20)
put(0x3b,b'NTEE\x00',5)
put(0x1000,Path('player.bin').read_bytes(),0x3f000)
put(0x40000,Path('lower.bin').read_bytes(),0xb4000)
put(0xf4000,Path('loft_materials.bin').read_bytes(),0xc000)
a=Path('packed.bin').read_bytes()
assert len(a)<=0x3f00000
put(1<<20,a,63<<20)
Path('Twelve-Tales-N64-50.z64').write_bytes(r)
