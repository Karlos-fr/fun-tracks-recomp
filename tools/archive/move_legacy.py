"""Étape 8.5 du plan : déplace le code de legacy/ vers game/, render/ et platform/.

Chaque #include "..." d'un fichier de legacy/ est d'abord résolu comme le compilateur le faisait
(dossier du fichier, puis la racine et les dossiers d'inclusion de legacy/legacy.cmake), puis réécrit
avec le chemin complet du fichier déplacé, depuis la racine du dépôt. Les fichiers sont déplacés par
git mv (l'historique suit). Les listes de sources (legacy/sources.cmake, tests/units/units.cmake)
sont mises à jour.

Usage : python tools/move_legacy.py [--dry-run]
"""
from __future__ import annotations

import pathlib
import re
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent

# Dossiers d'inclusion de l'ancien build, dans l'ordre de recherche.
INCLUDE_DIRS = ["", "legacy", "legacy/common", "legacy/game", "legacy/world", "legacy/raster", "legacy/engine"]

# Nouveau dossier de chaque dossier de legacy/ (le plus long préfixe l'emporte).
DESTINATIONS = {
    "legacy/base_types.h": "game/base_types.h",
    "legacy/game/harness_probe.c": "tests/harness/harness_probe.c",
    "legacy/game/application": "game/application",
    "legacy/game/audio": "game/audio",
    "legacy/game/math": "game/math",
    "legacy/game/platform": "game/input",
    "legacy/game/reconstruction": "game/data",
    "legacy/game/renderer": "game/renderer",
    "legacy/game/simulation": "game/simulation",
    "legacy/game/ui": "game/ui",
    "legacy/game/world": "game/world",
    "legacy/common/audio": "game/audio",
    "legacy/common/reconstruction": "game/data",
    "legacy/common/renderer": "render/software",
    "legacy/common/settings": "game/settings",
    "legacy/common/simulation": "game/simulation",
    "legacy/common/world": "game/world",
    "legacy/engine/audio": "game/audio",
    "legacy/engine/renderer": "render/software",
    "legacy/engine/platform": "platform/engine",
    "legacy/engine/application": "platform/engine",
    "legacy/engine/runtime": "platform/engine",
    "legacy/raster/renderer": "render/software/raster",
    "legacy/world/renderer": "render/world",
}

SOURCE_SUFFIXES = {".c", ".cpp", ".h", ".asm"}
INCLUDE = re.compile(r'^(\s*#\s*include\s*")([^"]+)(")', re.M)


def destination(old: str) -> str:
    best = max((prefix for prefix in DESTINATIONS if old == prefix or old.startswith(prefix + "/")), key=len)
    return DESTINATIONS[best] + old[len(best):]


def resolve(including: str, name: str, existing: set[str]) -> str | None:
    base = pathlib.PurePosixPath(including).parent
    for directory in [str(base)] + INCLUDE_DIRS:
        candidate = pathlib.PurePosixPath(directory) / name if directory else pathlib.PurePosixPath(name)
        normalized = str(pathlib.PurePosixPath(*[p for p in candidate.parts if p != "."]))
        parts = []
        for part in pathlib.PurePosixPath(normalized).parts:
            if part == "..":
                parts.pop()
            else:
                parts.append(part)
        normalized = "/".join(parts)
        if normalized in existing:
            return normalized
    return None


def main() -> int:
    dry_run = "--dry-run" in sys.argv
    tracked = subprocess.run(["git", "ls-files"], cwd=ROOT, capture_output=True, text=True, check=True).stdout.split()
    existing = set(tracked)
    moving = [f for f in tracked if f.startswith("legacy/") and pathlib.PurePosixPath(f).suffix in SOURCE_SUFFIXES]
    mapping = {old: destination(old) for old in moving}
    targets = {}
    for old, new in mapping.items():
        if new in targets or (new in existing and new not in mapping):
            print(f"collision : {old} -> {new}")
            return 1
        targets[new] = old

    # Réécriture des inclusions de tous les fichiers sources du dépôt qui incluent du legacy/.
    rewritten = {}
    unresolved = []
    for path in tracked:
        if pathlib.PurePosixPath(path).suffix not in {".c", ".cpp", ".h"}:
            continue
        if not (path.startswith("legacy/") or path.startswith("tests/") or path.startswith("game/")
                or path.startswith("render/") or path.startswith("platform/")):
            continue
        text = (ROOT / path).read_bytes().decode("utf-8")

        def replace(match: re.Match) -> str:
            name = match.group(2)
            target = resolve(path, name, existing)
            if target is None:
                if path.startswith("legacy/"):
                    unresolved.append(f"{path}: {name}")
                return match.group(0)
            if target in mapping:
                return match.group(1) + mapping[target] + match.group(3)
            return match.group(1) + target + match.group(3)

        new_text = INCLUDE.sub(replace, text)
        if new_text != text:
            rewritten[path] = new_text
    for line in unresolved:
        print("non résolu :", line)

    print(f"{len(mapping)} fichiers déplacés, {len(rewritten)} fichiers aux inclusions réécrites")
    if dry_run:
        for old, new in sorted(mapping.items()):
            print(f"  {old} -> {new}")
        return 0

    for path, text in rewritten.items():
        (ROOT / path).write_bytes(text.encode("utf-8"))
    for old, new in mapping.items():
        (ROOT / new).parent.mkdir(parents=True, exist_ok=True)
        subprocess.run(["git", "mv", old, new], cwd=ROOT, check=True)

    # Listes de sources.
    for listing in ["legacy/sources.cmake", "tests/units/units.cmake", "legacy/legacy.cmake"]:
        path = ROOT / listing
        text = path.read_bytes().decode("utf-8")
        for old in sorted(mapping, key=len, reverse=True):
            text = text.replace(old, mapping[old])
        path.write_bytes(text.encode("utf-8"))
    return 0


if __name__ == "__main__":
    sys.exit(main())
