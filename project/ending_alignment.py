"""Plan the final gift and separate restart using the first recording only.
This script generates measurements, never inserts a scene in the ROM.
"""
from pathlib import Path
import numpy as np,sys,csv,subprocess,hashlib
v=Path(sys.argv[1])
assert hashlib.sha256(v.read_bytes()).hexdigest()=='75b401ff645fe17a7f91193f539456298e0a35fe759a1dcb6223c664d334acd3'
def align(a,b,name,base,count):
 raw=subprocess.check_output(['ffmpeg','-v','error','-ss',str(a/25),'-i',str(v),'-frames:v',str(b-a+1),'-vf','scale=320:180:flags=lanczos:in_color_matrix=bt709','-pix_fmt','rgb24','-f','rawvideo','-'])
 frames=np.frombuffer(raw,'u1').reshape(b-a+1,180,320,3)
 x=np.memmap(name+'.bin',mode='r',dtype='>u2',shape=(count,60160))[:,:57600].reshape(-1,180,320)
 imgs=((x[...,None]>>np.array([11,6,1],'u2'))&31).astype('i2')
 imgs=(imgs<<3)|(imgs>>2)
 prev={};back={}
 for t,frame in enumerate(frames):
  scores={}
  for k in range(max(t-26,0),min(t+27,count)):
   err=np.abs(imgs[k,::5,27:304:5]-frame[::5,27:304:5]).mean()
   penalty,j=min(((prev[j]+.35*abs(k-j-1),j) for j in range(k-4,k+1) if j in prev),default=(0 if t==0 else float('inf'),-1))
   scores[k]=err+penalty;back[t,k]=j
  prev=scores
 k=min(prev,key=prev.get);rows=[]
 for t in reversed(range(len(frames))):
  d=np.abs(frames[t,:,26:304]-imgs[k,:,26:304])
  rows.append([t+a,name,k,k+base,round(d.mean(),4),round(d[:,:116].mean(),4),round(d[:,116:].mean(),4)])
  k=back[t,k]
 print(name,len(rows),'frames compared. Record range',rows[-1][2],rows[0][2], 'mean absolute RGB error',round(np.mean([r[4] for r in rows]),4))
 return rows[::-1]
with open('ending_alignment.csv','w') as f:
 w=csv.writer(f)
 w.writerow(['source_frame','candidate_bank','candidate_index','earlier_frame','active_rgb_mae','left_rgb_mae','right_rgb_mae'])
 w.writerows(align(93984,94367,'reward',26110,510))
 w.writerows(align(95804,95944,'assets',0,500))
