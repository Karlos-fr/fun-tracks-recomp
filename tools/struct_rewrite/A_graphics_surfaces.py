"""Réécrit hors du moteur les déclarations et accès par décalage à g_graphics_surface_records
(FtGraphicsSurfaceRecords, legacy/engine/platform/graphics.h). Rejouable après une fusion.

usage : python tools/struct_rewrite/A_graphics_surfaces.py
"""
from __future__ import annotations

import pathlib
import re

ROOT = pathlib.Path(__file__).resolve().parents[2] / "legacy"
G = "g_graphics_surface_records"
REPLACEMENTS = [
    (re.compile(rf"^extern (?:uint8_t|unsigned char) {G}\[1248\];$", re.M), '#include "platform/graphics.h"'),
    (re.compile(rf"\({G} \+ 240\)"), f"&{G}.primary"),
    (re.compile(rf"\({G} \+ 288\)"), f"{G}.offscreen"),
    (re.compile(rf"\((unsigned long|FtAddress32)\){G}\)"), rf"(\1){G}.back_buffers)"),
    (re.compile(rf"\(\(FtAddress32\)\(unsigned long\){G}\)"), f"((FtAddress32)(unsigned long){G}.back_buffers)"),
]


def main() -> None:
    for path in sorted(ROOT.rglob("*")):
        if path.suffix.lower() not in (".c", ".h", ".cpp") or "engine" in path.parts:
            continue
        raw = path.read_bytes()
        text = raw.decode("utf-8-sig")
        crlf = "\r\n" in text
        text = text.replace("\r\n", "\n")
        new = text
        for pattern, replacement in REPLACEMENTS:
            new = pattern.sub(replacement, new)
        if new != text:
            if crlf:
                new = new.replace("\n", "\r\n")
            bom = b"\xef\xbb\xbf" if raw.startswith(b"\xef\xbb\xbf") else b""
            path.write_bytes(bom + new.encode("utf-8"))
            print(path.relative_to(ROOT.parent))
        for line_no, line in enumerate(new.split("\n"), 1):
            if re.search(rf"\b{G}\s*\+|\){G}\)", line):
                print(f"reste : {path.relative_to(ROOT.parent)}:{line_no}: {line.strip()}")


if __name__ == "__main__":
    main()
