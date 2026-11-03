"""Extraction des pages de texture du jeu, base de travail d'un pack de textures (docs/TEXTURE_PACKS_PLAN.md).

Lit les fichiers .TEX d'une installation de Fun Tracks (circuits, voitures, effets, voiture et scène des
menus) et écrit chaque page de 256 × 256 en image BMP indexée (palette du circuit ; pour les fichiers
communs, celle du Canada), sous le chemin qu'elle a dans un pack : <chemin du fichier>/<rang de la page sur
deux chiffres>.bmp, par exemple CARS/Cars.tex/00.bmp. Une image retouchée ou agrandie, carrée, de toute
taille, enregistrée en PNG ou BMP au même chemin dans packs/<nom du pack>/, remplace la page dans le jeu.

usage : python tools/dump_textures.py --game <dossier du jeu> --output <dossier> [--palette <fichier .COL>]
"""
import argparse
import pathlib
import struct
import sys

PAGE_SIZE = 256
PAGE_BYTES = PAGE_SIZE * PAGE_SIZE
# Fichiers communs à tous les circuits (chemins relatifs au dossier du jeu, sans tenir compte de la casse).
COMMON_FILES = ["CARS/Cars.tex", "GENERAL/BOOM.TEX", "GENERAL/DARKSMOK.TEX", "GENERAL/DIVSPR.TEX",
                "GENERAL/EXSMOKE.TEX", "GENERAL/LIGHT.TEX", "GENERAL/SMOKE.TEX", "Baltazar/data/Menucar.tex",
                "Baltazar/data/textures/CANADA.TEX", "Baltazar/data/textures/CARS.TEX",
                "Baltazar/data/textures/DIVSPR.TEX", "Baltazar/data/textures/LIGHT.TEX",
                "Baltazar/data/textures/SMOKE.TEX", "Baltazar/data/textures/DARKSMOK.TEX",
                "Baltazar/data/textures/BOOM.TEX", "Baltazar/data/textures/EXSMOKE.TEX"]


def read_palette(path: pathlib.Path) -> bytes:
    """Palette d'un fichier .COL : 256 couleurs RGB de 8 bits, à partir de l'octet 8."""
    return path.read_bytes()[8:8 + 768]


def write_indexed_bmp(path: pathlib.Path, page: bytes, palette: bytes) -> None:
    """Écrit une page en BMP 8 bits indexé (lignes de bas en haut, palette BGR0)."""
    page = page.ljust(PAGE_BYTES, b"\0")
    colors = b"".join(bytes((palette[3 * i + 2], palette[3 * i + 1], palette[3 * i], 0)) for i in range(256))
    rows = b"".join(page[y * PAGE_SIZE:(y + 1) * PAGE_SIZE] for y in reversed(range(PAGE_SIZE)))
    offset = 14 + 40 + len(colors)
    header = struct.pack("<2sIHHI", b"BM", offset + len(rows), 0, 0, offset)
    info = struct.pack("<IiiHHIIiiII", 40, PAGE_SIZE, PAGE_SIZE, 1, 8, 0, len(rows), 2835, 2835, 256, 0)
    path.write_bytes(header + info + colors + rows)


def find(game: pathlib.Path, relative: str):
    """Fichier du jeu par son chemin, sans tenir compte de la casse ; None s'il manque."""
    current = game
    for part in pathlib.PurePosixPath(relative).parts:
        matches = [child for child in current.iterdir() if child.name.lower() == part.lower()] if current.is_dir() else []
        if not matches:
            return None
        current = matches[0]
    return current


def main() -> int:
    """Extrait les pages de tous les fichiers .TEX ; rend 0 si au moins une page est écrite."""
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--game", type=pathlib.Path, required=True)
    parser.add_argument("--output", type=pathlib.Path, required=True)
    parser.add_argument("--palette", type=pathlib.Path, help="palette des fichiers communs (défaut : Canada)")
    args = parser.parse_args()

    args.output.mkdir(parents=True, exist_ok=True)
    common_palette_path = args.palette or find(args.game, "LEVELS/Canada/CANADA.COL")
    if common_palette_path is None:
        print("palette du Canada introuvable : --palette <fichier .COL>")
        return 1
    sources = []
    levels = find(args.game, "LEVELS")
    for level in sorted(levels.iterdir() if levels else []):
        textures = [f for f in level.iterdir() if f.suffix.lower() == ".tex"]
        palettes = [f for f in level.iterdir() if f.suffix.lower() == ".col"]
        if textures and palettes:
            sources.append((textures[0], palettes[0]))
    for relative in COMMON_FILES:
        path = find(args.game, relative)
        if path is not None:
            sources.append((path, common_palette_path))
    written = 0
    for texture, palette_path in sources:
        data = texture.read_bytes()
        palette = read_palette(palette_path)
        directory = args.output / texture.relative_to(args.game)
        directory.mkdir(parents=True, exist_ok=True)
        for page_index in range((len(data) + PAGE_BYTES - 1) // PAGE_BYTES):
            page = data[page_index * PAGE_BYTES:(page_index + 1) * PAGE_BYTES]
            write_indexed_bmp(directory / f"{page_index:02d}.bmp", page, palette)
            written += 1
    print(f"{written} pages écrites dans {args.output}")
    return 0 if written else 1


if __name__ == "__main__":
    sys.exit(main())
