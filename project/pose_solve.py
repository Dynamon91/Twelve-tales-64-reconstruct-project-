"""Choose a continuous sequence of poses by penalizing large changes between samples."""
import sys
import numpy as np
from pathlib import Path
x=np.loadtxt(sys.argv[1]).reshape(28,1125,6)
p=x[0,:,1:5]
D=p[:,None]-p
penalty=((D*D)*np.array([.21,.21,.23,.06])).sum(2).astype('f')
cost=(x[:,:,5]+((p-[2,2,2,4])**2@np.array([.11,.11,.14,.012]))).astype("f")
links=[]
for i in range(1,len(x)):
 t=penalty+cost[i-1]
 links.append(t.argmin(1))
 cost[i]+=t.min(1)
seq=[cost[-1].argmin()]
for m in links[::-1]:seq.append(m[seq[-1]])
v=(p[seq[::-1]]*[8,8,6,2]+[-16,-16,-12,-8]).astype(int)
print('// Foot x and y, projected height and upper body flexion offsets.')
print('static const signed char poseTrack[][4]={')
for i,row in enumerate(v): print(' {'+','.join(map(str,row))+'}, // '+str(93474+i*3))
print('};')
