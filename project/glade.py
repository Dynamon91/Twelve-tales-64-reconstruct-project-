"""Pack the Windmill Glade approach, entrance, recorded messages and book page."""
import subprocess as sp, numpy as np,sys,hashlib
from pathlib import Path

src=Path(sys.argv[1])
assert hashlib.sha256(src.read_bytes()).hexdigest()=='75b401ff645fe17a7f91193f539456298e0a35fe759a1dcb6223c664d334acd3'
def frames(start,n,w,h):
 b=sp.check_output(['ffmpeg','-v','error','-ss',str(start/25),'-i',str(src),'-frames:v',str(n),'-vf',f'scale={w}:{h}:flags=lanczos:in_color_matrix=bt709','-pix_fmt','rgb24','-f','rawvideo','-'])
 return np.frombuffer(b,'u1').reshape(n,h,w,3)
def pack(a):
 r,g,b=np.moveaxis(a.astype('uint16')>>3,-1,0)
 return ((r<<11)|(g<<6)|(b<<1)|1).astype('>u2').tobytes()
def shot(n):return frames(n,1,640,360)[0]
def resize(a,w,h):return a[np.arange(h)*len(a)//h][:,np.arange(w)*a.shape[1]//w]
with open('glade.bin','wb') as f:
 def store(a,w,h):f.write(pack(resize(a,w,h)))
 # Reproject the clean central door from a later shot onto the earlier porch.
 a=shot(28235).copy()
 b=shot(28750)
 a[95:224,264:440]=resize(b[188:309,275:449],176,129)
 # Match the wall above the porch and use the fully visible top of the sign.
 upper=b[:88].copy()
 for y in range(88):
  # Blend two sky and wall views. Stay within the active picture.
  x=np.arange(640)
  u=np.clip(x+(88-y)*(x-300)//1100,56,603)
  row=a[0,u].copy()
  center=(x>177)&(x<464)
  row[center]=b[y//2,center]
  alpha=np.clip((y-56)/32,0,1)
  upper[y]=np.rint((1-alpha)*b[y//2,u]+alpha*row)
 scene=np.vstack((upper,a[:340]))
 sign=shot(28270)
 scene[72:114,322:388]=resize(sign[39:93,336:407],66,42)
 store(scene[:,56:604],320,180)
 # Far shore, river texture and moss-lined cobbles.
 store(shot(27660)[:165,56:604],320,90)
 q=shot(27600)
 store(q[109:234,58:200],96,64)
 store(shot(27440)[140:248,78:299][::-1].transpose(1,0,2),96,96)
 # Response bubble and guide reminder
 for n,x,y,w,h in [(28320,336,9,140,100),(29025,110,80,252,95)]:
  tex=resize(shot(n)[y:y+h,x:x+w],112,48)
  v,u=np.indices((48,112))
  pix=np.frombuffer(pack(tex),'>u2').reshape(48,112)
  f.write(np.where(((u-56)*48)**2+((v-24)*112)**2<2688**2,pix,0).astype('>u2').tobytes())
 store(shot(27000),320,180)
print(Path('glade.bin').stat().st_size)
