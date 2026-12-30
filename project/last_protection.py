"""Check that the planned clean page and black holds are present throughout."""
import csv,sys
import numpy as np
from pathlib import Path
with open('last_frames.csv') as f:
 rows={int(r['reference_frame']):int(r['nominal_vi']) for r in csv.DictReader(f)}
assert len(rows)==8157
v=np.memmap(sys.argv[1],dtype='<u4',mode='r').reshape(-1,28800)
page=v[rows[94998]]
assert np.unique(page).size>10
for f in range(94998,95765):assert np.array_equal(v[rows[f]],page), f
for f in range(95765,95804):assert (v[rows[f]]==0x10001).all(), f
print('Verified clean page at 94998 through 95764 and black at 95765 through 95803.')
with open('last_pages.csv') as f: samples=list(csv.DictReader(f))
assert all(int(x['frame'])<95049 or int(x['frame'])>=95804 or x['source']=='black' for x in samples)
assert samples[-1]['frame']=='95944'
print('No sampled images from diagnostic or dropout section. End reached at 95944.')
with open('last_capture.txt') as f: changes=[int(x.split()[-1]) for x in f if x.startswith('audio buffer change at VI')]
assert len(changes)>0 and max(changes)<rows[87788]
print('Last observed change of audio buffer at VI',max(changes),'before entry at VI',rows[87788])
