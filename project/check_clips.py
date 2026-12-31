from pathlib import Path
import ctypes as c,re
lz=c.CDLL('liblz4.so.1')
r=Path('Twelve-Tales-N64-50.z64').read_bytes()
import struct,csv,hashlib
header=Path("layout.h").read_text()
def define(key):
 return int(re.search("#define "+key+r" (\d+)",header)[1])
with open("block_manifest.csv") as f:banks={row['bank']:row for row in csv.DictReader(f)}
def unpack_bank(name,start=None):
 entry=banks.pop(name)
 o=define(name+'_POS')
 assert int(entry['offset'])==o and (start is None or start==o)
 t=1048576+o
 decoded=bytearray()
 while True:
  n,size=struct.unpack_from('>II',r,t)
  t+=8
  if not n:
   assert size==0
   break
  assert n<=120864 and size<=131072
  buf=c.create_string_buffer(n)
  assert any(lz.LZ4_decompress_safe(r[t:t+size],buf,size-pad,n)==n for pad in range(8))
  decoded.extend(buf.raw)
  t+=size
 assert len(decoded)==int(entry["unpacked"]) and t-1048576-o==int(entry["storage"])
 assert hashlib.sha256(decoded).hexdigest()==entry["sha256"]
 return t-1048576
bank_count=len(banks)
for name in list(banks):
 if name=='LOFT':break
 unpack_bank(name)
pos=int(re.search(r'#define CLIP_POS (\d+)',Path('layout.h').read_text())[1])
sizes=list(map(int,re.search(r'clipSize\[\]=\{([^}]+)',Path('layout.h').read_text())[1].split(',')))
raw=Path('combat.bin').read_bytes()[485088:3785952]+Path('jump.bin').read_bytes()[513952:]+Path('barn.bin').read_bytes()[161792:]
assert len(sizes)==350 and len(raw)==350*19648
buf=c.create_string_buffer(19648)
for i,n in enumerate(sizes):
 data=r[1048576+pos:1048576+pos+n]
 assert any(lz.LZ4_decompress_safe(data,buf,n-k,19648)==19648 and buf.raw==raw[19648*i:19648*(i+1)] for k in range(8))
 pos+=n
assert pos==int(re.search(r'#define LOFT_POS (\d+)',Path('layout.h').read_text())[1])
pos=unpack_bank('LOFT',pos)
b=Path('arrival.bin').read_bytes()
pos=unpack_bank('BOOK2',unpack_bank('BOOK',pos))
assert pos==define('ARRIVAL_POS')
sizes=list(map(int,re.search(r'arrivalSize\[\]=\{([^}]+)',Path('layout.h').read_text())[1].split(',')))
assert len(sizes)==160
for i,n in enumerate(sizes):
 data=r[1048576+pos:1048576+pos+n]
 assert any(lz.LZ4_decompress_safe(data,buf,n-k,19648)==19648 and buf.raw==b[230400+19648*i:230400+19648*(i+1)] for k in range(8))
 pos+=n
pos=unpack_bank('BERRI2',unpack_bank('BERRI',pos))
raw=Path('lesson.bin').read_bytes()
sizes=list(map(int,re.search(r'lessonSize\[\]=\{([^}]+)',Path('layout.h').read_text())[1].split(',')))
assert len(sizes)==484
buf=c.create_string_buffer(32912)
for i,n in enumerate(sizes):
 data=r[1048576+pos:1048576+pos+n]
 assert any(lz.LZ4_decompress_safe(data,buf,n-k,32912)==32912 and buf.raw==raw[i*32912:i*32912+32912] for k in range(8))
 pos+=n
pos=unpack_bank('FARM',pos)
import struct
idx=int(re.search(r'#define INDEX_POS (\d+)',Path('layout.h').read_text())[1])
ix=struct.unpack_from('>1480I',r,1048576+idx)
for bank,n,k in [('ridge',290,1011),('mill',114,1302),('pool',61,1417)]:
 raw=Path(bank+'.bin').read_bytes()
 pos=unpack_bank(bank.upper(),pos)
 for i in range(n):
  assert pos==ix[k+i]
  end=ix[k+i+1]
  data=r[1048576+pos:1048576+end]
  assert any(lz.LZ4_decompress_safe(data,buf,len(data)-pad,32912)==32912 and buf.raw==raw[i*32912:i*32912+32912] for pad in range(8))
  pos=end
assert pos==idx
print("1459 indexed pictures verified")
o=list(map(int,re.findall('[0-9]+',Path('layout.h').read_text().splitlines()[0].split('{')[1])))
assert list(ix[:1011])==o
sound=list(map(int,header.split('soundLength[]={')[1].split('}')[0].split(',')))
assert len(sound)==1010
buf=c.create_string_buffer(115200)
for name,j,count in [('assets',0,500),('reward',500,510)]:
 with open(name+'.bin','rb') as f:
  for i in range(j,j+count):
   pix=f.read(115200);f.read(5120)
   data=r[1048576+o[i]:1048576+o[i+1]-sound[i]]
   assert any(lz.LZ4_decompress_safe(data,buf,len(data)-k,115200)==115200 and buf.raw==pix for k in range(8)),i
print('All 1010 opening and reward images decoded exactly.')

header=Path("layout.h").read_text()
for key in ["still","branches","clipSize","arrivalSize","lessonSize","soundLength"]:
 off=int(re.search(r"#define "+key+r" .filmIndex.(\d+)",header)[1])
 values=list(map(int,re.search(key+r".{4}([^}]+)",header)[1].split(",")))
 assert list(struct.unpack_from(">"+str(len(values))+"I",r,1048576+idx+off*4))==values
pos=1048576+idx+int(re.search(r"#define INDEX_BYTES (\d+)",header)[1])
for bank in ('lesson3',):
 assert int(re.search('#define '+bank.upper()+r'_ROM (0x[0-9a-f]+)',header)[1],16)==0x10000000+pos
 raw=Path(bank+'.bin').read_bytes()
 start=pos
 decoded=b''
 while True:
  n,size=struct.unpack_from('>II',r,pos)
  pos+=8
  if not n:break
  assert n<=120864 and size<=131072
  buf=c.create_string_buffer(n)
  assert any(lz.LZ4_decompress_safe(r[pos:pos+size],buf,size-pad,n)==n and buf.raw==raw[len(decoded):len(decoded)+n] for pad in range(8))
  decoded+=buf.raw
  pos+=size
 assert decoded==raw
 print(bank,len(raw),'bytes verified, stored in',pos-start)

pages=Path('pages.bin').read_bytes()
offsets,times=[list(map(int,header.split(key+'[]={')[1].split('}')[0].split(','))) for key in ('pageOff','pageTime')]
assert len(times)+1==len(offsets) and times==list(pages[::32913])
buf=c.create_string_buffer(32912)
for i,t in enumerate(times):
 assert pos==1048576+offsets[i]
 size=offsets[i+1]-offsets[i]
 assert any(lz.LZ4_decompress_safe(r[pos:pos+size],buf,size-pad,32912)==32912 and buf.raw==pages[i*32913+1:(i+1)*32913] for pad in range(8))
 pos+=size
print(len(times),'pause images verified')
offsets,sizes=[list(map(int,header.split(key+'[]={')[1].split('}')[0].split(','))) for key in ('restartPos','restartSize')]
raw=Path('restart.bin').read_bytes()
assert len(offsets)==len(sizes)==49
for i,(addr,size) in enumerate(zip(offsets,sizes)):
 start=addr-0x10000000
 assert any(lz.LZ4_decompress_safe(r[start:start+size],buf,size-pad,32912)==32912 and buf.raw==raw[i*32912:(i+1)*32912] for pad in range(8))
 assert start==pos
 pos+=size
print('49 restart images verified')
story,times=[list(map(int,header.split(key+'[]={')[1].split('}')[0].split(','))) for key in ('storyPos','storyTime')]
assert times==[int(x)-71545 for x in Path('story_times.csv').read_text().splitlines()[1:]]
raw=Path("story.bin").read_bytes()
assert len(raw)==32912*(len(story)-1)
for i,(o,end) in enumerate(zip(story,story[1:])):
 assert 1048576+o==pos
 size=end-o
 assert any(lz.LZ4_decompress_safe(r[pos:pos+size],buf,size-pad,32912)==32912 and buf.raw==raw[i*32912:(i+1)*32912] for pad in range(8))
 pos+=size
print(len(times),'new story pictures and',len(story)-1-len(times),'return corrections verified')
pos=1048576+unpack_bank('HILL',pos-1048576)
for key in ('ACTORS','GLEN','LINES','CROSSING','SHOAL','BASIN','LAST'):pos=1048576+unpack_bank(key,pos-1048576)
assert not banks
offsets=list(map(int,header.split('lastIndex[]={')[1].split('}')[0].split(',')))
book=Path('finalbook.bin').read_bytes()
assert len(book)==(len(offsets)-1)*21248
for i,(a,b) in enumerate(zip(offsets,offsets[1:])):
 assert pos==1048576+a
 size=b-a
 buf=c.create_string_buffer(21248)
 assert any(lz.LZ4_decompress_safe(r[pos:pos+size],buf,size-pad,21248)==21248 and buf.raw==book[i*21248:(i+1)*21248] for pad in range(8))
 pos+=size
print(len(offsets)-1,'ending pictures verified')
print(bank_count,'compressed banks verified against the build manifest')
print('Free packed bytes',0x4000000-pos)
assert pos==1048576+len(Path("packed.bin").read_bytes())
pos=0x40000
for bank in ('field','shore','stomp','duo','canal','brook'):
 assert int(re.search('#define '+bank.upper()+r'_ROM (0x[0-9a-f]+)',header)[1],16)==0x10000000+pos
 raw=Path(bank+'.bin').read_bytes()
 start=pos
 decoded=b''
 while True:
  n,size=struct.unpack_from('>II',r,pos)
  pos+=8
  if not n:break
  assert n<=120864 and size<=131072
  buf=c.create_string_buffer(n)
  assert any(lz.LZ4_decompress_safe(r[pos:pos+size],buf,size-pad,n)==n and buf.raw==raw[len(decoded):len(decoded)+n] for pad in range(8))
  decoded+=buf.raw
  pos+=size
 assert decoded==raw
 print(bank,len(raw),'bytes verified, stored in',pos-start)
assert pos<=0xf4000
art=Path('loft_materials.bin').read_bytes()
assert 0<len(art)<=0xc000 and len(art)%16==0 and r[0xf4000:0xf4000+len(art)]==art
print('Lower bank free',0xf4000-pos,'Loft materials',len(art))
