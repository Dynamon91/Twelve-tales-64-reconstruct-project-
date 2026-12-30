import numpy as np,sys
v=np.memmap(sys.argv[1],dtype='<u4',mode='r').reshape(-1,28800)
b=open('barn.bin','rb').read()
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
for j in range(22):
 idx=match(indexed(161792+j*19648,184,104),idx+1)
 print('Door',44080+3*j,idx)
