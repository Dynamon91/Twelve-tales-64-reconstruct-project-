import sys,struct
if len(sys.argv)==1:
 with open('/tmp/controller','wb') as f:
  for i in range(1,501):
   f.write(struct.pack('<I',{10:8224,30:1,40:2,50:128,90:16,115:4128}.get(i,0)))
else:
 import numpy as np
 data=np.memmap(sys.argv[1],'<u4','r').reshape(-1,28800)
 book=open('arrival.bin','rb').read()
 def locate(raw,i):
  ref=np.frombuffer(raw,'>u4')
  return next(k for k in range(i,len(data)) if np.array_equal(data[k],ref))
 a=locate(book[:115200],0)
 b=locate(book[115200:230400],a+1)
 c=locate(book[:115200],b+1)
 print('Left, right, left',a,b,c,'total',len(data))
