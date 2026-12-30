from PIL import ImageDraw
"""Brook passage from the first recording."""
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
with open("brook.bin","wb") as f,open("brook_assets.h","w") as hfile:
 def piece(name,n,rect,size,poly=None):
  print("#define BR_"+name+" (ROUTE+"+str(f.tell()//2)+")",file=hfile)
  im=Image.fromarray(shot(n)).crop(rect)
  tex=np.frombuffer(pack(np.array(im.resize(size))),'>u2').copy()
  if poly:
   m=Image.new('L',im.size)
   ImageDraw.Draw(m).polygon(poly,fill=255)
   tex[np.array(m.resize(size)).ravel()<128]=0
  f.write(tex.tobytes())
 # Distant hills. Both views exclude the player and non-game recording edges.
 piece("HILL",68756,(26,0,304,55),(232,60))
 piece("GROVE",68444,(26,0,304,31),(200,32))
 piece("BARK",68444,(152,26,174,42),(64,16))
 piece("FALL",69380,(26,0,304,96),(240,96))
 # Power-of-two textures for the scanline mapper.
 # A continuous row of water tones interpolates the dark and light stretches.
 blue=np.asarray(Image.fromarray(shot(68016)).crop((29,75,108,148)).resize((64,64)),dtype=np.int32)
 foam=np.asarray(Image.fromarray(shot(68294)).crop((38,116,158,177)).resize((64,64)),dtype=np.int32)
 print("#define BR_WATER (ROUTE+"+str(f.tell()//2)+")",file=hfile)
 for k in range(4):f.write(pack(((5-k)*blue+k*foam)//5))
 piece("GRASS",68354,(42,75,147,157),(64,64))
 piece("GREEN",68722,(32,83,115,176),(64,64))
 piece("STONE",68444,(224,60,302,89),(64,32))
 # Rectify the diagonal purple and yellow coping in the wall view.
 cap=shot(68444)
 print("#define BR_CAP (ROUTE+"+str(f.tell()//2)+")",file=hfile)
 f.write(pack(np.array([cap[44-(x-198)//7:60-(x-198)//7,x] for x in range(198,262)]).transpose(1,0,2)))
 piece("ROCK",69252,(245,111,303,168),(64,64))
 piece("BOARD",69120,(139,40,266,64),(64,16))
 piece("UNDER",69148,(80,2,270,24),(64,32))

 piece("WEED",68936,(213,102,246,143),(32,40),[(1,12),(12,26),(8,1),(20,23),(24,3),(24,27),(32,17),(25,40),(12,38)])
 piece("BLOOM",69220,(110,17,142,40),(32,24),[(1,14),(7,8),(9,2),(22,1),(31,16),(22,21),(4,20)])
 piece("DAISY",69332,(263,99,281,120),(20,24),[(1,8),(5,2),(15,2),(17,11),(12,15),(10,20),(5,15)])
 piece("ACORN",69136,(181,110,225,161),(40,48),[(0,33),(7,11),(15,1),(25,1),(37,13),(43,32),(40,43),(30,49),(11,49),(3,43)])
 piece("FLARE",68984,(146,97,186,141),(40,44),[(0,19),(14,16),(20,0),(26,16),(39,22),(25,28),(22,43),(14,27)])
 piece("TURN",68444,(141,76,206,125),(64,48),[(0,12),(6,6),(26,5),(31,14),(38,14),(36,1),(49,2),(59,9),(64,22),(62,36),(51,45),(38,39),(40,21),(33,18),(38,30),(33,46),(14,48),(16,30),(13,22),(8,21)])
 piece("RUN",68722,(146,84,220,128),(76,44),[(1,13),(9,5),(24,0),(43,4),(73,24),(61,33),(48,32),(36,19),(47,40),(41,43),(32,31),(20,41),(12,36),(21,33),(14,20),(6,21)])
 piece("SHADOW",69136,(190,161,226,179),(36,16),[(0,7),(9,3),(20,2),(32,5),(35,11),(21,14),(8,13)])
 piece("PAL",66740,(84,79,132,132),(48,52),[(2,18),(8,8),(23,1),(38,6),(45,20),(38,32),(31,36),(34,48),(17,51),(14,42),(19,35),(6,30)])
 piece("BACK",66900,(119,101,171,180),(52,76),[(6,29),(14,12),(21,3),(30,4),(45,17),(48,39),(36,49),(42,71),(15,77),(13,57),(18,49),(6,42)])
 piece("BERRI",66155,(150,80,201,127),(52,48),[(2,15),(9,3),(25,1),(39,12),(49,39),(35,40),(24,23),(26,43),(9,44),(12,26)])
 piece("SIDE",66740,(171,73,243,120),(72,48),[(3,17),(12,8),(27,7),(33,1),(48,3),(70,29),(57,37),(37,25),(34,16),(27,23),(27,43),(13,44),(15,25)])
 piece("AIR",66460,(147,16,187,75),(40,56),[(1,29),(6,25),(10,15),(21,7),(23,1),(35,3),(37,19),(31,26),(38,33),(32,34),(34,56),(26,53),(24,45),(22,56),(18,55),(16,44),(8,46),(2,40)])
 piece("STOMP",66440,(157,57,205,76),(56,20))
 piece("WADE",68234,(164,80,260,129),(96,48),[(0,42),(10,36),(9,18),(14,3),(26,2),(39,15),(49,19),(75,27),(95,27),(87,40),(66,44),(45,32),(36,20),(31,25),(31,44),(18,47)])
 piece("WAKE",67728,(92,109,184,137),(92,28),[(1,12),(30,2),(54,1),(24,8),(10,16),(50,20),(91,13),(80,22),(49,27),(14,23)])
 piece("SPRAY",68294,(175,98,240,121),(64,24),[(1,11),(18,11),(16,2),(38,9),(43,5),(52,12),(63,4),(60,16),(34,22),(10,17)])
 assert f.tell()<=241728
 print(f.tell())
