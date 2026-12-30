"""Return from Lesson 3, first recording only. Run with the first MP4."""
import subprocess as sp, numpy as np,sys,hashlib
from pathlib import Path
from PIL import Image
src=Path(sys.argv[1])
assert hashlib.sha256(src.read_bytes()).hexdigest()=='75b401ff645fe17a7f91193f539456298e0a35fe759a1dcb6223c664d334acd3'
def frames(start,n,w,h):
 b=sp.check_output(['ffmpeg','-v','error','-ss',str(start/25),'-i',str(src),'-frames:v',str(n),'-vf',f'scale={w}:{h}:flags=lanczos:in_color_matrix=bt709','-pix_fmt','rgb24','-f','rawvideo','-'])
 return np.frombuffer(b,'u1').reshape(n,h,w,3)
def pack(a):
 r,g,b=np.moveaxis(a.astype('uint16')>>3,-1,0)
 return ((r<<11)|(g<<6)|(b<<1)|1).astype('>u2').tobytes()
# Re-use boot images by matching on a small monotonic window.
a=frames(0,500,80,45).astype('i2')
b=frames(71545,500,80,45).astype('i2')
m=[]
for i,pic in enumerate(b):
 lo=max(0,i-6,m[-1] if m else 0)
 k=min(range(lo,min(500,i+7)),key=lambda j: abs(a[j]-pic).mean()+abs(j-i)*.02)
 m.append(k)
with open("return_alignment.csv","w") as f:
 print("source,boot_picture,mean_rgb_difference_80x45",file=f)
 for i,k in enumerate(m):print(71545+i,k,round(abs(a[k]-b[i]).mean(),4),sep=',',file=f)
print('matched',m[:20],m[-20:],np.mean(abs(a[m]-b)),np.max(np.mean(abs(a[m]-b),axis=(1,2,3))))
fix=[71545+i for i,k in enumerate(m) if np.mean(abs(a[k]-b[i]))>14]
with open("return_alignment.h","w") as h:
 print("static const unsigned short returning[]={"+",".join(map(str,m))+"};",file=h)
 print("static const unsigned short repairTime[]={"+",".join(str(t-71545) for t in fix)+"};",file=h)
 print('#define NUM_REPAIR',len(fix),file=h)
times=[*range(72045,72119,6),*range(72119,72161,2),72161,*range(72162,72255,3),72256,72258,72277,72279,72280,*range(72281,72340,4),72340,*range(72342,72392,2),72393,*range(72501,72665,3)]
a=frames(71545,1123,240,135)
with open("story.bin","wb") as f:
 for n in times+fix:
  pic=Image.fromarray(a[n-71545]).quantize(colors=128,dither=0)
  pal=np.zeros((256,3),'u1')
  q=np.asarray(pic.getpalette()).reshape(-1,3)
  pal[:len(q)]=q
  f.write(pack(pal)+pic.tobytes())
Path('story_times.csv').write_text('frame\n'+''.join(str(n)+'\n' for n in times))
