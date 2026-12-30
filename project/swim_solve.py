"""Choose a continuous sequence of poses by penalizing large changes between samples."""
import sys
import numpy as np
from pathlib import Path
x=np.loadtxt(sys.argv[1]).reshape(105,1125,6)
p=x[0,:,1:5]
D=p[:,None]-p
penalty=((D*D)*np.array([.78,1.3,1.25,1.88])).sum(2).astype('f')
cost=(x[:,:,5]+(p*p@np.array([.3,.24,.46,.17]))).astype('f')
links=[]
for i in range(1,len(x)):
 t=penalty+cost[i-1]
 links.append(t.argmin(1))
 cost[i]+=t.min(1)
seq=[cost[-1].argmin()]
for m in links[::-1]:seq.append(m[seq[-1]])
v=(p[seq[::-1]]*[38,36,19,2]).astype(int)
print('fitted camera ranges',v.min(0),v.max(0))
with open(sys.argv[2],'w') as f:
 print('''// Corrections to the timed camera every 10 source frames from 90173.
// Distance, height, vertical framing in pixels and heading in 64ths of a turn.
// Live collision coordinates are independent of this shot track.
static const signed char swimCorrections[][4]={''',file=f)
 for i,row in enumerate(v):print(' {'+','.join(map(str,row))+'}, // '+str(90173+10*i),file=f)
 print('''};
''',file=f)
