"""Compare the scripted replay with every actual framebuffer switch, in order."""
import numpy as np,csv,sys,hashlib
from pathlib import Path
v=np.memmap(sys.argv[1],dtype='<u4',mode='r').reshape(-1,28800)
flips=np.memmap(sys.argv[2],dtype='<u4',mode='r').reshape(-1,28800)
host=np.memmap(sys.argv[3],dtype='<u2',mode='r').reshape(-1,57600)
rows=np.loadtxt('last_schedule.csv',dtype=int,skiprows=1,delimiter=',')
assert len(rows)==len(host)==len(flips)-11,(len(rows),len(host),len(flips))
updates=np.flatnonzero([i>0 and not np.array_equal(v[i],v[i-1]) for i in range(len(v))])[10:]
base=int(updates[0])
idx=0;last=None
errors=[]
events={87788: 'Hill', 87855: 'Crops', 87920: 'Tree', 88184: 'Sunflowers', 88360: 'Signpost', 88536: 'Approach', 88624: 'Stone passage', 88712: 'Target door', 88844: 'Turn away', 89152: 'Hive', 89328: 'Circling bees', 89540: 'Flying visitor', 89680: 'Stream', 89856: 'Bridge', 89972: 'Falls', 90084: 'Rafts', 90173: 'Water entry', 90276: 'Submerged', 90468: 'Surface', 90756: 'Raft jump', 91140: 'Exit lake', 91332: 'Hill at night', 91498: 'Purple pad', 91572: 'Bounce', 91796: 'Bars', 92064: 'Barn approach', 92097: 'Door opens', 92116: 'Black transition', 92148: 'Inside', 92343: 'Crates', 92616: 'First landing', 92704: 'Crate 1 breaks', 92906: 'Landing by intact crate', 93201: 'Pumpkin', 93318: 'Rafters', 93661: 'Crate 3 breaks', 93747: 'Contact', 93906: 'Beam', 93920: 'Crate 4 breaks', 93942: 'Present', 93984: 'Flash', 94008: 'Barn page', 94039: 'Gift flight', 94139: 'Desk', 94247: 'Unwrapping', 94351: 'Rainbow', 94368: 'Return', 94500: 'Barn Busters', 94820: 'Glove', 94898: 'Practice', 94998: 'Clean hold', 95765: 'Black', 95804: 'Restart', 95944: 'Last recorded image'}
with open('last_timing.csv','w') as f,open('last_events.csv','w') as p:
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
  des=(t-87788)/25;time=(j-base)/60;delta=round((time-des)*1000,2);errors.append(delta)
  w.writerow([t,j,digest,delta])
  if t in events:ev.writerow([events[t],t,des,j,round(time,4),delta])
 assert idx==len(updates)
print(len(rows),"display buffers match host rendering in sequence")
print("First and last change",base,j,"distinct consecutive views",idx)
print("Worst display deviation in ms",max(map(abs,errors)),"mean absolute",round(np.mean(np.abs(errors)),3))
