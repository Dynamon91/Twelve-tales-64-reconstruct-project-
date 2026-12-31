"""Check temporary surfaces against the active 4 MiB memory map in the barn."""
from itertools import combinations
from pathlib import Path
import re


def size(name):
    return Path(name + ".bin").stat().st_size


source = Path("motion51_cache.h").read_text()
starts = re.findall(r"0x(80[0-9a-f]{6})u", source.split("return (Pixel*)")[0])
assert len(starts) == 11
top, bottom = [int(s, 16) for s in re.findall(r"0x(80[0-9a-f]{6})u", source.split("#define MC_TOP")[1])]
surfaces = [(f"view {i}", int(s, 16), 320*180*2) for i, s in enumerate(starts)]
surfaces.extend([("split top", top, 320*128*2), ("split bottom", bottom, 320*52*2)])
assert sum(n for _, _, n in surfaces) == 12*320*180*2
assert all(address % 16 == 0 for _, address, _ in surfaces)
# The PI decompressor, dialogue bank, audio queue and entry buffer are
# inactive here. The ROM index must survive until the book resumes.
occupied = [
    ("program", 0x80000000, 0x40000),
    ("route", 0x80090000, size("glen")),
    ("VI 0", 0x80110000, 320*240*2),
    ("VI 1", 0x80140000, 320*240*2),
    ("index", 0x80190000, 0x4000),
    ("water", 0x801a0000, size("basin")),
    ("crossing", 0x80220000, size("crossing")),
    ("shore", 0x802bc200, size("shoal")),
    ("barn", 0x8030d800, size("last")),
    ("materials", 0x803a0000, size("loft_materials")),
    ("PIF and stack", 0x803e0000, 0x20000),
]
for label, address, length in occupied+surfaces:
    assert 0x80000000 <= address < address+length <= 0x80400000, label
for (a, x, n), (b, y, m) in combinations(occupied+surfaces, 2):
    assert x+n <= y or y+m <= x, (a, b)
print("All 12 temporary targets fit beside the active banks in 4 MiB.")
