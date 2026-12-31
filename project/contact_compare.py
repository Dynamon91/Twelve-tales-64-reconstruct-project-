"""Generate paired measurements on the 192 barn frames."""
import csv
from statistics import mean

def read(path):
    with open(path) as src:
        return {int(r['reference_frame']):float(r['mean_absolute_rgb_error_0_to_255'])
                for r in csv.DictReader(src) if 93366<=int(r['reference_frame'])<93558}
old, new = read('contact_baseline.csv'), read('last_comparison.csv')
assert old.keys()==new.keys()==set(range(93366,93558))
with open('contact_changes.csv','w') as f:
    w=csv.writer(f)
    w.writerow(['first','last','build_45_mean','build_46_mean','percent_error_reduction','lower_error','higher_error','equal'])
    def compare(a,b):
        frames=range(a,b+1)
        x,y=mean(old[i] for i in frames),mean(new[i] for i in frames)
        row=[a,b,round(x,3),round(y,3),round(100*(1-y/x),2),sum(new[i]<old[i] for i in frames),sum(new[i]>old[i] for i in frames),sum(new[i]==old[i] for i in frames)]
        w.writerow(row)
        print(*row)
    compare(93366,93557)
    for a,b in [(93366,93437),(93438,93473),(93474,93497),(93498,93557),(93474,93557),(93492,93503),(93530,93540)]:
        compare(a,b)

baseline=read('tail_baseline.csv')
assert baseline.keys()==old.keys()
regressed=[f for f in old if old[f]>baseline[f]]
print('Earlier regressions recovered',sum(new[f]<baseline[f] for f in regressed),'of',len(regressed))
print('Improved vs Build 44',sum(new[f]<baseline[f] for f in old))
print('Worse vs Build 44',[f for f in old if new[f]>baseline[f]])
print('Worse vs Build 45',[f for f in old if new[f]>old[f]])
