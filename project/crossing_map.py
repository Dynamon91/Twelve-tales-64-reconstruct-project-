"""Align first recording to the direct D-pad Right + Start replay at nominal 60 Hz."""
import csv,sys,hashlib,subprocess
import numpy as np
from pathlib import Path
src=Path(sys.argv[1])
assert hashlib.sha256(src.read_bytes()).hexdigest()=='75b401ff645fe17a7f91193f539456298e0a35fe759a1dcb6223c664d334acd3'
v=np.memmap(sys.argv[2],dtype='<u4',mode='r').reshape(-1,28800)
with open("crossing_timing.csv") as f:timeline=list(csv.DictReader(f))
vis=[int(i['changed_vi']) for i in timeline if i['changed_vi']]
base=vis[0]
start,end=77308,80633
p=subprocess.Popen(['ffmpeg','-v','error','-ss',str(start/25),'-i',str(src),'-frames:v',str(end-start+1),'-pix_fmt','rgb24','-f','rawvideo','-'],stdout=subprocess.PIPE)
with open("crossing_frames.csv","w") as f:
 w=csv.writer(f)
 w.writerow(['reference_frame','source_seconds','nominal_vi','last_changed_display_vi','source_rgb24_sha256','emulator_le_words_sha256'])
 for frame in range(start,end+1):
  rgb=p.stdout.read(640*360*3)
  assert len(rgb)==640*360*3
  i=base+round((frame-start)*60/25)
  j=vis[np.searchsorted(vis,i,side='right')-1]
  assert np.array_equal(v[i],v[j])
  w.writerow([frame,frame/25,i,j,hashlib.sha256(rgb).hexdigest(),hashlib.sha256(v[i]).hexdigest()])
assert p.wait()==0
print(end-start+1,'source frames indexed,',len(vis),'changed game displays')
