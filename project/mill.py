from PIL import ImageDraw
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
# Roof departure to bridge
with open('mill.bin','wb') as f:
 for start,count,step in [(59790,114,7)]:
  for i in range(0,count,20):
   for im in frames(start+i*step,min(20,count-i)*step,240,135)[::step]:
    pic=Image.fromarray(im).quantize(colors=256,method=Image.Quantize.MEDIANCUT)
    pal=np.zeros((256,3),'u1')
    rgb=np.array(pic.getpalette(),'u1').reshape(-1,3)
    pal[:len(rgb)]=rgb
    f.write(pack(pal)+pic.tobytes())
 assert f.tell()==114*32912
 def piece(n,rect,size,poly=None):
  im=Image.fromarray(shot(n)).crop(rect)
  tex=np.frombuffer(pack(np.array(im.resize(size))),'>u2').copy()
  if poly:
   m=Image.new('L',im.size)
   ImageDraw.Draw(m).polygon(poly,fill=255)
   tex[np.array(m.resize(size)).ravel()<128]=0
  f.write(tex.tobytes())
 piece(60648,(26,0,304,52),(256,96))
 piece(60610,(100,126,166,154),(96,64))
 piece(60648,(225,85,256,134),(32,64))
 piece(60839,(26,131,269,178),(128,64))
 piece(60686,(215,87,269,126),(48,40),[(0,14),(10,7),(27,1),(39,7),(52,15),(49,26),(35,36),(16,36),(1,29)])
 piece(60610,(165,41,194,98),(32,60),[(5,26),(6,11),(13,1),(19,7),(23,19),(25,32),(20,38),(24,49),(15,55),(9,45),(8,34)])
 piece(60752,(127,86,164,130),(40,48),[(1,12),(12,4),(24,2),(34,9),(30,17),(25,23),(24,32),(33,39),(20,42),(10,36),(6,23)])
 piece(60621,(26,87,72,135),(64,64))
 f.write(bytes(114*32912+241728-f.tell()))
