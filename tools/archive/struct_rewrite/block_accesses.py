"""Liste les accès à un bloc de données nommé par son adresse : décalage, type et ligne de code.

usage : python tools/struct_rewrite/block_accesses.py <nom> [<nom>...]
Sert à reconstituer la structure d'un bloc avant de le nommer (étape 4).
"""
from __future__ import annotations

import collections
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2] / "legacy"
TYPE = r"(unsigned\s+long|unsigned\s+int|unsigned\s+char|unsigned\s+short|signed\s+char|long|int|short|char|int32_t|uint32_t|int16_t|uint16_t|uint8_t|double|float|FtAddress32|void\s*\*|[A-Z]\w+)"
NUM = r"(0x[0-9A-Fa-f]+|\d+)"


def main() -> int:
    for name in sys.argv[1:]:
        found = collections.defaultdict(list)
        plain = []
        for path in sorted(ROOT.rglob("*")):
            if path.suffix not in (".c", ".cpp", ".h"):
                continue
            for number, line in enumerate(path.read_text(encoding="utf-8", errors="replace").splitlines(), 1):
                if name not in line or re.match(r"\s*(extern|//|/\*|#undef)", line):
                    continue
                where = f"{path.relative_to(ROOT).as_posix()}:{number}"
                hits = 0
                for match in re.finditer(r"\(\s*" + TYPE + r"\s*\*+\s*\)\s*(?:\([^()]*\)\s*)?\(?\s*&?\(?\s*"
                                         + re.escape(name) + r"\s*\)?\s*(?:\+\s*" + NUM + r")?", line):
                    offset = int(match.group(2) or "0", 0)
                    found[offset].append((" ".join(match.group(1).split()), where, line.strip()[:110]))
                    hits += 1
                for match in re.finditer(r"FT_\w+_IN\(\s*\(?\s*" + re.escape(name) + r"\s*(?:\+\s*" + NUM + r")?\s*\)?\s*,\s*" + NUM, line):
                    offset = int(match.group(1) or "0", 0) + int(match.group(2), 0)
                    found[offset].append(("macro", where, line.strip()[:110]))
                    hits += 1
                if not hits:
                    plain.append((where, line.strip()[:110]))
        print(f"== {name}")
        for offset in sorted(found):
            kinds = collections.Counter(kind for kind, _, _ in found[offset])
            print(f"  +{offset:#05x} {dict(kinds)}")
            for kind, where, text in found[offset][:3]:
                print(f"        {where}  {text}")
        for where, text in plain[:12]:
            print(f"  autre {where}  {text}")
        if len(plain) > 12:
            print(f"  ... {len(plain) - 12} autres lignes")
    return 0


if __name__ == "__main__":
    sys.exit(main())
