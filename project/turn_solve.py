"""Smooth the 25 submitted beach views with a quadratic motion penalty."""
import numpy as np,sys
data=np.loadtxt(sys.argv[1]).reshape(25,3120,6)
assert (data[:,0,0]==np.arange(91120,91219,4)).all()
p=data[0,:,1:5]
score=data[:,:,5].copy()
# Preserve a close view of the jump and pull back as the character reaches the corner.
target=np.interp(np.arange(25),[0,3,7,14,24],[210,160,368,495,301])
score+=((210+p[:,0]*59-target[:,None])/100)**2*1.15
score+=((6+p[:,1]*3-np.interp(np.arange(25),[0,7,17,24],[6,14,13,8])[:,None])/3)**2*.9
links=[]
q=p.astype('f')
for i in range(1,len(data)):
 k=score[i-1].argsort()[:380]
 t=score[i-1,k]+sum(w*(q[:,j,None]-q[k,j])**2 for j,w in enumerate([1.2,1.3,1.1,.72]))
 links.append(k[t.argmin(1)])
 score[i]+=t.min(1)
s=[score[-1].argmin()]
for m in links[::-1]:s.append(m[s[-1]])
v=(p[s[::-1]]*[59,3,28,2]+[210,6,-120,4]).astype(int)
print('// Camera distance, downward angle, bank offset, yaw. Angles in 64ths of a turn.')
print('static const short turnKeys[][4]={')
for i,row in enumerate(v): print(' {'+','.join(map(str,row))+'}, // '+str(91120+4*i))
print('};')
