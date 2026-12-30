"""Optional extraction for the separation experiment. Run in an isolated temporary environment."""
import hashlib,sys,subprocess
from pathlib import Path
src=Path(sys.argv[1])
assert hashlib.sha256(src.read_bytes()).hexdigest()=='75b401ff645fe17a7f91193f539456298e0a35fe759a1dcb6223c664d334acd3'
for name,t,d in [('assets',0,20),('reward',1044.4,20.4)]:
 data=subprocess.check_output(['ffmpeg','-v','error','-threads','2','-ss',str(t),'-i',str(src),'-t',str(d),'-ac','2','-ar','32000','-f','s16be','-'])
 assert len(data)==round(d*128000)
 Path('/tmp/'+name+'.pcm').write_bytes(data)
