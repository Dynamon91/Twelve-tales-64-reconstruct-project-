import numpy as np,sys
v=np.memmap(sys.argv[1],dtype='<u4',mode='r').reshape(-1,28800)
b=open('combat.bin','rb').read()
def match(im,start):
 ref=np.frombuffer(im,'>u4')
 for i in range(start,len(v)):
  if np.array_equal(v[i],ref):return i
 raise AssertionError(('missing at',start))
idx=0
for j in range(3):
 pos=139488+115200*j
 idx=match(b[pos:pos+115200],idx)
 print('Card',j+1,idx)
for j in range(168):
 pos=485088+j*19648
 pal=np.frombuffer(b,'>u2',256,pos)
 im=np.frombuffer(b,'u1',184*104,pos+512).reshape(104,184)
 frame=pal[im[np.arange(180)*104//180][:,np.arange(320)*23//40]]
 idx=match(frame.astype('>u2').tobytes(),idx+1)
 if j in [0,167]:print('Clip',j,idx)
print('All 168 prize images in order. Book at',match(b[:115200],idx))
