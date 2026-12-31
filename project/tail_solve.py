"""Choose a continuous sequence of poses by penalizing large changes between samples."""
import sys
import numpy as np
from pathlib import Path
x=np.loadtxt(sys.argv[1]).reshape(53,405,6)
p=x[0,:,1:5]
D=p[:,None]-p
penalty=((D*D)*np.array([.025,.035,.060,.015])).sum(2).astype('f')
cost=(x[:,:,5]+((p-[4,0,2,1])**2@np.array([.009,.04,.04,.012]))).astype("f")
links=[]
for i in range(1,len(x)):
 t=penalty+cost[i-1]
 links.append(t.argmin(1))
 cost[i]+=t.min(1)
seq=[cost[-1].argmin()]
for m in links[::-1]:seq.append(m[seq[-1]])
v=(p[seq[::-1]]*[2,6,4,5]+[-8,0,-8,-5]).astype(int)
print('// Tail angle, depth, foot screen y and stride corrections per submitted view.')
print('static const signed char tailTrack[][4]={')
for i,row in enumerate(v): print(' {'+','.join(map(str,row))+'}, // '+str(int(x[i,0,0])))
print('};')
