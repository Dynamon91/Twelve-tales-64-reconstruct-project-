"""Compare the scripted replay with every actual framebuffer switch, in order."""
import numpy as np,csv,sys,hashlib
from pathlib import Path
v=np.memmap(sys.argv[1],dtype='<u4',mode='r').reshape(-1,28800)
flips=np.memmap(sys.argv[2],dtype='<u4',mode='r').reshape(-1,28800)
host=np.memmap(sys.argv[3],dtype='<u2',mode='r').reshape(-1,57600)
rows=np.loadtxt('crossing_schedule.csv',dtype=int,skiprows=1,delimiter=',')
assert len(rows)==len(host)==len(flips)-11,(len(rows),len(host),len(flips))
updates=np.flatnonzero([i>0 and not np.array_equal(v[i],v[i-1]) for i in range(len(v))])[10:]
base=int(updates[0])
idx=0;last=None
errors=[]
events={77308:'Gift flash',77464:'Desk',77573:'Gift close-up',77679:'Rainbow',77802:'New page',78145:'Glove',78169:'Color',78216:'Field',78258:'Birds',78471:'Gift dialogue',78534:'Swim instruction',78782:'Jump',79213:'Butterflies',79298:'Pier',79353:'Gift close-up',79364:'Fish',79398:'Fish dialogue view',79401:'Already eaten',79444:'Swim for it',79481:'Control back',79559:'Splash',79600:'Dive',80010:'First taunt',80587:'Second taunt',80633:'Last view'}
with open('crossing_timing.csv','w') as f,open('crossing_events.csv','w') as p:
 w=csv.writer(f);ev=csv.writer(p)
 w.writerow(['frame','changed_vi','image_sha256_be16','error_ms'])
 ev.writerow(['cue','frame','expected_seconds','observed_vi','observed_seconds','delta_ms'])
 for i,row in enumerate(rows):
  t=int(row[0]);pic=host[i].astype('>u2').tobytes()
  assert flips[11+i].byteswap().tobytes()==pic,(i,t,"Switch mismatch")
  digest=hashlib.sha256(pic).hexdigest()
  if digest==last:w.writerow([t,'',digest,'']);continue
  j=int(updates[idx]);idx+=1;last=digest
  assert v[j].byteswap().tobytes()==pic,(i,t,"VI mismatch")
  des=(t-77308)/25;time=(j-base)/60;delta=round((time-des)*1000,2);errors.append(delta)
  w.writerow([t,j,digest,delta])
  if t in events:ev.writerow([events[t],t,des,j,round(time,4),delta])
 assert idx==len(updates)
print(len(rows),"display buffers match host rendering in sequence")
print("First and last change",base,j,"distinct consecutive views",idx)
print("Worst display deviation in ms",max(map(abs,errors)),"mean absolute",round(np.mean(np.abs(errors)),3))
