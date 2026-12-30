"""Restore the compressed Build 35 inputs and verify them before compiling."""
import hashlib
import lzma
from pathlib import Path
import tempfile

ROOT = Path(__file__).resolve().parent
PROJECT = ROOT / "project"
BANKS = ("assets.bin", "lesson.bin", "reward.bin")


def copy_and_hash(source, target=None):
    digest = hashlib.sha256()
    while True:
        data = source.read(1024 * 1024)
        if not data:
            return digest.hexdigest()
        digest.update(data)
        if target is not None:
            target.write(data)


def restore(name, expected):
    dest = PROJECT / name
    if dest.exists():
        with dest.open("rb") as current:
            if copy_and_hash(current) != expected:
                raise SystemExit(f"{name} has local changes. Move it aside before restoring.")
        print(f"Verified {name}")
        return
    archive = ROOT / "banks" / (name + ".xz")
    with tempfile.TemporaryDirectory(dir=PROJECT) as folder:
        tmp = Path(folder) / name
        with lzma.open(archive, "rb") as source, tmp.open("wb") as target:
            if copy_and_hash(source, target) != expected:
                raise SystemExit(f"Checksum mismatch in {archive.name}")
        tmp.rename(dest)
    print(f"Restored and verified {name}")


def main():
    lines = (PROJECT / "SHA256SUMS").read_text(encoding="utf-8").splitlines()
    hashes = {name: digest for digest, name in (line.split(None, 1) for line in lines)}
    for name in BANKS:
        restore(name, hashes[name])


if __name__ == "__main__":
    main()
