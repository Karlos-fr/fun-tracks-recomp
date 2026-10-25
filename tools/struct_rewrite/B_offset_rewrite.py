"""Remplace des accès par décalage brut à un enregistrement par des champs nommés (périmètre B).

usage :
    python tools/struct_rewrite/B_offset_rewrite.py <fichier> <macro> <structure> [options]

<macro> est une macro d'accès de la forme M(décalage) ou M(base, décalage), définie dans le fichier
ou dans un en-tête (« (*(T *)(... + (off))) ») : son type T est lu dans sa définition, ou donné par
--type. Chaque appel dont le décalage est une constante (entier, hexadécimal, somme de constantes)
devient un accès au champ de <structure> à ce décalage :
    M(off)        -> <préfixe>->champ           (--prefix obligatoire)
    M(base, off)  -> ((<structure> *)(base))->champ, ou alias->champ si --alias base=alias
Le champ doit commencer au décalage (ou être un élément de tableau) et avoir le type de l'accès ;
sinon l'appel est laissé tel quel et signalé. La disposition des structures vient de clang
(B_map_views.dump) via l'en-tête --header.
"""
from __future__ import annotations

import argparse
import json
import pathlib
import re
import sys
import tempfile

sys.path.insert(0, str(pathlib.Path(__file__).parent))
import B_map_views  # noqa: E402

NORMAL = {"long": "i32", "int32_t": "i32", "int": "i32", "unsigned long": "u32",
          "uint32_t": "u32", "FtAddress32": "u32", "double": "f64", "float": "f32",
          "signed char": "i8", "char": "i8", "unsigned char": "u8", "uint8_t": "u8",
          "short": "i16", "int16_t": "i16", "unsigned short": "u16", "uint16_t": "u16",
          "int8_t": "i8"}


def layout(structure: str, header: str) -> list[tuple[int, int, str, str, list[int], int]]:
    entries = [e for e in json.loads(B_map_views.BUILD.read_text()) if e["file"].endswith(".c")
               and "legacy" in e["file"]]
    probe = pathlib.Path(tempfile.gettempdir()) / "b_offset_rewrite_probe.c"
    probe.write_text(f'#include "{header}"\nint b_offset_rewrite_probe[sizeof({structure})];\n')
    record = B_map_views.dump(entries[0], str(probe))[structure]
    members = []
    for offset, depth, decl in record["fields"]:
        if depth == 1:
            ctype, name, sizes = B_map_views.split(decl)
            members.append((offset, ctype, name, sizes))
    ends = [m[0] for m in members[1:]] + [record["size"]]
    table = []
    for (offset, ctype, name, sizes), end in zip(members, ends):
        count = 1
        for size in sizes:
            count *= size
        table.append((offset, end, ctype, name, sizes, (end - offset) // count))
    return table


def split_args(text: str, start: int) -> tuple[list[str], int]:
    """Arguments de l'appel dont la parenthèse ouvrante est à `start` ; renvoie (args, fin)."""
    depth = 0
    args, current = [], []
    index = start
    while index < len(text):
        char = text[index]
        if char == "(":
            depth += 1
            if depth > 1:
                current.append(char)
        elif char == ")":
            depth -= 1
            if depth == 0:
                args.append("".join(current).strip())
                return args, index + 1
            current.append(char)
        elif char == "," and depth == 1:
            args.append("".join(current).strip())
            current = []
        else:
            current.append(char)
        index += 1
    raise ValueError("parenthèse non fermée")


def constant(expr: str) -> int | None:
    expr = expr.strip()
    if not re.fullmatch(r"[0-9a-fA-FxX+\-*() \t]+", expr):
        return None
    try:
        return int(eval(expr, {"__builtins__": {}}))  # noqa: S307 - constantes seulement
    except Exception:
        return None


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("file", type=pathlib.Path)
    parser.add_argument("macro")
    parser.add_argument("structure")
    parser.add_argument("--header", default="simulation/car.h")
    parser.add_argument("--type", help="type de l'accès, si la définition ne le donne pas")
    parser.add_argument("--prefix", help="expression de l'enregistrement pour M(décalage)")
    parser.add_argument("--alias", action="append", default=[],
                        help="base=alias : base déjà typée (pointeur sur la structure)")
    parser.add_argument("--base-format",
                        help="forme de l'enregistrement pour M(base, décalage), {base} remplacé")
    parser.add_argument("--base-offset", type=int, default=0,
                        help="décalage à ajouter (base pointant à l'intérieur)")
    parser.add_argument("--base-match",
                        help="expression régulière : seuls les appels dont la base correspond")
    parser.add_argument("--dry-run", action="store_true")
    options = parser.parse_args()
    table = layout(options.structure, options.header)
    text = options.file.read_text(encoding="utf-8")
    access_type = options.type
    if access_type is None:
        root = pathlib.Path(__file__).resolve().parents[2] / "legacy"
        sources = [text] + [p.read_text(encoding="utf-8", errors="replace")
                            for p in root.rglob("*.h")]
        for source in sources:
            found = re.search(r"#define\s+" + re.escape(options.macro) +
                              r"\s*\([^)]*\)\s*\(\s*\*\s*\(\s*([A-Za-z_][\w ]*?)\s*\*\s*\)", source)
            if found:
                access_type = found.group(1).strip()
                break
    if access_type is None:
        raise SystemExit("type d'accès introuvable : --type")
    aliases = dict(item.split("=", 1) for item in options.alias)
    pattern = re.compile(r"\b" + re.escape(options.macro) + r"\s*\(")
    output, cursor, done, left = [], 0, 0, []
    for match in pattern.finditer(text):
        if match.start() < cursor:
            continue
        line_start = text.rfind("\n", 0, match.start()) + 1
        if text[line_start:match.start()].lstrip().startswith("#define"):
            continue
        args, end = split_args(text, match.end() - 1)
        if len(args) == 1:
            base, offset_text = None, args[0]
        elif len(args) == 2:
            base, offset_text = args
        else:
            continue
        if options.base_match and (base is None or not re.search(options.base_match, base)):
            continue
        offset = constant(offset_text)
        line = text.count("\n", 0, match.start()) + 1
        if offset is None:
            left.append(f"{line}: décalage non constant : {text[match.start():end]}")
            continue
        offset += options.base_offset
        if offset < 0:
            left.append(f"{line}: décalage négatif : {text[match.start():end]}")
            continue
        record_size = table[-1][1]
        element = offset // record_size
        offset -= element * record_size
        hit = next((t for t in table if t[0] <= offset < t[1]), None)
        if hit is None:
            left.append(f"{line}: 0x{offset:X} hors de {options.structure}")
            continue
        start, stop, ctype, name, sizes, elem = hit
        if NORMAL.get(ctype, ctype) != NORMAL.get(access_type, access_type) or \
                name.startswith("unidentified_after_"):
            left.append(f"{line}: 0x{offset:X} est {name} ({ctype}), accès {access_type}")
            continue
        if offset == start and not sizes:
            field = name
        elif sizes and (offset - start) % elem == 0:
            index = (offset - start) // elem
            indices = []
            for size in reversed(sizes):
                indices.append(index % size)
                index //= size
            field = name + "".join(f"[{i}]" for i in reversed(indices))
        else:
            left.append(f"{line}: 0x{offset:X} au milieu de {name}")
            continue
        if element:
            # Enregistrement suivant d'un tableau : base[element].champ.
            field_access = f"[{element}].{field}"
        else:
            field_access = f"->{field}"
        if base is None:
            if not options.prefix:
                raise SystemExit("--prefix obligatoire pour une macro à un argument")
            replacement = f"{options.prefix}{field_access}"
        elif base in aliases:
            replacement = f"{aliases[base]}{field_access}"
        elif options.base_format:
            replacement = options.base_format.format(base=base) + field_access
        else:
            replacement = f"(({options.structure} *)({base})){field_access}"
        output.append(text[cursor:match.start()])
        output.append(replacement)
        cursor = end
        done += 1
    output.append(text[cursor:])
    if not options.dry_run:
        options.file.write_text("".join(output), encoding="utf-8")
    print(f"{options.file}: {done} accès réécrits" + (" (essai)" if options.dry_run else ""))
    for item in left:
        print("  laissé " + item)
    return 0


if __name__ == "__main__":
    sys.exit(main())
