"""Build the Arduino Library Manager style ZIP from the repository root."""
import json
from pathlib import Path
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED

root=Path(__file__).resolve().parents[1]
files=['library.properties','library.json','LICENSE','LICENSE-model.md','LICENSING.md',
       'NOTICE','THIRD_PARTY_NOTICES.md','WASM-NOTICES.txt','G2P-Nano.md','ARDUINO.md',
       'CHANGELOG.md','mcu/esp32s3/library/fft.h','models/frontend/reading.inc',
       'models/frontend/DICTIONARY-COPYING.txt','platformio.ini','mcu/esp32s3/demo/main.cpp']
for directory in ['src','examples','speakers/koyori']:
    files.extend(sorted(p.relative_to(root).as_posix() for p in (root/directory).rglob('*')
                        if p.is_file() and p.suffix in {'.h','.cpp','.inc','.ino','.tsv','.md'}))
version=json.loads((root/'library.json').read_text(encoding='utf8'))['version']
out=root/f'.build/KoyoriNano-{version}.zip'
out.parent.mkdir(exist_ok=True)
with ZipFile(out,'w',ZIP_DEFLATED) as z:
    for name in files+['README.md']:
        source=root/('ARDUINO.md' if name=='README.md' else name)
        data=source.read_bytes().replace(b'\r\n',b'\n')
        info=ZipInfo('KoyoriNano/'+name)
        info.create_system=3
        info.external_attr=0o100644 << 16
        z.writestr(info,data,compress_type=ZIP_DEFLATED)
with ZipFile(out) as z:
    assert z.testzip() is None
    assert sum(p.endswith('.ino') for p in z.namelist())==8
    assert 'KoyoriNano/speakers/koyori/model/a34_weights.h' in z.namelist()
print(out,out.stat().st_size)
