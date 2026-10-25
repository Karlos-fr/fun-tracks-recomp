"""Réécrit les accès par décalage brut à des globales dont la structure est déclarée (périmètre A).

usage : python tools/struct_rewrite/A_offsets.py <disposition> [--dry-run]

<disposition> est un module Python de tools/struct_rewrite/ (sans .py) qui définit LAYOUTS :
{nom_de_la_globale: [(champ, décalage, taille_élément, nombre_éléments), ...]}. Un champ de
nombre 0 est un scalaire ; sinon c'est un tableau (le chemin rendu est champ[i]).

Formes traitées, B étant « (unsigned char *)&G + d » (ou char *, uint8_t *) :
    (*(T *)(B))            -> G.champ (ou G.champ[i])
    (*(T *)&G)             -> G.premier_champ
    ((T *)(B))[k]          -> G.champ[k] si d ouvre un tableau d'éléments de taille sizeof(T)
    &((T *)(B))[0]         -> G.champ (tableau d'octets)
    ((T *)(B))             -> G.champ (tableau) ou &G.champ
Ce qui reste est laissé tel quel et signalé.
Le script est rejouable : il sert à réappliquer la réécriture après une fusion.
"""
from __future__ import annotations

import importlib
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
SIZES = {"long": 4, "unsigned long": 4, "int": 4, "unsigned int": 4, "int32_t": 4, "uint32_t": 4,
         "short": 2, "unsigned short": 2, "int16_t": 2, "uint16_t": 2,
         "char": 1, "unsigned char": 1, "signed char": 1, "uint8_t": 1, "int8_t": 1,
         "const char": 1, "const unsigned char": 1, "float": 4, "double": 8,
         "void *": 4, "FtAddress32": 4}
TYPE = r"(?:const\s+)?(?:unsigned\s+|signed\s+)?(?:long|int|short|char|int32_t|uint32_t|int16_t|uint16_t|uint8_t|int8_t|float|double|FtAddress32)"
BYTEPTR = r"\(\s*(?:const\s+)?(?:unsigned\s+char|char|uint8_t)\s*\*\s*\)"


def number(text: str) -> int:
    return int(text, 0)


def locate(fields, offset: int, size: int | None):
    """Chemin du champ (ou élément) commençant à offset ; None si rien ne commence là."""
    for name, base, elem, count in fields:
        span = elem * max(count, 1)
        if base <= offset < base + span:
            if count == 0:
                return (name, True, 0) if offset == base else None
            index, rest = divmod(offset - base, elem)
            if rest:
                return None
            return (f"{name}[{index}]", False, index) if size is None or size == elem else (name, None, index)
    return None


def rewrite(text: str, layouts) -> tuple[str, int]:
    total = 0
    for glob, fields in layouts.items():
        g = re.escape(glob)
        base = rf"\(\s*{BYTEPTR}\s*&\s*{g}\s*\+\s*(0x[0-9A-Fa-f]+|\d+)\s*\)"
        by_name = {f[0]: f for f in fields}

        def scalar(m):
            t, off = m.group(1), number(m.group(2))
            size = SIZES.get(re.sub(r"\s+", " ", t).strip())
            hit = locate(fields, off, size)
            if not hit or hit[1] is None:
                return m.group(0)
            path = hit[0]
            field = by_name[path.split("[")[0]]
            if field[2] != size:
                return m.group(0)
            return f"{glob}.{path}"

        def first(m):
            t = m.group(1)
            size = SIZES.get(re.sub(r"\s+", " ", t).strip())
            f = fields[0]
            if f[1] != 0 or f[2] != size:
                return m.group(0)
            return f"{glob}.{f[0]}" + ("[0]" if f[3] else "")

        def indexed(m):
            t, off, idx = m.group(1), number(m.group(2)), m.group(3)
            size = SIZES.get(re.sub(r"\s+", " ", t).strip())
            for name, b, elem, count in fields:
                if b == off and count and elem == size:
                    return f"{glob}.{name}[{idx}]"
            return m.group(0)

        def array_start(m):
            off = number(m.group(2))
            for name, b, elem, count in fields:
                if b == off and count and elem == 1:
                    return f"{glob}.{name}"
            return m.group(0)

        def pointer(m):
            t, off = m.group(1), number(m.group(2))
            size = SIZES.get(re.sub(r"\s+", " ", t).strip())
            for name, b, elem, count in fields:
                if b == off and elem == size:
                    return f"{glob}.{name}" if count else f"(&{glob}.{name})"
            return m.group(0)

        rules = [
            (rf"\(\s*\*\s*\(\s*({TYPE})\s*\*\s*\)\s*{base}\s*\)", scalar),
            (rf"\(\s*\*\s*\(\s*({TYPE})\s*\*\s*\)\s*&\s*{g}\s*\)", first),
            (rf"&\s*\(\s*\(\s*({TYPE})\s*\*\s*\)\s*{base}\s*\)\s*\[\s*0\s*\]", array_start),
            (rf"\(\s*\(\s*({TYPE})\s*\*\s*\)\s*{base}\s*\)\s*\[([^\[\]]+)\]", indexed),
            (rf"\(\s*\(\s*({TYPE})\s*\*\s*\)\s*{base}\s*\)", pointer),
            (rf"\*\s*\(\s*({TYPE})\s*\*\s*\)\s*{base}", scalar),
        ]
        for pattern, fn in rules:
            text, n = re.subn(pattern, fn, text)
            total += n
        # &G.octets[0] -> G.octets (tableau d'octets) ; parenthèses superflues : (G.x) -> G.x.
        for name, b, elem, count in fields:
            if count and elem == 1:
                text, n = re.subn(rf"(?<![\w\)\]])\(\s*&\s*{g}\.{name}\[0\]\s*\)|&\s*{g}\.{name}\[0\]", f"{glob}.{name}", text)
                total += n
        text = re.sub(rf"\(\(({g}\.[A-Za-z_]\w*(?:\[[^\[\]]+\])?)\)\)", r"(\1)", text)
        text = re.sub(rf"(?<![\w\)\]])\(({g}\.[A-Za-z_]\w*(?:\[[^\[\]()]+\])?)\)(?!\s*\()", r"\1", text)
    return text, total


def main() -> int:
    if len(sys.argv) < 2:
        print(__doc__)
        return 2
    sys.path.insert(0, str(pathlib.Path(__file__).parent))
    layouts = importlib.import_module(sys.argv[1]).LAYOUTS
    dry = "--dry-run" in sys.argv
    leftovers = []
    for path in sorted((ROOT / "legacy").rglob("*")):
        if path.suffix.lower() not in (".c", ".h", ".cpp"):
            continue
        raw = path.read_bytes()
        bom = raw.startswith(b"\xef\xbb\xbf")
        text = raw.decode("utf-8-sig")
        crlf = "\r\n" in text
        text = text.replace("\r\n", "\n")
        new, count = rewrite(text, layouts)
        for glob in layouts:
            for line_no, line in enumerate(new.split("\n"), 1):
                if re.search(rf"&\s*{re.escape(glob)}\s*\+|\*\s*\)\s*&\s*{re.escape(glob)}\b", line):
                    leftovers.append(f"{path.relative_to(ROOT)}:{line_no}: {line.strip()}")
        if count and not dry:
            if crlf:
                new = new.replace("\n", "\r\n")
            path.write_bytes((b"\xef\xbb\xbf" if bom else b"") + new.encode("utf-8"))
        if count:
            print(f"{count:5d}  {path.relative_to(ROOT)}")
    for line in leftovers:
        print("reste :", line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
