"""Propose la table de renommage des données dont le nom du decomp décrit déjà le rôle.

usage : python tools/make_data_renames.py <sortie.csv>

g_FtNomDescriptif → g_<module>_<mots en snake_case>. Si le premier mot désigne un sous-système
(SUBSYSTEMS), il sert de module (g_FtRaceElapsedSeconds → g_race_elapsed_seconds) ; sinon le module
vient du dossier du fichier de définition (g_FtActiveCarCount → g_sim_active_car_count). Écartés : les
noms qui contiennent une adresse (à étudier à la main) et ceux déjà renommés.
"""
from __future__ import annotations

import csv
import pathlib
import re
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from make_function_renames import ADDRESS, FILE_MODULES, MODULES, snake_case  # noqa: E402

ROOT = pathlib.Path(__file__).resolve().parents[1]
SUBSYSTEMS = {
    "race", "car", "cars", "menu", "sound", "audio", "render", "renderer", "world", "track", "lft",
    "font", "input", "keyboard", "ghost", "cd", "script", "frame", "graphics", "display", "memory",
    "resource", "palette", "multiplayer", "participant", "level", "camera", "hud", "timer", "direct",
    "joystick", "software", "rasterizer", "collision", "dynamic", "particle", "weather", "music",
    "application", "mixer", "voice", "pause", "loading", "scene", "texture", "mesh", "file", "game",
}
DATA_MODULES = dict(MODULES, **{
    "legacy/game/reconstruction": "game", "legacy/game/ui": "ui", "legacy/game/formats": "fmt",
    "legacy/engine/application": "net", "legacy/game/math": "math",
})


def main() -> int:
    rows = list(csv.DictReader((ROOT / "docs" / "ORIGIN_MAP.csv").open(encoding="utf-8")))
    output = []
    for row in rows:
        name, path = row["nom"], row["fichier"]
        if row["genre"] != "donnée" or not name.startswith("g_Ft"):
            continue
        if ADDRESS.search(name):
            continue
        words = snake_case(name[4:])
        first = words.split("_")[0]
        if first in SUBSYSTEMS and "_" in words:
            new = "g_" + words.replace("renderer_", "render_", 1) if first == "renderer" else "g_" + words
        else:
            module = FILE_MODULES.get(path) or DATA_MODULES.get(path.rsplit("/", 1)[0], "game")
            new = f"g_{module}_{words}"
        output.append((name, new))
    seen = {}
    for old, new in output:
        seen.setdefault(new, []).append(old)
    with open(sys.argv[1], "w", encoding="utf-8", newline="") as handle:
        writer = csv.writer(handle, lineterminator="\n")
        writer.writerow(("old", "new"))
        for old, new in sorted(set(output)):
            if len(seen[new]) > 1:
                print("collision :", new, seen[new])
                continue
            writer.writerow((old, new))
    print(f"{len(output)} données")
    return 0


if __name__ == "__main__":
    sys.exit(main())
