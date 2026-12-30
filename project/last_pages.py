from last_source import reference
import numpy as np,csv,ctypes as c
from PIL import Image
from pathlib import Path
frame=reference()
lz=c.CDLL('liblz4.so.1')
reward={int(r['source_frame']):int(r['candidate_index']) for r in csv.DictReader(open('ending_alignment.csv')) if r['candidate_bank']=='reward'}
# Retain the barn objective before and after the shared reward animation.
# The separate startup uses the exact concluding segment of this recording.
w,h=192,108
picks=[];raw=bytearray();sizes=[]
def select(a,b,step,tol):
 prev=None
 for i in range(a,b,step):
  x=frame(i)
  if prev is not None and abs(x[::2,::2].astype('i2')-prev[::2,::2]).mean()<tol:continue
  prev=x
  im=Image.fromarray(x).resize((w,h),Image.Resampling.LANCZOS).quantize(64,method=Image.Quantize.MEDIANCUT,dither=0)
  pal=np.zeros((256,3),'u2')
  tmp=np.array(im.getpalette(),dtype='u2').reshape(-1,3)
  pal[:len(tmp)]=tmp
  r,g,blue=pal.T>>3
  buf=((r<<11)|(g<<6)|(blue<<1)|1).astype('>u2').tobytes()+im.tobytes()
  picks.append((i,len(sizes)))
  out=c.create_string_buffer(131072)
  size=lz.LZ4_compress_HC(buf,out,len(buf),len(out),10)
  assert size>0
  sizes.append((size+7)&~7)
  raw.extend(buf)
 print(a,b,'cumulative',len(sizes),sum(sizes))
select(93984,94039,4,1.3)
for i in range(94039,94366,2):picks.append((i,-1-reward[i]))
select(94368,94460,5,1.6)
select(94460,94760,8,2.4)
select(94760,94998,6,2.3)
select(94998,94999,1,0)
picks.append((95765,-999))
select(95804,95944,4,0.5)
select(95944,95945,1,0)
assert all(f<95049 or f>=95804 or k==-999 for f,k in picks)
assert picks==sorted(picks)
Path('finalbook.bin').write_bytes(raw)
with open('last_pages.h','w') as f:
 print('#define FN_W',w,'\n#define FN_H',h,'\n#define FN_BYTES',w*h+512,file=f)
 print('static const short fnPage[][2]={'+','.join('{%d,%d}'%(i-93984,k) for i,k in picks)+'};',file=f)
 print('#define FN_N',len(picks),file=f)
with open('last_pages.csv','w') as f:
 wr=csv.writer(f);wr.writerow(['frame','source','index'])
 for i,k in picks:wr.writerow([i,'black' if k==-999 else 'reward' if k<0 else 'first recording',-k-1 if k<0 else k])
