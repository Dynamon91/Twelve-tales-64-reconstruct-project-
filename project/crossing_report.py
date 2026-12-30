"""Recompute errors by scene and leave audio candidates for the later listening pass."""
import csv
with open('crossing_comparison.csv') as f: rows=list(csv.DictReader(f))
assert len(rows)==3326
parts=[('Gift and rainbow',77308,77692),('Page and glove',77693,78215),('Scarecrow and meadow',78216,79297),('Pier and fish',79298,79558),('Entry and chase',79559,80633)]
with open('crossing_report.csv','w') as f:
 w=csv.writer(f);w.writerow(['scene','start','end','frames','mean_channel_error_of_255','peak_error_at_frame'])
 for label,a,b in parts:
  samples={int(i['reference_frame']):float(i['mean_absolute_rgb_error_0_to_255']) for i in rows if a<=int(i['reference_frame'])<=b}
  assert len(samples)==b-a+1
  w.writerow([label,a,b,len(samples),round(sum(samples.values())/len(samples),3),max(samples,key=samples.get)])
with open('crossing_events.csv') as f: cues=list(csv.DictReader(f))
with open('crossing_audio_review.csv','w') as f:
 w=csv.writer(f);w.writerow(['source_frame','recording_seconds','relative_seconds','visual_cue','review','status'])
 for r in cues:
  k=int(r['frame'])
  w.writerow([k,round(k/25,2),r['expected_seconds'],r['cue'],'Check uploaded sound at this visual marker and isolate game audio only','Pending listening and human voice exclusion'])
