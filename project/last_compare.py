"""Measure active-picture error. This is diagnostic only and never modifies a frame."""
import csv, subprocess, hashlib, sys
import numpy as np
from pathlib import Path
src=Path(sys.argv[1])
assert hashlib.sha256(src.read_bytes()).hexdigest()=='75b401ff645fe17a7f91193f539456298e0a35fe759a1dcb6223c664d334acd3'
vi=np.memmap(sys.argv[2],dtype='<u4',mode='r').reshape(-1,28800)
with open('last_frames.csv') as f: rows=list(csv.DictReader(f))
assert len(rows)==8157
p=subprocess.Popen(['ffmpeg','-v','error','-ss',str(87788/25),'-i',str(src),'-frames:v','8157','-vf','scale=320:180:flags=lanczos:in_color_matrix=bt709','-pix_fmt','rgb24','-f','rawvideo','-'],stdout=subprocess.PIPE)
values=[]
with open('last_comparison.csv','w') as f:
 out=csv.writer(f)
 out.writerow(['reference_frame','nominal_vi','mean_absolute_rgb_error_0_to_255','mean_absolute_error_center_96x96','reference_luma_mean','render_luma_mean'])
 for n,row in enumerate(rows):
  assert int(row['reference_frame'])==87788+n
  k=int(row['nominal_vi'])
  assert hashlib.sha256(vi[k]).hexdigest()==row['emulator_le_words_sha256']
  halves=vi[k].view('<u2').reshape(180,160,2)[:,:,::-1].reshape(180,320)
  rgb=((halves[:,:,None]>>np.array([11,6,1],'u2'))&31).astype(np.int16)
  render=(rgb<<3)|(rgb>>2)
  ref=np.frombuffer(p.stdout.read(320*180*3),'u1').reshape(180,320,3)
  # Same central field on both images. Discard the black capture margins.
  diff=np.abs(render-ref)
  def luma(x):
   return np.mean(x[:,26:304,:],axis=(0,1))@np.array([0.2126,0.7152,0.0722])
  e=diff[:,26:304,:].mean()
  values.append(e)
  out.writerow([87788+n,k,round(e,3),round(diff[42:138,112:208,:].mean(),3),round(luma(ref),3),round(luma(render),3)])
assert p.wait()==0
print('Frames compared:',len(values))
print('Mean absolute RGB error at 320 x 180 excluding side margins:',round(np.mean(values),3),'of 255')
print('Exact active picture matches:',values.count(0))
print('Largest error at source frame:',87788+np.argmax(values))
print('Different displayed images at successive 25 Hz sampling times:',1+sum(a['emulator_le_words_sha256']!=b['emulator_le_words_sha256'] for a,b in zip(rows,rows[1:])))

clean=[v for i,v in enumerate(values,87788) if not 95049<=i<=95803]
print('Without masked interval',len(clean),round(np.mean(clean),3))
print('Gameplay through 93983',round(np.mean(values[:93984-87788]),3))
