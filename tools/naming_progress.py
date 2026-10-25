"""Avancement de l'étape 4 : noms interdits restants dans legacy/ et entités renommées.

usage : python tools/naming_progress.py
Compte les occurrences des motifs de tools/check_names.ps1 (sans les exceptions, règle FtAddress32
comprise pour information) et les entités de docs/ORIGIN_MAP.csv dont le nom a changé.
"""
from __future__ import annotations

import csv
import pathlib
import re

ROOT = pathlib.Path(__file__).resolve().parents[1]
RULES = {
    "nom tiré d'une adresse (Observed..., OpaqueZeroFill...)":
        r"ObservedAbsoluteData|OpaqueZeroFillRegion|ObservedDataBlock|ObservedInitializedBlock",
    "nom contenant une adresse hexadécimale": r"\b[A-Za-z_]\w*?(?:_|By|Offset)(?:0x)?[0-9A-Fa-f]{6,8}\b",
    "accès par décalage brut (FT_LONG_AT...)": r"\bFT_(?:LONG|DWORD|WORD|BYTE|DOUBLE|FLOAT)_(?:AT|IN)\s*\(",
    "champ sans nom (field_XX...)": r"\b(?:field|unknown|unk|pad)_[0-9A-Fa-f]+\b",
    "adresse rangée dans un entier (FtAddress32, étape 8)": r"\bFtAddress32\b",
}


def main() -> None:
    counts = {name: 0 for name in RULES}
    compiled = {name: re.compile(pattern) for name, pattern in RULES.items()}
    for path in (ROOT / "legacy").rglob("*"):
        if path.suffix.lower() not in (".c", ".cpp", ".h"):
            continue
        text = path.read_text(encoding="utf-8", errors="replace")
        for name, pattern in compiled.items():
            counts[name] += len(pattern.findall(text))
    for name, count in counts.items():
        print(f"{count:7d}  {name}")
    with (ROOT / "docs" / "ORIGIN_MAP.csv").open(encoding="utf-8") as handle:
        rows = list(csv.DictReader(handle))
    renamed = sum(1 for row in rows if row["nom"] != row["nom_decomp"])
    print(f"{renamed:7d}  entités renommées sur {len(rows)}")


if __name__ == "__main__":
    main()
