"""Inputs are little-endian word dumps from the instrumented Mupen64Plus core."""
import numpy as np,sys
assets=open('assets.bin','rb').read()
v=np.fromfile(sys.argv[1],'<u4').byteswap().reshape(-1,28800)
a=np.fromfile(sys.argv[2],'<u4').byteswap().reshape(-1,1280)
print('Observed framebuffer switches',len(v),'and queued PCM blocks',len(a))
assert len(v)>=501 and len(a)>=500
for i in range(500):
 p=120320*i
 assert v[i].tobytes()==assets[p:p+115200],i
 assert a[i].tobytes()==assets[p+115200:p+120320],i
print('Opening pictures and PCM buffers match 500/500')
for i,n in enumerate([*range(50),0,49,48]):
 p=60160000+115200*n
 assert v[500+i].tobytes()==assets[p:p+115200],(i,n)
print('50 stills, wrap and reverse passed')
assert v[553].tobytes()==assets[:115200]
print('Restart passed')
