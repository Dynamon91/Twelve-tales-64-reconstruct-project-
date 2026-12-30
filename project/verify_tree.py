"""Decode the indexed tree bank independently and compare with RDRAM."""
import numpy as np,sys,hashlib
v=np.memmap(sys.argv[1],dtype='<u4',mode='r').reshape(-1,28800)
def digest(a):return hashlib.sha256(a.tobytes()).digest()
bank={}
with open('tree.bin','rb') as f:
 f.seek(115200)
 for i in range(192):
  pal=np.frombuffer(f.read(512),'>u2')
  ids=np.frombuffer(f.read(32400),'u1').reshape(135,240)
  pic=pal[ids][np.arange(180)*3//4][:,np.arange(320)*3//4]
  bank[digest(pic.astype('>u2'))]=i
match=[(j,bank[h]) for j,a in enumerate(v) if (h:=digest(a.astype('>u4'))) in bank]
print(len(match),'matching displays',match[0],match[-1])
seq=[i for _,i in match]
print(len(set(seq)),'unique frames')
assert set(seq)==set(range(192))
assert len(seq)==match[-1][0]-match[0][0]+1
assert all(b==a or b==a+1 or (a,b)==(191,152) for a,b in zip(seq,seq[1:]))
print('All 192 tree frames matched in sequence, including loop.')
