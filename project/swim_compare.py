"""Generate paired measurements on the 1,046 swim frames."""
import csv
from statistics import mean

def read(path):
    with open(path) as src:
        return {int(r['reference_frame']):float(r['mean_absolute_rgb_error_0_to_255'])
                for r in csv.DictReader(src) if 90173<=int(r['reference_frame'])<91219}
old, new = read('swim_baseline.csv'), read('last_comparison.csv')
assert old.keys()==new.keys()==set(range(90173,91219))
with open('swim_changes.csv','w') as f:
    w=csv.writer(f)
    w.writerow(['first','last','build_36_mean','build_37_mean','percent_error_reduction','lower_error','higher_error','equal'])
    def compare(a,b):
        frames=range(a,b+1)
        x,y=mean(old[i] for i in frames),mean(new[i] for i in frames)
        row=[a,b,round(x,3),round(y,3),round(100*(1-y/x),2),sum(new[i]<old[i] for i in frames),sum(new[i]>old[i] for i in frames),sum(new[i]==old[i] for i in frames)]
        w.writerow(row)
        print(*row)
    compare(90173,91218)
    for a,b in [(90173,90460),(90461,90777),(90778,90931),(90932,91119),(91120,91218),(90884,90884)]:
        compare(a,b)
