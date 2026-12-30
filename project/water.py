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
def frame(n,filt,w,h):
 b=sp.check_output(['ffmpeg','-v','error','-ss',str(n/25),'-i',str(src),'-frames:v','1','-vf',filt,'-pix_fmt','rgb24','-f','rawvideo','-'])
 r,g,b=np.frombuffer(b,'u1').reshape(h,w,3).astype('uint16').transpose(2,0,1)>>3
 return ((r<<11)|(g<<6)|(b<<1)|1).astype('>u2')
from functools import lru_cache
@lru_cache(None)
def shot(n):return frame(n,'null',640,360)
def trace(n,rect,size,poly):
 x0,y0,x1,y1=rect;w,h=size
 x,y=np.meshgrid(np.linspace(x0,x1,w),np.linspace(y0,y1,h))
 pts=np.array(list(map(int,poly.split()))).reshape(-1,2)
 keep=np.zeros_like(x,dtype=bool)
 for (a,b),(c,d) in zip(pts,np.roll(pts,1,axis=0)):
  if b!=d:keep ^= ((b>y)!=(d>y)) & (x<(c-a)*(y-b)/(d-b)+a)
 f.write(np.where(keep,shot(n)[y.astype(int),x.astype(int)],0).astype('>u2').tobytes())
with open('water.bin','wb') as f:
 p=shot(24100)[:,56:604].copy()
 for y in range(158,360):
  p[y,:270]=p[y,539:269:-1]
 q=shot(23500)[:,55:254]
 for tex in [p,np.hstack([q,q[:,::-1]])]:
  f.write(tex[::2][:,np.arange(352)*tex.shape[1]//352].astype('>u2').tobytes())
 trace(25800,(294,86,554,150),(128,32),'297 113 394 89 456 90 552 94 551 126 470 148 299 133')
 trace(23160,(247,11,476,126),(112,56),'249 76 259 46 292 32 319 14 360 17 393 12 428 30 460 42 469 86 447 115 289 121 258 102')
 trace(23160,(343,122,402,181),(48,48),'345 161 355 146 375 132 388 124 400 131 397 142 375 153 385 170 362 179 345 170')
 trace(24100,(247,159,321,199),(64,36),'248 168 277 165 296 161 318 169 302 173 309 190 288 198 272 182 254 183')
 trace(24010,(205,214,324,300),(64,48),'206 251 214 229 231 216 284 231 294 248 317 259 312 275 322 295 288 283 243 267')
 trace(23600,(402,16,501,92),(64,48),'405 21 428 22 465 27 498 47 477 71 444 89 427 78 434 59 404 48 419 41')
 trace(23750,(305,97,362,136),(32,24),'307 114 313 105 327 99 348 101 358 110 359 123 348 133 326 134 312 128')
 trace(23220,(387,149,443,182),(40,20),'389 165 403 172 421 176 431 172 415 165 418 151 440 160 436 174 415 180 399 176')
assert Path('water.bin').stat().st_size==298816,Path('water.bin').stat().st_size
