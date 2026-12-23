"""Bundle the local WASM app and all notices for standalone use."""
from pathlib import Path
import base64, html, json, sys

d=Path('docs')
def read(p):return Path(p).read_text('utf-8-sig')
def emit(path,data):
    p=d/path
    if '--check' in sys.argv:
        if not p.exists() or p.read_bytes()!=data:raise SystemExit(f'Out of date: {p}')
    else:
        p.parent.mkdir(parents=True,exist_ok=True)
        p.write_bytes(data)

reader=read('models/frontend/reader.js')
wasm=base64.b64encode(Path('.build/nano.wasm').read_bytes()).decode()
source=reader+'\nconst nanoWasm="'+wasm+'";\n'
emit('assets/nano.js',('const nanoSource='+json.dumps(source,ensure_ascii=False)+';\n').encode())
emit('tatoeba.tsv',Path('speakers/koyori/tatoeba.tsv').read_bytes())
page="""<!doctype html><html lang="ja"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Koyori-TTS Nano v2.0 ｜ 利用条件</title>
<style>body{max-width:48rem;margin:auto;padding:1.5rem;background:#f7f6ef;color:#20231f;font:16px/1.8 system-ui}pre{font:inherit;white-space:pre-wrap;overflow-wrap:anywhere}a{color:#176866}h2{padding-top:1em;border-top:1px solid #bbb}</style>
<a href="index.html">← 試聴に戻る</a><h1>Koyori-TTS Nano v2.0</h1>
<a href="#voice">音声</a>　<a href="#model">モデル</a>　<a href="#credits">出典</a>　<a href="tatoeba.tsv">Tatoeba 一覧</a>"""
for key,title,path in [
 ('voice','話者 Koyori','speakers/koyori/NOTICE.md'),('model','モデル','LICENSE-model.md'),
 ('scope','適用範囲','LICENSING.md'),('credits','第三者の権利表示','THIRD_PARTY_NOTICES.md'),
 ('dictionary','辞書','models/frontend/DICTIONARY-COPYING.txt'),('notice','権利表示','NOTICE'),
 ('apache','コード','LICENSE'),('wasm','WebAssembly','WASM-NOTICES.txt')]:
    page+=f'<h2 id="{key}">{title}</h2><pre>{html.escape(read(path))}</pre>'
emit('licenses.html',(page+'</html>\n').encode())
