"""Choose a continuous sequence of poses by penalizing large changes between samples."""
import sys
import numpy as np
from pathlib import Path
x=np.loadtxt(sys.argv[1]).reshape(48,1125,6)
p=x[0,:,1:5]
D=p[:,None]-p
penalty=((D*D)*np.array([.76,.58,.67,.51])).sum(2).astype('f')
cost=(x[:,:,5]+((p-[2,2,2,4])**2@np.array([.48,.46,.96,.04]))).astype("f")
links=[]
for i in range(1,len(x)):
 t=penalty+cost[i-1]
 links.append(t.argmin(1))
 cost[i]+=t.min(1)
seq=[cost[-1].argmin()]
for m in links[::-1]:seq.append(m[seq[-1]])
v=(p[seq[::-1]]*[18,12,10,2]+[-36,-24,-20,-8]).astype(int)
print('// Distance, lateral offset, vertical offset, heading correction in 64ths of a turn.')
print('static const signed char boxTrack[][4]={')
for i,row in enumerate(v): print(' {'+','.join(map(str,row))+'}, // '+str(93366+i*4))
print('};')
