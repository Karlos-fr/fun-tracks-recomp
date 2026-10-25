"""Réécrit les accès aux tampons d'arête des rasteriseurs logiciels (FtRasterSampleEdgeBuffer) :
décalages en octets (ligne * 12, + 8 pour l'en-tête) remplacés par des indices de ligne passés à
ft_raster_edge_entry(). Rejouable : sans effet sur un fichier déjà réécrit.

usage : python tools/struct_rewrite/A_raster_edges.py
"""
from __future__ import annotations

import pathlib
import re

ROOT = pathlib.Path(__file__).resolve().parents[2] / "legacy" / "engine" / "renderer"
FILES = ["software_lookup_rasterization.c", "software_sample_rasterization.c"]

ROW = re.compile(
    r"\((?:FtRasterSampleEdgeBuffer|FtRasterSampleEdgeEntry) \*\)\(\s*(FT_BUFFER_\w+)\s*\+\s*"
    r"\(?\s*(\w+)(?:\s*\*\s*12)?\s*\)?\s*(?:\+\s*8\s*)?\)")
EDGE_ROW = re.compile(r"FT_EDGE_ROW\((FT_BUFFER_\w+),\s*(\w+)(?:\s*\*\s*12)?\)")
SIMPLE = [
    (re.compile(r"\b(offset|carried_offset) \+= 12;"), r"++\1;"),
    (re.compile(r"\bcarried_offset = rows \* 12;"), "carried_offset = rows;"),
    (re.compile(r"->entries_08\[0\]\."), "->"),
    (re.compile(r"\(FtAddress32\)blend->entries_08\b"), "(FtAddress32)blend"),
    (re.compile(r"FtRasterSampleEdgeBuffer \*(sample|blend);"), r"FtRasterSampleEdgeEntry *\1;"),
    (re.compile(r"->first_row_00\b"), "->first_row"),
    (re.compile(r"->count_04\b"), "->row_count"),
    (re.compile(r"\.source_coordinate_04\b|->source_coordinate_04\b"), "->source_coordinate"),
    (re.compile(r"->sample_00\b"), "->sample"),
    (re.compile(r"->x_08\b"), "->x"),
]


def main() -> None:
    for name in FILES:
        path = ROOT / name
        raw = path.read_bytes()
        text = raw.decode("utf-8")
        crlf = "\r\n" in text
        text = text.replace("\r\n", "\n")
        new = ROW.sub(r"ft_raster_edge_entry(\1, \2)", text)
        new = EDGE_ROW.sub(r"ft_raster_edge_entry(\1, \2)", new)
        for pattern, replacement in SIMPLE:
            new = pattern.sub(replacement, new)
        if new != text:
            if crlf:
                new = new.replace("\n", "\r\n")
            path.write_bytes(new.encode("utf-8"))
            print(path.relative_to(ROOT.parents[2]))
        for line_no, line in enumerate(new.split("\n"), 1):
            if re.search(r"FT_BUFFER_\w+\s*\+|\b12\b.*offset|offset.*\b12\b", line):
                print(f"reste : {name}:{line_no}: {line.strip()}")


if __name__ == "__main__":
    main()
