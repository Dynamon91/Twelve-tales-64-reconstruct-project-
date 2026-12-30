"""Generate paired measurements on the 99 shoreline frames."""
import csv
from statistics import mean

def read(path):
    with open(path) as src:
        return {int(r['reference_frame']):float(r['mean_absolute_rgb_error_0_to_255'])
                for r in csv.DictReader(src) if 91120<=int(r['reference_frame'])<91219}
old, new = read('turn_baseline.csv'), read('last_comparison.csv')
assert old.keys()==new.keys()==set(range(91120,91219))
with open('turn_changes.csv','w') as f:
    w=csv.writer(f)
    w.writerow(['first','last','build_37_mean','build_38_mean','percent_error_reduction','lower_error','higher_error','equal'])
    def compare(a,b):
        frames=range(a,b+1)
        x,y=mean(old[i] for i in frames),mean(new[i] for i in frames)
        row=[a,b,round(x,3),round(y,3),round(100*(1-y/x),2),sum(new[i]<old[i] for i in frames),sum(new[i]>old[i] for i in frames),sum(new[i]==old[i] for i in frames)]
        w.writerow(row)
        print(*row)
    compare(91120,91218)
    for a,b in [(91120,91139),(91140,91171),(91172,91218)]:
        compare(a,b)
