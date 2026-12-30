"""Extract trail and timber crossing from the original recording."""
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
def resize(a,w,h):return a[np.arange(h)*len(a)//h][:,np.arange(w)*a.shape[1]//w]
def crop(n,l,t,r,b):return shot(n)[round(t*1.6):round(b*1.6),round(l*1.6):round(r*1.6)]
with open('trail.bin','wb') as f:
 def store(a,w,h):f.write(pack(resize(a,w,h)))
 store(crop(29238,34,0,378,66),288,80)
 store(crop(29465,35,0,378,72),288,80)
 store(crop(29480,215,100,378,222),128,96)
 store(crop(29392,36,128,136,177),96,64)
 # Sample the deck along the two converging edges of the bridge.
 p=shot(29392)
 v,u=np.indices((96,128))/np.array([95,127])[:,None,None]
 x=(1-v)*(316+42*u)+v*(192+78*u)
 y=(1-v)*(82+8*u)+v*(116+26*u)
 store(p[(1.6*y).astype(int),(1.6*x).astype(int)],128,96)
assert Path('trail.bin').stat().st_size==153600
# Trace daisies beside the trail and grass at the near end of the crossing.
with open('trail.bin','ab') as f:
 def mask(n,rect,poly):
  l,t,r,b=rect
  x,y=np.meshgrid(np.linspace(l,r,64),np.linspace(t,b,32))
  pts=np.array(list(map(int,poly.split()))).reshape(-1,2)
  inside=np.zeros_like(x,dtype=bool)
  for (a,e),(c,d) in zip(pts,np.roll(pts,1,axis=0)):
   if e!=d:inside ^= ((e>y)!=(d>y)) & (x<(c-a)*(y-e)/(d-e)+a)
  rgb=shot(n)[(y*1.6).astype(int),(x*1.6).astype(int)]
  f.write(np.where(inside,np.frombuffer(pack(rgb),'>u2').reshape(32,64),0).astype('>u2').tobytes())
 mask(29025,(63,135,135,167),'65 152 72 147 71 141 82 137 90 140 92 144 99 142 106 138 115 142 117 146 126 141 132 145 134 153 126 164 115 165 103 162 89 165 72 163')
 mask(29392,(166,151,204,182),'169 158 180 165 178 153 186 166 188 153 192 155 193 165 202 156 194 176 183 180 172 171')
assert Path('trail.bin').stat().st_size==161792
