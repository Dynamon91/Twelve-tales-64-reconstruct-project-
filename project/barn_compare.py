"""Generate paired measurements on the 1,854 interior frames."""
import csv
from statistics import mean

def read(path):
    with open(path) as src:
        return {int(r['reference_frame']):float(r['mean_absolute_rgb_error_0_to_255'])
                for r in csv.DictReader(src) if 92130<=int(r['reference_frame'])<93984}
old, new = read('barn_baseline.csv'), read('last_comparison.csv')
assert old.keys()==new.keys()==set(range(92130,93984))
with open('barn_changes.csv','w') as f:
    w=csv.writer(f)
    w.writerow(['first','last','build_35_mean','build_36_mean','percent_error_reduction','lower_error','higher_error','equal'])
    def compare(a,b):
        frames=range(a,b+1)
        x,y=mean(old[i] for i in frames),mean(new[i] for i in frames)
        row=[a,b,round(x,3),round(y,3),round(100*(1-y/x),2),sum(new[i]<old[i] for i in frames),sum(new[i]>old[i] for i in frames),sum(new[i]==old[i] for i in frames)]
        w.writerow(row)
        print(*row)
    compare(92130,93983)
    for a,b in [(92130,92576),(92577,92913),(92914,93434),(93435,93785),(93786,93983)]:
        compare(a,b)
