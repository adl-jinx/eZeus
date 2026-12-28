"""Generate a settings reference with links to the first direct C++ use per file."""
from pathlib import Path
import re
import subprocess
from collections import defaultdict

root = Path(__file__).resolve().parents[1]
source = (root / "enumbers.cpp").read_text()
pattern = re.compile(r'load([ID])\("([^"]+)",\s*(\w+),\s*([^,]+),\s*([^,]+),\s*([^)]+)\);')
settings = list(pattern.finditer(source))
if not settings or len(settings) != len(re.findall(r'\bload[ID]\s*\(', source)):
    raise ValueError("Check the loader syntax in enumbers.cpp")
uses = defaultdict(dict)
paths = subprocess.check_output(["git", "ls-files", "*.cpp", "*.h"], cwd=root, text=True)
for path in paths.splitlines():
    if path == "enumbers.cpp":
        continue
    for line, text in enumerate((root / path).read_text(errors="replace").splitlines(), 1):
        for field in re.findall(r'eNumbers::(\w+)', text.split("//")[0]):
            uses[field].setdefault(path, line)
rows = ["# Balance settings", "",
        f"{len(settings)} entries from [enumbers.cpp](../enumbers.cpp). Search by key or source file. "
        "Select a key to inspect its definition. Use links show the first direct reference per file "
        "found by text search. A dash means no direct reference was found.", "",
        "See the [engine guide](ENGINE.md) for file precedence and testing. "
        "Regenerate with `python3 scripts/index-settings.py` after changing the loader.", "",
        "| Key | Type | Default | Min | Max | Direct uses |", "|---|---|---:|---:|---:|---|"]
for entry in sorted(settings, key=lambda match: match[2]):
    kind, key, field, default, low, high = entry.groups()
    line = source.count("\n", 0, entry.start()) + 1
    links = [f"[{Path(path).name}](../{path}#L{n})" for path, n in uses[field].items()]
    label = "int" if kind == "I" else "double"
    rows.append(f"| [`{key}`](../enumbers.cpp#L{line}) | {label} | {default} | {low} | {high} | {', '.join(links) or '—'} |")
(root / "docs" / "SETTINGS.md").write_text("\n".join(rows) + "\n")
