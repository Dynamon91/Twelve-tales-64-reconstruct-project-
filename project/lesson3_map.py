"""Align 25 Hz source frames to nominal 60 Hz replay intervals, zero based."""
import csv,sys,hashlib
import numpy as np
from pathlib import Path
src=Path(sys.argv[1])
assert hashlib.sha256(src.read_bytes()).hexdigest()=='75b401ff645fe17a7f91193f539456298e0a35fe759a1dcb6223c664d334acd3'
import subprocess
v=np.memmap(sys.argv[2],dtype='<u4',mode='r').reshape(-1,28800)
a=np.loadtxt('lesson3_timing.csv',delimiter=',',dtype=int)
assert a.shape[1]==9 and np.all(np.diff(a[:,0])==1)
updates=np.flatnonzero([i>0 and not np.array_equal(v[i],v[i-1]) for i in range(len(v))])
start,end=70577,71544
base=47
assert base in updates and len(v)>2368
_,x,z,h,tick,lesson,launch,paused,wait=a.T
air=np.r_[False, (h[1:]>0)&(h[:-1]==0)]
hit=np.r_[False, (launch[1:]>0)&(launch[:-1]==0)]
assert air.sum()==hit.sum()==2
jump=np.cumsum(air)
attack=np.cumsum(hit)
refs=[
(70784,'Enter tilled soil',z>=290),
(70873,'First jump',jump==1),
(70893,'Land behind the post',(jump==1)&(h==0)),
(70926,'Second jump',jump==2),
(70945,'Land facing back',(jump==2)&(h==0)),
(70971,'Lesson 3 title',lesson>=19),
(71034,'Button prompt',lesson>=96),
(71135,'Hit him if you can',lesson>=217),
(71165,'First attack',attack==1),
(71275,'Second attack',attack==2),
(71314,'Pause transition',paused==1)]
with open('lesson3_events.csv','w') as f:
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
with open('lesson3_frames.csv','w') as f:
 w=csv.writer(f)
 w.writerow(['reference_frame','source_seconds','nominal_vi','last_changed_display_vi','state_x_at_vi','state_z_at_vi','jump_height','tutorial_tick','target_flip_tick','paused','page_tick','source_rgb24_sha256','emulator_le_words_sha256'])
 for frame in range(start,end+1):
  rgb=p.stdout.read(640*360*3)
  assert len(rgb)==640*360*3
  i=base+round((frame-start)*60/25)
  j=updates[np.searchsorted(updates,i,side='right')-1]
  assert np.array_equal(v[i],v[j])
  row=a[i-a[0,0]] if frame<71496 else [""]*9
  w.writerow([frame,frame/25,i,j,*row[1:4],*row[5:9],hashlib.sha256(rgb).hexdigest(),hashlib.sha256(v[i]).hexdigest()])
assert p.wait()==0
print(end-start+1,'source frames indexed,',len(updates[(updates>=base)&(updates<=2368)]),'changed game displays')
# Check actual cut and sequence against the packed logo pictures.
from restart_check import indices
with open('lesson3_events.csv','a') as f:
 w=csv.writer(f)
 frame=71496
 delay=(indices[0]-base)/60
 t=(frame-start)/25
 w.writerow(['Return logo',frame,t,'',indices[0],round(delay,3),round(delay-t,3)])
assert indices[-1]>base+round((end-start)*60/25)
