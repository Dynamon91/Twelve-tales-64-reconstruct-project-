from PIL import ImageDraw
"""Crossing and four attacks from the first recording."""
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
clip=frames(73176,4132,320,180)
def shot(n):return clip[n-73176] if 73176<=n<=77307 else frames(n,1,320,180)[0]
with open("glen.bin","wb") as f,open("glen_assets.h","w") as hfile:
 def piece(name,n,rect,size,poly=None):
  print("#define GL_"+name+" (ROUTE+"+str(f.tell()//2)+")",file=hfile)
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
 def cut(name,n,rect,size,poly):
  piece(name,n,rect,size,[(x-rect[0],y-rect[1]) for x,y in poly])
 # Projected surfaces, including two sides of the grassy river bank.
 piece("GRASS",73374,(204,133,285,171),(64,64))
 piece("GREEN",73217,(233,116,302,171),(64,64))
 piece("DIRT",73426,(29,78,148,169),(64,64))
 piece("RED",75734,(47,105,149,165),(64,64))
 piece("RIVER",73291,(30,48,140,110),(64,64))
 piece("PATH",73176,(52,126,104,161),(64,32))
 piece("WALL",73491,(38,52,124,119),(64,64))
 piece("HEDGE",73491,(28,7,299,58),(160,32))
 piece("HIGH",73780,(25,6,301,60),(192,48))
 piece("DALE",73176,(27,1,297,84),(192,56))
 piece("STREAM",73524,(202,9,301,111),(96,64))
 piece("BARN",73217,(86,0,226,54),(112,44))
 piece("WHITE",73923,(198,13,258,58),(64,32))
 piece("STONE",73176,(196,119,255,164),(64,32))
 piece("POST",73191,(165,66,170,98),(64,16))
 piece("BARK",74134,(97,21,111,76),(64,32))
 piece("EYES",74134,(106,23,131,49),(64,32))
 piece("LEAF",73491,(166,77,173,85),(64,8))
 piece("HEAD",73491,(147,85,191,116),(64,48))
 piece("BACK",73923,(154,53,208,92),(64,32))
 piece("COAT",73491,(149,114,186,147),(64,32))
 piece("PURPLE",73491,(122,118,144,126),(64,32))
 piece("WOOD",73491,(111,119,120,125),(64,8))
 piece("FUR",73524,(95,70,133,90),(64,16))
 piece("BIB",73524,(160,91,177,106),(64,16))
 piece("SHOES",73524,(172,126,182,135),(64,8))
 piece("TIP",73524,(66,56,94,77),(64,16))
 piece("FACE",73524,(146,48,187,86),(64,48))
 piece("TAIL",73524,(86,72,131,95),(64,16))
 piece("BOX",76782,(139,108,165,123),(64,32))
 piece("GIFT",77299,(151,106,214,146),(64,32))
 piece("PUMPKIN",74611,(211,85,264,134),(64,32))
 piece("GRIN",76463,(213,113,273,148),(64,32))
 cut("PLANT",73996,(83,99,116,133),(28,32),[(84,101),(95,104),(101,112),(110,104),(115,104),(113,113),(106,117),(110,130),(98,132),(91,124),(94,116),(86,112)])
 cut("FLOWER",72674,(205,96,241,133),(20,20),[(206,111),(209,101),(216,97),(228,97),(238,104),(239,115),(230,121),(228,125),(240,121),(233,131),(224,132),(209,125),(221,125),(220,121),(211,117)])
 piece("LEFT",73165,(25,36,66,55),(48,20))
 piece("MILL",72674,(171,15,230,34),(64,20))
 cut("RAVEN",73491,(266,76,306,131),(40,56),[(267,77),(282,83),(305,104),(305,114),(281,126),(276,130),(268,122),(279,118),(275,108)])
 cut("WINGS",73508,(243,75,292,110),(48,32),[(244,77),(260,79),(273,90),(288,81),(290,85),(282,99),(277,105),(258,108),(268,99),(256,94)])
 cut("FLY",73925,(26,9,109,57),(64,40),[(25,21),(47,24),(49,11),(76,20),(85,40),(107,46),(106,55),(69,51),(57,55),(46,46),(26,35)])
 cut("BEE",73291,(131,11,176,35),(44,24),[(132,21),(146,19),(155,12),(160,20),(176,18),(174,27),(155,32),(143,27)])
 cut("DUST",73899,(115,85,162,121),(40,32),[(122,90),(144,86),(159,96),(152,111),(133,118),(117,105)])
 cut("AMMO",76925,(258,37,300,58),(32,16),[(258,43),(270,40),(292,38),(298,48),(291,56),(268,57)])
 cut("SPARK",77258,(181,94,218,122),(24,24),[(181,97),(207,95),(217,108),(205,121),(185,114)])
 f.write(bytes(-f.tell()%16))
 print('glen bytes',f.tell())
with open("lines.bin","wb") as f,open("glen_assets.h","a") as hfile:
 # Identical-sized speech masks let the camera move without replaying the frame.
 print('#ifdef __mips__\n#define GL_TEXT ((const Pixel*)0x80060000u)\n#else\nstatic Pixel glText[80896];\n#define GL_TEXT glText\n#endif',file=hfile)
 rows=[
 (73508,67,40,208,85),(73553,69,46,156,84),(73604,52,30,193,78),
 (73925,92,51,162,80),(73990,125,1,216,44),
 (74311,50,5,183,53),(74549,62,20,190,62),(74487,25,7,108,39),
 (75230,51,6,201,51),(75305,51,6,201,48),(75390,51,6,201,48),
 (76006,71,6,191,59),(76097,70,6,191,56),(76187,70,6,191,56),
 (76920,100,14,248,66),(77238,77,33,203,76),(77277,45,33,174,76)]
 for i,(n,x,y,X,Y) in enumerate(rows):
  w,h=X-x,Y-y
  m=Image.new("L",(w,h))
  ImageDraw.Draw(m).ellipse((-w//3 if i==7 else 0,0,w-1,h-1),fill=255)
  pic=Image.fromarray(shot(n)).crop((x,y,X,Y))
  a=np.frombuffer(pack(np.array(pic.resize((108,40)))),">u2").copy()
  a[np.array(m.resize((108,40))).ravel()<128]=0
  f.write(a.tobytes())
 for n in (76896,76925,76941,76956):
  pic=Image.fromarray(shot(n)).crop((260,9,302,34))
  a=np.frombuffer(pack(np.array(pic.resize((40,24)))),">u2").copy()
  p=a.reshape(24,40)
  p[:3,:3]=p[-3:,:3]=0
  f.write(a.tobytes())
 print('lines bytes',f.tell())
