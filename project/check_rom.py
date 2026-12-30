from pcm34 import decode
from pathlib import Path
import re
r=Path("Twelve-Tales-N64-39.z64").read_bytes()
assert len(r)==64*1024*1024
o=list(map(int,re.findall('[0-9]+',Path('layout.h').read_text().splitlines()[0].split('{')[1])))
assert len(o)==1011
sizes=list(map(int,Path('layout.h').read_text().split("soundLength[]={")[1].split('}')[0].split(',')))
print('Recovered bytes',2560*1010-sum(sizes))
for start,n,name in [(0,500,"intro"),(500,510,"reward")]:
 pcm=Path("clean_"+name+".pcm").read_bytes()
 for i in range(n):
  end=1048576+o[start+i+1]
  assert decode(r[end-sizes[start+i]:end])==pcm[i*5120:i*5120+5120]
 print(name,n,"approved PCM blocks verified in cartridge")
