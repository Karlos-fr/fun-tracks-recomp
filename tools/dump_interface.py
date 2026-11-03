"""Extraction des images de l'interface du jeu, base de travail d'un pack de textures (docs/TEXTURE_PACKS_PLAN.md).

Écrit, sous le chemin qu'elles ont dans un pack :
- chaque planche .pic : <chemin du fichier>.png (h_pan1.pic.png) ;
- chaque lettre des polices .LFT : <chemin de la police>/<code du caractère en 4 chiffres hexadécimaux>.png
  (fonts/small.LFT/0041.png pour « A »).
Couleurs d'une palette (celle du Canada par défaut : les couleurs à l'écran dépendent du moment du jeu),
couleur 0 transparente. Une image retouchée ou agrandie, de toute taille aux proportions de l'original,
enregistrée au même chemin dans packs/<nom du pack>/, remplace l'image dans le jeu (moteur 3D).

usage : python tools/dump_interface.py --game <dossier du jeu> --output <dossier> [--palette <fichier .COL>]
"""
import argparse
import pathlib
import struct
import sys

from PIL import Image

PICTURE_HEADER_BYTES = 846
LFT_GLYPH_COUNT = 224
LFT_FIRST_CODE = 0x20
LFT_GLYPH_OFFSETS = 0x0C
LFT_GLYPH_WIDTHS = 0x68C
LFT_PIXELS = 0x84C


def read_palette(path: pathlib.Path) -> bytes:
    """Palette d'un fichier .COL : 256 couleurs RGB de 8 bits, à partir de l'octet 8."""
    return path.read_bytes()[8:8 + 768]


def to_image(pixels: bytes, width: int, height: int, palette: bytes) -> Image.Image:
    """Image RGBA de pixels 8 bits, couleur 0 transparente."""
    rgba = bytearray()
    for index in pixels[:width * height]:
        rgba += bytes((palette[3 * index], palette[3 * index + 1], palette[3 * index + 2], 0 if index == 0 else 255))
    return Image.frombytes("RGBA", (width, height), bytes(rgba))


def picture(data: bytes):
    """Largeur, hauteur et pixels d'un fichier .pic (en-tête de 846 octets)."""
    width, height = struct.unpack_from("<HH", data, 6)
    return width, height, data[PICTURE_HEADER_BYTES:PICTURE_HEADER_BYTES + width * height]


def glyphs(data: bytes):
    """Lettres d'une police .LFT : (code, largeur, hauteur, pixels) des lettres présentes et non vides."""
    if data[:3] != b"LFT":
        return
    height = struct.unpack_from("<H", data, 10)[0]
    for glyph in range(LFT_GLYPH_COUNT):
        offset = struct.unpack_from("<i", data, LFT_GLYPH_OFFSETS + 4 * glyph)[0]
        width = struct.unpack_from("<h", data, LFT_GLYPH_WIDTHS + 2 * glyph)[0]
        if offset == -1 or width <= 0 or height <= 0:
            continue
        start = LFT_PIXELS + offset
        yield LFT_FIRST_CODE + glyph, width, height, data[start:start + width * height]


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
    """Écrit les planches et les lettres ; rend 0 si au moins une image est écrite."""
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--game", type=pathlib.Path, required=True)
    parser.add_argument("--output", type=pathlib.Path, required=True)
    parser.add_argument("--palette", type=pathlib.Path, help="palette (défaut : LEVELS/Canada/CANADA.COL)")
    args = parser.parse_args()

    palette_path = args.palette or find(args.game, "LEVELS/Canada/CANADA.COL")
    if palette_path is None:
        print("palette du Canada introuvable : --palette <fichier .COL>")
        return 1
    palette = read_palette(palette_path)
    written = 0
    for path in sorted(args.game.rglob("*")):
        relative = path.relative_to(args.game)
        if relative.parts[0].lower() == "packs" or not path.is_file():
            continue
        if path.suffix.lower() == ".pic":
            width, height, pixels = picture(path.read_bytes())
            target = args.output / (relative.as_posix() + ".png")
            target.parent.mkdir(parents=True, exist_ok=True)
            to_image(pixels, width, height, palette).save(target)
            written += 1
        elif path.suffix.lower() == ".lft":
            for code, width, height, pixels in glyphs(path.read_bytes()):
                target = args.output / relative / f"{code:04x}.png"
                target.parent.mkdir(parents=True, exist_ok=True)
                to_image(pixels, width, height, palette).save(target)
                written += 1
    print(f"{written} images écrites dans {args.output}")
    return 0 if written else 1


if __name__ == "__main__":
    sys.exit(main())
