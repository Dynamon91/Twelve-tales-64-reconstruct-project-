from pathlib import Path
import subprocess as sp,numpy as np,sys,hashlib,struct
src=Path(sys.argv[1])
assert hashlib.sha256(src.read_bytes()).hexdigest()=='75b401ff645fe17a7f91193f539456298e0a35fe759a1dcb6223c664d334acd3'
def ff(t,*args):
 return sp.check_output(['ffmpeg','-v','error','-threads','2','-ss',str(t),'-i',str(src),*args,'-'])
def pixels(t,n):
 b=ff(t,'-frames:v',str(n),'-vf','scale=320:180:flags=lanczos:in_color_matrix=bt709','-pix_fmt','rgb24','-f','rawvideo')
 x=np.frombuffer(b,dtype='u1').reshape(n,180,320,3).astype('uint16')>>3
 return ((x[...,0]<<11)|(x[...,1]<<6)|(x[...,2]<<1)|1).astype('>u2')
s=[525,1000,1175,1250,1600,2031,2400,3200,4500,5491,6400,8000,9600,11200,12800,14400,16800,18400,20800,23600,26400,28800,30400,32000,34400,36800,39200,41105,44843,46335,48000,50120,52000,55200,58400,60672,62400,64800,68800,71200,72627,75200,77600,80800,85033,88800,92800,94400,95070,95934]
with open('assets.bin','wb') as f:
 for i in range(0,500,50):
  if i==0:audio=Path('clean_intro.pcm').read_bytes()
  for j,im in enumerate(pixels(i/25,50)):
   k=(i+j)*5120
   f.write(im.tobytes()+audio[k:k+5120])
 for n in s:f.write(pixels(n/25,1).tobytes())
assert Path('assets.bin').stat().st_size==65920000
Path('scenes.csv').write_text('index,source_frame,source_ms\n'+''.join(f'{i},{n},{40*n}\n' for i,n in enumerate(s)))
