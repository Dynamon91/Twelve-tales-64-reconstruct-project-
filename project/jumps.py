"""Extract the first upload’s carpet, frog lessons, stone textures and Hop To It reward."""
import subprocess as sp, numpy as np,sys,hashlib
from pathlib import Path
from PIL import Image
src=Path(sys.argv[1])
assert hashlib.sha256(src.read_bytes()).hexdigest()=='75b401ff645fe17a7f91193f539456298e0a35fe759a1dcb6223c664d334acd3'
def frames(start,n,w,h):
 b=sp.check_output(['ffmpeg','-v','error','-ss',str(start/25),'-i',str(src),'-frames:v',str(n),'-vf',f'scale={w}:{h}:flags=lanczos:in_color_matrix=bt709','-pix_fmt','rgb24','-f','rawvideo','-'])
 return np.frombuffer(b,'u1').reshape(n,h,w,3)
def pack(a):
 r,g,b=np.moveaxis(a.astype('uint16')>>3,-1,0)
 return ((r<<11)|(g<<6)|(b<<1)|1).astype('>u2').tobytes()
def shot(n):return frames(n,1,320,180)[0]
def indexed(f,im):
 p=Image.fromarray(im).quantize(colors=256,method=Image.Quantize.MEDIANCUT)
 palette=np.zeros((256,3),'u1')
 rgb=np.array(p.getpalette(),'u1').reshape(-1,3)
 palette[:len(rgb)]=rgb
 f.write(pack(palette)+p.tobytes())
with open('jump.bin','wb') as f:
 for n in (37000,37210,37310,37385,37410,37485,39300,39450,39600,39700):
  indexed(f,frames(n,1,240,135)[0])
 f.write(pack(shot(41130)))
 a=frames(39800,1,640,360)[0]
 def tex(a,w,h):f.write(pack(a[np.arange(h)*len(a)//h][:,np.arange(w)*a.shape[1]//w]))
 tex(a[181:212,382:478],64,64)
 tex(a[225:263,402:494],64,64)
 tex(shot(39480)[7:98,26:217],160,64)
 rug=shot(37540)
 tile=rug[90:105,154:196].copy()
 tile[:2]=rug[110:112,146:188];tile[-2:]=rug[111:113,146:188]
 tile[:,0:3]=rug[110:113,146:161].transpose(1,0,2);tile[:,-3:]=tile[:,0:3]
 tex(tile,64,32)
 tex(shot(37570)[6:69,26:302],224,64)
 assert f.tell()==329120+115200+69632
 for im in frames(40610,480,184,104)[::3]:indexed(f,im)
