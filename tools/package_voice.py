"""Build a PlatformIO/C++ ZIP. No upload or publishing."""
from pathlib import Path
import subprocess, sys
from zipfile import ZipFile, ZIP_DEFLATED
root = Path(__file__).resolve().parents[1]
subprocess.run([sys.executable, root / 'tools/sync_notice.py', '--check'], check=True)
target = root / '.build/KoyoriNano.zip'
target.parent.mkdir(exist_ok=True)
with ZipFile(target, 'w', ZIP_DEFLATED) as z:
    for pattern in ('src/**/*.h','src/**/*.cpp','models/nano/*','models/frontend/reading.inc',
                    'models/LICENSE.md','models/frontend/DICTIONARY-COPYING.txt','TECHNICAL.md','mcu/esp32s3/library/*.h','library.json','LICENSE',
                    'NOTICE*','models/README.md','LICENSING.md','THIRD_PARTY_NOTICES.md','SERIAL.md'):
        for p in sorted(root.glob(pattern)):
            if p.is_file():
                z.write(p, 'KoyoriNano/'+p.relative_to(root).as_posix())
print(target)
