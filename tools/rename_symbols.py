"""Renomme des entités du code importé d'après une table (étape 4 du plan).

usage : python tools/rename_symbols.py <table.csv> [--dry-run]

Table CSV, en-tête « old,new » : un identifiant C par ligne. Le renommage s'applique, en mot entier,
à legacy/ et tests/ (fichiers .c, .cpp, .h ; dans les .asm, la forme décorée _old devient _new).
Le marqueur du decomp placé avant la définition (« // FUNCTION: FUNWIN 0x… » ou
« // GLOBAL: FUNWIN 0x… ») devient « /* Origine : 0x… AncienNom. */ », lu par
tools/gen_origin_map.py. Refuse un nouveau nom déjà employé ou un ancien nom introuvable.
"""
from __future__ import annotations

import argparse
import csv
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
SOURCE_DIRS = ("legacy", "tests")
C_SUFFIXES = {".c", ".cpp", ".h"}
ASM_SUFFIXES = {".asm", ".inc"}
MARKER = re.compile(r"^([ \t]*)// (?:FUNCTION|GLOBAL): FUNWIN (0x[0-9A-Fa-f]{8})[ \t]*$")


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
    """Remplace le marqueur du decomp qui précède la définition de old (3 lignes au plus)."""
    lines = text.split("\n")
    pattern = definition_pattern(old)
    for index, line in enumerate(lines):
        if not pattern.match(line) or line.lstrip().startswith(("extern", "return", "#")):
            continue
        for back in range(1, 4):
            if index - back < 0:
                break
            marker = MARKER.match(lines[index - back])
            if marker:
                lines[index - back] = f"{marker.group(1)}/* Origine : {marker.group(2).upper().replace('0X', '0x')} {old}. */"
                return "\n".join(lines)
    return text


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("table", type=pathlib.Path)
    parser.add_argument("--dry-run", action="store_true")
    options = parser.parse_args()
    with options.table.open(encoding="utf-8") as handle:
        pairs = [(row["old"].strip(), row["new"].strip()) for row in csv.DictReader(handle)
                 if row.get("old", "").strip()]
    files = source_files()
    contents = {path: read(path) for path in files}
    every_text = "\n".join(text for text, _, _ in contents.values())
    errors = []
    olds = {old for old, _ in pairs}
    for old, new in pairs:
        if not re.fullmatch(r"[A-Za-z_]\w*", new):
            errors.append(f"nom invalide : {new}")
        if not re.search(r"\b" + re.escape(old) + r"\b", every_text):
            errors.append(f"introuvable : {old}")
        if new not in olds and re.search(r"\b_?" + re.escape(new) + r"\b", every_text):
            errors.append(f"déjà employé : {new}")
    if errors:
        print("\n".join(errors))
        return 1

    counts = {old: 0 for old, _ in pairs}
    changed = 0
    for path, (text, newline, has_bom) in contents.items():
        original = text
        is_asm = path.suffix.lower() in ASM_SUFFIXES
        for old, new in pairs:
            if path.suffix.lower() in C_SUFFIXES and path.suffix.lower() != ".h":
                text = convert_marker(text, old)
            pattern = re.compile((r"\b_" if is_asm else r"\b") + re.escape(old) + r"\b")
            replacement = ("_" if is_asm else "") + new
            text, count = pattern.subn(replacement, text)
            if is_asm:
                # Noms non décorés éventuels (commentaires, étiquettes locales).
                text, extra = re.subn(r"\b" + re.escape(old) + r"\b", new, text)
                count += extra
            counts[old] += count
        if text != original:
            changed += 1
            if not options.dry_run:
                write(path, text, newline, has_bom)
    for old, new in pairs:
        print(f"{counts[old]:5d}  {old} -> {new}")
    print(f"{changed} fichiers modifiés" + (" (essai)" if options.dry_run else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main())
