"""Sample materials from fixed coordinates in the supplied primary recording."""
from last_source import reference
from PIL import Image,ImageDraw
import numpy as np
get=reference()
def frame(n):return Image.fromarray(get(n))
with open('last.bin','wb') as bank,open('last_assets.h','w') as header,open('last_samples.csv','w') as report:
 print('sample,source_frame,left,top,right,bottom,width,height,remaining_quad_coordinates',file=report)
 def patch(key,n,box,sz,mask=None,tile=False):
  art=frame(n)
  if len(box)==4:
   im=art.crop(box).resize(sz,Image.Resampling.LANCZOS)
  else:
   im=art.transform(sz,Image.Transform.QUAD,box,Image.Resampling.BICUBIC)
  array=np.array(im)
  if key=='WASH':
   # Feather the raft perimeter into water from the same route.
   water=np.array(frame(90493).crop((32,72,129,150)).resize(sz))
   y,x=np.mgrid[-1:1:32j,-1:1:64j]
   alpha=np.clip((1-(x**4+y**4)**.25)*3,0,1)[...,None]
   array=(array*alpha+water*(1-alpha)).astype('u1')
  if key=='TARGET':
   # The live character occludes the lower center. Use the same target's upper arc.
   array[59:,58:89]=array[20::-1,58:89]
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
  print('#define FN_'+key+' (FN_BASE+'+str(bank.tell()//2)+')',file=header)
  print(key,n,*box[:4],*sz,' '.join(map(str,box[4:])),sep=',',file=report)
  bank.write(tex.tobytes())
 # Warm dusk and the field.
 patch('RIDGE',87855,(39,0,180,83),(160,64))
 patch('CROP',87964,(198,140,278,171),(64,32),tile=True)
 patch('BARK',87855,(201,54,221,77),(64,32),tile=True)
 patch('TRUNK',87855,(192,49,236,132),(48,90),[(194,50),(202,54),(212,48),(218,53),(226,49),(232,58),(228,97),(235,130),(194,129),(197,100)])
 patch('HEATH',87788,(44,100,98,153),(64,64),tile=True)
 patch('MILL',88184,(30,14,80,109),(64,64))
 patch('PORCH',88184,(99,2,236,112),(132,106),[(105,44),(178,3),(225,24),(233,42),(230,111),(102,111)])
 patch('BLOOM',88184,(192,92,245,149),(44,48),'oval')
 patch('LANE',88228,(70,105,114,151),(64,64),tile=True)
 patch('BOARD',88360,(27,41,164,76),(140,38),[(28,40),(89,46),(95,53),(161,62),(161,75),(90,69),(65,76),(64,63),(28,54)])
 patch('POST',88360,(92,88,103,135),(64,32),tile=True)
 patch('TWILIGHT',88316,(167,1,297,57),(160,48))
 patch('ROAD',88536,(66,128,107,164),(64,64),tile=True)
 patch('GROVE',88536,(34,24,106,108),(68,86),[(39,54),(51,33),(82,24),(102,47),(97,71),(76,77),(75,108),(65,108),(65,72),(40,62)])
 patch('NIGHT',89096,(63,0,240,26),(176,32))
 patch('DARK',88536,(210,13,258,85),(64,64),tile=True)
 patch('TURF',89460,(216,60,288,136),(64,64),tile=True)
 patch('PAVING',88624,(119,105,150,155),(64,64),tile=True)
 patch('GATE',88676,(97,0,248,122),(64,64))
 patch('RED',88712,(37,33,78,94),(64,32),tile=True)
 patch('TARGET',88712,(92,29,220,109),(128,80),'oval')
 # Bee nest, moonlit stream and lake.
 patch('MOON',89768,(167,0,213,26),(48,24),[(169,26),(178,9),(197,1),(212,0),(196,13),(185,26)])
 patch('HILL',89768,(37,31,144,74),(128,40))
 patch('GOLD',89208,(44,109,91,139),(64,32),tile=True)
 patch('PAD',89152,(79,109,91,124),(64,64))
 patch('HORNET',89540,(133,56,192,85),(60,30),[(135,59),(157,68),(165,63),(172,68),(189,57),(176,75),(167,84),(153,80)])
 patch('RAIL',89815,(205,65,254,90),(64,32),tile=True)
 patch('SHALLOWS',90420,(258,130,298,173),(64,64),tile=True)
 patch('NIGHTWATER',90084,(213,42,289,88),(64,64),tile=True)
 patch('EVENING',91498,(48,54,119,79),(128,32))
 patch('MAT',91572,(108,168,190,177),(64,32))
 patch('RIVER',91796,(40,130,92,153),(64,32),tile=True)
 patch('CAGE',91796,(135,29,226,109),(92,84),[(134,104),(137,62),(150,44),(182,31),(216,45),(225,105)])
 patch('TILLED',91796,(237,122,292,169),(64,32),tile=True)
 patch('PLASTER',92091,(26,12,100,110),(64,64))
 patch('BLUE',92078,(157,37,266,120),(128,96))
 patch('BLUE2',92097,(189,0,246,136),(64,64))
 # Room materials.
 patch('BEAM',92343,(248,27,269,88),(64,32),tile=True)
 patch('THATCH',92148,(60,1,246,20),(64,32),tile=True)
 patch('WHITE',92148,(56,32,115,100),(64,64))
 patch('SHADE',93845,(189,26,249,75),(64,64))
 patch('STONE',92996,(200,54,232,78),(64,64),tile=True)
 patch('EARTH',92343,(39,126,133,173),(64,64),tile=True)
 patch('BAR',92343,(25,59,107,114),(84,58))
 patch('CRATE',92460,(69,79,75,149,193,157,200,83),(64,64))
 patch('LID',92460,(98,44,68,76,200,83,201,47),(64,64))
 patch('RIM',92460,(92,76,177,87),(64,16))
 patch('JACK',93190,(253,36,253,51,283,51,283,36),(64,16))
 patch('RIND',93270,(122,94,122,126,164,126,164,94),(64,16))
 patch('PRESENT',93975,(33,79,172,178),(64,64))
 patch('GIFTBLUE',93942,(105,66,106,164,179,146,179,70),(64,64))
 patch('RIBBON',93942,(47,70,47,146,104,164,104,66),(64,64))
 patch('SILT',90276,(75,104,155,177),(64,64),tile=True)
 patch('RIPPLE',90493,(32,72,129,150),(64,64),tile=True)
 patch('WASH',90884,(32,120,289,174),(64,32),tile=True)
 patch('SHORE',90884,(44,64,129,91),(64,32),tile=True)
 patch('BLUFF',90633,(27,1,297,82),(128,16))
 patch('CORNERCOAT',92780,(29,5,29,106,129,62,129,5),(64,16))
 patch('LOFTWALL',93542,(62,12,62,69,298,77,298,5),(48,12))
 patch('SLABS',93438,(201,127,294,174),(32,12))
 bank.write(bytes(-bank.tell()%16))
 print('Material bank bytes',bank.tell())
 assert bank.tell()<=0x72800
