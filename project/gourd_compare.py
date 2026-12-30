"""Generate paired measurements on the 1,069 barn frames."""
import csv
from statistics import mean

def read(path):
    with open(path) as src:
        return {int(r['reference_frame']):float(r['mean_absolute_rgb_error_0_to_255'])
                for r in csv.DictReader(src) if 92706<=int(r['reference_frame'])<93775}
old, new = read('gourd_baseline.csv'), read('last_comparison.csv')
assert old.keys()==new.keys()==set(range(92706,93775))
with open('gourd_changes.csv','w') as f:
    w=csv.writer(f)
    w.writerow(['first','last','build_40_mean','build_41_mean','percent_error_reduction','lower_error','higher_error','equal'])
    def compare(a,b):
        frames=range(a,b+1)
        x,y=mean(old[i] for i in frames),mean(new[i] for i in frames)
        row=[a,b,round(x,3),round(y,3),round(100*(1-y/x),2),sum(new[i]<old[i] for i in frames),sum(new[i]>old[i] for i in frames),sum(new[i]==old[i] for i in frames)]
        w.writerow(row)
        print(*row)
    compare(92706,93774)
    for a,b in [(92706,92853),(92854,93365),(92854,92937),(92938,93109),(93110,93365),(93366,93774)]:
        compare(a,b)
