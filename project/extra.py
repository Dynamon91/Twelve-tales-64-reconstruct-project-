from pathlib import Path
import subprocess as sp,numpy as np,sys,hashlib,struct
src=Path(sys.argv[1])
assert hashlib.sha256(src.read_bytes()).hexdigest()=='75b401ff645fe17a7f91193f539456298e0a35fe759a1dcb6223c664d334acd3'
def ff(t,*args):
 return sp.check_output(['ffmpeg','-v','error','-threads','2','-ss',str(t),'-i',str(src),*args,'-'])
def pixels(t,n):
 b=ff(t,'-frames:v',str(n),'-vf','scale=320:180:flags=lanczos:in_color_matrix=bt709','-pix_fmt','rgb24','-f','rawvideo')
 x=np.frombuffer(b,dtype='u1').reshape(n,180,320,3).astype('uint16')>>3
 return ((x[...,0]<<11)|(x[...,1]<<6)|(x[...,2]<<1)|1).astype('>u2')
audio=Path('clean_reward.pcm').read_bytes()
assert len(audio)==510*5120
with open('reward.bin','wb') as f:
 for i in range(0,510,30):
  for j,im in enumerate(pixels((26110+i)/25,30)):
   k=(i+j)*5120
   f.write(im.tobytes()+audio[k:k+5120])
def frame(n,filt,w,h):
 b=sp.check_output(['ffmpeg','-v','error','-ss',str(n/25),'-i',str(src),'-frames:v','1','-vf',filt,'-pix_fmt','rgb24','-f','rawvideo','-'])
 r,g,b=np.frombuffer(b,'u1').reshape(h,w,3).astype('uint16').transpose(2,0,1)>>3
 return ((r<<11)|(g<<6)|(b<<1)|1).astype('>u2')
from functools import lru_cache
@lru_cache(None)
def shot(n):return frame(n,'null',640,360)
def trace(n,rect,size,poly):
 x0,y0,x1,y1=rect;w,h=size
 x,y=np.meshgrid(np.linspace(x0,x1,w),np.linspace(y0,y1,h))
 pts=np.array(list(map(int,poly.split()))).reshape(-1,2)
 keep=np.zeros_like(x,dtype=bool)
 for (a,b),(c,d) in zip(pts,np.roll(pts,1,axis=0)):
  if b!=d:keep ^= ((b>y)!=(d>y)) & (x<(c-a)*(y-b)/(d-b)+a)
 f.write(np.where(keep,shot(n)[y.astype(int),x.astype(int)],0).astype('>u2').tobytes())
with open('lake.bin','wb') as f:
 p=shot(26099)
 # Extend the unobstructed band of water into the foreground.
 sky=np.vstack((p[:128,56:606],p[127:100:-1,56:606]))
 f.write(sky[np.arange(180)*155//180][:,np.arange(384)*550//384].astype('>u2').tobytes())
 # Stone rows below and to the side of the recorded pickup.
 tile=p[250:348,110:590].copy()
 tile[:24]=np.tile(p[250:274,160:280],(1,4))
 f.write(tile[np.arange(96)*98//96][:,np.arange(256)*480//256].astype('>u2').tobytes())
 trace(26099,(350,126,440,203),(64,56),'352 136 395 128 422 130 438 141 436 190 400 199 361 195 353 181')
 trace(26084,(246,97,320,162),(64,56),'249 109 268 100 306 101 314 107 318 145 300 160 251 154')
assert Path('lake.bin').stat().st_size==201728
