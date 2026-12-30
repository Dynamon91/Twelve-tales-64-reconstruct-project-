"""Recompute errors by scene and leave audio candidates for the later listening pass."""
import csv
with open('shoal_comparison.csv') as f: rows=list(csv.DictReader(f))
assert len(rows)==7154
parts=[('Return and dive',80634,81589),('Arch and approach',81590,82860),('First attempts',82861,85452),('Rafts and stone',85453,86336),('Across the bay',86337,87787)]
with open('shoal_report.csv','w') as f:
 w=csv.writer(f);w.writerow(['scene','start','end','frames','mean_channel_error_of_255','peak_error_at_frame'])
 for label,a,b in parts:
  samples={int(i['reference_frame']):float(i['mean_absolute_rgb_error_0_to_255']) for i in rows if a<=int(i['reference_frame'])<=b}
  assert len(samples)==b-a+1
  w.writerow([label,a,b,len(samples),round(sum(samples.values())/len(samples),3),max(samples,key=samples.get)])
with open('shoal_events.csv') as f: cues=list(csv.DictReader(f))
notes={
 80634:'Commentary and music over the surface view',
 80756:'Water sound near takeoff around 80745. A second short noise may be external',
 80946:'Bubbling and softer instrumental background',
 81511:'Bubbles under the speech balloon. No confirmed separate fish sound',
 82070:'Listen through 82125 for repeated bubbling followed by a water sound',
 82861:'Water sound begins just before the grip. Birdlike calls follow',
 83059:'Music and commentary overlap. No isolated grip sound yet',
 83152:'A short high sound is near this interval. Verify pickup association',
 83205:'Bubbling and a change of background level',
 83512:'Commentary covers parts of the dialogue. No confirmed fish sound',
 85453:'Water sound near 85421 and birdlike sound close to landing. Exclude click around 85430',
 85918:'Short high calls near the jumps. Verify their exact source',
 85980:'High calls overlap birds and music',
 86058:'Verify whether a pickup sound survives the commentary',
 86337:'Background becomes quieter. Speech overlaps the return to water',
 86401:'Submerged instrumental background and commentary',
 87103:'Speech and water sounds mask the change in lighting',
 87589:'Water sound repeats around 87565 before beach contact',
 87653:'Short water sound and overlapping commentary',
 87733:'High call and subsequent speech at the bank'}
with open('shoal_audio_review.csv','w') as f:
 w=csv.writer(f);w.writerow(['source_frame','recording_seconds','relative_seconds','visual_cue','review','status'])
 for r in cues:
  k=int(r['frame'])
  w.writerow([k,round(k/25,2),r['expected_seconds'],r['cue'],notes.get(k,'Review for a distinct cue against the mixed music and voices'),'Pending isolation and human voice exclusion'])
