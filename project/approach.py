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
frames=[29650,30000,30150,30350,30500,30800,31000]
Path('approach.bin').write_bytes(b''.join(pixels(n/25,1).tobytes() for n in frames))
