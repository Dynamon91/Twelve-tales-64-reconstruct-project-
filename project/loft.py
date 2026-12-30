"""Window, roof and walkway surfaces from the first upload."""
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
with open('loft.bin','wb') as f:
 def piece(n,rect,size):
  im=Image.fromarray(shot(n)).crop(rect).resize(size)
  f.write(pack(np.array(im)))
 piece(45670,(27,0,164,103),(320,104))
 piece(45090,(140,0,222,77),(80,68))
 piece(45772,(95,136,182,161),(64,32))
 piece(46100,(78,95,158,111),(64,32))
 piece(45670,(51,121,126,133),(64,16))
 piece(45190,(29,0,159,61),(320,64))
 # Reuse the padded portion of the loft bank for barn encounter sprites.
 from PIL import ImageDraw
 assert f.tell()==128640
 def cut(n,rect,size,poly):
  im=Image.fromarray(shot(n)).crop(rect)
  mask=Image.new('L',im.size)
  ImageDraw.Draw(mask).polygon(poly,fill=255)
  p=np.frombuffer(pack(np.array(im.resize(size))),'>u2').copy()
  p[np.array(mask.resize(size)).ravel()<128]=0
  if size==(72,56) or n==47023:
   p[np.array(im.resize(size)).min(axis=2).ravel()>171]=0
  f.write(p.tobytes())
 shape=[(0,20),(6,11),(18,7),(20,1),(24,1),(27,7),(38,11),(44,21),(43,27),(34,33),(21,35),(8,31)]
 cut(47086,(154,37,199,73),(48,40),shape)
 cut(47031,(124,102,169,138),(48,40),shape)
 for n in [47086,47300,47345]:
  cut(n,(25,9,92,58),(72,56),[(0,1),(41,4),(60,0),(66,10),(58,12),(67,26),(53,23),(56,36),(48,46),(30,47),(21,36),(29,21),(0,14)])
 cut(47023,(146,32,172,46),(24,16),[(0,1),(4,0),(24,9),(24,13),(15,11),(0,4)])
 cut(47023,(235,44,252,61),(24,16),[(1,15),(8,1),(16,2),(10,16)])
 cut(47023,(178,46,204,53),(24,16),[(1,3),(22,1),(25,5),(2,6)])
 f.write(bytes(241728-f.tell()))
