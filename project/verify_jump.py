import numpy as np,sys
v=np.memmap(sys.argv[1],dtype='<u4',mode='r').reshape(-1,28800)
b=open('jump.bin','rb').read()
def match(im,start):
 ref=np.frombuffer(im,'>u4')
 for i in range(start,len(v)):
  if np.array_equal(v[i],ref):return i
 raise AssertionError(('missing at',start))
def indexed(pos,w,h):
 pal=np.frombuffer(b,'>u2',256,pos)
 im=np.frombuffer(b,'u1',w*h,pos+512).reshape(h,w)
 return pal[im[np.arange(180)*h//180][:,np.arange(320)*w//320]].astype('>u2').tobytes()
idx=-1
for j in range(10):
 idx=match(indexed(32912*j,240,135),idx+1)
 print('Lesson',j+1,idx)
for j in range(160):
 idx=match(indexed(513952+j*19648,184,104),idx+1)
 if j in [0,159]:print('Clip',j,idx)
print('All 160 prize images in order. Book at',match(b[329120:444320],idx))
