"""Génère docs/ORIGIN_MAP.csv : nom actuel, nom du decomp et adresse d'origine de chaque entité.

usage : python tools/gen_origin_map.py [--check]

Sources lues : les définitions de legacy/, game/, render/ et platform/ précédées d'un commentaire « Origine : 0x… NomDuDecomp »
(entités renommées) ou d'un marqueur « // FUNCTION: FUNWIN 0x… » / « // GLOBAL: FUNWIN 0x… »
(pas encore renommées : nom actuel = nom du decomp). --check échoue si le fichier n'est pas à jour.
"""
from __future__ import annotations

import argparse
import csv
import io
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
ORIGIN = re.compile(r"Origine : (0x[0-9A-Fa-f]{8}) (\w+)")
MARKER = re.compile(r"// (FUNCTION|GLOBAL): FUNWIN (0x[0-9A-Fa-f]{8})")
# Code importé, puis les dossiers où il part en quittant legacy/ (étapes 5 à 8 du plan).
SOURCE_FOLDERS = ("legacy", "game", "render", "platform")
DEFINITION = re.compile(r"^[A-Za-z_][\w \t\*]*?\b([A-Za-z_]\w*)\s*(\(|\[|=|;)")


def entries() -> list[tuple[str, str, str, str, str]]:
    rows = []
    paths = [path for folder in SOURCE_FOLDERS for path in (ROOT / folder).rglob("*")]
    for path in sorted(paths):
        if path.suffix.lower() not in (".c", ".cpp"):
            continue
        lines = path.read_text(encoding="utf-8", errors="replace").splitlines()
        relative = path.relative_to(ROOT).as_posix()
        for index, line in enumerate(lines):
            origin = ORIGIN.search(line)
            marker = MARKER.search(line)
            if not origin and not marker:
                continue
            in_comment = False
            for following in lines[index + 1:index + 60]:
                stripped = following.strip()
                if in_comment:
                    in_comment = "*/" not in stripped
                    continue
                if stripped.startswith("/*"):
                    in_comment = "*/" not in stripped
                    continue
                if not stripped or stripped.startswith(("//", "#", "*")):
                    continue
                if MARKER.search(following) or ORIGIN.search(following):
                    break
                definition = DEFINITION.match(following)
                if definition and not following.lstrip().startswith(("extern", "return", "#")):
                    current = definition.group(1)
                    kind = "fonction" if definition.group(2) == "(" else "donnée"
                    if origin:
                        rows.append((current, origin.group(2), origin.group(1).upper().replace("0X", "0x"), kind, relative))
                    else:
                        rows.append((current, current, marker.group(2).upper().replace("0X", "0x"), kind, relative))
                break
    return sorted(set(rows), key=lambda row: (row[2], row[0]))


def render(rows) -> str:
    buffer = io.StringIO()
    writer = csv.writer(buffer, lineterminator="\n")
    writer.writerow(("nom", "nom_decomp", "adresse", "genre", "fichier"))
    writer.writerows(rows)
    return buffer.getvalue()


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--check", action="store_true")
    options = parser.parse_args()
    target = ROOT / "docs" / "ORIGIN_MAP.csv"
    text = render(entries())
    if options.check:
        current = target.read_text(encoding="utf-8") if target.exists() else ""
        if current != text:
            print("docs/ORIGIN_MAP.csv n'est pas à jour : python tools/gen_origin_map.py")
            return 1
        return 0
    target.write_text(text, encoding="utf-8")
    renamed = sum(1 for row in text.splitlines()[1:] if row.split(",")[0] != row.split(",")[1])
    print(f"{len(text.splitlines()) - 1} entités, dont {renamed} renommées")
    return 0


if __name__ == "__main__":
    sys.exit(main())
