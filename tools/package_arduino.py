"""Build the Arduino Library Manager style ZIP from the repository root."""
from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED

root=Path(__file__).resolve().parents[1]
files=['library.properties','library.json','LICENSE','LICENSE-model.md','LICENSING.md',
       'NOTICE','THIRD_PARTY_NOTICES.md','WASM-NOTICES.txt','G2P-Nano.md','ARDUINO.md',
       'CHANGELOG.md','mcu/esp32s3/library/fft.h','models/frontend/reading.inc',
       'models/frontend/DICTIONARY-COPYING.txt','platformio.ini','mcu/esp32s3/demo/main.cpp']
for directory in ['src','examples','speakers/koyori']:
    files.extend(sorted(p.relative_to(root).as_posix() for p in (root/directory).rglob('*')
                        if p.is_file() and p.suffix in {'.h','.cpp','.inc','.ino','.tsv','.md'}))
out=root/'.build/KoyoriNano-2.0.0.zip'
out.parent.mkdir(exist_ok=True)
with ZipFile(out,'w',ZIP_DEFLATED) as z:
    for name in files:
        z.write(root/name,'KoyoriNano/'+name)
    z.write(root/'ARDUINO.md','KoyoriNano/README.md')
with ZipFile(out) as z:
    assert z.testzip() is None
    assert sum(p.endswith('.ino') for p in z.namelist())==8
    assert 'KoyoriNano/speakers/koyori/model/a34_weights.h' in z.namelist()
print(out,out.stat().st_size)
