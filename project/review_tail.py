"""Review labels for automatic peaks, based on the first upload alone."""
import csv
with open('first_video_tail.csv') as f:
 frames=[int(r['source_frame']) for r in csv.DictReader(f) if int(r['cut_candidate'])]
views={
73176:"Wide shot from path looking at crest and mill route",
73489:"Scarecrow head-on view",
73524:"Conker reaction",
73566:"Back to scarecrow",
73621:"Scarecrow and Conker wide view",
76574:"White effect near crate and scarecrow",
77077:"Reverse at river edge",
77176:"Front of scarecrow",
77302:"Gift beside scarecrow",
77308:"Gift flash to white",
77464:"Desk with gift and quill",
77573:"Desk angle with character",
77679:"Rainbow flash",
78826:"Return to field by scarecrow",
79353:"Waterfall walkway and gift",
79364:"Fish close view",
79398:"Fish dialogue",
79481:"Return to stone walkway",
82647:"Raft by waterfall",
82793:"Camera at raft waterline",
88747:"Round target close-up",
90561:"Water surface",
90822:"Raft and swimming",
91139:"Bank and jumping",
92486:"Crate edge close-up",
92613:"Barn interior and crates",
92704:"Dust or impact over crates",
93330:"Under thatched roof",
93984:"White transition after barn",
94139:"Desk and gift",
94248:"Character and gift",
94352:"Rainbow transition",
94844:"Turning book page",
95765:"End of diagnostic page to black",
95804:"Logo restarts after static"}
with open('tail_review.csv','w') as f:
 w=csv.writer(f)
 w.writerow(['first_changed_frame','seconds','visual_review','decision'])
 for t in frames:
  if t not in views:assert 79600<=t<=87293
  w.writerow([t,t/25,views.get(t,'Water surface or underwater lighting and occlusion'),'Review in motion before cutting' if t in views else 'Keep in swimming sequence pending review'])
assert set(views).issubset(frames)
print(len(views),'individually labeled changes and',len(frames)-len(views),'swimming changes')
