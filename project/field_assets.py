"""Pack the supplied capture into N64 textures with hand-traced alpha contours."""
import subprocess as sp, numpy as np,sys,hashlib
from pathlib import Path
src=Path(sys.argv[1])
assert hashlib.sha256(src.read_bytes()).hexdigest()=='75b401ff645fe17a7f91193f539456298e0a35fe759a1dcb6223c664d334acd3'
def frame(n,filt,w,h):
 b=sp.check_output(['ffmpeg','-v','error','-ss',str(n/25),'-i',str(src),'-frames:v','1','-vf',filt,'-pix_fmt','rgb24','-f','rawvideo','-'])
 r,g,b=np.frombuffer(b,'u1').reshape(h,w,3).astype('uint16').transpose(2,0,1)>>3
 return ((r<<11)|(g<<6)|(b<<1)|1).astype('>u2')
def pose(n,xy,ax,ay,scale):
 pts=np.array(list(map(int,xy.split()))).reshape(-1,2)
 lo=pts.min(0);hi=pts.max(0)
 # Crop and sample only pixels within the outline. Store the pivot at (96,63).
 tex=frame(n,'null',640,360)
 y,x=np.indices((64,128))
 x=np.rint((x-96)*scale+ax).astype(int);y=np.rint((y-63)*scale+ay).astype(int)
 inside=np.zeros_like(x,dtype=bool)
 for (a,b),(c,d) in zip(pts,np.roll(pts,1,axis=0)):
  if b!=d:inside ^= ((b>y)!=(d>y)) & (x<(c-a)*(y-b)/(d-b)+a)
 f.write(np.where(inside,tex[y,x],0).astype('>u2').tobytes())
with open('field.bin','wb') as f:
 for n in (2388,2310):
  f.write(frame(n,'crop=552:322:54:18,scale=512:300:flags=lanczos:in_color_matrix=bt709',512,300).tobytes())
 pose(2575,'293 123 310 130 339 129 355 125 352 139 359 154 367 169 366 181 344 191 358 201 377 223 373 247 365 253 356 247 353 225 346 218 359 250 348 273 354 284 357 294 349 299 332 299 329 283 332 270 329 256 318 255 312 275 318 296 312 302 292 300 296 281 288 263 287 239 280 259 266 258 265 243 281 204 300 192 286 181 285 165 296 150',322,303,3)
 pose(3336,'301 168 310 152 325 140 340 147 353 165 351 209 358 230 347 232 343 251 335 252 331 242 325 243 320 249 312 244 310 226 302 229 309 211',329,252,1.9)
 pose(3345,'315 94 342 94 345 118 358 135 355 139 342 129 345 156 352 184 350 205 335 218 318 218 304 205 311 164 317 132 301 139 313 119',329,218,2.1)
 # Running silhouettes use the local coordinates of a 260 x 142 analysis window.
 def run(n,p,x,y):
  points=np.array(list(map(int,p.split()))).reshape(-1,2)+[138,96]
  pose(n,' '.join(map(str,points.flatten())),x+138,y+96,1.65)
 run(4494,'99 46 109 33 131 30 147 36 160 66 186 81 192 72 211 68 215 61 207 55 206 42 218 26 229 31 246 43 244 57 235 62 250 70 245 75 228 73 222 94 232 98 227 110 218 111 211 104 185 103 181 112 173 109 174 93 151 94 116 80',203,112)
 run(4497,'77 75 86 55 100 51 130 62 145 77 176 85 194 64 201 56 198 42 207 25 223 27 235 38 238 50 226 58 216 63 214 90 223 91 217 107 209 109 198 100 179 100 177 110 170 107 170 100 148 107 101 102',199,110)
 run(4500,'47 73 58 67 86 65 130 78 149 83 165 80 181 71 191 71 186 59 185 46 192 30 200 27 218 35 225 49 220 58 211 62 221 71 210 77 202 74 203 98 213 104 206 113 177 114 170 109 174 100 151 91 134 105 85 112 60 102',189,114)
 run(4503,'33 75 59 60 98 69 151 81 175 70 184 60 181 50 183 40 193 33 209 39 222 53 215 62 199 67 204 92 214 97 202 110 190 109 181 104 173 112 159 106 151 93 104 109 63 106',187,112)
 run(4506,'27 71 50 52 76 48 129 58 153 72 170 71 183 60 176 46 184 29 199 29 211 42 214 61 198 66 210 74 203 81 190 78 184 97 199 101 196 109 184 114 164 103 158 94 145 88 122 90 81 91 48 86',178,114)
assert Path('field.bin').stat().st_size==745472
# Extra side idle pose, wall panels, floor and props in the crate room.
with open('field.bin','ab') as f:
 pose(47700,'236 113 251 93 262 96 276 110 276 148 285 132 301 135 315 151 312 161 299 166 309 182 302 184 297 178 297 192 306 199 300 210 272 207 270 195 273 179 251 171 240 153',289,210,2)
 def quad(n,points,w,h,mask=None):
  # Bilinear UV sampling in capture coordinates. Preserve existing source shading.
  srcpx=frame(n,'null',640,360)
  v,u=np.indices((h,w));u=u/(w-1);v=v/(h-1)
  a,b,c,d=np.asarray(points)
  xy=np.rint(np.outer(((1-u)*(1-v)),a)+np.outer(u*(1-v),b)+np.outer(u*v,c)+np.outer((1-u)*v,d)).astype(int)
  tile=srcpx[xy[:,1],xy[:,0]].reshape(h,w)
  if mask is not None:tile[~mask]=0
  f.write(tile.astype('>u2').tobytes())
 quad(47900,[(54,1),(274,1),(274,99),(54,124)],128,128)
 quad(47900,[(275,1),(605,1),(605,133),(275,99)],192,128)
 quad(47900,[(57,214),(365,186),(377,310),(56,358)],192,96)
 quad(47900,[(401,167),(501,199),(496,281),(395,239)],64,64)
 quad(47900,[(505,200),(600,171),(589,243),(502,280)],64,64)
 quad(47900,[(400,165),(497,145),(592,168),(503,194)],64,64)
 y,x=np.indices((32,32))
 silhouette=((x-15.5)**2/12.5**2+(y-15)**2/15**2<1)|((x-15.5)**2/15**2+(y-23)**2/7**2<1)
 quad(44700,[(62,30),(114,30),(114,79),(62,79)],32,32,silhouette)
print(Path('field.bin').stat().st_size)
with open('field.bin','ab') as f:
 def idle(n,p):
  pts=np.array(list(map(int,p.split()))).reshape(-1,2)+[220,80]
  pose(n,' '.join(map(str,pts.flatten())),102+220,220+80,3.15)
 idle(2586,'70 56 85 54 100 59 136 52 132 66 142 91 151 105 134 117 149 126 157 151 165 159 154 169 141 170 138 146 136 183 123 195 139 211 137 218 109 217 112 189 109 178 96 178 92 197 99 218 69 219 76 193 65 170 42 171 36 162 47 153 59 119 79 116 64 108 65 93 75 91 81 67')
 idle(2594,'80 51 98 46 121 53 145 48 142 62 151 86 154 102 137 116 151 121 170 144 178 146 169 165 159 164 161 147 137 134 138 180 128 193 139 215 113 217 111 195 113 180 95 177 92 198 100 218 70 219 74 192 64 162 39 146 32 158 18 153 21 145 33 142 51 127 61 112 84 108 70 98 76 82 90 60')
 idle(2606,'59 33 91 29 128 28 126 40 136 67 141 90 135 98 166 89 180 82 190 96 181 101 167 94 133 119 140 151 138 184 127 191 135 211 110 215 111 180 96 173 91 192 99 215 73 219 74 187 67 166 48 155 58 122 30 104 18 111 11 97 24 87 36 94 72 102 66 83 73 47 58 43')
 idle(2619,'60 43 90 34 117 33 124 53 135 71 133 93 121 100 166 103 181 98 189 108 178 122 164 113 131 122 142 163 134 187 128 194 136 214 110 215 113 183 97 177 93 197 99 216 72 217 76 186 49 164 59 125 35 115 20 123 12 104 23 95 37 102 73 101 66 85 72 62 60 53')
assert Path('field.bin').stat().st_size==972800
