import numpy as np,sys
v=np.memmap(sys.argv[1],dtype='<u4',mode='r').reshape(-1,28800)
b=open('ridge.bin','rb').read()
def tag(a):return a[::211].astype('<u4').tobytes()
refs={}
for j in range(290):
 pos=j*32912
 pal=np.frombuffer(b,'>u2',256,pos)
 im=np.frombuffer(b,'u1',240*135,pos+512).reshape(135,240)
 ref=np.frombuffer(pal[im[np.arange(180)*3//4][:,np.arange(320)*3//4]].astype('>u2').tobytes(),'>u4')
 refs[tag(ref)]=j,ref
last=-1
seen=[]
for i,a in enumerate(v):
 result=refs.get(tag(a))
 if result is None:continue
 j,ref=result
 if j!=last and np.array_equal(a,ref):
  print(j,i)
  seen.append(j)
  last=j
print('unique',len(set(seen)),'of 290','total',len(v))
assert seen==list(range(290)), "expected one uninterrupted traversal with A buffered"
