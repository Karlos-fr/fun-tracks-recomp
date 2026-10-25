"""Agent D : retire les parenthèses superflues autour des noms d'un lot (après D_layout.py ou à la main).

usage : python tools/struct_rewrite/D_tidy.py <script de lot> [...]
Les noms sont ceux des blocs décrits par le script de lot (variable BLOCKS).
"""
from __future__ import annotations

import importlib.util
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from D_layout import ROOT, new_names, read, tidy, write  # noqa: E402


def main() -> int:
    names = []
    for script in sys.argv[1:]:
        spec = importlib.util.spec_from_file_location("lot", script)
        module = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(module)
        names.extend(new_names(module.BLOCKS))
    changed = 0
    for path in sorted(ROOT.rglob("*")):
        if path.suffix not in (".c", ".cpp", ".h"):
            continue
        text, newline, has_bom = read(path)
        new = tidy(text, names)
        if new != text:
            write(path, new, newline, has_bom)
            changed += 1
    print(f"{changed} fichier(s) modifié(s)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
