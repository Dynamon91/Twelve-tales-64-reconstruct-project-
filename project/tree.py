"""Pack the first recording into a walkable view and CI8 swing frames."""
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
with open('tree.bin','wb') as f,open('tree_frames.csv','w') as idx:
 p=frames(20735,1,640,360)[0].copy()
 # Fill the recorded player's footprint from the adjacent furrow.
 y,x=np.mgrid[186:284,263:347]
 edge=np.minimum.reduce([x-263,346-x,y-186,283-y])
 mix=np.clip(edge/15,0,1)[...,None]
 mix*=np.clip((x-263)/12,0,1)[...,None]
 p[y,x]=np.rint(p[y,x]*(1-mix)+p[y-2,x+73]*mix)
 f.write(pack(p[::2,56:584][:,np.arange(320)*528//320]))
 idx.write('index,frame,ms,section\n')
 i=0
 for start,n,section in [(20778,304,'lesson'),(21230,80,'swing')]:
  for j,im in enumerate(frames(start,n,240,135)[::2]):
   pic=Image.fromarray(im).quantize(colors=256,method=Image.Quantize.MEDIANCUT)
   palette=np.zeros((256,3),'u1')
   rgb=np.array(pic.getpalette(),'u1').reshape(-1,3)
   palette[:len(rgb)]=rgb
   f.write(pack(palette)+pic.tobytes())
   k=start+j*2
   idx.write(f'{i},{k},{40*k},{section}\n')
   i+=1
assert Path('tree.bin').stat().st_size==115200+192*32912
