"""Flag cuts for review, leaving the level associations open."""
import hashlib,sys,subprocess,csv
from pathlib import Path
import numpy as np
src=Path(sys.argv[1])
assert hashlib.sha256(src.read_bytes()).hexdigest()=='75b401ff645fe17a7f91193f539456298e0a35fe759a1dcb6223c664d334acd3'
s=73175
p=subprocess.Popen(['ffmpeg','-v','error','-ss',str(s/25),'-i',str(src),'-vf','scale=96:54:flags=area','-an','-f','rawvideo','-pix_fmt','rgb24','-'],stdout=subprocess.PIPE)
values=[]
while True:
 raw=p.stdout.read(96*54*3)
 if not raw:break
 pic=np.frombuffer(raw,'u1').reshape(54,96,3)[2:52,8:91].astype('i2')
 if values:
  diff=np.abs(pic-prev)
  values.append((diff.mean(),(diff.mean(2)>40).mean(),pic.mean()))
 else:values.append((0,0,pic.mean()))
 prev=pic
assert p.wait()==0 and len(values)==95945-s,len(values)
v=np.array(values);picks=[]
for i in range(1,len(v)):
 if v[i,0]<24 or v[i,1]<.28:continue
 if v[i,0]<np.max(v[max(0,i-5):i+6,0]):continue
 if v[i,0]<np.median(v[max(0,i-6):i+7,0])*2.4:continue
 picks.append(i)
with open("first_video_tail.csv","w") as f:
 w=csv.writer(f)
 w.writerow(['source_frame','mean_RGB_change_83x50','fraction_over_40','mean_RGB','cut_candidate'])
 marks=set(picks)
 for i,(a,b,c) in enumerate(values[1:],1):w.writerow([s+i,round(a,3),round(b,3),round(c,3),int(i in marks)])
print(len(values)-1,"successive comparisons,",len(picks),"large changes to review")
print("Candidates",*[s+i for i in picks])
