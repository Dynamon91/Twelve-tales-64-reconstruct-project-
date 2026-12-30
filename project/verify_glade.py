"""Check rendered displays against the new cartridge textures."""
import numpy as np,sys
v=np.memmap(sys.argv[1],dtype='<u4',mode='r').reshape(-1,28800)
bank=np.fromfile('glade.bin','>u4')
mask=np.arange(28800)<160*55
ids=np.where((v[:,mask]==bank[:28800][mask]).all(1))[0]
print('Windmill upper wall matches on',len(ids),'displays')
assert len(ids)>10
page=np.where((v==bank[-28800:]).all(1))[0]
assert len(page)>15 and np.all(np.diff(page)==1)
print('Book page exactly matches packed pixels on displays',page[0],'to',page[-1])
