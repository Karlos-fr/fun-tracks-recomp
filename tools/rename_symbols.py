"""Renomme des entités du code importé d'après une table (étape 4 du plan).

usage : python tools/rename_symbols.py <table.csv> [--dry-run]

Table CSV, en-tête « old,new » : un identifiant C par ligne. Le renommage s'applique, en mot entier,
à game/, render/, platform/ et tests/ (fichiers .c, .cpp, .h ; dans les .asm, la forme décorée _old devient _new).
Le marqueur du decomp placé avant la définition (« // FUNCTION: FUNWIN 0x… » ou
« // GLOBAL: FUNWIN 0x… ») devient « /* Origine : 0x… AncienNom. */ », lu par
tools/gen_origin_map.py ; ces commentaires d'origine ne sont jamais renommés. Refuse un nouveau
nom déjà employé, un ancien nom introuvable ou une table incohérente.
"""
from __future__ import annotations

import argparse
import csv
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
SOURCE_DIRS = ("game", "render", "platform", "tests")
C_SUFFIXES = {".c", ".cpp", ".h"}
ASM_SUFFIXES = {".asm", ".inc"}
MARKER = re.compile(r"^([ \t]*)// (?:FUNCTION|GLOBAL): FUNWIN (0x[0-9A-Fa-f]{8})[ \t]*$")
# Parties jamais renommées : commentaires d'origine et chaînes de caractères du programme.
ORIGIN_COMMENT = re.compile(r"(Origine : 0x[0-9A-Fa-f]{8} \w+|\"(?:[^\"\\\n]|\\.)*\")")
IDENTIFIER = re.compile(r"\b_?[A-Za-z_]\w*\b")


def source_files() -> list[pathlib.Path]:
    files = []
    for directory in SOURCE_DIRS:
        for path in sorted((ROOT / directory).rglob("*")):
            if path.suffix.lower() in C_SUFFIXES | ASM_SUFFIXES:
                files.append(path)
    return files


def read(path: pathlib.Path) -> tuple[str, str, bool]:
    raw = path.read_bytes()
    has_bom = raw.startswith(b"\xef\xbb\xbf")
    text = raw.decode("utf-8-sig")
    newline = "\r\n" if "\r\n" in text else "\n"
    return text.replace("\r\n", "\n"), newline, has_bom


def write(path: pathlib.Path, text: str, newline: str, has_bom: bool) -> None:
    data = text.replace("\n", newline).encode("utf-8")
    path.write_bytes((b"\xef\xbb\xbf" if has_bom else b"") + data)


def definition_pattern(name: str) -> re.Pattern:
    """Ligne de définition (fonction ou globale) : le nom suivi de « ( », « [ », « = » ou « ; »."""
    return re.compile(r"^[A-Za-z_][\w \t\*]*\b" + re.escape(name) + r"\s*(\(|\[|=|;)", re.M)


def convert_marker(text: str, old: str) -> str:
    """Remplace le marqueur du decomp qui précède la définition de old (commentaires sautés)."""
    lines = text.split("\n")
    pattern = definition_pattern(old)
    for index, line in enumerate(lines):
        if not pattern.match(line) or line.lstrip().startswith(("extern", "return", "#")):
            continue
        back = index - 1
        while back >= 0 and index - back < 80:
            marker = MARKER.match(lines[back])
            if marker:
                address = "0x" + marker.group(2)[2:].upper()
                lines[back] = f"{marker.group(1)}/* Origine : {address} {old}. */"
                return "\n".join(lines)
            stripped = lines[back].strip()
            # Ne remonte que les commentaires, lignes vides et directives du préprocesseur.
            if stripped and not stripped.startswith(("/*", "*", "//", "#")) and not stripped.endswith("*/"):
                break
            back -= 1
    return text


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("table", type=pathlib.Path)
    parser.add_argument("--dry-run", action="store_true")
    parser.add_argument("--tolerant", action="store_true",
                        help="fusion : ignore les noms introuvables ou déjà employés")
    parser.add_argument("--only", nargs="+", type=pathlib.Path,
                        help="fusion : ne traite que ces fichiers")
    options = parser.parse_args()
    with options.table.open(encoding="utf-8") as handle:
        pairs = [(row["old"].strip(), row["new"].strip()) for row in csv.DictReader(handle)
                 if row.get("old", "").strip()]
    files = source_files()
    if options.only:
        wanted = {path.resolve() for path in options.only}
        files = [path for path in files if path.resolve() in wanted]
    contents = {path: read(path) for path in files}
    present = set()
    for text, _, _ in contents.values():
        for word in IDENTIFIER.findall(text):
            present.add(word)
            present.add(word.lstrip("_"))
    errors = []
    mapping = dict(pairs)
    if len(mapping) != len(pairs):
        errors.append("ancien nom en double dans la table")
    news = [new for _, new in pairs]
    duplicates = sorted({new for new in news if news.count(new) > 1})
    if duplicates:
        errors.append("nouveau nom en double dans la table : " + ", ".join(duplicates))
    for old, new in pairs:
        if not re.fullmatch(r"[A-Za-z_]\w*", new):
            errors.append(f"nom invalide : {new}")
        if old not in present:
            errors.append(f"introuvable : {old}")
        if new not in mapping and new in present:
            errors.append(f"déjà employé : {new}")
    if options.tolerant:
        errors = [error for error in errors
                  if not error.startswith(("introuvable", "déjà employé"))]
    if errors:
        print("\n".join(errors))
        return 1

    alternation = "|".join(re.escape(old) for old in sorted(mapping, key=len, reverse=True))
    c_pattern = re.compile(r"\b(" + alternation + r")\b")
    asm_pattern = re.compile(r"\b_?(" + alternation + r")\b")
    counts = {old: 0 for old, _ in pairs}
    changed = 0
    for path, (text, newline, has_bom) in contents.items():
        original = text
        suffix = path.suffix.lower()
        is_asm = suffix in ASM_SUFFIXES
        pattern = asm_pattern if is_asm else c_pattern
        found = set(pattern.findall(text))
        if not found:
            continue
        if suffix in C_SUFFIXES and suffix != ".h":
            for old in found:
                text = convert_marker(text, old)

        def replace(match, is_asm=is_asm):
            old = match.group(1)
            counts[old] += 1
            prefix = "_" if is_asm and match.group(0).startswith("_") else ""
            return prefix + mapping[old]

        pieces = ORIGIN_COMMENT.split(text)
        text = "".join(piece if index % 2 else pattern.sub(replace, piece)
                       for index, piece in enumerate(pieces))
        if text != original:
            changed += 1
            if not options.dry_run:
                write(path, text, newline, has_bom)
    missing = [old for old, count in counts.items() if count == 0]
    print(f"{len(pairs)} noms, {sum(counts.values())} remplacements, {changed} fichiers modifiés"
          + (" (essai)" if options.dry_run else ""))
    if missing:
        print("sans remplacement : " + ", ".join(missing))
    return 0


if __name__ == "__main__":
    sys.exit(main())
