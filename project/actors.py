"""Pack the supplied capture into N64 textures with hand-traced alpha contours."""
import subprocess as sp, numpy as np,sys,hashlib
from pathlib import Path
src=Path(sys.argv[1])
assert hashlib.sha256(src.read_bytes()).hexdigest()=='75b401ff645fe17a7f91193f539456298e0a35fe759a1dcb6223c664d334acd3'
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
with open('actors.bin','wb') as f:
 for rect,w,h in [('390:140:216:0',256,96),('548:136:54:222',192,96)]:
  n=13953 if h==96 and w==256 else 12912
  f.write(frame(n,'crop='+rect+f',scale={w}:{h}:flags=lanczos',w,h).tobytes())
 # Three wind-up bird poses
 trace(2820,(251,129,502,287),(64,40),'254 183 284 172 341 176 360 172 434 134 440 142 415 174 431 215 449 213 458 198 482 194 497 206 489 220 495 233 486 252 462 248 447 226 429 225 421 244 454 277 433 282 417 247 379 245 389 223 371 238 349 235 348 225 312 233 300 225 275 217 287 198 263 194')
 trace(2850,(251,129,502,287),(64,40),'353 184 370 171 430 137 434 143 412 172 424 193 450 194 474 190 498 200 489 215 497 225 493 238 472 237 449 222 437 221 422 245 471 268 458 279 414 252 381 251 391 223 377 219 367 202 358 210')
 trace(2905,(251,129,502,287),(64,40),'352 181 370 170 432 135 438 144 414 170 424 184 445 185 455 194 427 203 431 216 447 215 466 207 498 212 489 224 497 236 471 238 446 222 431 222 421 250 452 277 434 284 417 246 370 245 381 234 370 223 379 210 360 213')
 trace(12100,(222,138,449,335),(96,80),'224 236 248 231 250 225 330 218 301 203 297 181 313 160 337 152 344 139 352 145 347 154 370 162 382 184 375 205 352 218 425 221 426 228 447 230 446 239 424 239 423 252 362 238 374 274 343 283 345 332 335 333 334 284 301 276 315 237 254 255 249 242 225 245')
 # Dialogue intensity is stored as four bits per sample from the original capture.
 for n,x,y,w,h in [(2687,173,149,110,42),(2725,240,85,162,43),(2780,242,67,147,78),(2850,241,76,155,62),(2905,234,74,170,65)]:
  p=shot(n)[y:y+h,x:x+w]
  lum=((p>>11)*2+((p>>6)&31)*3+(p>>1&31))//6
  ink=np.clip((lum.astype(int)-8)*15//21,0,15).astype('u1')
  canvas=np.zeros((44,128),dtype='u1')
  yy,xx=np.indices((h//2,w//2))
  canvas[22-h//4:22-h//4+h//2,64-w//4:64-w//4+w//2]=np.maximum.reduce([ink[yy*2+i,xx*2+j] for i in range(2) for j in range(2)])
  f.write(((canvas[:,::2]<<4)|canvas[:,1::2]).tobytes())
 trace(12781,(314,110,387,199),(64,64),'319 133 343 134 350 127 345 121 353 114 371 114 369 126 379 136 372 143 368 148 375 173 374 196 353 190 341 165 343 145 333 141 320 142')
 trace(12912,(187,6,327,76),(96,48),'188 42 204 17 232 8 284 7 315 21 326 39 315 60 286 73 233 74 203 65')
 trace(13400,(353,290,410,336),(32,32),'354 298 375 293 405 295 397 311 387 317 394 327 379 334 373 325 374 316')
 # Match the text backing to the blue upper portion of the recorded speech bubble.
 f.write(shot(2780)[60:61,303:311].tobytes())
assert Path('actors.bin').stat().st_size==150288
with open('actors.bin','ab') as f:
 trace(13550,(262,14,500,91),(128,44),'267 51 287 27 321 16 452 15 485 25 498 57 480 83 447 90 318 91 279 76')
 trace(13854,(80,197,173,273),(48,40),'83 241 94 222 108 217 104 202 115 201 137 214 159 222 173 242 162 256 141 263 108 271 86 256')
 trace(13914,(467,166,498,190),(16,16),'469 177 478 169 494 173 494 187 479 187')
assert Path('actors.bin').stat().st_size==165904
