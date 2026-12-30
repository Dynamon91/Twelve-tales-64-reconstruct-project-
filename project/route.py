"""Extract hilltop, fork, furrows and tracks from the first upload."""
import subprocess as sp, numpy as np,sys,hashlib
from pathlib import Path

src=Path(sys.argv[1])
assert hashlib.sha256(src.read_bytes()).hexdigest()=='75b401ff645fe17a7f91193f539456298e0a35fe759a1dcb6223c664d334acd3'
def frames(start,n,w,h):
 b=sp.check_output(['ffmpeg','-v','error','-ss',str(start/25),'-i',str(src),'-frames:v',str(n),'-vf',f'scale={w}:{h}:flags=lanczos:in_color_matrix=bt709','-pix_fmt','rgb24','-f','rawvideo','-'])
 return np.frombuffer(b,'u1').reshape(n,h,w,3)
def pack(a):
 r,g,b=np.moveaxis(a.astype('uint16')>>3,-1,0)
 return ((r<<11)|(g<<6)|(b<<1)|1).astype('>u2').tobytes()
def shot(n):return frames(n,1,640,360)[0]
def res(a,w,h):return a[np.arange(h)*len(a)//h][:,np.arange(w)*a.shape[1]//w]
def blend(a,start,l,r):
 # Reproject the visible stone wall on each side of the occluded region.
 u=np.linspace(0,1,r-l)[None,:,None]
 v=np.clip(np.arange(len(a)-start)/12,0,1)[:,None,None]
 left=a[start:,l-6:l].mean(1,keepdims=True)
 right=a[start:,r:r+6].mean(1,keepdims=True)
 a[start:,l:r]=v*(left*(1-u)+right*u)+(1-v)*a[start:,l:r]
with open('route.bin','wb') as f:
 def store(a,w,h):f.write(pack(res(a,w,h)))
 hill=shot(29650)
 a=hill[:146,53:601].copy()
 blend(a,88,209,309)
 store(a,320,100)
 store(shot(30350)[:185,53:601],320,100)
 c=shot(30700)
 a=c[:160,53:601].copy()
 blend(a,74,273,359)
 store(a,320,100)
 # Trace the stem and the four direction boards.
 y,x=np.mgrid[100:220,263:359]
 mask=((x>=295-(y-117)*.048)&(x<=316-(y-117)*.04)&(y>=105))|((x>=266)&(x<=305)&(y>=112+(x-267)*.15)&(y<125+(x-267)*.15))|((x>=273)&(x<306)&(y>=136-(x-273)*.16)&(y<147-(x-273)*.16))|((x>=308)&(x<=356)&(y>=130+(x-308)*.18)&(y<143+(x-308)*.18))
 sign=np.frombuffer(pack(hill[100:220,263:359]),'>u2').copy()
 sign[~mask.ravel()]=0
 f.write(sign.tobytes())
 tile=res(c[196:359,53:257],152,120).astype(float)
 mix=np.linspace(0,1,24)[None,:,None]
 tile[:,:24]=tile[:,128:]*(1-mix)+tile[:,:24]*mix
 mix=mix.transpose(1,0,2)
 tile[:24]=tile[96:]*(1-mix)+tile[:24]*mix
 store(tile[:96,:128],128,96)
 a=shot(31000)[266:290,153:197]
 marks=np.frombuffer(pack(a),'>u2').copy()
 marks[a[:,:,0].ravel()>151]=0
 f.write(marks.tobytes())
