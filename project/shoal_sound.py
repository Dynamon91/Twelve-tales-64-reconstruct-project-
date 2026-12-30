"""Find repeated, short sounds in the first recording. No audio goes into the ROM.
Template start times are review anchors rather than sample-accurate event onsets.
"""
import csv,hashlib,subprocess,sys,wave
from pathlib import Path
import numpy as np
from scipy import signal
src=Path(sys.argv[1])
assert hashlib.sha256(src.read_bytes()).hexdigest()=='75b401ff645fe17a7f91193f539456298e0a35fe759a1dcb6223c664d334acd3'
rate=16000
start,end=80634,87788
raw=subprocess.check_output(['ffmpeg','-v','error','-ss',str(start/25),'-i',str(src),'-vn','-t',str((end-start)/25),'-ar',str(rate),'-ac','1','-f','s16le','-'])
x=np.frombuffer(raw,'<i2').astype('f8')
assert len(x)==(end-start)*640
# Each selected segment is a short excerpt from the supplied video. Mixed
# music and background noise remain. No automatic decision about voice safety.
templates=[('water_pop',85421,9),('bubbles',82106,7),('high_call',85880,11),('birdlike',85454,10),('unidentified_click',85430,4)]
events=[(int(i['frame']),i['cue']) for i in csv.DictReader(open('shoal_events.csv'))]
result=[]
for name,frame,ticks in templates:
 c=(frame-start)*640;n=ticks*640
 y=signal.sosfilt(signal.butter(4,1100 if name!='bubbles' else 490,'highpass',fs=rate,output='sos'),x)
 template=y[c:c+n]
 square=np.r_[0.,np.cumsum(y*y)]
 power=(square[n:]-square[:-n])*np.dot(template,template)
 corr=signal.fftconvolve(y,template[::-1],'valid')/np.sqrt(np.maximum(power,1.))
 inds=signal.find_peaks(corr,height=.32,distance=rate*.36)[0]
 assert c in inds
 print(name,frame,len(inds)-1,'possible repeats')
 for i in inds:
  f=start+i/640
  k,e=min(events,key=lambda a:abs(a[0]-f))
  result.append([name,frame,ticks,i,round(f,3),round(start/25+i/rate,5),round(corr[i],4),e,k,round((f-k)*40,2),'template' if i==c else 'candidate'])
 if len(sys.argv)>2:
  dest=Path(sys.argv[2]);dest.mkdir(exist_ok=True,parents=True)
  with wave.open(str(dest/(name+'.wav')),'wb') as w:
   w.setparams((1,2,rate,0,'NONE','not compressed'));w.writeframes(raw[c*2:(c+n)*2])
with open('shoal_sound_matches.csv','w') as stream:
 w=csv.writer(stream)
 w.writerow(['excerpt','reference_frame','reference_duration_frames','sample_from_start_at_16kHz','estimated_frame','source_seconds','normalized_correlation','nearest_review_marker','marker_frame','offset_ms','kind'])
 w.writerows(sorted(result,key=lambda r:r[3]))
# Include the beginning and end of each locomotion mode, not just the
# 29 selected review markers. The time offset is relative to that model.
modes=['water','feet down','airborne','hanging','pulling up']
motion=[];prev=None
for r in csv.DictReader(open('shoal_motion.csv')):
 state=tuple(map(int,[r['mode'],r['deck'],r['items'],r['line']]))
 if state!=prev:
  label=modes[state[0]]
  if prev and state[2]!=prev[2]:label='pickup flag changes'
  elif prev and state[3]!=prev[3]:label='dialogue changes'
  motion.append((int(r['frame']),label,state[1]))
 prev=state
with open('shoal_trigger_review.csv','w') as stream:
 w=csv.writer(stream)
 w.writerow(['excerpt','audio_reference_frame','correlation','nearest_simulated_event','model_frame','model_deck','offset_ms','review_only'])
 for name,_,_,_,f,_,score,_,_,_,kind in sorted(result,key=lambda r:r[3]):
  k,label,on=min(motion,key=lambda a:abs(a[0]-f))
  reason='possible recording noise' if name=='unidentified_click' else 'mixed with music or effects'
  w.writerow([name,f,score,label,k,on,round((f-k)*40,2),reason])
