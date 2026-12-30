"""Choose a continuous sequence of poses by penalizing large changes between samples."""
import sys
import numpy as np
from pathlib import Path
x=np.loadtxt(sys.argv[1]).reshape(115,1125,6)
p=x[0,:,1:5]
D=p[:,None]-p
penalty=((D*D)*np.array([.78,1.3,1.25,1.88])).sum(2).astype('f')
cost=(x[:,:,5]+(p*p@np.array([.3,.24,.46,.17]))).astype('f')
cost[-4:]+=np.sum(p*p,axis=1)*10
links=[]
for i in range(1,len(x)):
 t=penalty+cost[i-1]
 links.append(t.argmin(1))
 cost[i]+=t.min(1)
seq=[cost[-1].argmin()]
for m in links[::-1]:seq.append(m[seq[-1]])
v=(p[seq[::-1]]*[45,47,18,2]).astype(int)
print('fitted camera ranges',v.min(0),v.max(0))
with open(sys.argv[2],'w') as f:
 print('''// Corrections to the timed camera every 16 source frames from 92148.
// Distance, height, vertical framing in pixels and heading in 64ths of a turn.
// Live collision coordinates are independent of this shot track.
static const signed char barnCorrections[][4]={''',file=f)
 for i,row in enumerate(v):print(' {'+','.join(map(str,row))+'}, // '+str(92148+16*i),file=f)
 print('''};
static void barnCamera(int f,int*d,int*h,int*p,int*y){
 int t=clamp(f-92148,0,1824),i=t/16,r=t%16;
 const signed char *a=barnCorrections[i],*b=barnCorrections[i+(i<114)];
 int c[4];
 for(int j=0;j<4;j++)c[j]=(a[j]*(16-r)+b[j]*r)/16;
 *d=clamp(*d+c[0],153,375);
 *h=clamp(*h+c[1],40,258);
 *p=clamp(*p+c[2],84,174);
 *y+=c[3];
}''',file=f)
