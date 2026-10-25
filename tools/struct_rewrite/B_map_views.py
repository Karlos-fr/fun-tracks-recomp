"""Table de réécriture des vues partielles vers une structure commune, d'après les dispositions clang.

usage (dans l'environnement vcvars32, build windows-x86-ubsan configuré) :
    python tools/struct_rewrite/B_map_views.py <structure> <en-tête> <sortie.json> <vue> [<vue>...]

<en-tête> : en-tête (chemin d'inclusion, par exemple simulation/car.h) qui définit la structure.
Les vues sont prises dans les unités de legacy/ qui les emploient. Chaque champ d'une vue est
rapproché du champ de la structure au même décalage (élément indicé s'il tombe dans un tableau).
Les écarts de type ou de bornes sont signalés : à traiter à la main.
La sortie se passe à B_rewrite_fields.py.
"""
from __future__ import annotations

import json
import pathlib
import re
import subprocess
import sys
import tempfile

ROOT = pathlib.Path(__file__).resolve().parents[2]
BUILD = ROOT / "build" / "windows-x86-ubsan" / "compile_commands.json"
NORMAL = {"long": "i32", "int32_t": "i32", "int": "i32", "unsigned long": "u32", "uint32_t": "u32",
          "FtAddress32": "u32", "double": "f64", "float": "f32"}


def dump(entry: dict, extra_source: str | None = None) -> dict:
    command = entry["command"]
    command = re.sub(r"/Fo\S+|/Fd\S+|/FS|/Zi|-Zi|-fsanitize\S*", "", command)
    out = pathlib.Path(tempfile.gettempdir()) / "b_map_views.obj"
    command = command.replace(" -- ", f" /Fo{out} -Xclang -fdump-record-layouts -- ")
    if extra_source is not None:
        command = command.rsplit(" -- ", 1)[0] + f" -- {extra_source}"
    result = subprocess.run(command, cwd=entry["directory"], capture_output=True, text=True,
                            shell=True, encoding="utf-8", errors="replace")
    records = {}
    for block in result.stdout.split("*** Dumping AST Record Layout"):
        lines = block.strip("\n").splitlines()
        if not lines:
            continue
        head = re.match(r"\s*0 \| (?:struct|union) (\w+)", lines[0])
        if not head:
            continue
        fields, size = [], None
        for line in lines[1:]:
            field = re.match(r"\s*(\d+)(?::\d+-\d+)? \|(\s+)(.*)$", line)
            if field:
                depth = (len(field.group(2)) - 1) // 2
                fields.append((int(field.group(1)), depth, field.group(3).strip()))
            found = re.search(r"\[sizeof=(\d+)", line)
            if found:
                size = int(found.group(1))
        records[head.group(1)] = {"size": size, "fields": fields}
    return records


def split(decl: str):
    match = re.match(r"(.*?)(\w+)((\[\d+\])*)$", decl)
    ctype, name, dims = match.group(1).strip(), match.group(2), match.group(3)
    dims += "".join(re.findall(r"\[\d+\]", ctype))
    ctype = re.sub(r"\[\d+\]", "", ctype).strip()
    sizes = [int(d) for d in re.findall(r"\d+", dims)]
    return ctype, name, sizes


def main() -> int:
    structure, header, output, *views = sys.argv[1:]
    entries = [e for e in json.loads(BUILD.read_text()) if e["file"].endswith(".c")
               and "legacy" in e["file"]]
    probe = pathlib.Path(tempfile.gettempdir()) / "b_map_views_probe.c"
    probe.write_text(f'#include "{header}"\nint b_map_views_probe[sizeof({structure})];\n')
    target = dump(entries[0], str(probe)).get(structure)
    if target is None:
        raise SystemExit(f"{structure} introuvable par {header}")
    members = []
    for offset, depth, decl in target["fields"]:
        if depth == 1:
            ctype, name, sizes = split(decl)
            members.append((offset, ctype, name, sizes))
    # Taille d'un élément : écart au membre suivant divisé par le nombre d'éléments.
    bounds = [m[0] for m in members[1:]] + [target["size"]]
    table = []
    for (offset, ctype, name, sizes), end in zip(members, bounds):
        count = 1
        for size in sizes:
            count *= size
        table.append((offset, end, ctype, name, sizes, (end - offset) // count))
    found_views = {}
    for entry in entries:
        text = pathlib.Path(entry["file"]).read_text(encoding="utf-8", errors="replace")
        if not any(view in text for view in views if view not in found_views):
            continue
        for name, record in dump(entry).items():
            if name in views and name not in found_views:
                found_views[name] = record
        if len(found_views) == len(views):
            break
    for view in views:
        if view not in found_views:
            # Vue sans unité qui la nomme directement : essai par tous les en-têtes.
            for entry in entries:
                record = dump(entry).get(view)
                if record:
                    found_views[view] = record
                    break
    result, problems = {}, []
    for view in views:
        record = found_views.get(view)
        if record is None:
            problems.append(f"{view} : disposition introuvable")
            continue
        mapping = {}
        for off, depth, decl in record["fields"]:
            if depth != 1:
                continue
            vtype, vname, vsizes = split(decl)
            hit = next((t for t in table if t[0] <= off < t[1]), None)
            if hit is None:
                problems.append(f"{view}.{vname} : hors de {structure}")
                continue
            offset, end, ctype, name, sizes, elem = hit
            vcount = 1
            for size in vsizes:
                vcount *= size
            if off == offset and vsizes == sizes:
                mapping[vname] = name
            elif sizes and not vsizes and len(sizes) == 1 and (off - offset) % elem == 0:
                mapping[vname] = f"{name}[{(off - offset) // elem}]"
            else:
                mapping[vname] = name
                if not re.match(r"(pad|unknown|unused|tail|field_000)", vname):
                    problems.append(f"{view}.{vname} ({decl} à 0x{off:X}) -> {name} : bornes")
                continue
            if NORMAL.get(vtype, vtype) != NORMAL.get(ctype, ctype) and \
                    not re.match(r"(pad|unknown|tail)", vname):
                problems.append(f"{view}.{vname} ({decl} à 0x{off:X}) -> {name} ({ctype}) : type")
        result[view] = mapping
    pathlib.Path(output).write_text(json.dumps({"views": result}, indent=1, ensure_ascii=False),
                                    encoding="utf-8")
    if problems:
        print("à traiter à la main :\n  " + "\n  ".join(problems))
    print(f"{sum(len(m) for m in result.values())} champs, {len(result)} vues -> {output}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
