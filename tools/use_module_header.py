"""Remplace les déclarations locales des fonctions d'un module par l'inclusion de son en-tête.

usage : python tools/use_module_header.py <en-tête> <nom> [<nom>...]
  exemple : python tools/use_module_header.py math/game_math.h ft_math_wrap_radians ...

Dans chaque fichier de legacy/ (sauf l'en-tête lui-même et son .c), les déclarations « extern »
ou prototypes de ces noms (une ou plusieurs lignes jusqu'au « ; ») sont supprimées ; le fichier
reçoit alors « #include "<en-tête>" » après sa première inclusion.
"""
from __future__ import annotations

import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1] / "legacy"


def main() -> int:
    header, names = sys.argv[1], sys.argv[2:]
    header_path = next(ROOT.rglob(header.split("/")[-1]))
    module_source = header_path.with_suffix(".c")
    alternation = "|".join(re.escape(name) for name in names)
    declaration = re.compile(
        r"^[ \t]*(?!(?:return|else|case|goto|if|while|for|do)\b)(?:extern[ \t]+)?"
        r"[A-Za-z_][\w \t\*]*[ \t\*](?:" + alternation + r")\s*\([^;{()]*(?:\([^()]*\)[^;{()]*)*\)\s*;[^\n]*\n",
        re.M | re.S)
    include_line = f'#include "{header}"\n'
    for path in sorted(ROOT.rglob("*")):
        if path.suffix not in (".c", ".cpp", ".h") or path in (header_path, module_source):
            continue
        raw = path.read_bytes().decode("utf-8")
        newline = "\r\n" if "\r\n" in raw else "\n"
        text = raw.replace("\r\n", "\n")
        new_text, count = declaration.subn("", text)
        if not count:
            continue
        if include_line not in new_text:
            first = re.search(r"^#include[^\n]*\n", new_text, re.M)
            position = first.end() if first else 0
            new_text = new_text[:position] + include_line + new_text[position:]
        path.write_bytes(new_text.replace("\n", newline).encode("utf-8"))
        print(f"{count} déclaration(s) retirée(s) : {path.relative_to(ROOT.parent).as_posix()}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
