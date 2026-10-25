"""Étape 4 (périmètre C) : retire les étiquettes _FtKernelAddress_XXXXXXXX qui doublent une
étiquette nommée dans les .asm de legacy/game/renderer/.

usage : python tools/struct_rewrite/C_03_asm_alias_labels.py
Une étiquette d'adresse placée juste après une étiquette nommée désigne le même point : ses
renvois dans le même fichier passent au nom, puis son PUBLIC et sa ligne disparaissent. Une
étiquette d'adresse employée hors de son fichier reste en place (elle relève d'autres modules).
"""
from __future__ import annotations

import pathlib
import re

ROOT = pathlib.Path(__file__).resolve().parents[2]
LABEL = re.compile(r"^_(FtKernelAddress_[0-9A-F]{8})(?::|\s+LABEL\b)")
NAMED = re.compile(r"^_(\w+)(?::|\s+LABEL\b)")


def main() -> None:
    sources = [p for p in (ROOT / "legacy").rglob("*") if p.suffix.lower() in (".c", ".cpp", ".h", ".asm", ".inc")]
    for path in sorted((ROOT / "legacy/game/renderer").glob("*.asm")):
        raw = path.read_bytes().decode("utf-8")
        newline = "\r\n" if "\r\n" in raw else "\n"
        lines = raw.replace("\r\n", "\n").split("\n")
        aliases = {}
        for index, line in enumerate(lines):
            match = LABEL.match(line)
            previous = NAMED.match(lines[index - 1]) if index else None
            if match and previous and not previous.group(1).startswith("FtKernelAddress_"):
                aliases[match.group(1)] = previous.group(1)
        others = [p for p in sources if p != path]
        aliases = {old: new for old, new in aliases.items()
                   if not any(old in p.read_text(encoding="utf-8", errors="replace") for p in others)}
        if not aliases:
            continue
        kept = []
        for line in lines:
            label = LABEL.match(line)
            if label and label.group(1) in aliases:
                continue
            if re.match(r"^PUBLIC _(FtKernelAddress_[0-9A-F]{8})\s*$", line) and line.split("_", 1)[1].strip() in aliases:
                continue
            for old, new in aliases.items():
                line = re.sub(r"\b_" + old + r"\b", "_" + new, line)
            kept.append(line)
        path.write_bytes(newline.join(kept).encode("utf-8"))
        print(f"{len(aliases):4d}  {path.relative_to(ROOT).as_posix()}")


if __name__ == "__main__":
    main()
