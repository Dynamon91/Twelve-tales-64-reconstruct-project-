"""Barn material and door crossing from recording one."""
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
from PIL import ImageDraw
def write(a,size,poly=None):
 im=Image.fromarray(a)
 p=np.frombuffer(pack(np.array(im.resize(size))),'>u2').copy()
 if poly:
  m=Image.new('L',im.size)
  ImageDraw.Draw(m).polygon(poly,fill=255)
  p[np.array(m.resize(size)).ravel()<128]=0
 f.write(p.tobytes())
with open('barn.bin','wb') as f:
 a=shot(43860)
 wing=a[:81,153:282]
 write(np.concatenate([wing[:,::-1],wing],axis=1),(288,96))
 b=shot(44191)
 r=shot(44135)
 w=r[35:105,63:131]
 back=np.tile(np.concatenate([w,w[:,::-1]],axis=1),(1,3,1))[:,:274].copy()
 back[:,:23]=r[35+np.arange(70)*43//70,26:49]
 back[:,-23:]=r[35+np.arange(70)*43//70,26:49][:,::-1]
 write(np.vstack([r[:35,26:300],back]),(288,96))
 write(shot(43900)[94:150,190:258],(72,64),[(2,39),(11,27),(15,14),(25,4),(40,3),(53,12),(55,23),(66,41),(55,35),(53,45),(57,55),(45,52),(22,53),(10,54),(15,46),(12,34)])
 write(shot(43980)[114:173,59:115],(40,40),[(0,42),(6,20),(25,1),(39,3),(51,18),(55,43),(48,55),(12,57)])
 write(a[105:178,218:304],(96,48))
 write(b[27:71,169:237],(96,64),[(1,3),(65,0),(65,9),(62,10),(62,28),(66,30),(64,43),(0,42),(2,30),(6,28),(5,11),(1,9)])
 write(shot(44020)[17:76,91:170],(80,56),[(1,30),(10,13),(31,2),(64,2),(78,16),(78,41),(63,56),(23,58),(8,46)])
 write(a[81:88,167:235],(64,16))
 assert f.tell()<=161792
 f.write(bytes(161792-f.tell()))
 for im in frames(44080,66,184,104)[::3]:
  pic=Image.fromarray(im).quantize(colors=256,method=Image.Quantize.MEDIANCUT)
  palette=np.zeros((256,3),'u1')
  rgb=np.array(pic.getpalette(),'u1').reshape(-1,3)
  palette[:len(rgb)]=rgb
  f.write(pack(palette)+pic.tobytes())
