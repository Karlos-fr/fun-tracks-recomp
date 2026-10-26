"""Une seule déclaration par fonction : celle de l'en-tête du fichier qui la définit.

Le code importé redéclare beaucoup de fonctions à la main dans les fichiers qui les appellent,
souvent avec d'autres types (entier à la place d'une adresse). Pour chaque nom donné, l'outil
retire ces redéclarations, ajoute aux fichiers concernés l'inclusion de l'en-tête propriétaire et
vérifie que la déclaration de cet en-tête existe.

Usage : python tools/dedupe_prototypes.py NOM [NOM...] [--header chemin/de/l_en-tete.h]
        python tools/dedupe_prototypes.py --list   (fonctions redéclarées, par nombre de copies)
"""
import argparse
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
LEGACY = ROOT / "legacy"
PROJECTS = ("common", "game", "world", "raster", "engine")
# Début d'instruction : jamais un type de retour.
NOT_STATEMENT = r"(?!(?:return|else|do|case|goto)\b)"
SOURCES = sorted(list(LEGACY.rglob("*.c")) + list(LEGACY.rglob("*.cpp")) + list(LEGACY.rglob("*.h")))


def prototype_pattern(name):
    # Déclaration sans corps : type de retour, nom, paramètres sur une ou plusieurs lignes, « ; ».
    # Un mot-clé d'instruction (« return f(x); », « else f(x); ») n'est jamais un type de retour.
    return re.compile(r"^[ \t]*(?:extern[ \t]+(?:\"C\"[ \t]+)?)?" + NOT_STATEMENT + r"(?:[A-Za-z_][\w \t\*]*?[\s\*])"
                      + re.escape(name) + r"[ \t]*\([^;{}()]*(?:\([^;{}()]*\)[^;{}()]*)*\)[ \t]*;[ \t]*(?:/\*[^\n]*\*/)?\n",
                      re.MULTILINE)


def definition_pattern(name):
    return re.compile(r"^(?:[A-Za-z_][\w \t\*]*?[\s\*])" + re.escape(name)
                      + r"[ \t]*\([^;{}]*\)[ \t]*\n?\s*\{", re.MULTILINE)


def include_name(header):
    relative = header.relative_to(LEGACY)
    parts = relative.parts
    if parts[0] in PROJECTS:
        return "/".join(parts[1:])
    return "/".join(parts)


def read(path):
    raw = path.read_bytes().decode("utf-8")
    return raw.replace("\r\n", "\n"), "\r\n" in raw


def write(path, text, crlf):
    path.write_bytes((text.replace("\n", "\r\n") if crlf else text).encode("utf-8"))


def find_definition(name):
    found = []
    pattern = definition_pattern(name)
    for path in SOURCES:
        if path.suffix == ".h":
            continue
        text, _ = read(path)
        if pattern.search(text):
            found.append(path)
    return found


def add_include(text, include):
    line = f'#include "{include}"\n'
    if line in text:
        return text
    # Fichiers C++ du jeu : tout est dans un bloc extern "C" (édition des liens en C).
    block = re.search(r'^extern "C" \{[^\n]*\n', text, re.MULTILINE)
    if block:
        return text[:block.end()] + line + text[block.end():]
    matches = list(re.finditer(r'^#include "[^"]+"[^\n]*\n', text, re.MULTILINE))
    if matches:
        position = matches[0].end()
        return text[:position] + line + text[position:]
    guard = re.search(r"^#define [A-Z0-9_]+_H\w*\n", text, re.MULTILINE)
    position = guard.end() if guard else 0
    return text[:position] + line + text[position:]


def dedupe(name, header):
    definitions = find_definition(name)
    if header is None:
        candidates = [d.with_suffix(".h") for d in definitions if d.with_suffix(".h").exists()]
        if len(candidates) != 1:
            print(f"{name} : en-tête propriétaire introuvable (définitions : {[str(d) for d in definitions]})")
            return False
        header = candidates[0]
    pattern = prototype_pattern(name)
    header_text, _ = read(header)
    if not pattern.search(header_text):
        print(f"{name} : pas de déclaration dans {header.relative_to(ROOT)} ; à ajouter d'abord")
        return False
    include = include_name(header)
    removed = 0
    for path in SOURCES:
        if path == header:
            continue
        text, crlf = read(path)
        if not pattern.search(text):
            continue
        new_text, count = pattern.subn("", text)
        new_text = add_include(new_text, include)
        write(path, new_text, crlf)
        removed += count
    print(f"{name} : {removed} redéclaration(s) retirée(s), déclaration gardée dans {include}")
    return True


def dedupe_within_files():
    """Dans un même fichier, garde la première déclaration de chaque fonction."""
    decl = re.compile(r"^[ \t]*(?:extern[ \t]+(?:\"C\"[ \t]+)?)?" + NOT_STATEMENT + r"[A-Za-z_][\w \t\*]*?[\s\*](ft_\w+)[ \t]*"
                      r"\([^;{}()]*(?:\([^;{}()]*\)[^;{}()]*)*\)[ \t]*;[ \t]*(?:/\*[^\n]*\*/)?\n", re.MULTILINE)
    total = 0
    for path in SOURCES:
        text, crlf = read(path)
        seen = set()
        pieces = []
        last = 0
        for m in decl.finditer(text):
            if m.group(1) in seen:
                pieces.append(text[last:m.start()])
                last = m.end()
                total += 1
            seen.add(m.group(1))
        if pieces:
            pieces.append(text[last:])
            write(path, "".join(pieces), crlf)
    print(f"{total} redéclaration(s) retirée(s) à l'intérieur des fichiers")


def list_duplicates():
    counts = {}
    decl = re.compile(r"^[ \t]*(?:extern[ \t]+)?" + NOT_STATEMENT + r"[A-Za-z_][\w \t\*]*?[\s\*](ft_\w+)[ \t]*\([^;{}]*\)[ \t]*;", re.MULTILINE)
    for path in SOURCES:
        text, _ = read(path)
        for m in decl.finditer(text):
            counts.setdefault(m.group(1), set()).add(path)
    for name, paths in sorted(counts.items(), key=lambda item: -len(item[1])):
        if len(paths) > 1:
            print(f"{len(paths):3} {name}")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("names", nargs="*")
    parser.add_argument("--header", type=pathlib.Path)
    parser.add_argument("--list", action="store_true")
    parser.add_argument("--within", action="store_true", help="redéclarations dans un même fichier")
    args = parser.parse_args()
    if args.list:
        list_duplicates()
        return 0
    if args.within:
        dedupe_within_files()
        return 0
    header = (ROOT / args.header).resolve() if args.header else None
    ok = all([dedupe(name, header) for name in args.names])
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
