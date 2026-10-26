"""Remplace des vues partielles d'un enregistrement par une structure unique (étape 4, périmètre B).

usage (dans l'environnement vcvars32, après `cmake --preset windows-x86-ubsan`) :
    python tools/struct_rewrite/B_rewrite_fields.py <table.json> [--dry-run]

La table JSON donne, pour chaque vue, le nouveau nom de chaque champ lu ou écrit :
    {"views": {"FtVueA": {"ancien_champ": "nouveau_champ", ...}, ...}}
Le nouveau nom peut porter un indice (« wheel_surface_codes[1] »). Les accès sont trouvés par
l'arbre syntaxique de clang (MemberExpr, type de l'objet accédé) : un même nom de champ dans deux
vues différentes est donc traité séparément. Seul le jeton du champ est réécrit, à sa position
d'écriture (dans le .c ou dans la définition d'une macro). Le nom des types n'est pas touché :
le remplacement des vues par la structure commune se fait ensuite (table de renommage).
Un accès à un champ absent de la table est signalé et laisse le fichier intact.
"""
from __future__ import annotations

import argparse
import json
import pathlib
import re
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
BUILD = ROOT / "build" / "windows-x86-ubsan" / "compile_commands.json"


def record_of(qual: str) -> str:
    q = re.sub(r"\b(const|volatile|struct|union)\b", "", qual).replace("*", "")
    q = re.sub(r"\[.*\]", "", q)
    return q.strip()


def parse_all(text: str):
    decoder = json.JSONDecoder()
    index = 0
    while True:
        start = text.find("{", index)
        if start < 0:
            return
        obj, index = decoder.raw_decode(text, start)
        yield obj


def member_accesses(entry: dict, wanted: set[str]) -> list[dict]:
    """Accès aux champs des enregistrements `wanted` dans une unité de compilation."""
    command = entry["command"]
    command = re.sub(r"/Fo\S+|/Fd\S+|/FS|/Zi|-Zi|-fsanitize\S*", "", command)
    command = command.replace(" -c ", " ")
    command = command.replace(" -- ", " /Zs -Xclang -ast-dump=json -- ")
    result = subprocess.run(command, cwd=entry["directory"], capture_output=True, text=True,
                            shell=True, encoding="utf-8", errors="replace")
    if result.returncode:
        raise SystemExit(f"échec de clang pour {entry['file']} :\n{result.stderr[-2000:]}")
    found = []
    state = {"file": None}

    def bare(loc):
        if "file" in loc:
            state["file"] = loc["file"]
        return state["file"]

    def visit(loc):
        if not isinstance(loc, dict):
            return None
        if "spellingLoc" in loc or "expansionLoc" in loc:
            spelling = loc.get("spellingLoc")
            spelling_file = bare(spelling) if spelling and "offset" in spelling else None
            expansion = loc.get("expansionLoc")
            if expansion and "offset" in expansion:
                bare(expansion)
            return spelling_file, spelling
        if "offset" in loc:
            return bare(loc), loc
        return None

    def walk(node):
        if isinstance(node, list):
            for child in node:
                walk(child)
            return
        if not isinstance(node, dict):
            return
        member = None
        for key, value in node.items():
            if key == "loc":
                visit(value)
            elif key == "range":
                if isinstance(value, dict):
                    visit(value.get("begin"))
                    end = visit(value.get("end"))
                    if node.get("kind") == "MemberExpr":
                        member = end
            elif key != "type" and isinstance(value, (dict, list)):
                if key == "inner" and node.get("kind") == "MemberExpr" and member and value:
                    base_type = value[0].get("type", {})
                    record = record_of(base_type.get("desugaredQualType",
                                                     base_type.get("qualType", "")))
                    if record in wanted and member[0]:
                        found.append({"record": record, "field": node.get("name"),
                                      "file": member[0], "offset": member[1]["offset"],
                                      "length": member[1]["tokLen"]})
                    member = None
                walk(value)

    for obj in parse_all(result.stdout):
        walk(obj)
    return found


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("table", type=pathlib.Path)
    parser.add_argument("--dry-run", action="store_true")
    parser.add_argument("--only", nargs="*", default=[],
                        help="préfixes de chemins (legacy/...) des unités à analyser")
    options = parser.parse_args()
    table = json.loads(options.table.read_text(encoding="utf-8"))["views"]
    wanted = set(table)
    entries = [entry for entry in json.loads(BUILD.read_text())
               if entry["file"].endswith((".c", ".cpp")) and "legacy" in entry["file"]]
    if options.only:
        def relative(entry):
            return pathlib.Path(entry["file"]).resolve().relative_to(ROOT).as_posix()
        entries = [entry for entry in entries
                   if any(relative(entry).startswith(prefix) for prefix in options.only)]
    edits: dict[pathlib.Path, dict[int, tuple[int, str, str]]] = {}
    missing = set()
    for entry in entries:
        for access in member_accesses(entry, wanted):
            mapping = table[access["record"]]
            new = mapping.get(access["field"])
            if new is None:
                missing.add(f"{access['record']}.{access['field']}")
                continue
            path = pathlib.Path(access["file"]).resolve()
            edits.setdefault(path, {})[access["offset"]] = (access["length"], access["field"], new)
    if missing:
        print("champs sans nouveau nom :\n  " + "\n  ".join(sorted(missing)))
        return 1
    total = 0
    for path, by_offset in sorted(edits.items()):
        data = path.read_bytes()
        for offset in sorted(by_offset, reverse=True):
            length, old, new = by_offset[offset]
            token = data[offset:offset + length].decode("utf-8")
            if token != old:
                raise SystemExit(f"{path}:{offset}: jeton « {token} », attendu « {old} »")
            data = data[:offset] + new.encode("utf-8") + data[offset + length:]
            total += 1
        if not options.dry_run:
            path.write_bytes(data)
        print(f"{path.relative_to(ROOT).as_posix()}: {len(by_offset)} accès")
    print(f"{total} accès réécrits" + (" (essai)" if options.dry_run else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main())
