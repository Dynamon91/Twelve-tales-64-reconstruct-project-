"""Lossless block packing for the two previously filtered mono streams."""
import numpy as np
def encode(stereo):
 x=np.frombuffer(stereo,'>i2').reshape(1280,2).astype('i4')
 assert np.array_equal(x[:,0],x[:,1])
 dx=np.diff(x[:,0],prepend=0).astype('i2').astype('i4')
 code=np.where(dx<0,-dx*2-1,dx*2).reshape(40,32)
 packed=bytearray()
 for row in code:
  bits=int(row.max()).bit_length()
  packed.append(bits)
  group=0
  for c in row:group=(group<<bits)|int(c)
  packed.extend(group.to_bytes(4*bits,'big'))
 packed.extend(bytes((-len(packed))%8))
 assert decode(packed)==stereo
 return packed
def decode(raw):
 idx=0;prev=0;out=bytearray()
 for _ in range(40):
  bits=raw[idx];idx+=1
  assert bits<=16
  group=int.from_bytes(raw[idx:idx+bits*4],'big')
  idx+=bits*4
  for j in reversed(range(32)):
   v=(group>>(bits*j))&((1<<bits)-1)
   prev=(prev+((v>>1)^-(v&1)))&65535
   out+=prev.to_bytes(2,'big')*2
 assert len(raw)-idx<8 and not any(raw[idx:])
 return bytes(out)
