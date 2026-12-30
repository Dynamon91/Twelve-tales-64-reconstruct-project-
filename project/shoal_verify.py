"""Compare the scripted replay with every actual framebuffer switch, in order."""
import numpy as np,csv,sys,hashlib
from pathlib import Path
v=np.memmap(sys.argv[1],dtype='<u4',mode='r').reshape(-1,28800)
flips=np.memmap(sys.argv[2],dtype='<u4',mode='r').reshape(-1,28800)
host=np.memmap(sys.argv[3],dtype='<u2',mode='r').reshape(-1,57600)
rows=np.loadtxt('shoal_schedule.csv',dtype=int,skiprows=1,delimiter=',')
assert len(rows)==len(host)==len(flips)-11,(len(rows),len(host),len(flips))
updates=np.flatnonzero([i>0 and not np.array_equal(v[i],v[i-1]) for i in range(len(v))])[10:]
base=int(updates[0])
idx=0;last=None
errors=[]
events={80634: 'Waterline', 80756: 'First jump', 80946: 'Underwater', 81511: 'Taunt', 82070: 'Arch', 82647: 'Dive', 82793: 'Approach', 82861: 'Hold raft 1', 82904: 'Pull up', 83059: 'Hold raft 2', 83152: 'First acorn', 83205: 'Miss raft 3', 83512: 'Fish returns', 84429: 'Remount', 84698: 'Miss raft 2', 85453: 'Final remount', 85593: 'Hold raft 2 again', 85744: 'Hold raft 3', 85825: 'Climb raft 3', 85918: 'Stone step', 85980: 'High ledge', 86058: 'Second acorn', 86337: 'Leave terrace', 86401: 'Dive', 87103: 'Dusk', 87589: 'First beach landing', 87653: 'Splash', 87733: 'Last landing', 87787: 'Hill'}
with open('shoal_timing.csv','w') as f,open('shoal_events.csv','w') as p:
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
  des=(t-80634)/25;time=(j-base)/60;delta=round((time-des)*1000,2);errors.append(delta)
  w.writerow([t,j,digest,delta])
  if t in events:ev.writerow([events[t],t,des,j,round(time,4),delta])
 assert idx==len(updates)
print(len(rows),"display buffers match host rendering in sequence")
print("First and last change",base,j,"distinct consecutive views",idx)
print("Worst display deviation in ms",max(map(abs,errors)),"mean absolute",round(np.mean(np.abs(errors)),3))
