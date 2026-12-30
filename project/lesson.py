"""Field lesson from the first recording."""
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
with open('lesson.bin','wb') as f:
 for i in range(51800,53252,240):
  for im in frames(i,min(240,53252-i),240,135)[::3]:
   pic=Image.fromarray(im).quantize(colors=256,method=Image.Quantize.MEDIANCUT)
   pal=np.zeros((256,3),'u1')
   rgb=np.array(pic.getpalette(),'u1').reshape(-1,3)
   pal[:len(rgb)]=rgb
   f.write(pack(pal)+pic.tobytes())
 assert f.tell()==484*32912
