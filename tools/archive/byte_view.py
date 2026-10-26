"""Rend explicites les additions d'octets sur une globale avant de lui donner un type de structure.

Le code importé additionne des octets à des globales FtAddress32 (« base + index * 32 »). Si la
globale devient un pointeur de structure, ces additions changent de sens sans avertissement. Pour
chaque nom (et les macros qui ne font que le nommer), l'outil écrit « ((uint8_t *)NOM) » pour chaque
addition ou soustraction qui n'est pas déjà faite sur une conversion en octets, et pour le premier
argument d'une macro d'accès (« FT_L(NOM, 0x7c) ») ; « (*(uint8_t **)&NOM) » prend la même forme.
À lancer AVANT le changement de type : après, une addition d'éléments serait prise pour des octets.

Usage : python tools/byte_view.py NOM [NOM...] [--dry-run], puis python tools/retype_global.py ...
"""
import argparse
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
LEGACY = ROOT / "legacy"
SOURCES = sorted(list(LEGACY.rglob("*.c")) + list(LEGACY.rglob("*.cpp")) + list(LEGACY.rglob("*.h")))
BYTE_CASTS = ("(uint8_t *)", "(unsigned char *)", "(const uint8_t *)", "(const unsigned char *)", "(uintptr_t)",
              "(uint32_t)", "(int32_t)", "(int)")


def convert(text, name):
    count = 0
    # (*(uint8_t * *)&NOM) et variantes : la valeur de NOM vue en octets.
    alias = re.compile(r"\(\*\((?:uint8_t|unsigned char) \* ?\*\)&" + re.escape(name) + r"\)")
    text, n = alias.subn("((uint8_t *)" + name + ")", text)
    count += n
    # Premier argument d'une macro d'accès par décalage (« FT_L(NOM, 0x7c) ») : vu en octets aussi.
    macro_argument = re.compile(r"(\b[A-Z][A-Z_0-9]*\(\s*)" + re.escape(name) + r"(?=\s*,)")
    text, n = macro_argument.subn(r"\1((uint8_t *)" + name + ")", text)
    count += n
    arithmetic = re.compile(r"(?<![\w&.>])" + re.escape(name) + r"(?=\s*\)?\s*[+-][^+\-=>])")
    reverse = re.compile(r"(?<=[^+\-]\s[+-]\s)" + re.escape(name) + r"\b(?!\s*\[)")
    out = []
    position = 0
    for pattern in (arithmetic, reverse):
        pieces = []
        last = 0
        for match in pattern.finditer(text):
            before = text[max(0, match.start() - 24):match.start()].rstrip()
            if before.endswith(BYTE_CASTS) or before.endswith("((uint8_t *)"):
                continue
            # Une macro qui ne fait que nommer la globale reste telle quelle (ses usages sont traités
            # sous le nom de la macro) ; une addition dans le corps d'une macro est convertie.
            line_start = text.rfind("\n", 0, match.start()) + 1
            line_end = text.find("\n", match.end())
            line = text[line_start:line_end if line_end >= 0 else len(text)]
            if re.match(r"\s*#\s*define\s+\w+\s+\(?\s*" + re.escape(name) + r"\s*\)?\s*$", line):
                continue
            pieces.append(text[last:match.start()])
            pieces.append("((uint8_t *)" + name + ")")
            last = match.end()
            count += 1
        pieces.append(text[last:])
        text = "".join(pieces)
    return text, count


def alias_macros(names):
    """Macros qui ne font que nommer une des globales (« #define FT_X g_y », suites de lignes comprises)."""
    aliases = set()
    body_pattern = re.compile(r"^\(?\s*(" + "|".join(map(re.escape, names)) + r")\s*\)?$")
    for path in SOURCES:
        text = path.read_bytes().decode("utf-8").replace("\r\n", "\n").replace("\\\n", " ")
        for match in re.finditer(r"^[ \t]*#[ \t]*define[ \t]+(\w+)[ \t]+([^\n]*)$", text, re.MULTILINE):
            if body_pattern.match(match.group(2).strip()):
                aliases.add(match.group(1))
    return sorted(aliases)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("names", nargs="+")
    parser.add_argument("--dry-run", action="store_true")
    args = parser.parse_args()
    aliases = alias_macros(args.names)
    if aliases:
        print("macros alias : " + ", ".join(aliases))
        args.names = list(args.names) + aliases
    total = 0
    for path in SOURCES:
        raw = path.read_bytes().decode("utf-8")
        crlf = "\r\n" in raw
        text = raw.replace("\r\n", "\n")
        changed = 0
        for name in args.names:
            if name in text:
                text, n = convert(text, name)
                changed += n
        if changed:
            total += changed
            print(f"{path.relative_to(ROOT)}: {changed}")
            if not args.dry_run:
                path.write_bytes((text.replace("\n", "\r\n") if crlf else text).encode("utf-8"))
    print(f"{total} addition(s)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
