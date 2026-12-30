"""Extract combat and second reward views from the first upload."""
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
with open('combat.bin','wb') as f:
 f.write(pack(shot(36675)))
 y,x=np.mgrid[:48,:96]
 for n,top,left in [(33880,0,208),(34900,90,25)]:
  hint=np.frombuffer(pack(shot(n)[top:top+48,left:left+96]),'>u2').copy()
  hint[(((x-48)/48)**2+((y-24)/23)**2>1).ravel()]=0
  f.write(hint.tobytes())
 f.write(pack(shot(36065)[64:92,88:124]))
 y,x=np.mgrid[:40,:48]
 p=np.frombuffer(pack(shot(34970)[140:180,224:272]),'>u2').copy()
 p[~((((x-25)/23)**2+((y-21)/15)**2<1)|((abs(x-26)<6)&(y<12))).ravel()]=0
 f.write(p.tobytes())
 assert f.tell()==139488
 for n in (33300,34200,36000):f.write(pack(shot(n)))
 for im in frames(36152,504,184,104)[::3]:
  pic=Image.fromarray(im).quantize(colors=256,method=Image.Quantize.MEDIANCUT)
  palette=np.zeros((256,3),'u1')
  rgb=np.array(pic.getpalette(),'u1').reshape(-1,3)
  palette[:len(rgb)]=rgb
  f.write(pack(palette)+pic.tobytes())
 assert f.tell()==139488+345600+168*19648

 pic=frames(32640,1,640,360)[0]
 f.write(pack(pic[15:111:2,54:604][:,np.arange(320)*550//320]))
 f.write(pack(pic[200:328,389:581][::2,::2]))
