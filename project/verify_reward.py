import sys,numpy as np
rec=np.fromfile('reward.bin','>u4').reshape(510,-1)
def match(path,expected):
 v=np.memmap(path,dtype='<u4',mode='r').reshape(-1,expected.shape[1])
 ids=np.where((v==expected[0]).all(1))[0]
 print(path,len(v),ids[:5])
 start=next(i for i in ids if (v[i:i+510]==expected).all()) if "audio" in path else ids[0]
 if 'vi.bin' in path:
  end=np.where((v==expected[-1]).all(1))[0][-1]
  print('Last VI',end,'Duration',(end-start+1)/60)
 else:
  assert (v[start:start+510]==expected).all()
  print('All 510 records match')
for path in sys.argv[1:]:match(path,rec[:,28800:] if 'audio' in path else rec[:,:28800])
