"""Fabrique un pack de textures (docs/TEXTURE_PACKS_PLAN.md), à partir de pages entières ou d'éléments.

Pages entières :

    python tools/make_pack.py <correspondances.json> <dossier du pack>

Les correspondances sont une liste JSON, une entrée par page remplacée :

    [{"hash": "677c1b26", "png": "png/textures/main/page_00.png", "kind": "textures"}, ...]

- hash : empreinte de la page d'origine (tools/dump_textures.py, ou les pages écrites par le jeu avec
  FT_PACK_DUMP) ;
- png : image qui la remplace, chemin relatif au fichier des correspondances ;
- kind : textures (pages de texture 3D, par défaut) ou interface (pages d'images de l'interface).

Chaque image est copiée sous <dossier du pack>/<kind>/<hash>.png. Une image doit être carrée, comme la
page de 256 × 256 qu'elle remplace ; sa taille est libre.

Éléments (un glyphe, un compteur, un cadre) :

    python tools/make_pack.py --elements <manifeste.json> --pages <dossier FT_PACK_DUMP> [--scale 8] <pack>

Le manifeste a une liste « resources » ; chaque élément donne « reference » (l'élément d'origine, à sa
taille, transparent hors du dessin) et « png » (sa version HD), chemins relatifs au manifeste. L'élément
d'origine est cherché dans les pages d'interface écrites par le jeu (FT_PACK_DUMP=<dossier>, puis une
partie) ; chaque page qui en contient au moins un est agrandie (au plus proche : les éléments sans
version HD gardent leur dessin) à scale × 256 pixels, et chaque version HD y est posée à sa place, à
l'échelle de la page. Une version HD qui n'a pas les proportions de l'élément est refusée.

Le dossier du pack va dans packs/ des données du jeu ; son nom est celui que montre le menu (ligne
TEXTURES des options graphiques).
"""
import argparse
import json
import pathlib
import shutil
import sys

import numpy as np
from PIL import Image

KINDS = ("textures", "interface")
PAGE_SIZE = 256
# Écart des proportions toléré entre un élément et sa version HD (arrondis du générateur d'images).
RATIO_TOLERANCE = 0.02
# Écart toléré par composante de couleur entre l'élément d'origine et la page (palettes voisines).
COLOR_TOLERANCE = 8


def copy_pages(mapping: pathlib.Path, pack: pathlib.Path) -> int:
    """Copie des pages entières sous leur empreinte ; rend le nombre d'entrées refusées."""
    errors = 0
    copied = 0
    for entry in json.loads(mapping.read_text(encoding="utf-8")):
        kind = entry.get("kind", "textures")
        hash_text = entry["hash"].lower()
        source = mapping.parent / entry["png"]
        if kind not in KINDS or len(hash_text) != 8 or any(c not in "0123456789abcdef" for c in hash_text):
            print(f"entrée refusée : {entry}")
            errors += 1
            continue
        with Image.open(source) as image:
            size = image.size
            image_format = image.format
        if size[0] != size[1] or image_format not in ("PNG", "BMP"):
            print(f"{source} : {size[0]} × {size[1]} {image_format}, une page est une image PNG ou BMP carrée")
            errors += 1
            continue
        target = pack / kind / f"{hash_text}.{image_format.lower()}"
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(source, target)
        copied += 1
    print(f"{pack} : {copied} images copiées, {errors} refusées")
    return errors


def find_element(reference: np.ndarray, page: np.ndarray) -> list[tuple[int, int]]:
    """Places (x, y) de la page où se trouve l'élément d'origine (pixels opaques et transparents)."""
    height, width = reference.shape[:2]
    if height > PAGE_SIZE or width > PAGE_SIZE:
        return []
    opaque = reference[:, :, 3] > 0
    page_opaque = page[:, :, 3] > 0
    places = PAGE_SIZE - height + 1, PAGE_SIZE - width + 1
    candidates = np.ones(places, dtype=bool)
    # Quelques pixels d'abord, puis tous pour les places restantes.
    points = [(y, x) for y in range(height) for x in range(width)]
    order = points[:: max(1, len(points) // 64)] + points
    for y, x in order:
        if not candidates.any():
            break
        window = (slice(y, y + places[0]), slice(x, x + places[1]))
        if opaque[y, x]:
            difference = np.abs(page[window][:, :, :3].astype(int) - reference[y, x, :3].astype(int)).max(axis=2)
            candidates &= page_opaque[window] & (difference <= COLOR_TOLERANCE)
        else:
            candidates &= ~page_opaque[window]
    return [(int(x), int(y)) for y, x in zip(*np.nonzero(candidates))]


def build_from_elements(manifest_path: pathlib.Path, pages_directory: pathlib.Path, scale: int,
                        pack: pathlib.Path) -> int:
    """Pose les versions HD des éléments dans les pages d'interface agrandies ; rend le nombre de refus."""
    manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
    pages = {path.stem: np.asarray(Image.open(path).convert("RGBA"))
             for path in sorted((pages_directory / "interface").glob("*.png"))}
    outputs: dict[str, Image.Image] = {}
    errors = 0
    for element in manifest["resources"]:
        reference = np.asarray(Image.open(manifest_path.parent / element["reference"]).convert("RGBA"))
        height, width = reference.shape[:2]
        hd = Image.open(manifest_path.parent / element["png"]).convert("RGBA")
        ratio_x, ratio_y = hd.width / width, hd.height / height
        if abs(ratio_x - ratio_y) > RATIO_TOLERANCE * max(ratio_x, ratio_y):
            print(f"{element['png']} : {hd.width} × {hd.height} pour {width} × {height}, pas à l'échelle")
            errors += 1
            continue
        hd = hd.resize((width * scale, height * scale), Image.LANCZOS)
        found = 0
        for name, page in pages.items():
            for x, y in find_element(reference, page):
                if name not in outputs:
                    outputs[name] = Image.fromarray(page).resize((PAGE_SIZE * scale,) * 2, Image.NEAREST)
                output = outputs[name]
                # La place de l'élément est vidée, puis sa version HD posée (sa transparence comprise).
                output.paste((0, 0, 0, 0), (x * scale, y * scale, (x + width) * scale, (y + height) * scale))
                output.alpha_composite(hd, (x * scale, y * scale))
                found += 1
        if found == 0:
            print(f"{element['reference']} : absent des pages de {pages_directory}")
            errors += 1
    target = pack / "interface"
    target.mkdir(parents=True, exist_ok=True)
    for name, output in outputs.items():
        output.save(target / f"{name}.png")
    print(f"{pack} : {len(outputs)} pages d'interface, {errors} éléments refusés ou absents")
    return errors


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("source", type=pathlib.Path, help="correspondances des pages, ou manifeste avec --elements")
    parser.add_argument("pack", type=pathlib.Path)
    parser.add_argument("--elements", action="store_true")
    parser.add_argument("--pages", type=pathlib.Path)
    parser.add_argument("--scale", type=int, default=8)
    options = parser.parse_args()
    if options.elements:
        if options.pages is None:
            parser.error("--elements demande --pages (dossier FT_PACK_DUMP)")
        errors = build_from_elements(options.source, options.pages, options.scale, options.pack)
    else:
        errors = copy_pages(options.source, options.pack)
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
