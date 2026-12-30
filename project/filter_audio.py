import numpy as np
from scipy.signal import stft, istft
from scipy.ndimage import maximum_filter
for i,name in enumerate(('assets','reward'),1):
 def samples(p):return np.fromfile('/tmp/'+p+'.pcm','>i2').reshape(-1,2).mean(axis=1)
 raw=samples(name)
 clean=samples('clean%d'%i)
 def spec(a):return stft(a,32000,nperseg=1536,noverlap=1280)[2]
 c=spec(clean)
 v=abs(spec(raw-clean))
 ratio=maximum_filter(v/(abs(c)+v+0.001),size=(1,2))
 gain=np.clip((.69-ratio)*2.65,0,1)**2
 y=istft(c*gain,32000,nperseg=1536,noverlap=1280)[1][:len(raw)]
 if i==2:
  y*=np.clip((16.35-np.arange(len(y))/32000)/.18,0,1)
 y[:8000]*=np.clip((np.arange(8000)-6400)/1600,0,1)
 y[-1600:]*=np.linspace(1,0,1600)
 np.clip(y,-32768,32767).astype('>i2').repeat(2).tofile('/tmp/f%d.pcm'%i)
