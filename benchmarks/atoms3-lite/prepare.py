from pathlib import Path
s=Path('../../src/koyori.cpp').read_text()
assert s.count('int len=encode(e);')==1
Path('src/engine.inc').write_text(s.replace('int len=encode(e);','unsigned t0=micros(); int len=encode(e); enc=micros()-t0;'))
