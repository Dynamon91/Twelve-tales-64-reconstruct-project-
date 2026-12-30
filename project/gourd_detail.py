"""Measure the same visible pumpkin regions in two host replay dumps.
Arguments: reference RGB24, old schedule, old dump, new schedule, new dump.
"""
import csv,re,sys
from pathlib import Path
import numpy as np
p=Path('barn_gourd.h').read_text().split('pumpkinPath[]={')[1].split('};')[0]
points=np.array([list(map(int,row.split(','))) for row in re.findall(r'\{([0-9,-]+)\}',p)])
assert (np.diff(points[:,0])>0).all()
ref=np.fromfile(sys.argv[1],'u1').reshape(512,180,320,3)
def load(table,dump):
    t=np.loadtxt(table,delimiter=',',skiprows=1,dtype=int)[:,0]
    v=np.memmap(dump,dtype='<u2',mode='r').reshape(len(t),180,320)
    return t,v
streams=[load(*sys.argv[j:j+2]) for j in (2,4)]
total=[]
with open('gourd_detail.csv','w') as fp:
    w=csv.writer(fp)
    w.writerow(['frame','x0','y0','x1_exclusive','y1_exclusive','build_40','build_41'])
    for j in range(len(ref)):
        f=92854+j
        if 92889<f<92926:continue
        x,y,d=[round(np.interp(f,points[:,0],points[:,k])) for k in (1,2,3)]
        x0,x1=max(26,x-d//2),min(304,x+d//2)
        y0,y1=max(0,y-d//2),min(180,y+d//2)
        if x1-x0<d/2 or y1-y0<d/2:continue
        err=[]
        for t,v in streams:
            pix=v[np.searchsorted(t,f,'right')-1,y0:y1,x0:x1,None]
            rgb=(pix>>np.array([11,6,1],'u2'))&31
            diff=np.abs(((rgb<<3)|(rgb>>2)).astype('i2')-ref[j,y0:y1,x0:x1])
            err.append(round(diff.mean(),3))
        w.writerow([f,x0,y0,x1,y1,*err])
        total.append(err)
print(len(total),np.mean(total,axis=0),sum(y<x for x,y in total))
