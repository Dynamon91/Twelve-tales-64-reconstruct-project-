from pcm34 import encode
import hashlib
approved={'assets': ('clean_intro.pcm', '5705a5129b7ba35dea4847a9db47932e30a1f5fe84e0bc2554166393525e689b'), 'reward': ('clean_reward.pcm', '3d177167ea5013982af420484dd3f78da404f9746063fad7614d415e94db2ec6')}
import numpy as np, struct
from pathlib import Path
import ctypes as c
lz=c.CDLL('liblz4.so.1')
def compress(b,films=False):
 out=c.create_string_buffer(131072)
 n=lz.LZ4_compress_HC(b,out,len(b),len(out),10)
 assert 0<n<131064
 restored=c.create_string_buffer(len(b))
 assert lz.LZ4_decompress_safe(out,restored,n,len(b))==len(b) and restored.raw==b
 data=out.raw[:(n+7)&~7]
 if films:
  out=c.create_string_buffer(131072)
  m=lz.LZ4_compress_HC(b,out,len(b),len(out),12)
  if 0<m<len(data)-7:
   assert lz.LZ4_decompress_safe(out,restored,m,len(b))==len(b) and restored.raw==b
   return out.raw[:(m+7)&~7]
 return data
with open('packed.bin','wb') as f,open('layout.h','w') as h:
 offsets=[0];soundSizes=[]
 for name,n in [('assets',500),('reward',510)]:
  file,digest=approved[name]
  clean=Path(file).read_bytes()
  if hashlib.sha256(clean).hexdigest()!=digest:raise ValueError('Unapproved voice mix')
  with open(name+'.bin','rb') as src:
   for i in range(n):
    b=src.read(115200);a=src.read(5120)
    assert len(b)==115200 and len(a)==5120
    if a!=clean[i*5120:i*5120+5120]:raise ValueError('Audio bank mismatch')
    if a[::4]!=a[2::4] or a[1::4]!=a[3::4]:raise ValueError("Expected identical channels")
    f.write(compress(b,True));block=encode(a);soundSizes.append(len(block));f.write(block);offsets.append(f.tell())
   if name=='assets':gallery=src.read()
  print(name,f.tell())
 print('// offset[]={',','.join(map(str,offsets)),'};',file=h)
 print('// static const unsigned short soundLength[]={',','.join(map(str,soundSizes)),'};',file=h)
 print('PCM unpacked vs packed',2560*1010,sum(soundSizes))
 still=[f.tell()]
 for i in range(50):
  f.write(compress(gallery[i*115200:(i+1)*115200]));still.append(f.tell())
 print('// static const u32 still[]={',','.join(map(str,still)),'};',file=h)
 manifest=['bank,offset,storage,unpacked,sha256']
 def put_bank(key,data):
  assert len(data)>0 and len(data)%16==0
  start=f.tell()
  print('#define '+key+'_POS',start,file=h)
  for off in range(0,len(data),120864):
   piece=data[off:off+120864]
   encoded=compress(piece)
   f.write(struct.pack('>II',len(piece),len(encoded))+encoded)
  f.write(bytes(8))
  manifest.append(','.join(map(str,[key,start,f.tell()-start,len(data),hashlib.sha256(data).hexdigest()])))
 guide=Path('approach.bin').read_bytes()
 assert len(guide)==7*115200
 put_bank('SIGN',guide[5*115200:6*115200])
 put_bank('ROUTE',Path('route.bin').read_bytes())
 tree=Path('tree.bin').read_bytes()
 put_bank('LAKE',Path('lake.bin').read_bytes()+Path('water.bin').read_bytes()+tree[:115200])
 branches=[f.tell()]
 for i in range(192):
  f.write(compress(tree[115200+32912*i:115200+32912*(i+1)]))
  branches.append(f.tell())
 print('// static const u32 branches[]={',','.join(map(str,branches)),'};',file=h)
 put_bank('GLADE',Path('glade.bin').read_bytes())
 put_bank('TRAIL',Path('trail.bin').read_bytes())
 cbt=Path('combat.bin').read_bytes()
 put_bank('COMBAT',cbt[:139488])
 for k in range(3):put_bank('CARD'+str(k),cbt[139488+k*115200:139488+(k+1)*115200])
 put_bank('CBEND',cbt[3785952:])
 j=Path('jump.bin').read_bytes()
 assert len(j)==513952+160*19648
 for k in range(10):put_bank('J'+str(k),j[k*32912:(k+1)*32912])
 put_bank('JBOOK',j[329120:444320])
 put_bank('JUMP',j[444320:513952])
 barn=Path('barn.bin').read_bytes()
 put_bank('BARN',barn[:161792])
 clips=[f.tell()]
 for seq in [cbt[485088:3785952],j[513952:],barn[161792:]]:
  for i in range(0,len(seq),19648):
   f.write(compress(seq[i:i+19648]))
   clips.append(f.tell())
 assert len(clips)==351
 print('#define CLIP_POS',clips[0],file=h)
 print('// static const unsigned short clipSize[]={',','.join(map(str,np.diff(clips))),'};',file=h)
 put_bank('LOFT',Path('loft.bin').read_bytes())
 print('Free bytes',0x3f00000-f.tell())
 b=Path('arrival.bin').read_bytes()
 put_bank('BOOK',b[:115200])
 put_bank('BOOK2',b[115200:230400])
 print('#define ARRIVAL_POS',f.tell(),file=h)
 sizes=[]
 for i in range(160):
  data=compress(b[230400+19648*i:230400+19648*(i+1)])
  sizes.append(len(data));f.write(data)
 print('// static const unsigned short arrivalSize[]={',','.join(map(str,sizes)),'};',file=h)
 arrivalList=sizes.copy()
 put_bank('BERRI',Path('berri.bin').read_bytes()[:241728])
 put_bank('BERRI2',Path('berri.bin').read_bytes()[241728:])
 print('Final free space',0x3f00000-f.tell())
 print('#define LESSON_POS',f.tell(),file=h)
 seq=Path('lesson.bin').read_bytes()
 assert len(seq)==484*32912
 sizes=[]
 for i in range(484):
  b=compress(seq[32912*i:32912*(i+1)])
  sizes.append(len(b));f.write(b)
 print('// static const unsigned short lessonSize[]={',','.join(map(str,sizes)),'};',file=h)
 put_bank('FARM',Path('training.bin').read_bytes())
 print('Remaining after lesson',0x3f00000-f.tell())
 # Store seek tables outside the boot program. All offsets are big endian.
 routeIndex=[]
 for name,count in [('ridge',290),('mill',114),('pool',61)]:
  b=Path(name+'.bin').read_bytes()
  assert len(b)==count*32912+241728
  put_bank(name.upper(),b[-241728:])
  for i in range(count):
   routeIndex.append(f.tell())
   f.write(compress(b[i*32912:(i+1)*32912]))
  routeIndex.append(f.tell())
 ix=offsets+routeIndex
 ix+=[0]*(-len(ix)%4)
 for key,vals in [('still',still),('branches',branches),('clipSize',np.diff(clips)),('arrivalSize',arrivalList),('lessonSize',sizes),('soundLength',soundSizes)]:
  print('#define '+key+' (filmIndex+'+str(len(ix))+')',file=h)
  ix.extend(map(int,vals))
 ix+=[0]*(-len(ix)%4)
 print('#define INDEX_POS',f.tell(),file=h)
 print('#define INDEX_BYTES',4*len(ix),file=h)
 assert len(ix)*4<=65536
 f.write(np.asarray(ix,'>u4').tobytes())
 assert f.tell()<=0x3f00000
 print('Remaining after pool',0x3f00000-f.tell())

 # Place the next patch after the fixed lookup table.
 raw=Path('lesson3.bin').read_bytes()
 assert 0<len(raw)<=241728
 print('#define LESSON3_ROM',hex(0x10100000+f.tell())+'u',file=h)
 for i in range(0,len(raw),120864):
  block=raw[i:i+120864]
  packed=compress(block)
  f.write(struct.pack('>II',len(block),len(packed))+packed)
 f.write(bytes(8))
 pages=Path('pages.bin').read_bytes()
 assert len(pages)%32913==0
 timestamps=[];offsets=[]
 for i in range(0,len(pages),32913):
  timestamps.append(pages[i])
  offsets.append(f.tell())
  f.write(compress(pages[i+1:i+32913]))
 offsets.append(f.tell())
 assert timestamps==sorted(set(timestamps)) and timestamps[0]==0
 print('static const u32 pageOff[]={'+','.join(map(str,offsets))+'};',file=h)
 print('static const unsigned char pageTime[]={'+','.join(map(str,timestamps))+'};',file=h)
 print('#define PAGE_COUNT',len(timestamps),file=h)
 # Absolute ROM offsets in the lower megabyte. Every unpack fits PI scratch.
 with open('lower.bin','wb') as bank:
  for name in ['field','shore','stomp','duo','canal','brook']:
   raw=Path(name+'.bin').read_bytes()
   assert len(raw)==972800 if name=='field' else 0<len(raw)<=241728
   print('#define '+name.upper()+'_ROM',hex(0x10040000+bank.tell())+'u',file=h)
   for i in range(0,len(raw),120864):
    block=raw[i:i+120864]
    packed=compress(block)
    bank.write(struct.pack('>II',len(block),len(packed))+packed)
   bank.write(bytes(8))
  # Extra lead-in captured after B quits from the pause book.
  frames=Path('restart.bin').read_bytes()
  assert len(frames)==49*32912
  positions=[];lengths=[]
  for j in range(49):
   packed=compress(frames[j*32912:(j+1)*32912])
   target,addr=f,0x10100000
   positions.append(addr+target.tell())
   lengths.append(len(packed))
   target.write(packed)
  for key,vals in [('restartPos',positions),('restartSize',lengths)]:
   print('static const u32 '+key+'[]={'+','.join(map(str,vals))+'};',file=h)
  print('Remaining after Lesson 3',0x3f00000-f.tell())
  assert f.tell()<=0x3f00000
  assert bank.tell()<=0xc0000
  print('Lower bank free',0xc0000-bank.tell())

 times=list(map(int,Path('story_times.csv').read_text().splitlines()[1:]))
 data=Path('story.bin').read_bytes()
 repairs=int(Path('return_alignment.h').read_text().split('NUM_REPAIR ')[1])
 assert times==sorted(set(times)) and len(data)==(len(times)+repairs)*32912 and times[0]==72045 and times[-1]<72668
 positions=[]
 for i in range(len(times)+repairs):
  positions.append(f.tell())
  f.write(compress(data[i*32912:(i+1)*32912]))
 positions.append(f.tell())
 print('static const u32 storyPos[]={'+','.join(map(str,positions))+'};',file=h)
 print('static const unsigned short storyTime[]={'+','.join(str(t-71545) for t in times)+'};',file=h)
 print('#define STORY_COUNT',len(times),file=h)
 print('Remaining after book',0x3f00000-f.tell())
 hill=Path('hill.bin').read_bytes()
 assert 0<len(hill)<=241728
 put_bank('HILL',hill)
 put_bank('ACTORS',Path('actors.bin').read_bytes())
 print('Free after repack',0x3f00000-f.tell())
 for key,limit in [('GLEN',241728),('LINES',161792)]:
  data=Path(key.lower()+'.bin').read_bytes()
  assert len(data)<=limit
  put_bank(key,data)
 put_bank('CROSSING',Path('crossing.bin').read_bytes())
 put_bank('SHOAL',Path('shoal.bin').read_bytes())
 put_bank('BASIN',Path('basin.bin').read_bytes())
 print('#define BASIN_ROM',hex(0x10100000+int(manifest[-1].split(',')[1]))+'u',file=h)
 put_bank('LAST',Path('last.bin').read_bytes())
 print('After last artwork',0x3f00000-f.tell())
 pages=Path('finalbook.bin').read_bytes()
 off=[];unit=21248
 assert len(pages)%unit==0
 for i in range(0,len(pages),unit):
  off.append(f.tell());f.write(compress(pages[i:i+unit]))
 off.append(f.tell())
 print('static const u32 lastIndex[]={'+','.join(map(str,off))+'};',file=h)
 Path("block_manifest.csv").write_text(chr(10).join(manifest)+chr(10))
 print('Remaining after finale',0x3f00000-f.tell())
 assert f.tell()<=0x3f00000
