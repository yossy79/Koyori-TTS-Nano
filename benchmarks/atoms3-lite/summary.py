"""Summarize a complete AtomS3 Lite serial capture."""
import csv
import sys
from pathlib import Path

path = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).with_name("results.txt")
lines = path.read_text().splitlines()
assert lines[-1] == "DONE"
_, _, idle1, interval = lines[1].split()
rows = [{k: int(v) for k, v in row.items()} for row in csv.DictReader(lines[2:-1])]
assert len(rows) == 42
for i in range(7):
    sample = [r for r in rows if r["id"] == i]
    assert sorted((r["mode"], r["rep"]) for r in sample) == [
        (0, 0), (0, 1), (0, 2), (0, 3), (1, 0), (2, 0)]
    assert len({(r["samples"], r["hash"]) for r in sample}) == 1

for mode in range(3):
    group = [r for r in rows if r["mode"] == mode and (mode or r["rep"])]
    elapsed = sum(r["us"] for r in group) / 1e6
    audio = sum(r["samples"] for r in group) / 24000
    first = [r["first"] / 1000 for r in group]
    busy = 1 - sum(r["idle1"] for r in group) * int(interval) / int(idle1) / (elapsed * 1e6)
    print(f"mode={mode} n={len(group)} core1={busy:.1%} first={min(first):.1f}–{max(first):.1f} ms")
    if mode == 0:
        print(f"{audio:.2f} s in {elapsed:.6f} s, RTF={elapsed/audio:.4f}, speed={audio/elapsed:.2f}x")
    else:
        print("late blocks:", sum(r["late"] for r in group))
print("min free heap:", min(r["minfree"] for r in rows))
print("loop stack used:", 32768 - min(r["stackfree"] for r in rows))
