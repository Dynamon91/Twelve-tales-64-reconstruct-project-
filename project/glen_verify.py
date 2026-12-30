"""Compare the scripted replay with every actual framebuffer switch, in order."""
import numpy as np,csv,sys,hashlib
from pathlib import Path
v=np.memmap(sys.argv[1],dtype='<u4',mode='r').reshape(-1,28800)
flips=np.memmap(sys.argv[2],dtype='<u4',mode='r').reshape(-1,28800)
host=np.memmap(sys.argv[3],dtype='<u2',mode='r').reshape(-1,57600)
rows=np.loadtxt('glen_schedule.csv',dtype=int,skiprows=1,delimiter=',')
assert len(rows)==len(host)==len(flips)-11,(len(rows),len(host),len(flips))
updates=np.flatnonzero([i>0 and not np.array_equal(v[i],v[i-1]) for i in range(len(v))])[10:]
base=int(updates[0])
idx=0;last=None
errors=[]
events={73176:'Wide view',73291:'Crossing',73489:'Scarecrow cut',73524:'Conker cut',73566:'Return to teacher',73621:'Follow',73962:'Punch prompt',74142:'Punch hit',74310:'Stomp lesson',74990:'Stomp hit',75215:'Air lesson',75694:'Air hit',75965:'Moving target lesson',76318:'First spin hit',76536:'Second spin hit',76574:'Third spin hit',76806:'Crate opens',76889:'Ammunition line',77178:'Bow',77211:'Congratulations',77270:'Gift appears',77307:'Last display'}
with open('glen_timing.csv','w') as f,open('glen_events.csv','w') as p:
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
  des=(t-73176)/25;time=(j-base)/60;delta=round((time-des)*1000,2);errors.append(delta)
  w.writerow([t,j,digest,delta])
  if t in events:ev.writerow([events[t],t,des,j,round(time,4),delta])
 assert idx==len(updates)
print(len(rows),"display buffers match host rendering in sequence")
print("First and last change",base,j,"distinct consecutive views",idx)
print("Worst display deviation in ms",max(map(abs,errors)),"mean absolute",round(np.mean(np.abs(errors)),3))
