"""Fabrique un pack de textures à partir d'images de pages (docs/TEXTURE_PACKS_PLAN.md).

Usage : python tools/make_pack.py <correspondances.json> <dossier du pack>

Les correspondances sont une liste JSON, une entrée par page remplacée :

    [{"source": "CARS/Cars.tex", "page": 0, "png": "png/textures/main/page_00.png",
      "aliases": ["Baltazar/data/Menucar.tex"]}, ...]

- source : chemin du fichier du jeu, page : rang de la page dans ce fichier ;
- png : image qui la remplace, chemin relatif au fichier des correspondances ;
- aliases : autres fichiers du jeu au même contenu (facultatif), qui prennent la même image.

Chaque image est copiée sous <dossier du pack>/<fichier du jeu>/<rang de la page sur deux chiffres>.png.
Une image doit être carrée, comme la page de 256 × 256 qu'elle remplace ; sa taille est libre. Le dossier
du pack va dans packs/ des données du jeu ; son nom est celui que montre le menu (ligne TEXTURES des
options graphiques).
"""
import argparse
import json
import pathlib
import shutil
import sys

from PIL import Image


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("mapping", type=pathlib.Path)
    parser.add_argument("pack", type=pathlib.Path)
    options = parser.parse_args()

    errors = 0
    copied = 0
    for entry in json.loads(options.mapping.read_text(encoding="utf-8")):
        source = options.mapping.parent / entry["png"]
        with Image.open(source) as image:
            size = image.size
            image_format = image.format
        if size[0] != size[1] or image_format not in ("PNG", "BMP"):
            print(f"{source} : {size[0]} × {size[1]} {image_format}, une page est une image PNG ou BMP carrée")
            errors += 1
            continue
        files = [entry["source"]] + [alias for alias in entry.get("aliases", []) if alias != entry["source"]]
        for game_file in files:
            target = options.pack / game_file / f"{int(entry['page']):02d}.{image_format.lower()}"
            target.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(source, target)
            copied += 1
    print(f"{options.pack} : {copied} images copiées, {errors} refusées")
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
