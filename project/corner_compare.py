"""Generate paired measurements on the 158 barn corner frames."""
import csv
from statistics import mean

def read(path):
    with open(path) as src:
        return {int(r['reference_frame']):float(r['mean_absolute_rgb_error_0_to_255'])
                for r in csv.DictReader(src) if 92780<=int(r['reference_frame'])<92938}
old, new = read('corner_baseline.csv'), read('last_comparison.csv')
assert old.keys()==new.keys()==set(range(92780,92938))
with open('corner_changes.csv','w') as f:
    w=csv.writer(f)
    w.writerow(['first','last','build_39_mean','build_40_mean','percent_error_reduction','lower_error','higher_error','equal'])
    def compare(a,b):
        frames=range(a,b+1)
        x,y=mean(old[i] for i in frames),mean(new[i] for i in frames)
        row=[a,b,round(x,3),round(y,3),round(100*(1-y/x),2),sum(new[i]<old[i] for i in frames),sum(new[i]>old[i] for i in frames),sum(new[i]==old[i] for i in frames)]
        w.writerow(row)
        print(*row)
    compare(92780,92937)
    for a,b in [(92780,92834),(92835,92889),(92890,92937),(92906,92906)]:
        compare(a,b)
