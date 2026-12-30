"""Choose a continuous sequence of poses by penalizing large changes between samples."""
import sys
import numpy as np
from pathlib import Path
x=np.loadtxt(sys.argv[1]).reshape(85,1040,6)
p=x[0,:,1:5]
D=p[:,None]-p
penalty=((D*D)*np.array([1.6,1.4,1.8,1.45])).sum(2).astype('f')
cost=(x[:,:,5]+((p-[2,2,1.3,6])**2@np.array([.48,.46,.96,.04]))).astype("f")
links=[]
for i in range(1,len(x)):
 t=penalty+cost[i-1]
 links.append(t.argmin(1))
 cost[i]+=t.min(1)
seq=[cost[-1].argmin()]
for m in links[::-1]:seq.append(m[seq[-1]])
v=(p[seq[::-1]]*[64,54,21,2]+[212,100,82,16]).astype(int)
print('// Distance, height, foot position, azimuth in 64ths of a turn.')
print('static const short impactTrack[][4]={')
for i,row in enumerate(v): print(' {'+','.join(map(str,row))+'}, // '+str(92577+i*4))
print('};')
