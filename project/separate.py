import torch,numpy as np,sys,hashlib
from pathlib import Path
from scipy.signal import resample_poly
from demucs.states import load_model
from demucs.apply import apply_model
torch.set_num_threads(4)
weights=Path(sys.argv[1])
assert hashlib.sha256(weights.read_bytes()).hexdigest()=='8726e21a993978c7ba086d3872e7608d7d5bfca646ca4aca459ffda844faa8b4'
model=load_model(torch.load(weights,map_location='cpu',weights_only=False)).eval()
for i,name in enumerate(('assets','reward'),1):
 a=np.fromfile('/tmp/'+name+'.pcm','>i2').reshape(-1,2).T.astype('f')
 x=torch.from_numpy(resample_poly(a,441,320,axis=1))
 s=x.mean(0).std(); m=x.mean()
 with torch.no_grad(): y=apply_model(model,((x-m)/s)[None],shifts=0,overlap=.25)[0]*s
 v=resample_poly(y[model.sources.index('vocals')].numpy(),320,441,axis=1)[:,:a.shape[1]]
 np.clip((a-v).T,-32768,32767).astype('>i2').tofile('/tmp/clean%d.pcm'%i)
