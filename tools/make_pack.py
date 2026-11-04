"""Fabrique un pack de textures à partir d'images de pages ou d'éléments de l'interface
(docs/TEXTURE_PACKS_PLAN.md).

Pages de textures :

    python tools/make_pack.py <correspondances.json> <dossier du pack>

Les correspondances sont une liste JSON, une entrée par page remplacée :

    [{"source": "CARS/Cars.tex", "page": 0, "png": "png/textures/main/page_00.png",
      "aliases": ["Baltazar/data/Menucar.tex"]}, ...]

- source : chemin du fichier du jeu, page : rang de la page dans ce fichier ;
- png : image qui la remplace, chemin relatif au fichier des correspondances ;
- aliases : autres fichiers du jeu au même contenu (facultatif), qui prennent la même image.

Chaque image est copiée sous <dossier du pack>/<fichier du jeu>/<rang de la page sur deux chiffres>.png ;
elle doit être carrée, comme la page de 256 × 256 qu'elle remplace.

Éléments de l'interface :

    python tools/make_pack.py --interface <manifeste.json> <dossier du pack>

Le manifeste a une liste « resources » ; chaque élément donne « png » (sa version HD, chemin relatif au
manifeste), « source » (fichier du jeu d'où il vient) et, pour un bloc d'une planche .pic, « source_rect »
(x, y, largeur, hauteur dans la planche) ou, pour une lettre d'une police .LFT, « code » (code du
caractère) et « native_size ». Un bloc est copié sous <planche>/<x>_<y>_<largeur>_<hauteur>.png, une
lettre sous <police>/<code en 4 chiffres hexadécimaux>.png. Une version HD qui n'a pas les proportions de
son original est refusée.

Capsules des menus (solution 2 : une capsule complète par couleur, que le jeu découpe et étire) :

    python tools/make_pack.py --capsules <manifeste.json> <dossier du pack> [--scale 8]

Le manifeste donne les capsules complètes rouge et bleue (« red_capsule », « blue_capsule ») avec leur
calage sur l'original (« native_to_png ») ; chacune est remise aux proportions de la capsule d'origine de
160 × 38, --scale fois plus grande, sous MenuBkg.dat/capsule.png et MenuBkg.dat/capsule_bleu.png.

Le dossier du pack va dans packs/ des données du jeu ; son nom est celui que montre le menu (ligne
TEXTURES des options graphiques). Toute image peut avoir la taille voulue, aux proportions de l'original.
"""
import argparse
import json
import pathlib
import shutil
import sys

from PIL import Image

# Écart des proportions toléré entre une version HD et son original (arrondis du générateur d'images).
RATIO_TOLERANCE = 0.02


def is_to_scale(width: int, height: int, original_width: int, original_height: int) -> bool:
    """Dit si une image a les proportions de l'original."""
    ratio_x = width / original_width
    ratio_y = height / original_height
    return abs(ratio_x - ratio_y) <= RATIO_TOLERANCE * max(ratio_x, ratio_y)


def copy_pages(mapping: pathlib.Path, pack: pathlib.Path) -> int:
    """Copie des images de pages sous le nom de leur fichier ; rend le nombre de refus."""
    errors = 0
    copied = 0
    for entry in json.loads(mapping.read_text(encoding="utf-8")):
        source = mapping.parent / entry["png"]
        with Image.open(source) as image:
            size = image.size
            image_format = image.format
        if size[0] != size[1] or image_format not in ("PNG", "BMP"):
            print(f"{source} : {size[0]} × {size[1]} {image_format}, une page est une image PNG ou BMP carrée")
            errors += 1
            continue
        files = [entry["source"]] + [alias for alias in entry.get("aliases", []) if alias != entry["source"]]
        for game_file in files:
            target = pack / game_file / f"{int(entry['page']):02d}.{image_format.lower()}"
            target.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(source, target)
            copied += 1
    print(f"{pack} : {copied} images copiées, {errors} refusées")
    return errors


def build_interface(manifest_path: pathlib.Path, pack: pathlib.Path) -> int:
    """Copie les éléments de l'interface sous les noms de leurs blocs ; rend le nombre de refus."""
    errors = 0
    written = 0
    for element in json.loads(manifest_path.read_text(encoding="utf-8"))["resources"]:
        hd_path = manifest_path.parent / element["png"]
        with Image.open(hd_path) as hd:
            hd_size = hd.size
        if "code" in element:
            width, height = element["native_size"]
            target = pack / element["source"] / f"{int(element['code']):04x}.png"
        else:
            x, y, width, height = element["source_rect"]
            target = pack / element["source"] / f"{x}_{y}_{width}_{height}.png"
        if not is_to_scale(hd_size[0], hd_size[1], width, height):
            print(f"{element['png']} : {hd_size[0]} × {hd_size[1]} pour {width} × {height}, pas à l'échelle")
            errors += 1
            continue
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(hd_path, target)
        written += 1
    print(f"{pack} : {written} images copiées, {errors} éléments refusés")
    return errors


def build_capsules(manifest_path: pathlib.Path, scale: int, pack: pathlib.Path) -> int:
    """Remet aux proportions d'une capsule de 160 × 38 les capsules complètes du manifeste (rouge et
    bleue), d'après leur calage sur l'original (« native_to_png » : échelle et décalage), et les écrit
    sous MenuBkg.dat/capsule.png et MenuBkg.dat/capsule_bleu.png ; rend le nombre de refus."""
    names = {"red_capsule": "capsule.png", "blue_capsule": "capsule_bleu.png"}
    written = 0
    for element in json.loads(manifest_path.read_text(encoding="utf-8"))["resources"]:
        if element["id"] not in names:
            continue
        width, height = element["native_size"]
        (scale_x, scale_y) = element["native_to_png"]["scale"]
        (offset_x, offset_y) = element["native_to_png"]["translation"]
        hd = Image.open(manifest_path.parent / element["png"]).convert("RGBA")
        box = (round(offset_x), round(offset_y), round(offset_x + width * scale_x), round(offset_y + height * scale_y))
        target = pack / "MenuBkg.dat" / names[element["id"]]
        target.parent.mkdir(parents=True, exist_ok=True)
        hd.crop(box).resize((width * scale, height * scale), Image.LANCZOS).save(target)
        written += 1
    print(f"{pack} : {written} capsules écrites")
    return 0 if written == len(names) else 1


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("source", type=pathlib.Path,
                        help="correspondances des pages, ou manifeste avec --interface ou --capsules")
    parser.add_argument("pack", type=pathlib.Path)
    parser.add_argument("--interface", action="store_true")
    parser.add_argument("--capsules", action="store_true")
    parser.add_argument("--scale", type=int, default=8)
    options = parser.parse_args()
    if options.capsules:
        errors = build_capsules(options.source, options.scale, options.pack)
    elif options.interface:
        errors = build_interface(options.source, options.pack)
    else:
        errors = copy_pages(options.source, options.pack)
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
