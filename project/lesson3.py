from PIL import ImageDraw
"""Jump attack lesson from the first recording."""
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
clip=frames(70577,979,320,180)
def shot(n):return clip[n-70577] if 70577<=n<=71555 else frames(n,1,320,180)[0]
with open("lesson3.bin","wb") as f,open("lesson3_assets.h","w") as hfile:
 def piece(name,n,rect,size,poly=None):
  print("#define L3_"+name+" (ROUTE+"+str(f.tell()//2)+")",file=hfile)
  im=Image.fromarray(shot(n)).crop(rect)
  a=np.array(im.resize(size))
  if name in ("DIRT","POST","HILL","COAT","STRAW","SKY",'REEF','SAND','RIPPLE','EDGE','RIVER','BED','SHOAL','GRASS','GREEN','CORAL','FALLING'):
   # Blend opposing edges of each sampled material in the wrap region.
   for axis in (0,1):
    b=a.swapaxes(axis,0)
    for k in range(5):
     lo,hi=b[k].astype('i4'),b[-1-k].astype('i4')
     b[k]=((5+k)*lo+(5-k)*hi)//10
     b[-1-k]=((5-k)*lo+(5+k)*hi)//10
  tex=np.frombuffer(pack(a),'>u2').copy()
  if poly:
   m=Image.new('L',im.size)
   ImageDraw.Draw(m).polygon(poly,fill=255)
   tex[np.array(m.resize(size)).ravel()<128]=0
  f.write(tex.tobytes())
 piece("GRASS",68354,(42,75,147,157),(64,64))
 piece("GREEN",68722,(32,83,115,176),(64,64))
 piece("TURN",68444,(141,76,206,125),(64,48),[(0,12),(6,6),(26,5),(31,14),(38,14),(36,1),(49,2),(59,9),(64,22),(62,36),(51,45),(38,39),(40,21),(33,18),(38,30),(33,46),(14,48),(16,30),(13,22),(8,21)])
 piece("RUN",68722,(146,84,220,128),(76,44),[(1,13),(9,5),(24,0),(43,4),(73,24),(61,33),(48,32),(36,19),(47,40),(41,43),(32,31),(20,41),(12,36),(21,33),(14,20),(6,21)])
 piece("SHADOW",69136,(190,161,226,179),(36,16),[(0,7),(9,3),(20,2),(32,5),(35,11),(21,14),(8,13)])
 piece("BERRI",66155,(150,80,201,127),(52,48),[(2,15),(9,3),(25,1),(39,12),(49,39),(35,40),(24,23),(26,43),(9,44),(12,26)])
 piece("AIR",66460,(147,16,187,75),(40,56),[(1,29),(6,25),(10,15),(21,7),(23,1),(35,3),(37,19),(31,26),(38,33),(32,34),(34,56),(26,53),(24,45),(22,56),(18,55),(16,44),(8,46),(2,40)])
 piece("GLIDE",70531,(160,45,208,82),(48,36),[(1,12),(6,8),(12,8),(14,3),(20,1),(30,2),(38,9),(47,14),(41,19),(30,16),(22,7),(17,7),(21,19),(26,26),(22,27),(22,35),(9,35),(16,31),(15,26),(8,23),(14,20),(10,17),(5,16)])
 piece("BARN",70642,(102,44,189,76),(88,32),[(0,24),(12,11),(31,5),(54,4),(67,5),(78,11),(74,28),(51,28),(19,31),(6,30)])
 piece("LEAF",70925,(155,5,159,11),(64,16))
 piece("HILL",70953,(60,0,303,95),(208,80))
 piece("FIELD",70715,(40,0,302,59),(208,64))
 piece("MILL",70620,(26,0,303,52),(208,44))
 piece("DIRT",70796,(181,123,246,153),(64,32))
 piece("SHOOT",70796,(80,101,103,127),(22,26),[(0,3),(7,4),(9,9),(16,3),(21,4),(13,14),(14,24),(7,24),(6,12)])
 piece("BEE",70715,(139,69,192,96),(52,28),[(1,5),(12,4),(16,7),(15,0),(26,1),(32,7),(49,5),(52,9),(33,15),(24,25),(19,18),(14,17)])
 piece("FRONT",70925,(123,11,187,53),(64,48))
 piece("PROFILE",70898,(71,16,148,72),(64,48))
 piece("POST",70838,(205,123,214,155),(64,32))
 piece("BUTTONS",70838,(191,58,236,117),(64,64))
 piece("COAT",70838,(200,91,231,114),(64,32))
 piece("SLEEVE",70838,(247,53,294,69),(64,32))
 piece("REST",71081,(173,73,211,126),(38,54),[(1,14),(8,10),(8,1),(21,5),(24,11),(31,26),(37,47),(29,44),(33,52),(17,49),(13,45),(4,45),(6,36),(9,22)])
 piece("FIRST",71166,(167,76,216,121),(50,46),[(1,10),(10,5),(21,6),(26,16),(24,10),(28,3),(37,1),(46,9),(48,25),(41,35),(30,28),(34,22),(25,28),(30,37),(14,44),(6,42),(14,31),(6,24)])
 piece("SPIN",71284,(155,76,198,121),(44,46),[(0,25),(10,20),(11,6),(16,1),(35,3),(37,11),(42,28),(30,38),(25,44),(17,42),(15,36),(5,30)])
 piece("BARK",70796,(46,89,65,108),(64,32))
 piece("BROW",70796,(41,65,68,91),(64,32))
 piece("FRUIT",70732,(40,84,53,97),(64,32))
 piece("DODGE",71184,(161,76,226,123),(64,46),[(0,14),(7,9),(19,8),(24,11),(31,1),(47,3),(58,11),(64,27),(57,34),(43,27),(36,8),(29,13),(39,25),(29,31),(39,37),(25,41),(17,46),(20,31),(13,27),(16,21),(5,21)])
 piece("SIDE",70838,(79,80,161,122),(82,42),[(0,13),(15,10),(28,2),(48,1),(52,7),(59,3),(76,7),(81,16),(70,13),(63,21),(68,36),(57,41),(44,39),(48,25),(53,18),(52,9),(43,5),(38,18),(18,25),(5,22)])
 piece("AWAY",70715,(109,77,153,124),(44,48),[(1,34),(11,24),(15,11),(29,1),(41,1),(42,11),(38,19),(42,30),(38,37),(41,46),(24,45),(22,39),(10,41)])
 from PIL import ImageFilter
 for name,n,x,y,w,h in [('TITLE',70995,154,12,69,30),('KEY',71081,146,14,82,24),('HIT',71143,158,17,60,20),('JUMP',71184,163,12,80,35)]:
  print('#define L3_'+name+' (ROUTE+'+str(f.tell()//2)+')',file=hfile)
  a=shot(n)[y:y+h,x:x+w]
  pix=np.frombuffer(pack(a),'>u2').copy()
  g=shot(n).min(axis=2)
  low=np.array(Image.fromarray(g).filter(ImageFilter.GaussianBlur(radius=2.3)))[y:y+h,x:x+w]
  keep=(a.min(axis=2)>np.minimum(low.astype(float)*0.63+72,205))&(a.min(axis=2)>118)
  pix[keep.ravel()]=0xfff9
  iy,ix=np.indices(keep.shape)
  if name in ['KEY','JUMP']:
   circle=(ix-(63 if name=='KEY' else 61))**2+(iy-(16 if name=='KEY' else 15))**2<=54
   keep|=circle
   pix[circle.ravel()]=np.frombuffer(pack(a),'>u2')[circle.ravel()]
  if name=='JUMP':keep[24:,:13]=False
  pix[~keep.ravel()]=0
  f.write(pix.tobytes())
 print('Model and pose textures',f.tell())
 assert f.tell()<=241728
times=[71314,71316,71318,71320,71323,71327,71336,71350,71353,71357,71361,71365,71369,71374,71379,71384,71389,71393,71398,71404,71411,71425,71431,71438,71444,71450,71457,71463,71470,71495]
with open('pages.bin','wb') as f:
 for n in times:
  im=Image.fromarray(shot(n)).crop((26,0,304,180)).resize((240,135)).quantize(64,dither=Image.Dither.NONE)
  f.write(bytes([n-times[0]]))
  f.write(pack(np.array(im.getpalette(),'u1').reshape(-1,3)).ljust(512,b'\0'))
  f.write(im.tobytes())
with open('restart.bin','wb') as f:
 for n in range(71496,71545):
  im=Image.fromarray(shot(n)).resize((240,135)).quantize(20,dither=Image.Dither.NONE)
  f.write(pack(np.array(im.getpalette(),'u1').reshape(-1,3)).ljust(512,b'\0'))
  f.write(im.tobytes())
