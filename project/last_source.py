"""Decode the final part of the supplied primary recording, without audio."""
from pathlib import Path
import numpy as np,sys,hashlib,subprocess
def reference():
 source=Path(sys.argv[1])
 assert hashlib.sha256(source.read_bytes()).hexdigest()=='75b401ff645fe17a7f91193f539456298e0a35fe759a1dcb6223c664d334acd3'
 if len(sys.argv)>2:
  path=Path(sys.argv[2])
  if not path.exists():
   subprocess.run(['ffmpeg','-v','error','-ss','3511.52','-i',str(source),'-frames:v','8157','-vf','scale=320:180:flags=lanczos:in_color_matrix=bt709','-pix_fmt','rgb24','-f','rawvideo',str(path)],check=True)
  full=np.memmap(path,mode='r',dtype='u1').reshape(8157,180,320,3)
  return lambda n:full[n-87788]
 def frame(n):
  raw=subprocess.check_output(['ffmpeg','-v','error','-ss',str(n/25),'-i',str(source),'-frames:v','1','-vf','scale=320:180:flags=lanczos:in_color_matrix=bt709','-pix_fmt','rgb24','-f','rawvideo','-'])
  return np.frombuffer(raw,dtype='u1').reshape(180,320,3)
 return frame
