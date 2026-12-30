"""Generate the lake bank from individually selected views of recording one."""
import hashlib,sys,subprocess
from pathlib import Path
import numpy as np
from PIL import Image,ImageDraw
src=Path(sys.argv[1])
assert hashlib.sha256(src.read_bytes()).hexdigest()=='75b401ff645fe17a7f91193f539456298e0a35fe759a1dcb6223c664d334acd3'
views={}
def frame(n):
 if n not in views:
  raw=subprocess.check_output(['ffmpeg','-v','error','-ss',str(n/25),'-i',str(src),'-frames:v','1','-vf','scale=320:180:flags=lanczos:in_color_matrix=bt709','-pix_fmt','rgb24','-f','rawvideo','-'])
  views[n]=Image.fromarray(np.frombuffer(raw,'u1').reshape(180,320,3))
 return views[n]
with open('shoal.bin','wb') as bank,open('shoal_assets.h','w') as header,open('shoal_samples.csv','w') as report:
 print('sample,source_frame,left,top,right,bottom,width,height,remaining_quad_coordinates',file=report)
 def patch(key,n,box,sz,mask=None,tile=False):
  art=frame(n)
  if len(box)==4:
   im=art.crop(box).resize(sz,Image.Resampling.LANCZOS)
  else:
   im=art.transform(sz,Image.Transform.QUAD,box,Image.Resampling.BICUBIC)
  array=np.array(im)
  if tile:
   for axis in (0,1):
    b=array.swapaxes(0,axis)
    for k in range(7):
     l,r=b[k].astype('i4'),b[-1-k].astype('i4')
     b[k]=(l*(7+k)+r*(7-k))//14
     b[-1-k]=(r*(7+k)+l*(7-k))//14
  r,g,b=np.moveaxis(array.astype('u2')>>3,2,0)
  tex=((r<<11)|(g<<6)|(b<<1)|1).astype('>u2')
  if mask is not None:
   m=Image.new('L',sz)
   p=ImageDraw.Draw(m)
   if mask=='oval':p.ellipse((0,0,sz[0]-1,sz[1]-1),fill=255)
   else:p.polygon([((x-box[0])*sz[0]/(box[2]-box[0]),(y-box[1])*sz[1]/(box[3]-box[1])) for x,y in mask],fill=255)
   tex[np.asarray(m)==0]=0
   if key=='FROND':
    R,G,B=np.moveaxis(array.astype('i4'),2,0)
    tex[(R>G+9)|(R>190)|(B>132)]=0
  print('#define SQ_'+key+' (SQ_BASE+'+str(bank.tell()//2)+')',file=header)
  print(key,n,*box[:4],*sz,' '.join(map(str,box[4:])),sep=',',file=report)
  bank.write(tex.tobytes())
 # Corners of the board from near the third landing. A separate layer describes its rim.
 patch('PLANK',85849,(90,89,61,108,226,169,250,134),(64,32))
 patch('TOP',85849,(71,92,42,119,237,173,295,115),(64,64))
 patch('END',83146,(66,114,230,127),(64,16))
 patch('SIDE',82862,(186,79,238,95),(64,16))
 patch('METAL',85849,(231,110,249,121),(16,12),'oval')
 patch('RING',84448,(65,123,136,157),(64,24),'oval')
 patch('STONE',86140,(53,53,43,144,131,137,123,49),(64,64),tile=True)
 patch('MOSS',83886,(74,16,173,53),(64,32),tile=True)
 patch('WALL',80644,(122,4,236,48),(64,32),tile=True)
 patch('PIER',83270,(82,67,137,139),(64,64),tile=True)
 patch('CORAL',81104,(113,57,126,93),(64,32))
 patch('SAND',82862,(64,66,103,87),(64,32),tile=True)
 patch('BAY',84448,(205,67,280,148),(64,64),tile=True)
 patch('DEEP',84584,(243,54,292,138),(64,64),tile=True)
 patch('WAVE',82820,(202,100,280,174),(64,64),tile=True)
 patch('LIGHT',82685,(30,56,95,137),(64,64),tile=True)
 patch('GREEN',81104,(205,65,283,162),(64,64),tile=True)
 patch('SHALLOW',82491,(205,105,279,166),(64,64),tile=True)
 patch('PINK',81472,(212,76,290,149),(64,64),tile=True)
 patch('FOAM',86220,(194,25,287,49),(64,32),tile=True)
 patch('SHELF',82820,(51,1,290,85),(224,64))
 patch('CLEAR',80817,(27,1,302,58),(224,56))
 patch('LIME',87787,(52,91,113,139),(64,64),tile=True)
 patch('SKIN',83355,(147,17,178,66),(64,32),tile=True)
 patch('TIPS',83355,(159,8,175,26),(64,16))
 patch('GLOVE',80979,(158,123,168,139),(64,16))
 patch('SHOES',83270,(148,104,161,122),(64,16))
 patch('SUN',87410,(95,1,274,48),(176,44))
 patch('CLIFF',82820,(27,2,300,50),(240,58))
 patch('CLOUD',82491,(102,2,295,46),(176,48))
 patch('HILL',87787,(106,24,302,78),(184,48))
 patch('SLOPE',82613,(27,0,276,51),(176,40))
 patch('FALL',86220,(205,0,291,40),(64,64),tile=True)
 patch('TOWER',87410,(49,7,67,43),(64,32))
 patch('FROND',87599,(175,43,202,123),(36,52),[(176,74),(184,86),(180,63),(188,78),(188,51),(193,74),(200,60),(196,93),(200,83),(193,121),(186,113)])
 patch('NUT',83146,(113,61,148,89),(48,40),[(115,76),(121,68),(131,63),(141,69),(146,78),(137,86),(122,84)])
 patch('SCHOOL',81240,(165,66,212,105),(48,40),[(166,85),(171,69),(190,70),(207,82),(210,95),(191,100),(176,94),(172,103)])
 patch('TALK',81538,(114,65,240,100),(132,38),'oval')
 patch('SECOND',83537,(87,24,183,82),(104,56),'oval')
 patch('GLINT',83160,(136,75,174,113),(40,40),[(136,89),(148,87),(153,76),(159,85),(172,82),(167,94),(172,103),(160,102),(154,111),(146,102),(137,102),(143,96)])
 bank.write(bytes(-bank.tell()%16))
 print('Lake material bank',bank.tell())
 assert bank.tell()<=0x51600
