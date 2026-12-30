"""Generate paired measurements on the 337 barn frames."""
import csv
from statistics import mean

def read(path):
    with open(path) as src:
        return {int(r['reference_frame']):float(r['mean_absolute_rgb_error_0_to_255'])
                for r in csv.DictReader(src) if 92577<=int(r['reference_frame'])<92914}
old, new = read('impact_baseline.csv'), read('last_comparison.csv')
assert old.keys()==new.keys()==set(range(92577,92914))
with open('impact_changes.csv','w') as f:
    w=csv.writer(f)
    w.writerow(['first','last','build_38_mean','build_39_mean','percent_error_reduction','lower_error','higher_error','equal'])
    def compare(a,b):
        frames=range(a,b+1)
        x,y=mean(old[i] for i in frames),mean(new[i] for i in frames)
        row=[a,b,round(x,3),round(y,3),round(100*(1-y/x),2),sum(new[i]<old[i] for i in frames),sum(new[i]>old[i] for i in frames),sum(new[i]==old[i] for i in frames)]
        w.writerow(row)
        print(*row)
    compare(92577,92913)
    for a,b in [(92577,92693),(92694,92713),(92714,92834),(92835,92913),(92703,92703)]:
        compare(a,b)
