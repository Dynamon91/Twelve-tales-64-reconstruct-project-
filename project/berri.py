"""Berri views from upload one."""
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
with open('arrival.bin','wb') as f:
 for n in (50424,50454): f.write(pack(shot(n)))
 for i in range(50455,51415,240):
  for im in frames(i,240,184,104)[::6]:
   pic=Image.fromarray(im).quantize(colors=256,method=Image.Quantize.MEDIANCUT)
   pal=np.zeros((256,3),'u1')
   rgb=np.array(pic.getpalette(),'u1').reshape(-1,3)
   pal[:len(rgb)]=rgb
   f.write(pack(pal)+pic.tobytes())
 assert f.tell()==230400+160*19648
from PIL import ImageDraw
with open('berri.bin','wb') as f:
 def piece(n,rect,size,poly=None):
  im=Image.fromarray(shot(n)).crop(rect)
  tex=np.frombuffer(pack(np.array(im.resize(size))),'>u2').copy()
  if poly:
   m=Image.new('L',im.size)
   if size==(128,80):
    ImageDraw.Draw(m).ellipse((2,2,im.width-3,im.height-3),fill=255)
   else:ImageDraw.Draw(m).polygon(poly,fill=255)
   tex[np.array(m.resize(size)).ravel()<128]=0
  f.write(tex.tobytes())
 for n,rect in [(51358,(26,0,304,106)),(51613,(26,0,182,131)),(51790,(26,0,304,95))]:
  piece(n,rect,(320,110))
 piece(51406,(202,100,302,176),(128,96))
 f.write(bytes(241728-f.tell()))
 # Rear, movement, profile and front silhouettes. Use native source crops.
 for n,rect,poly in [
 (51442,(131,98,195,132),[(20,12),(23,3),(34,1),(42,6),(41,19),(38,23),(42,29),(33,33),(21,30),(19,23)]),
 (51518,(127,88,191,130),[(10,17),(14,9),(30,4),(48,1),(53,8),(50,20),(46,26),(50,39),(39,41),(28,35),(30,24),(12,23)]),
 (51554,(145,66,209,104),[(15,18),(22,12),(24,3),(33,1),(55,12),(52,21),(43,22),(35,18),(33,29),(36,37),(18,37)]),
 (51613,(186,87,250,134),[(1,12),(5,2),(20,1),(31,9),(61,11),(63,21),(52,28),(27,22),(25,31),(28,44),(15,45),(0,43),(5,36),(11,28),(6,19)]),
 (51358,(122,106,186,145),[(0,8),(8,1),(33,6),(49,3),(63,12),(55,20),(47,21),(43,37),(31,38),(27,31),(21,38),(22,31),(35,19),(33,11),(11,17),(2,15)]),
 (50926,(109,49,194,156),[(8,62),(15,30),(37,1),(59,4),(70,23),(66,36),(81,29),(85,40),(72,54),(61,51),(67,69),(68,101),(54,106),(47,80),(44,104),(33,102),(33,72),(15,76)]),
 (51708,(112,78,176,120),[(15,15),(21,5),(32,2),(43,6),(45,16),(40,22),(46,30),(40,32),(36,41),(27,40),(23,27)]),
 (51698,(117,73,181,121),[(9,26),(17,11),(30,0),(44,8),(54,17),(42,26),(43,45),(32,41),(15,47),(17,37),(25,32)])]:
  piece(n,rect,(64,56),poly)
 for n,rect in [(51422,(118,39,227,107)),(51518,(130,22,244,91)),(51660,(105,2,236,76))]:
  x,y,r,b=rect;w=r-x;h=b-y
  piece(n,rect,(128,80),[(1,h*.45),(w*.12,h*.21),(w*.36,2),(w*.68,2),(w*.9,h*.2),(w-2,h*.46),(w*.9,h*.76),(w*.68,h*.94),(w*.29,h*.94),(w*.09,h*.77)])
 piece(51406,(46,84,89,109),(48,32),[(4,10),(10,4),(22,1),(32,6),(37,15),(30,24),(20,21),(12,23),(8,16)])
 f.write(bytes(403520-f.tell()))
