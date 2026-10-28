"""Fabrique les packs de textures HD (docs/GRAPHICS_PLAN.md, étape 5) : toutes les pages de texture du jeu
agrandies 2 et 4 fois, fidèles au dessin d'origine.

Algorithme Scale2x (EPX, famille des agrandisseurs pour pixel-art) appliqué aux numéros de couleur : un
texel devient quatre ; chacun prend la couleur d'un voisin quand deux voisins égaux forment une diagonale,
sinon garde la sienne. Aucun détail n'est inventé (les couleurs sont celles de la page), seuls les
escaliers des diagonales s'adoucissent ; ×4 est Scale2x appliqué deux fois. Les voisins sont pris en
boucle sur la page, comme le jeu lit ses textures : une image qui se répète garde ses raccords. Les
pages sont lues dans les fichiers .TEX du jeu (tools/dump_textures.py) et écrites en PNG RGB, nommées
par l'empreinte de la page d'origine, dans <sortie>\\x2 et <sortie>\\x4.

usage : python tools/upscale_textures.py --game <dossier du jeu> [--output <dossier>] [--scale 2|4]
        (sortie par défaut : <dossier du jeu>\\textures_hd)
"""
import argparse
import pathlib
import struct
import sys
import zlib

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import dump_textures as dump  # noqa: E402  (outil voisin : lecture des pages et des palettes)


def scale2x(pixels: list, size: int) -> list:
    """Scale2x d'une image carrée de numéros de couleur (lignes de size valeurs), voisins en boucle ;
    rend l'image de côté 2 × size."""
    output = []
    for y in range(size):
        above = pixels[(y - 1) % size]
        row = pixels[y]
        below = pixels[(y + 1) % size]
        left = row[-1:] + row[:-1]
        right = row[1:] + row[:1]
        top_row = []
        bottom_row = []
        for a, c, p, b, d in zip(above, left, row, right, below):
            if c == a and c != d and a != b:
                e0 = c
            else:
                e0 = p
            if a == b and a != c and b != d:
                e1 = b
            else:
                e1 = p
            if d == c and d != b and c != a:
                e2 = c
            else:
                e2 = p
            if b == d and b != a and d != c:
                e3 = b
            else:
                e3 = p
            top_row += (e0, e1)
            bottom_row += (e2, e3)
        output.append(top_row)
        output.append(bottom_row)
    return output


def write_png(path: pathlib.Path, rows: list, palette: bytes) -> None:
    """Écrit une image de numéros de couleur en PNG RGB 8 bits (couleurs de la palette)."""
    size = len(rows)
    lookup = [palette[3 * i:3 * i + 3] for i in range(256)]
    raw = b"".join(b"\0" + b"".join(lookup[index] for index in row) for row in rows)

    def chunk(kind: bytes, data: bytes) -> bytes:
        """Bloc PNG : longueur, type, données, CRC."""
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data) & 0xFFFFFFFF)

    header = struct.pack(">IIBBBBB", size, size, 8, 2, 0, 0, 0)
    path.write_bytes(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", header) + chunk(b"IDAT", zlib.compress(raw, 9))
                     + chunk(b"IEND", b""))


def pages(game: pathlib.Path):
    """Pages distinctes du jeu : (empreinte, numéros de couleur en lignes, palette)."""
    common_palette = dump.read_palette(dump.find(game, "LEVELS/Canada/CANADA.COL"))
    sources = []
    levels = dump.find(game, "LEVELS")
    for level in sorted(levels.iterdir() if levels else []):
        textures = [f for f in level.iterdir() if f.suffix.lower() == ".tex"]
        palettes = [f for f in level.iterdir() if f.suffix.lower() == ".col"]
        if textures and palettes:
            sources.append((textures[0], dump.read_palette(palettes[0])))
    for relative in dump.COMMON_FILES:
        path = dump.find(game, relative)
        if path is not None:
            sources.append((path, common_palette))
    seen = set()
    for texture, palette in sources:
        data = texture.read_bytes()
        for page_index in range((len(data) + dump.PAGE_BYTES - 1) // dump.PAGE_BYTES):
            page = data[page_index * dump.PAGE_BYTES:(page_index + 1) * dump.PAGE_BYTES].ljust(dump.PAGE_BYTES, b"\0")
            name = f"{dump.page_hash(page):08x}"
            if name in seen:
                continue
            seen.add(name)
            rows = [list(page[y * dump.PAGE_SIZE:(y + 1) * dump.PAGE_SIZE]) for y in range(dump.PAGE_SIZE)]
            yield name, rows, palette


def main() -> int:
    """Écrit les packs demandés ; rend 0 si des pages sont écrites."""
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--game", type=pathlib.Path, required=True)
    parser.add_argument("--output", type=pathlib.Path)
    parser.add_argument("--scale", type=int, choices=(2, 4))
    args = parser.parse_args()
    output = args.output or args.game / "textures_hd"
    scales = [args.scale] if args.scale else [2, 4]
    for scale in scales:
        (output / f"x{scale}").mkdir(parents=True, exist_ok=True)
    count = 0
    for name, rows, palette in pages(args.game):
        doubled = scale2x(rows, dump.PAGE_SIZE)
        if 2 in scales:
            write_png(output / "x2" / f"{name}.png", doubled, palette)
        if 4 in scales:
            write_png(output / "x4" / f"{name}.png", scale2x(doubled, 2 * dump.PAGE_SIZE), palette)
        count += 1
        print(f"\r{count} pages", end="", flush=True)
    print(f"\n{count} pages agrandies dans {output}")
    return 0 if count else 1


if __name__ == "__main__":
    sys.exit(main())
