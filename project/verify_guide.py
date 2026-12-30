import numpy as np,sys
v=np.memmap(sys.argv[1],dtype='<u4',mode='r').reshape(-1,28800)
q=np.fromfile("approach.bin",">u4").reshape(7,28800)[5]
ids=np.where((v==q).all(1))[0]
assert len(ids)>0 and np.all(np.diff(ids)==1)
print('Scarecrow dialogue matches source picture from',ids[0],'to',ids[-1])
