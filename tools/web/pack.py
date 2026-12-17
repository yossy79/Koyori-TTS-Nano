from pathlib import Path
import base64,json,subprocess,sys
subprocess.run([sys.executable,"tools/sync_notice.py","--check"],check=True)
d=Path('docs')
s=Path('models/frontend/reader.js').read_text(encoding='utf8')
w=base64.b64encode(Path('.build/nano.wasm').read_bytes()).decode()
(d/'assets/nano.js').write_text('const nanoSource='+json.dumps(s+'\nconst nanoWasm="'+w+'";\n',ensure_ascii=False)+';\n',encoding='utf8')
