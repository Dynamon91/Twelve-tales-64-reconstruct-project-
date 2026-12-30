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
with open("stomp.bin","wb") as f,open("stomp_assets.h","w") as hfile:
 def piece(name,n,rect,size,poly=None):
  print("#define ST_"+name+" (ROUTE+"+str(f.tell()//2)+")",file=hfile)
  im=Image.fromarray(shot(n)).crop(rect)
  tex=np.frombuffer(pack(np.array(im.resize(size))),'>u2').copy()
  if poly:
   m=Image.new('L',im.size)
   ImageDraw.Draw(m).polygon(poly,fill=255)
   tex[np.array(m.resize(size)).ravel()<128]=0
  f.write(tex.tobytes())
 piece("HILL",63485,(26,0,304,77),(288,80))
 piece("MILL",65570,(89,0,304,76),(288,80))
 piece("GRASS",63560,(30,113,123,176),(96,64))
 piece("EARTH",64050,(40,129,213,175),(128,48))
 piece("BACK",63735,(75,14,205,121),(120,96),[(1,54),(46,47),(53,44),(40,32),(43,13),(58,5),(63,1),(82,8),(89,31),(76,45),(128,53),(126,62),(81,61),(87,81),(69,81),(68,106),(63,106),(62,81),(43,80),(49,60),(2,62)])
 piece("FRONT",64663,(65,18,132,85),(96,80),[(1,34),(25,29),(18,26),(16,15),(24,7),(30,1),(35,6),(44,9),(46,19),(39,29),(66,33),(65,39),(41,37),(45,49),(35,51),(35,65),(30,65),(30,51),(23,49),(26,37),(2,40)])
 piece("RUN",63485,(152,77,195,124),(40,48),[(1,15),(12,6),(24,1),(40,12),(37,19),(28,21),(29,35),(18,45),(10,40),(14,27)])
 piece("STAND",64050,(110,63,167,111),(56,48),[(1,32),(13,8),(26,1),(38,2),(54,6),(51,14),(46,18),(52,30),(47,34),(49,45),(36,46),(31,31),(35,18),(24,33),(15,36)])
 piece("AIR",64135,(134,24,176,79),(40,56),[(2,23),(15,16),(15,7),(25,2),(37,12),(38,26),(33,33),(37,46),(26,53),(18,42),(18,29)])
 piece("DOWN",64943,(168,35,199,140),(32,96),[(3,16),(13,2),(23,8),(25,39),(19,53),(24,72),(20,89),(29,102),(11,100),(9,77),(6,60),(13,51)])
 piece("BIG",64341,(47,49,103,109),(56,60),[(1,36),(9,20),(24,15),(26,1),(33,2),(32,15),(47,20),(54,42),(47,54),(32,58),(14,55)])
 piece("SMALL",64050,(238,116,302,157),(56,36),[(1,24),(10,10),(28,5),(54,1),(49,10),(62,19),(58,32),(34,39),(8,34)])
 piece("FLAT",65570,(161,127,254,146),(88,20),[(1,11),(13,4),(43,1),(81,6),(91,11),(73,17),(14,17)])
 piece("BIRD",63535,(161,52,184,64),(24,12),[(1,5),(8,1),(13,4),(18,1),(22,7),(12,10)])
 for name,n,x,y in [('ONE',63840,75,11),('TWO',63910,104,11),('THREE',64015,90,13)]:
  piece(name,n,(x,y,x+108,y+28),(108,28))
 assert f.tell()<=241728
 print(f.tell())
