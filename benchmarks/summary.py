"""Measure the exported Nano acoustic arrays and host timings, using Python 3."""
import csv
from pathlib import Path
import re
import statistics
import sys

base = Path(__file__).resolve().parents[1] / 'models/nano'
model = (base / 'model.inc').read_text(encoding='utf8')
arrays = re.findall(r'static const (float|int8_t) (\w+)\[(\d+)\]=\{([^}]+)\}', model)
if not arrays or not any(name == 'basis' for _, name, _, _ in arrays):
    raise ValueError('Unsupported export format')
size = parameters = 0
for dtype, name, count, data in arrays:
    assert len(data.rstrip(',').split(',')) == int(count)
    if name.endswith(('weight', 'bias')):
        parameters += int(count)
    size += int(count) * (4 if dtype == 'float' else 1)
bank = (base / 'lf.inc').read_text(encoding='utf8').split('{',1)[1].split('}',1)[0]
table = len(bytes(int(n) for n in re.findall(r'\d+', bank)))
print(f'Acoustic parameters: {parameters}, arrays: {size} B, LF: {table} B, total: {size+table} B')
with open(sys.argv[1], encoding='utf-8-sig') as stream:
    rows = list(csv.DictReader(stream))
for r in range(6):
    assert sorted(int(x['example']) for x in rows if int(x['round']) == r) == list(range(7))
print('Initial call TTFA (ms):', rows[0]['first_pcm_ms'])
warm = [x for x in rows if int(x['round']) > 0]
rtf = sum(float(x['ms']) for x in warm) * 24 / sum(int(x['samples']) for x in warm)
delays = [float(x['first_pcm_ms']) for x in warm]
print(f'RTF: {rtf:.6f}, TTFA median: {statistics.median(delays):.3f} ms, max: {max(delays):.3f} ms')
