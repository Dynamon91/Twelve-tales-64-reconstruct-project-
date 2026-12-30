"""Recompute errors by scene and leave audio candidates for the later listening pass."""
import csv
with open('last_comparison.csv') as f: rows=list(csv.DictReader(f))
assert len(rows)==8157
parts=[('Crops and door',87788,89000),('Hive and bridge',89001,90172),('Second swim',90173,91218),('Bank to barn',91219,92129),('Barn and crates',92130,93983),('Gift and rainbow',93984,94367),('Book',94368,95048),('Suppressed diagnostics and dropout',95049,95803),('Restart',95804,95944)]
with open('last_report.csv','w') as f:
 w=csv.writer(f);w.writerow(['scene','start','end','frames','mean_channel_error_of_255','peak_error_at_frame'])
 for label,a,b in parts:
  samples={int(i['reference_frame']):float(i['mean_absolute_rgb_error_0_to_255']) for i in rows if a<=int(i['reference_frame'])<=b}
  assert len(samples)==b-a+1
  w.writerow([label,a,b,len(samples),round(sum(samples.values())/len(samples),3),max(samples,key=samples.get)])
with open('last_events.csv') as f: cues=list(csv.DictReader(f))
notes={88712:'Check impact and locked-door sound',89152:'Check buzz against ambient bed',90173:'Compare splash with earlier lake',91572:'Separate pad sound from jump',92097:'Check door noise',92704:'Compare breaking timber',92906:'Review landing and bouncing pumpkin',93661:'Compare breaking timber',93920:'Compare breaking timber and gift sound',93984:'Compare to earlier gift sequence',95804:'Keep separate from preceding scene'}
with open('last_audio_review.csv','w') as f:
 w=csv.writer(f);w.writerow(['source_frame','recording_seconds','relative_seconds','visual_cue','review','status'])
 for r in cues:
  k=int(r['frame'])
  w.writerow([k,round(k/25,2),r['expected_seconds'],r['cue'],notes.get(k,'Review for a distinct cue against the mixed music and voices'),'Pending isolation and human voice exclusion'])
