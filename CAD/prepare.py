"""Stage an Arduino sketch and an offline copy of its embedded page."""
from pathlib import Path
from shutil import copyfile

root = Path(__file__).resolve().parents[1]
source = root / "Firmware"
output = root / "build"
sketch = output / "Pacer"
sketch.mkdir(parents=True, exist_ok=True)
for path in [source / "Pacer.ino", *source.glob("*.h")]:
    copyfile(path, sketch / path.name)

header = (source / "Page.h").read_text(encoding="utf-8")
_, start, body = header.partition('R"HTML(')
html, end, _ = body.partition(')HTML"')
if not start or not end:
    raise ValueError("Cannot locate the embedded page in Page.h")
preview = output / "PaceBot.html"
preview.write_text(html, encoding="utf-8")
print(preview, sketch / "Pacer.ino", sep="\n")
