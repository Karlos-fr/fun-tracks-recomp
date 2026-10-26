"""Icônes du lanceur Android tirées de l'icône du jeu d'origine (.ico).

Usage : python tools/make_icons.py <fichier.ico> <dossier res>
Écrit <dossier res>/mipmap-*/ic_launcher.png (48 à 192 points) : la plus grande image de l'icône,
agrandie en gros pixels (sans lissage), avec sa transparence. Sans dépendance : PNG écrit à la main.
"""
import struct
import sys
import zlib
from pathlib import Path

DENSITIES = {"mipmap-mdpi": 48, "mipmap-hdpi": 72, "mipmap-xhdpi": 96, "mipmap-xxhdpi": 144,
             "mipmap-xxxhdpi": 192}


def decode_ico(data):
    """Plus grande image de l'icône : largeur, hauteur et points RGBA, ligne par ligne."""
    count = struct.unpack_from("<H", data, 4)[0]
    entries = []
    for index in range(count):
        width, _, _, _, _, _, size, offset = struct.unpack_from("<BBBBHHII", data, 6 + 16 * index)
        entries.append((width or 256, size, offset))
    width, size, offset = max(entries)
    image = data[offset:offset + size]
    header_size, width, double_height, _, bits = struct.unpack_from("<IiiHH", image, 0)
    height = double_height // 2
    palette_count = struct.unpack_from("<I", image, 32)[0] or (1 << bits if bits <= 8 else 0)
    palette = [image[header_size + 4 * i:header_size + 4 * i + 3] for i in range(palette_count)]
    pixels = header_size + 4 * palette_count
    stride = (width * bits + 31) // 32 * 4
    mask = pixels + stride * height
    mask_stride = (width + 31) // 32 * 4
    rows = []
    for y in range(height):
        source = height - 1 - y
        row = []
        for x in range(width):
            if bits == 32:
                b, g, r, a = image[pixels + source * stride + 4 * x:pixels + source * stride + 4 * x + 4]
            else:
                if bits == 24:
                    b, g, r = image[pixels + source * stride + 3 * x:pixels + source * stride + 3 * x + 3]
                else:
                    byte = image[pixels + source * stride + x * bits // 8]
                    index = byte if bits == 8 else (byte >> (0 if x & 1 else 4)) & 15
                    b, g, r = palette[index]
                masked = image[mask + source * mask_stride + x // 8] >> (7 - (x & 7)) & 1
                a = 0 if masked else 255
            row.append((r, g, b, a))
        rows.append(row)
    return width, height, rows


def write_png(path, size, rows):
    """PNG RGBA de size × size points, agrandi depuis rows sans lissage."""
    height, width = len(rows), len(rows[0])
    raw = bytearray()
    for y in range(size):
        raw.append(0)
        source = rows[y * height // size]
        for x in range(size):
            raw.extend(source[x * width // size])

    def chunk(kind, payload):
        return struct.pack(">I", len(payload)) + kind + payload + struct.pack(">I", zlib.crc32(kind + payload))

    png = b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", size, size, 8, 6, 0, 0, 0))
    png += chunk(b"IDAT", zlib.compress(bytes(raw), 9)) + chunk(b"IEND", b"")
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(png)


def main():
    ico, out = Path(sys.argv[1]), Path(sys.argv[2])
    _, _, rows = decode_ico(ico.read_bytes())
    for folder, size in DENSITIES.items():
        write_png(out / folder / "ic_launcher.png", size, rows)
    print("icônes écrites dans", out)


if __name__ == "__main__":
    main()
