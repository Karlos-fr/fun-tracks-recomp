"""Propose la table de renommage des fonctions dont le nom du decomp décrit déjà le rôle.

usage : python tools/make_function_renames.py <sortie.csv>

Nom du decomp (CamelCase) → ft_<module>_<mots en snake_case>, le module venant du dossier du
fichier (voir MODULES). Écartés : WinMain, les noms qui contiennent une adresse (à étudier à la main)
et ceux déjà renommés. La table est relue avant d'être appliquée par tools/rename_symbols.py.
"""
from __future__ import annotations

import csv
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
MODULES = {
    "legacy/game/application": "app",
    "legacy/game/simulation": "sim",
    "legacy/game/renderer": "gfx",
    "legacy/game/world": "track",
    "legacy/game/audio": "sound",
    "legacy/game/platform": "sys",
    "legacy/engine/audio": "audio",
    "legacy/engine/formats": "l3d",
    "legacy/engine/platform": "platform",
    "legacy/engine/renderer": "render",
    "legacy/engine/runtime": "file",
    "legacy/raster/renderer": "raster",
    "legacy/world/renderer": "scene",
}
FILE_MODULES = {
    "legacy/engine/application/application_diagnostics.c": "diag",
    "legacy/engine/application/debug_logging.c": "diag",
    "legacy/engine/application/directplay.c": "net",
    "legacy/engine/application/directplay_session_shutdown.c": "net",
    "legacy/engine/application/directplay_state_initialization.c": "net",
}
KEEP = {"WinMain"}
ADDRESS = re.compile(r"(?:_|By|Offset)(?:0x)?[0-9A-Fa-f]{6,8}|[0-9A-Fa-f]{6,8}")


def snake_case(name: str) -> str:
    # Un groupe de chiffres reste collé à ce qui l'entoure : Vec3d, 3x3, 2D, Li00.
    words = re.findall(r"[A-Z]?[a-z]*\d+[A-Za-z]?(?:x\d+)?(?![a-z])|[A-Z]+(?=[A-Z][a-z])|[A-Z]?[a-z]+|[A-Z]+", name)
    text = "_".join(word.lower() for word in words)
    # Dimensions « 3x3 », « 320x200 » d'un seul tenant et séparées du mot qui précède.
    text = re.sub(r"(\d+)x_(\d+)", r"\1x\2", text)
    text = re.sub(r"([a-z])(\d+x\d+)", r"\1_\2", text)
    return text.replace("to8_bit", "to_8bit")


def main() -> int:
    rows = list(csv.DictReader((ROOT / "docs" / "ORIGIN_MAP.csv").open(encoding="utf-8")))
    output = []
    for row in rows:
        name, path = row["nom"], row["fichier"]
        if row["genre"] != "fonction" or name.startswith("ft_") or name in KEEP:
            continue
        if ADDRESS.search(name):
            print("à la main :", name, path)
            continue
        module = FILE_MODULES.get(path) or MODULES.get(path.rsplit("/", 1)[0])
        if module is None:
            print("sans module :", name, path)
            continue
        words = snake_case(name)
        if words == module or words.startswith(module + "_"):
            words = words[len(module) + 1:] or words
        output.append((name, f"ft_{module}_{words}"))
    with open(sys.argv[1], "w", encoding="utf-8", newline="") as handle:
        writer = csv.writer(handle, lineterminator="\n")
        writer.writerow(("old", "new"))
        writer.writerows(sorted(set(output)))
    print(f"{len(output)} fonctions")
    return 0


if __name__ == "__main__":
    sys.exit(main())
