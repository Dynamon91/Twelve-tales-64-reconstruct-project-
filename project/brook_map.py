"""Align 25 Hz source frames to nominal 60 Hz replay intervals, zero based."""
import csv,sys,hashlib
import numpy as np
from pathlib import Path
src=Path(sys.argv[1])
assert hashlib.sha256(src.read_bytes()).hexdigest()=='75b401ff645fe17a7f91193f539456298e0a35fe759a1dcb6223c664d334acd3'
import subprocess
v=np.memmap(sys.argv[2],dtype='<u4',mode='r').reshape(-1,28800)
a=np.loadtxt('brook_timing.csv',delimiter=',',dtype=int)
assert a.shape[1]==9 and np.all(np.diff(a[:,0])==1)
updates=np.flatnonzero([i>0 and not np.array_equal(v[i],v[i-1]) for i in range(len(v))])
start,end=68444,69380
base=50
assert base in updates and len(v)>2296
refs=[
(68784,'Water entry spray',a[:,8]>0),
(68974,'Acorn sparkle',a[:,6]>0),
(69140,'Wooden bridge approach under deck',a[:,2]>=1088),
(69300,'Left bank exit',(a[:,2]>1200)&(a[:,2]>=1216+(a[:,1]+74)*3))]
with open('brook_events.csv','w') as f:
 w=csv.writer(f)
 w.writerow(['visual_cue','reference_frame','reference_seconds_from_start','state_vi','next_changed_display_vi','display_seconds_from_start','estimated_delta_seconds'])
 for frame,name,mask in refs:
  assert np.any(mask)
  state=a[np.argmax(mask),0]
  display=updates[np.searchsorted(updates,state,side='right')]
  t=(frame-start)/25
  delay=(display-base)/60
  w.writerow([name,frame,t,state,display,round(delay,3),round(delay-t,3)])
p=subprocess.Popen(['ffmpeg','-v','error','-ss',str(start/25),'-i',str(src),'-frames:v',str(end-start+1),'-pix_fmt','rgb24','-f','rawvideo','-'],stdout=subprocess.PIPE)
with open('brook_frames.csv','w') as f:
 w=csv.writer(f)
 w.writerow(['reference_frame','source_seconds','nominal_vi','last_changed_display_vi','state_x_at_vi','state_z_at_vi','source_rgb24_sha256','emulator_le_words_sha256'])
 for frame in range(start,end+1):
  rgb=p.stdout.read(640*360*3)
  assert len(rgb)==640*360*3
  i=base+round((frame-start)*60/25)
  j=updates[np.searchsorted(updates,i,side='right')-1]
  assert np.array_equal(v[i],v[j])
  row=a[i-a[0,0]]
  w.writerow([frame,frame/25,i,j,*row[1:3],hashlib.sha256(rgb).hexdigest(),hashlib.sha256(v[i]).hexdigest()])
assert p.wait()==0
print(end-start+1,'source frames indexed,',len(updates[(updates>=50)&(updates<=2296)]),'changed game displays')
