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
with open("canal.bin","wb") as f,open("canal_assets.h","w") as hfile:
 def piece(name,n,rect,size,poly=None):
  print("#define CA_"+name+" (ROUTE+"+str(f.tell()//2)+")",file=hfile)
  im=Image.fromarray(shot(n)).crop(rect)
  tex=np.frombuffer(pack(np.array(im.resize(size))),'>u2').copy()
  if poly:
   m=Image.new('L',im.size)
   ImageDraw.Draw(m).polygon(poly,fill=255)
   tex[np.array(m.resize(size)).ravel()<128]=0
  f.write(tex.tobytes())
 piece("HILL",67568,(26,0,146,78),(192,80))
 piece("GATE",67888,(220,23,275,71),(80,68),[(0,47),(2,15),(28,0),(52,12),(54,46)])
 piece("SIGN",68144,(283,60,303,97),(20,40),[(4,0),(19,3),(15,18),(11,18),(7,36),(5,36),(7,17),(0,14)])
 piece("FROG",67792,(174,111,225,150),(48,36),[(0,34),(11,25),(21,19),(25,4),(43,0),(49,10),(41,19),(35,20),(29,30),(38,37),(25,36),(17,32)])
 piece("NUT",67664,(142,120,185,155),(40,32),[(0,22),(8,7),(18,0),(31,3),(41,18),(39,28),(22,34),(5,30)])
 piece("BLUE",68016,(28,74,114,158),(88,84))
 piece("GRASS",68354,(42,75,147,157),(104,80))
 piece("DIRT",68016,(213,60,304,171),(92,112))
 piece("PAL",66740,(84,79,132,132),(48,52),[(2,18),(8,8),(23,1),(38,6),(45,20),(38,32),(31,36),(34,48),(17,51),(14,42),(19,35),(6,30)])
 piece("BACK",66900,(119,101,171,180),(52,76),[(6,29),(14,12),(21,3),(30,4),(45,17),(48,39),(36,49),(42,71),(15,77),(13,57),(18,49),(6,42)])
 piece("BERRI",66155,(150,80,201,127),(52,48),[(2,15),(9,3),(25,1),(39,12),(49,39),(35,40),(24,23),(26,43),(9,44),(12,26)])
 piece("SIDE",66740,(171,73,243,120),(72,48),[(3,17),(12,8),(27,7),(33,1),(48,3),(70,29),(57,37),(37,25),(34,16),(27,23),(27,43),(13,44),(15,25)])
 piece("AIR",66460,(147,16,187,75),(40,56),[(1,29),(6,25),(10,15),(21,7),(23,1),(35,3),(37,19),(31,26),(38,33),(32,34),(34,56),(26,53),(24,45),(22,56),(18,55),(16,44),(8,46),(2,40)])
 piece("STOMP",66440,(157,57,205,76),(56,20))
 piece("WADE",68234,(164,80,260,129),(96,48),[(0,42),(10,36),(9,18),(14,3),(26,2),(39,15),(49,19),(75,27),(95,27),(87,40),(66,44),(45,32),(36,20),(31,25),(31,44),(18,47)])
 piece("WAKE",67728,(92,109,184,137),(92,28),[(1,12),(30,2),(54,1),(24,8),(10,16),(50,20),(91,13),(80,22),(49,27),(14,23)])
 piece("SPRAY",68294,(175,98,240,121),(64,24),[(1,11),(18,11),(16,2),(38,9),(43,5),(52,12),(63,4),(60,16),(34,22),(10,17)])
 print(f.tell())
