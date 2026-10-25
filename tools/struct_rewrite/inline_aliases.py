"""Remplace les macros d'alias locales d'un fichier (#define NOM expression) par leur expression.

usage : python tools/struct_rewrite/inline_aliases.py <préfixe>... [--dry-run]
Ne traite que les .c/.cpp de legacy/ et les macros sans paramètre dont le nom commence par un des
préfixes et dont l'expression ne vise plus un bloc nommé par son adresse. « (*(unsigned long *)&X) »
devient X quand X est déclaré FtAddress32 dans le fichier ou ses en-têtes du menu.
"""
from __future__ import annotations

import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2] / "legacy"


def main() -> int:
    prefixes = [a for a in sys.argv[1:] if not a.startswith("--")]
    dry_run = "--dry-run" in sys.argv
    address_typed = set()
    for header in ROOT.rglob("*.h"):
        address_typed |= set(re.findall(r"^extern FtAddress32 (\w+);", header.read_text(encoding="utf-8", errors="replace"), re.M))
    define = re.compile(r"^[ \t]*#define[ \t]+((?:" + "|".join(map(re.escape, prefixes)) + r")\w*)[ \t]+([^\n\\]+?)[ \t]*$", re.M)
    for path in sorted(ROOT.rglob("*")):
        if path.suffix not in (".c", ".cpp"):
            continue
        raw = path.read_bytes().decode("utf-8")
        newline = "\r\n" if "\r\n" in raw else "\n"
        text = raw.replace("\r\n", "\n")
        aliases = {}
        for match in define.finditer(text):
            body = match.group(2)
            # Restent : vues encore par décalage (+ N) ou sur un bloc nommé par son adresse.
            if re.search(r"g_Ft\w*[0-9A-F]{6}|FT_\w+_IN\(|\bg_FtAlias|\+\s*(?:0x)?[0-9]", body):
                continue
            simple = re.fullmatch(r"\(\*\(unsigned long \*\)&(\w+)\)", body)
            if simple and simple.group(1) in address_typed:
                body = simple.group(1)
            aliases[match.group(1)] = body
        if not aliases:
            continue
        names = "|".join(map(re.escape, sorted(aliases, key=len, reverse=True)))
        text = re.sub(r"^[ \t]*#(?:define|undef)[ \t]+(" + names + r")\b[^\n]*\n", "", text, flags=re.M)
        for _ in range(3):
            text = re.sub(r"\b(" + names + r")\b", lambda m: aliases[m.group(1)], text)
        print(f"{len(aliases):3d}  {path.relative_to(ROOT).as_posix()}")
        if not dry_run:
            path.write_bytes(text.replace("\n", newline).encode("utf-8"))
    return 0


if __name__ == "__main__":
    sys.exit(main())
