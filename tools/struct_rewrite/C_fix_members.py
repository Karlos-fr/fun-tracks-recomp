"""Étape 4 (périmètre C) : renomme des champs de structure en suivant les erreurs du compilateur.

usage : python tools/struct_rewrite/C_fix_members.py <journal_de_build> old=new [old=new ...]

Après avoir renommé les champs dans la déclaration de la structure, le build MSVC signale chaque
accès à l'ancien nom (« error C2039: 'old': is not a member of ... ») avec fichier et ligne ; ce
script remplace l'ancien nom à la colonne signalée seulement, ce qui laisse intacts les champs
homonymes des autres structures. À relancer jusqu'à ce que le build passe.
"""
from __future__ import annotations

import pathlib
import re
import sys

ERROR = re.compile(r"^\s*(?:\d+>)?(?P<file>[A-Za-z]:[^(]+)\((?P<line>\d+),(?P<column>\d+)\)\s*:\s*error C2039:\s*'(?P<name>\w+)'")


def main() -> int:
    log = pathlib.Path(sys.argv[1]).read_text(encoding="utf-8", errors="replace")
    mapping = dict(pair.split("=", 1) for pair in sys.argv[2:])
    targets: dict[pathlib.Path, set[tuple[int, int, str]]] = {}
    for line in log.splitlines():
        match = ERROR.match(line)
        if match and match.group("name") in mapping:
            path = pathlib.Path(match.group("file").strip())
            site = (int(match.group("line")), int(match.group("column")), match.group("name"))
            targets.setdefault(path, set()).add(site)
    total = 0
    for path, sites in targets.items():
        raw = path.read_bytes()
        text = raw.decode("utf-8")
        newline = "\r\n" if "\r\n" in text else "\n"
        lines = text.split(newline)
        # De droite à gauche, pour que les colonnes restent justes sur une même ligne.
        for number, column, name in sorted(sites, key=lambda site: (site[0], -site[1])):
            line = lines[number - 1]
            start = column - 1
            if line[start:start + len(name)] == name:
                lines[number - 1] = line[:start] + mapping[name] + line[start + len(name):]
                total += 1
            else:
                print(f"  à voir à la main : {path}:{number}:{column} {name}")
        path.write_bytes(newline.join(lines).encode("utf-8"))
        print(f"{len(sites):4d} lignes  {path}")
    print(f"{total} accès renommés")
    return 0


if __name__ == "__main__":
    sys.exit(main())
