"""Change le type d'une donnée globale dans toutes ses déclarations de legacy/ (étape 8.3).

Le code importé redéclare beaucoup de globales à la main, dans les en-têtes et les fichiers qui les
lisent. L'outil réécrit le type de chaque déclaration (« extern TYPE NOM[...]; ») et de la définition
(« TYPE NOM[...] = ...; »), en gardant les tailles de tableau. Avec --header, les déclarations
« extern » des autres fichiers sont retirées, l'en-tête donné garde la seule, et les fichiers qui en
perdent une incluent cet en-tête.

Usage : python tools/retype_global.py NOM "TYPE" [--header chemin/de/l_en-tete.h] [--include en-tete/du/type.h] [--dry-run]
  TYPE : le type sans le nom, par exemple "FtMenuObjectRecord *" ou "const char *".
"""
import argparse
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
LEGACY = ROOT / "legacy"
PROJECTS = ("common", "game", "world", "raster", "engine")
SOURCES = sorted(list(LEGACY.rglob("*.c")) + list(LEGACY.rglob("*.cpp")) + list(LEGACY.rglob("*.h")))
TYPE_WORD = r"(?:const|volatile|unsigned|signed|struct|union|enum)"


def declaration_pattern(name):
    # Début de ligne, « extern » facultatif, type (mots, puis étoiles), nom, tableaux, « ; » ou « = ».
    # Un mot-clé d'instruction (« return g_x; », « else g_x = 0; ») n'est jamais un type ; une
    # définition sans « extern » n'est prise qu'en début de ligne (hors des fonctions).
    return re.compile(r"^(?:(?P<extern_indent>[ \t]*)(?P<extern>extern[ \t]+)|(?P<indent>))"
                      r"(?!(?:return|else|case|goto|do|sizeof)\b)(?P<type>(?:" + TYPE_WORD + r"[ \t]+)*"
                      r"[A-Za-z_]\w*(?:[ \t]*\*)*[ \t]*(?:__cdecl[ \t]*)?)\b" + re.escape(name)
                      + r"(?P<arrays>(?:[ \t]*\[[^\]\n]*\])*)(?P<end>[ \t]*(?:;(?P<tail>[^\n]*\n?)|=))", re.MULTILINE)


def include_name(header):
    parts = header.relative_to(LEGACY).parts
    if parts[0] in PROJECTS:
        parts = parts[1:]
    return "/".join(parts)


def read(path):
    raw = path.read_bytes().decode("utf-8")
    return raw.replace("\r\n", "\n"), "\r\n" in raw


def write(path, text, crlf):
    path.write_bytes((text.replace("\n", "\r\n") if crlf else text).encode("utf-8"))


def add_include(text, include):
    line = f'#include "{include}"'
    if line in text:
        return text
    # En C++, l'en-tête C va dans le bloc extern "C" du fichier.
    block = re.search(r'^extern "C" \{\n', text, re.MULTILINE)
    if block:
        return text[:block.end()] + line + "\n" + text[block.end():]
    match = re.search(r"^#include[^\n]*\n", text, re.MULTILINE)
    if match:
        return text[:match.end()] + line + "\n" + text[match.end():]
    guard = re.search(r"^#define FUNTRACKS_\w+\n", text, re.MULTILINE)
    position = guard.end() if guard else 0
    return text[:position] + line + "\n" + text[position:]


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("name")
    parser.add_argument("type")
    parser.add_argument("--header", type=pathlib.Path)
    parser.add_argument("--dry-run", action="store_true")
    parser.add_argument("--include", help="inclusion ajoutée aux fichiers modifiés (en-tête du nouveau type)")
    args = parser.parse_args()
    pattern = declaration_pattern(args.name)
    new_type = args.type.rstrip()
    separator = "" if new_type.endswith("*") else " "
    header = (ROOT / args.header).resolve() if args.header else None
    header_has_declaration = False
    changed = 0
    for path in SOURCES:
        text, crlf = read(path)
        if args.name not in text:
            continue
        removed = False

        def replace(match):
            nonlocal removed, header_has_declaration, changed
            if match.group("extern") and header is not None and path.resolve() != header:
                removed = True
                changed += 1
                return ""
            if match.group("extern") and header is not None:
                header_has_declaration = True
            changed += 1
            return ((match.group("extern_indent") or "") + (match.group("extern") or "") + new_type + separator + args.name
                    + match.group("arrays") + match.group("end"))

        new_text = pattern.sub(replace, text)
        if removed:
            new_text = add_include(new_text, include_name(header))
        if new_text != text and args.include:
            new_text = add_include(new_text, args.include)
        if new_text != text:
            print(f"{path.relative_to(ROOT)}")
            if not args.dry_run:
                write(path, new_text, crlf)
    if header is not None and not header_has_declaration:
        print(f"attention : aucune déclaration extern de {args.name} dans {args.header}", file=sys.stderr)
        return 1
    print(f"{changed} déclaration(s)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
