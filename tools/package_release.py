import hashlib
import json
from pathlib import Path
import subprocess
import sys
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED

root = Path(__file__).resolve().parents[1]
version = json.loads((root / "library.json").read_text(encoding="utf8"))["version"]
if sys.argv[1:] != ["v" + version]:
    sys.exit("Expected tag v" + version)
if "version=" + version not in (root / "library.properties").read_text(encoding="utf8").splitlines():
    sys.exit("library.properties version mismatch")
heading = "# v" + version
changes = (root / "CHANGELOG.md").read_text(encoding="utf8")
if changes.splitlines()[0] != heading:
    sys.exit("Update CHANGELOG.md before tagging")

subprocess.run([sys.executable, root / "tools/package_arduino.py"], check=True)
out = root / ".build"
arduino = out / f"KoyoriNano-{version}.zip"
web = out / f"KoyoriNano-Web-{version}.zip"
with ZipFile(web, "w") as archive:
    for path in sorted((root / "docs").rglob("*")):
        if path.is_file():
            name = "KoyoriNano-Web/" + path.relative_to(root / "docs").as_posix()
            data = path.read_bytes()
            if path.suffix in {".js", ".html", ".svg", ".tsv", ".css"}:
                data = data.replace(b"\r\n", b"\n")
            entry = ZipInfo(name)
            entry.create_system = 3
            entry.external_attr = 0o100644 << 16
            archive.writestr(entry, data, compress_type=ZIP_DEFLATED)
with ZipFile(web) as archive:
    assert archive.testzip() is None
    for name in ("index.html", "licenses.html", "assets/nano.js", "engine.js", "app.js"):
        archive.getinfo("KoyoriNano-Web/" + name)
sums = "".join(f"{hashlib.sha256(p.read_bytes()).hexdigest()}  {p.name}\n" for p in (arduino, web))
(out / "SHA256SUMS.txt").write_bytes(sums.encode())
notes = changes[len(heading):].split("\n# ", 1)[0].strip()
notes += f"""

## ダウンロード
- **{arduino.name}** を Arduino IDE の「.ZIP形式のライブラリをインストール」から追加してください。
- **{web.name}** を展開し、フォルダ内の index.html をブラウザで開いてください。
- **SHA256SUMS.txt** で両 ZIP の SHA-256 を確認できます。
"""
(out / "release.md").write_text(notes, encoding="utf8")
