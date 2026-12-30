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
with open("shore.bin","wb") as f:
 def piece(n,rect,size,poly=None):
  im=Image.fromarray(shot(n)).crop(rect)
  tex=np.frombuffer(pack(np.array(im.resize(size))),'>u2').copy()
  if poly:
   m=Image.new('L',im.size)
   ImageDraw.Draw(m).polygon(poly,fill=255)
   tex[np.array(m.resize(size)).ravel()<128]=0
  f.write(tex.tobytes())
 piece(63076,(176,129,298,177),(128,64))
 piece(62985,(160,30,301,91),(128,64))
 piece(63220,(38,60,101,115),(128,64))
 piece(63125,(195,26,302,141),(128,128))
 piece(63099,(26,0,304,16),(256,16))
 piece(63260,(132,39,184,99),(56,60),[(2,21),(10,15),(9,8),(20,2),(31,3),(37,13),(47,11),(51,25),(47,34),(39,45),(34,57),(23,52),(19,58),(14,44),(3,35)])
 piece(63099,(146,102,171,129),(24,28),[(1,19),(5,14),(6,6),(12,2),(20,4),(22,15),(24,19),(20,24),(7,25)])
 piece(63050,(87,94,169,140),(80,48),[(2,7),(33,1),(57,6),(70,8),(79,19),(64,22),(65,30),(57,39),(62,43),(48,42),(36,37),(49,31),(49,19),(55,12),(30,17),(12,16)])
 piece(63076,(122,94,162,136),(40,44),[(2,21),(6,8),(19,1),(35,5),(38,14),(30,22),(31,31),(24,38),(15,35),(16,24)])
 piece(63144,(135,46,174,102),(40,56),[(2,29),(11,12),(18,3),(29,4),(35,16),(35,29),(28,33),(34,43),(26,54),(17,49),(12,34)])
 piece(63220,(132,67,198,128),(64,60),[(2,32),(13,22),(29,19),(30,7),(42,1),(59,8),(63,17),(51,24),(35,17),(41,33),(45,47),(37,58),(22,57),(22,41)])
 piece(61336,(108,65,146,96),(40,32),[(1,24),(10,19),(18,3),(29,1),(34,7),(30,14),(33,23),(24,28),(4,28)])
 piece(63125,(26,6,96,60),(72,56),[(0,5),(24,3),(37,7),(53,4),(65,8),(53,13),(64,22),(51,21),(52,38),(43,51),(30,52),(22,39),(24,30),(31,23),(13,15),(0,17)])
 print(f.tell())
