import numpy as np,subprocess as sp,sys
def get(n,k):
 return np.frombuffer(sp.check_output(['ffmpeg','-v','error','-ss',str(n/25),'-i',sys.argv[1],'-frames:v',str(k),'-vf','scale=80:45','-pix_fmt','rgb24','-f','rawvideo','-']),'u1').reshape(k,-1).astype('i2')
a,b=get(0,40),get(71496,100)
for i in range(0,40,4):
 e=np.abs(a[i]-b).mean(axis=1)
 print(i,e.argmin(),round(e.min(),2))
