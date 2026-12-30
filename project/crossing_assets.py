"""Artwork and alignment. The only external input is the first uploaded recording."""
import sys,hashlib,csv,subprocess
from pathlib import Path
import numpy as np
from PIL import Image,ImageDraw
video=Path(sys.argv[1])
assert hashlib.sha256(video.read_bytes()).hexdigest()=='75b401ff645fe17a7f91193f539456298e0a35fe759a1dcb6223c664d334acd3'
def rgb(buf):
 return np.stack([(buf>>11)&31,(buf>>6)&31,(buf>>1)&31],axis=-1).astype('i2')*8
def pic(a):
 r,g,b=np.moveaxis(a.astype('uint16')>>3,-1,0)
 return ((r<<11)|(g<<6)|(b<<1)|1).astype('>u2')
def read(t,n):
 b=subprocess.check_output(['ffmpeg','-v','error','-ss',str(t/25),'-i',str(video),'-frames:v',str(n),'-vf','scale=320:180:flags=lanczos:in_color_matrix=bt709','-pix_fmt','rgb24','-f','rawvideo','-'])
 return np.frombuffer(b,'u1').reshape(n,180,320,3)
ref=read(77308,3326)
def image(n):return Image.fromarray(ref[n-77308])
# Compare both earlier reward passes. Build a monotone alignment with sparse
# holds and a penalty for skipping captures. The book artwork must come from
# the earlier Furry Fist sequence rather than the other objective.
first=np.fromfile('reward.bin','>u2').reshape(510,-1)[:,:57600].reshape(-1,180,320)
records=np.frombuffer(Path('combat.bin').read_bytes()[485088:3785952],'u1').reshape(168,19648)
pal=records[:,:512].copy().view('>u2')
second=pal[np.arange(168)[:,None,None],records[:,512:].reshape(-1,104,184)[:,np.arange(180)*104//180][:,:,np.arange(320)*23//40]]
def track(a,b,candidates,nominal,step):
 values=rgb(candidates[:,::5,::5])
 cost={}; paths={}; errors={}
 for t in range(a,b):
  center=round((t-a)/step)+nominal
  best={}
  for k in range(max(0,center-21),min(len(values),center+22)):
   e=np.abs(values[k]-ref[t-77308,::5,::5]).mean()
   if t==a:score,prev=0,-1
   else:
    weights=[(cost[j]+abs((k-j)*step-1)*0.32,j) for j in range(k-4,k+1) if j in cost]
    if not weights:continue
    score,prev=min(weights)
   best[k]=score+e;paths[t,k]=prev;errors[t,k]=e
  cost=best
 k=min(cost,key=cost.get)
 out=[]
 for t in reversed(range(a,b)):
  out.append([t,k,round(errors[t,k],3)])
  k=paths[t,k]
 return out[::-1]
r=track(77308,77693,first,0,1)
s=track(77693,77802,second,133,3)
with open('reward_alignment.csv','w') as f:
 w=csv.writer(f);w.writerow(['frame','bank','record','earlier_frame','sample_rgb_mae'])
 for rows,prefix,start,stride in [(r,'reward',26110,1),(s,'combat',36152,3)]:
  for t,k,e in rows:w.writerow([t,prefix,k,start+k*stride,e])
  print(prefix,rows[0],rows[-1],round(np.mean([x[2] for x in rows]),3),max(rows,key=lambda a:a[2]))
with open('crossing_assets.h','w') as h,open('crossing.bin','wb') as bank:
 print('static const unsigned short crRepeat[]={'+','.join(str(k) for t,k,e in r+s)+'};',file=h)
 def piece(name,t,box,size,mask=None):
  im=image(t).crop(box).resize(size)
  array=np.array(im)
  if name in ('TURF','SWELL','PAVER','SEA','BRICK','CAUSTIC'):
   for axis in (0,1):
    b=array.swapaxes(0,axis)
    for k in range(8):
     low,high=b[k].astype('i4'),b[-1-k].astype('i4')
     b[k]=(low*(8+k)+high*(8-k))//16
     b[-1-k]=(high*(8+k)+low*(8-k))//16
  data=pic(array)
  if mask is not None:
   m=Image.new("L",size)
   p=ImageDraw.Draw(m)
   if mask=='oval':p.ellipse((0,0,size[0]-1,size[1]-1),fill=255)
   elif mask=='right':p.ellipse((0,0,size[0]*1.18,size[1]-1),fill=255)
   else:p.polygon([((x-box[0])*size[0]/(box[2]-box[0]),(y-box[1])*size[1]/(box[3]-box[1])) for x,y in mask],fill=255)
   data[np.asarray(m)==0]=0
  print('#define CR_'+name+' (CR_BASE+'+str(bank.tell()//2)+')',file=h)
  bank.write(data.tobytes())
 # Right page before and after the glove, with the full printed margins.
 piece('PAGE',77932,(0,0,320,180),(320,180))
 piece('COLOR',78192,(0,0,320,180),(256,144))
 piece('VIGNETTE',78214,(35,0,286,180),(152,96))
 piece('GLOVE',78145,(167,0,307,180),(112,144),[(174,0),(257,0),(270,32),(270,55),(279,57),(306,141),(306,180),(224,180),(177,96),(213,75),(169,34),(168,23),(179,20),(191,26)])
 piece('TIP',78123,(243,32,306,167),(48,104),[(244,45),(259,32),(278,34),(306,60),(306,149),(282,164),(249,113),(245,96),(252,92),(264,98)])
 for i,(t,x,y,X,Y) in enumerate([(78496,177,106,305,168),(78566,172,99,305,165),(79412,34,32,188,88),(79457,34,31,188,91),(80040,102,38,219,72),(80597,38,63,176,127)]):
  piece('SAY'+str(i),t,(x,y,X,Y),(128,52),'right' if i<2 else 'oval')
 piece('REACH',78237,(30,4,270,77),(192,62))
 piece('DUSK',79063,(52,0,294,46),(176,60))
 piece('TURF',79166,(45,90,132,161),(64,64))
 piece('PLANK',79358,(113,78,194,147),(64,32))
 piece('PAVER',79318,(148,130,220,165),(64,32))
 piece('SWELL',79412,(195,52,288,120),(64,64))
 piece('FIN',79366,(157,62,272,130),(64,64))
 piece('TAIL',79366,(115,92,158,113),(64,64))
 piece('FISH',79412,(141,94,178,119),(64,32))
 piece('MOUTH',79457,(141,94,178,119),(64,32))
 piece('DEEP',79705,(199,5,283,45),(64,32))
 piece('BACK',80005,(54,81,120,128),(64,64))
 piece('BRICK',79624,(66,19,144,74),(64,32))
 piece('WING',79213,(105,21,166,54),(48,24),[(106,24),(126,20),(139,32),(160,35),(164,45),(153,49),(137,48),(124,51),(125,43),(106,37)])
 piece('SHORE',79155,(38,0,304,78),(160,48))
 piece('WATERWALL',79318,(26,0,145,48),(104,32))
 piece('SEA',79569,(115,13,257,148),(64,64))
 piece('CAUSTIC',79624,(245,133,300,170),(64,64))
 piece('TAILTIP',79984,(137,107,155,122),(64,16))
 piece('HELM',79984,(162,112,185,120),(64,16))
 piece('CLOSE',79420,(138,78,181,137),(40,56),[(159,79),(166,91),(173,96),(180,111),(175,122),(164,132),(160,136),(153,127),(142,120),(139,103),(147,93)])
 piece('OPEN',79412,(138,78,181,137),(40,56),[(159,79),(166,91),(173,96),(180,111),(175,122),(164,132),(160,136),(153,127),(142,120),(139,103),(147,93)])
 piece('LEAP',79366,(78,6,278,166),(64,64))
 bank.write(bytes(-bank.tell()%16))
 print('bank bytes',bank.tell())
