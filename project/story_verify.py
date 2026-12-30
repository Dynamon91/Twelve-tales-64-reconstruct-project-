"""Verify every ROM output against decoded source assets and independent host renders."""
import csv,sys,hashlib
import numpy as np
from pathlib import Path
def expand(b):
 pal=np.frombuffer(b,dtype='>u2',count=256)
 pix=np.frombuffer(b,dtype='u1',offset=512).reshape(135,240)
 return pal[pix[(np.arange(180)*3//4)[:,None],(np.arange(320)*3//4)[None,:]]].astype('>u2').tobytes()
v=np.memmap(sys.argv[1],dtype='<u4',mode='r').reshape(-1,28800)
flips=np.memmap(sys.argv[2],dtype='<u4',mode='r').reshape(-1,28800)
hill=np.memmap(sys.argv[3],dtype='<u2',mode='r').reshape(-1,57600)
with open("return_alignment.csv") as f:align=list(csv.DictReader(f))
raw=Path("story.bin").read_bytes()
assets=Path("assets.bin").read_bytes()
times=list(map(int,Path('story_times.csv').read_text().splitlines()[1:]))
output=[]
def append(t,name,data):
 if output:assert output[-1][0]<t
 output.append((t,name,hashlib.sha256(data).digest()))
k=len(times)
for i,row in enumerate(align):
 if float(row['mean_rgb_difference_80x45'])>14:
  append(71545+i,"return patch",expand(raw[k*32912:(k+1)*32912]))
  k+=1
 else:
  j=int(row["boot_picture"])
  append(71545+i,"boot",assets[j*120320:j*120320+115200])
assert k*32912==len(raw)
for i,t in enumerate(times):
 append(t,"book and approach",expand(raw[i*32912:(i+1)*32912]))
for t in map(int,Path("hill_schedule.txt").read_text().splitlines()):
 append(t,"hill renderer",hill[t-72668].astype(">u2").tobytes())
assert len(output)+11==len(flips),(len(output),len(flips))
for i,(t,name,d) in enumerate(output):
 assert d==hashlib.sha256(flips[i+11].byteswap()).digest(),(i,t,name)
print(len(output),"buffer switches matched in order including",len(output)-500-len(times),"host hill renders")
changes=[]
for i in range(len(v)):
 if i and np.array_equal(v[i],v[i-1]):continue
 changes.append((i,hashlib.sha256(v[i].byteswap()).digest()))
assert changes[11][1]==output[0][2]
actual=changes[11:]
base=actual[0][0]
idx=0
marks={71545:'Opening',72045:'Title extension',72119:'Chase',72161:'Candle',72258:'White page',72277:'Book opens',72340:'Choice',72390:'Fade',72501:'Bridge',72668:'Crest',72698:'Yawn',72737:'Rise',72791:'Stretch',72829:'Mill cut',72860:'Arrival',72874:'Greeting',72907:'Lazybones',72965:'Presents',73023:'Scarecrow',73080:'Follow me',73139:'Departure',73157:'Clear sky',73175:'End'}
with open('story_events.csv','w') as f,open('story_timing.csv','w') as g:
 w=csv.writer(f)
 z=csv.writer(g)
 w.writerow(['cue','source_frame','expected_seconds','display_vi','display_seconds','difference_ms'])
 z.writerow(['frame','kind','changed_vi','image_sha256_be16','error_ms'])
 errors=[]
 for i,(t,name,d) in enumerate(output):
  if i and output[i-1][2]==d:
   z.writerow([t,name,'',d.hex(),''])
   continue
  j,h=actual[idx]
  assert d==h,(i,t,j)
  idx+=1
  delta=(j-base)/60-(t-71545)/25
  errors.append(delta)
  z.writerow([t,name,j,d.hex(),round(1000*delta,2)])
  if t in marks:w.writerow([marks[t],t,(t-71545)/25,j,round((j-base)/60,3),round(1000*delta,2)])
 assert idx==len(actual)
 print('Base',base,'last changed VI',actual[-1][0],'distinct successive pictures',idx)
 print('Largest absolute nominal timing deviation in milliseconds',round(max(map(abs,errors))*1000,2))
