from pathlib import Path
import numpy as np,sys
def expand(b):
 pal=np.frombuffer(b,dtype='>u2',count=256)
 pix=np.frombuffer(b,dtype='u1',offset=512).reshape(135,240)
 return pal[pix[(np.arange(180)*3//4)[:,None],(np.arange(320)*3//4)[None,:]]].astype('>u2').tobytes()
v=np.memmap(sys.argv[-1],dtype='<u4',mode='r').reshape(-1,28800)
data=Path('restart.bin').read_bytes()
frames=[expand(data[n*32912:(n+1)*32912]) for n in range(49)]
opening=Path('assets.bin').open('rb').read(115200)
expected=frames+[opening]
i=0
indices=[]
for k in range(2110,len(v)):
 if v[k].byteswap().tobytes()==expected[i]:
  i+=1
  indices.append(k)
  if i==50:break
print(i,'of 50 matched including original opening',indices)
assert i==50
print('Intervals',indices[-1]-indices[0])
