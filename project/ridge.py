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
# Three sample rates for approach, second swing, launch
with open('ridge.bin','wb') as f:
 for start,count,step in [(56816,178,10),(58596,80,8),(59234,32,4)]:
  for i in range(0,count,20):
   for im in frames(start+i*step,min(20,count-i)*step,240,135)[::step]:
    pic=Image.fromarray(im).quantize(colors=256,method=Image.Quantize.MEDIANCUT)
    pal=np.zeros((256,3),'u1')
    rgb=np.array(pic.getpalette(),'u1').reshape(-1,3)
    pal[:len(rgb)]=rgb
    f.write(pack(pal)+pic.tobytes())
 assert f.tell()==290*32912
 def piece(n,rect,size,poly=None):
  im=Image.fromarray(shot(n)).crop(rect)
  tex=np.frombuffer(pack(np.array(im.resize(size))),'>u2').copy()
  if poly:
   m=Image.new('L',im.size)
   ImageDraw.Draw(m).polygon(poly,fill=255)
   tex[np.array(m.resize(size)).ravel()<128]=0
  f.write(tex.tobytes())
 piece(59362,(26,0,131,102),(320,112))
 piece(59362,(107,119,164,179),(96,96))
 piece(59564,(29,116,94,179),(96,96))
 piece(59456,(126,121,184,177),(56,56),[(2,37),(6,31),(8,19),(17,6),(26,1),(33,3),(44,12),(48,26),(53,34),(47,47),(32,53),(13,51)])
 piece(59362,(131,64,164,115),(32,52),[(4,9),(10,2),(22,3),(29,10),(32,31),(23,33),(21,42),(26,48),(10,50),(5,47),(10,42),(11,34),(3,35),(3,28),(7,22),(3,17)])
 piece(59467,(135,31,190,92),(56,60),[(1,38),(14,37),(18,24),(14,20),(25,16),(24,3),(31,1),(48,10),(39,14),(33,11),(34,21),(40,35),(52,38),(49,45),(40,42),(36,49),(39,55),(28,60),(15,56),(16,44),(8,43),(5,47)])
 f.write(bytes(290*32912+241728-f.tell()))
