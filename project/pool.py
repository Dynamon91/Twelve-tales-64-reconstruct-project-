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
# Fish encounter
with open('pool.bin','wb') as f:
 for start,count,step in [(60978,37,4),(62128,16,4),(62612,8,4)]:
  for i in range(0,count,20):
   for im in frames(start+i*step,min(20,count-i)*step,240,135)[::step]:
    pic=Image.fromarray(im).quantize(colors=256,method=Image.Quantize.MEDIANCUT)
    pal=np.zeros((256,3),'u1')
    rgb=np.array(pic.getpalette(),'u1').reshape(-1,3)
    pal[:len(rgb)]=rgb
    f.write(pack(pal)+pic.tobytes())
 assert f.tell()==61*32912
 def piece(n,rect,size,poly=None):
  im=Image.fromarray(shot(n)).crop(rect)
  tex=np.frombuffer(pack(np.array(im.resize(size))),'>u2').copy()
  if poly:
   m=Image.new('L',im.size)
   ImageDraw.Draw(m).polygon(poly,fill=255)
   tex[np.array(m.resize(size)).ravel()<128]=0
  f.write(tex.tobytes())
 for n in [61126,61130]:piece(n,(26,0,304,38),(256,40))
 piece(61188,(98,0,262,115),(192,96))
 piece(61170,(131,66,163,82),(40,20),[(0,10),(21,1),(31,3),(18,14),(3,15)])
 piece(61576,(219,32,258,65),(40,32),[(1,12),(12,4),(24,1),(36,2),(27,11),(27,25),(11,28)])
 piece(61216,(115,24,229,97),(112,72),[(2,38),(11,19),(25,12),(39,4),(73,2),(96,9),(111,29),(110,45),(95,56),(84,68),(52,70),(31,67),(13,56)])
 piece(61233,(68,12,182,84),(112,72),[(2,40),(10,22),(25,10),(46,3),(72,3),(96,11),(110,26),(110,44),(93,61),(77,68),(48,69),(21,62)])
 piece(62700,(218,15,259,89),(40,72),[(2,13),(10,2),(24,2),(37,12),(37,57),(29,69),(16,72),(3,62)])
 piece(62580,(55,134,104,174),(40,32),[(2,19),(11,6),(26,2),(39,7),(47,15),(45,27),(34,36),(17,37),(6,32)])
 piece(62385,(146,82,188,136),(40,52),[(5,14),(20,2),(35,9),(38,19),(31,29),(37,45),(27,52),(19,43),(11,51),(2,46),(10,28)])
 piece(62780,(208,100,304,164),(96,64))
 f.write(bytes(69632*2+61*32912-f.tell()))
 piece(61600,(26,0,167,180),(256,144))
 piece(61126,(137,132,215,179),(64,48))
 piece(60972,(162,36,191,62),(32,28),[(1,3),(25,1),(28,22),(4,25)])
 piece(61126,(151,76,176,107),(24,32),[(0,10),(10,1),(23,8),(17,11),(20,21),(18,29),(9,27),(7,18)])
 piece(60950,(155,91,178,116),(24,32),[(3,13),(10,2),(19,5),(21,14),(18,14),(18,24),(7,23)])
 piece(61336,(108,65,146,96),(40,32),[(1,24),(10,19),(18,3),(29,1),(34,7),(30,14),(33,23),(24,28),(4,28)])
 piece(61528,(123,97,234,147),(72,32),[(1,23),(22,7),(55,1),(87,4),(109,36),(96,36),(98,46),(83,42),(75,30),(53,30),(39,22),(13,31)])
 piece(61968,(48,16,161,96),(56,40),[(0,24),(27,29),(39,5),(68,0),(95,14),(112,49),(67,75),(36,74),(21,55),(2,57)])
 piece(62017,(137,23,190,67),(48,40),[(0,27),(14,10),(34,0),(34,16),(50,9),(49,34),(34,29),(27,41),(14,38)])
 print(f.tell()-61*32912)
 assert f.tell()<=61*32912+241728
 f.write(bytes(61*32912+241728-f.tell()))
