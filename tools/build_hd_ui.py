"""Reconstruit les sources SVG et exports HD de l'interface originale.

Origine : aucune ; ajout de la recomp. Les contours assistés sont ajustables via
assets/hd_ui/overrides/ ; le A validé est conservé sans modification.
"""

from __future__ import annotations

import argparse
import csv
import hashlib
import io
import json
import math
import re
import struct
import xml.etree.ElementTree as ET
from collections import Counter
from importlib.metadata import version
from pathlib import Path

import numpy as np
import resvg_py
import vtracer
from PIL import Image, ImageDraw, ImageFilter

GLYPH_COUNT = 224
FIRST_CODE = 32
PIXEL_OFFSET = 2124
TRACE_SCALE = 8
EXPORT_SCALE = 16
ATLAS_SCALE = 8
ATLAS_WIDTH = 2048
ATLAS_PADDING = 4
SVG_NAMESPACE = "http://www.w3.org/2000/svg"
ACCENTS = {0x61: "Å", 0x62: "Ä", 0x63: "Ö", 0x65: "Ó", 0x66: "Ñ",
           0x68: "Ü", 0x69: "¿", 0x6a: "¡"}


def save_json(path: Path, document: object) -> None:
    """Écrit un document JSON stable et lisible."""
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(document, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")


def palette_image(indices: np.ndarray, palette: np.ndarray, transparent: bool) -> Image.Image:
    """Décode les indices de palette et distingue le noir opaque de l'index transparent."""
    rgba = np.concatenate((palette[indices], np.full((*indices.shape, 1), 255, dtype=np.uint8)), axis=2)
    if transparent:
        rgba[:, :, 3] = np.where(indices == 0, 0, 255)
    return Image.fromarray(rgba)


def vector_paths(mask: np.ndarray, smoothing: float = 0.40) -> str:
    """Reconstruit des courbes de Bézier à partir d'un masque, sans marches de pixels."""
    if not mask.any():
        return ""
    # Le prolongement au bord garde les raccords ouverts ; le viewBox coupe l'excédent.
    border = 2
    padded = np.pad(mask.astype(np.uint8) * 255, border, mode="edge")
    image = Image.fromarray(padded).resize(
        (padded.shape[1] * TRACE_SCALE, padded.shape[0] * TRACE_SCALE), Image.Resampling.BILINEAR)
    image = image.filter(ImageFilter.GaussianBlur(smoothing * TRACE_SCALE))
    image = image.point(lambda pixel: 0 if pixel >= 128 else 255).convert("RGBA")
    svg = vtracer.convert_pixels_to_svg(
        list(image.get_flattened_data()), image.size, colormode="binary", mode="spline",
        filter_speckle=0, corner_threshold=75, length_threshold=4.0,
        max_iterations=10, splice_threshold=45, path_precision=3)
    node = ET.fromstring(svg)
    paths = []
    for path in node.findall(f"{{{SVG_NAMESPACE}}}path"):
        transform = path.attrib.get("transform", "")
        paths.append(f'<path d="{path.attrib["d"]}" transform="{transform}"/>')
    return (f'<g transform="translate(-{border} -{border}) scale({1 / TRACE_SCALE})">'
            + "".join(paths) + "</g>")


def svg_document(width: int, height: int, content: str, title: str) -> str:
    """Crée une source indépendante de toute police installée ou image incorporée."""
    return (f'<svg xmlns="{SVG_NAMESPACE}" width="{width * EXPORT_SCALE}" '
            f'height="{height * EXPORT_SCALE}" viewBox="0 0 {width} {height}">\n'
            f'<title>{title}</title>\n'
            '<desc>Reconstruction vectorielle assistée des contours du bitmap original ; '
            'courbes éditables, sans bitmap incorporé.</desc>\n'
            f'{content}\n</svg>\n')


def render_svg(svg: str, width: int, height: int, scale: int) -> Image.Image:
    """Rasterise directement les tracés à la résolution demandée, avec alpha."""
    return Image.open(io.BytesIO(resvg_py.svg_to_bytes(
        svg_string=svg, width=width * scale, height=height * scale))).convert("RGBA")


def yellow_mask(rgb: np.ndarray) -> np.ndarray:
    """Sépare la face jaune des fonds rouges, bleus et du contour noir."""
    colors = rgb.astype(float)
    return ((colors[:, :, 0] > 100) & (colors[:, :, 1] > colors[:, :, 0] * .58)
            & (colors[:, :, 2] < colors[:, :, 0] * .25))


def transform_path(path: str, sx: float, sy: float, tx: float, ty: float) -> str:
    """Transforme les coordonnées absolues en gardant une épaisseur de contour uniforme."""
    tokens = re.findall(r"[A-Z]|-?\d+(?:\.\d+)?", path)
    command, coordinate, output = "", 0, []
    for token in tokens:
        if token.isalpha():
            command, coordinate = token, 0
            output.append(token)
        else:
            is_x = command == "H" or command != "V" and coordinate % 2 == 0
            number = float(token) * (sx if is_x else sy) + (tx if is_x else ty)
            output.append(f"{number:.4f}".rstrip("0").rstrip("."))
            coordinate += 1
    return " ".join(output)


def manual_menu_svg(mask: np.ndarray, width: int, height: int, face: str,
                    name: str, code: int) -> str | None:
    """Ajuste les tracés manuels des menus aux limites mesurées du glyphe source."""
    geometry = json.loads((Path(__file__).resolve().parents[1] / "assets/hd_ui/menu_geometry.json").read_text(encoding="utf-8"))["paths"]
    character = chr(code)
    path = geometry.get(character)
    # Les codes a à j sont des caractères propres au jeu, pas des minuscules latines.
    accented = {"a": ("A", "ring"), "b": ("A", "diaeresis"), "c": ("O", "diaeresis"),
                "e": ("O", "acute"), "f": ("N", "tilde"), "g": ("E", "acute"), "h": ("U", "diaeresis")}
    geometry["A"] = "M4 0 H6 L10 12 H7.5 L6.8 10 H3.2 L2.5 12 H0 Z M5 4 L3.8 8 H6.2 Z"
    if character in accented:
        base, accent = accented[character]
        path = transform_path(geometry[base], 1, .72, 0, 3.36)
        accents = {"ring": "M5 0 C8 0 8 3 5 3 C2 3 2 0 5 0 Z M5 1 C4 1 4 2 5 2 C6 2 6 1 5 1 Z",
                   "diaeresis": "M1 0 H4 V2 H1 Z M6 0 H9 V2 H6 Z",
                   "acute": "M5 0 H9 L6 2 H3 Z",
                   "tilde": "M0 1 C3 -1 6 3 10 0 V2 C6 5 3 1 0 3 Z"}
        path += " " + accents[accent]
    if character in ("i", "j"):
        path = transform_path(geometry["?" if character == "i" else "!"], -1, -1, 10, 12)
    if path is None or not mask.any():
        return None
    yy, xx = np.nonzero(mask)
    left, top = float(xx.min()), float(yy.min())
    face_width, face_height = float(xx.max() + 1 - left), float(yy.max() + 1 - top)
    path = transform_path(path, face_width / 10, face_height / 12, left, top)
    return svg_document(width, height,
        f'<path d="{path}" fill="{face}" fill-rule="evenodd" stroke="#000" '
        'stroke-width=".85" stroke-linejoin="round" paint-order="stroke fill"/>', f"{name} — code 0x{code:02X}")


def glyph_svg(indices: np.ndarray, palette: np.ndarray, name: str, code: int,
              geometry_indices: np.ndarray | None, override: Path) -> tuple[str, str]:
    """Construit le glyphe et son état ; une correction manuelle reste prioritaire."""
    height, width = indices.shape
    if override.exists():
        return override.read_text(encoding="utf-8"), "approved_v1" if name == "red_lite" and code == 65 else "manual_override"
    menu = name.startswith(("red_", "blue"))
    rgb = palette[indices]
    if menu:
        source = geometry_indices if geometry_indices is not None else indices
        mask = yellow_mask(palette[source])
        face = "#525252" if "grey" in name else "#a88707" if "dark" in name else "#f0d101"
        outline = .85
        approved_a = Path(__file__).resolve().parents[1] / "assets/hd_ui/overrides/red_lite/glyph_0041.svg"
        if code == 65 and approved_a.exists() and width == 14 and height == 15:
            return approved_a.read_text(encoding="utf-8").replace("#f0d101", face), "shared_approved_geometry"
        manual = manual_menu_svg(mask, width, height, face, name, code)
        if manual is not None:
            return manual, "manual_geometry_pending_review"
    else:
        mask = yellow_mask(rgb)
        if name.startswith("yellow"):
            mask = np.min(rgb, axis=2) > 100
            face = "url(#face)"
        else:
            face = "#f0d101"
        outline = .32 if height <= 8 else .55 if height <= 15 else .9
    # La forme jaune suffit à retrouver contour et contreformes sans fond incrusté.
    if not mask.any():
        mask = np.max(rgb, axis=2) > 80
    paths = vector_paths(mask, .26 if height <= 8 else .4)
    gradient = ('<defs><linearGradient id="face" x2="0" y2="1">'
                '<stop stop-color="#fff"/><stop offset=".55" stop-color="#eee"/>'
                '<stop offset="1" stop-color="#888"/></linearGradient></defs>') if face.startswith("url") else ""
    content = (gradient + f'<g fill="{face}" stroke="#000" stroke-width="{outline}" '
               'stroke-linejoin="round" paint-order="stroke fill">' + paths + "</g>")
    # Les tracés sont mis à l'échelle dans leur groupe : compenser la largeur du trait.
    content = content.replace(f'stroke-width="{outline}"', f'stroke-width="{outline * TRACE_SCALE}"')
    return svg_document(width, height, content, f"{name} — code 0x{code:02X}"), "vectorized_pending_review"


def read_fonts(game: Path) -> list[dict]:
    """Lit et contrôle les tables LFT sans dépendre de l'ordre du système de fichiers."""
    fonts = []
    for path in sorted(game.rglob("*")):
        if not path.is_file() or path.suffix.lower() != ".lft":
            continue
        payload = path.read_bytes()
        if payload[:6] != b"LFT\0d\0" or len(payload) < PIXEL_OFFSET:
            raise ValueError(f"LFT non reconnu : {path}")
        height = struct.unpack_from("<H", payload, 10)[0]
        glyphs = {}
        for index in range(GLYPH_COUNT):
            offset = struct.unpack_from("<i", payload, 12 + 4 * index)[0]
            width = struct.unpack_from("<h", payload, 1676 + 2 * index)[0]
            if offset >= 0 and width > 0:
                end = PIXEL_OFFSET + offset + width * height
                if end > len(payload):
                    raise ValueError(f"Glyphe tronqué : {path}, {index + FIRST_CODE}")
                glyphs[index + FIRST_CODE] = np.frombuffer(
                    payload[PIXEL_OFFSET + offset:end], dtype=np.uint8).reshape(height, width)
        fonts.append({"name": path.stem.lower(), "source": path.relative_to(game).as_posix(),
                      "sha256": hashlib.sha256(payload).hexdigest(), "glyph_height": height,
                      "default_width": struct.unpack_from("<h", payload, 8)[0],
                      "payload": payload, "glyphs": glyphs})
    return fonts


def make_sheet(items: list[tuple[str, Image.Image, Image.Image]], target: Path) -> None:
    """Produit une planche annotée original/HD pour une inspection exhaustive."""
    columns, cell_width, cell_height = (1, 560, 400) if len(items) == 1 else (6, 220, 140)
    sheet = Image.new("RGB", (columns * cell_width, max(1, math.ceil(len(items) / columns)) * cell_height), "#303038")
    draw = ImageDraw.Draw(sheet)
    for index, (label, original, hd) in enumerate(items):
        x, y = (index % columns) * cell_width, (index // columns) * cell_height
        draw.text((x + 8, y + 5), label, fill="white")
        for column, image in enumerate((original, hd)):
            preview_width = cell_width // 2 - 15
            scale = min(preview_width / image.width, (cell_height - 35) / image.height)
            preview = image.resize((max(1, round(image.width * scale)), max(1, round(image.height * scale))),
                                   Image.Resampling.NEAREST if column == 0 else Image.Resampling.LANCZOS)
            sheet.paste(preview, (x + column * (cell_width // 2) + 5, y + 27), preview if preview.mode == "RGBA" else None)
    target.parent.mkdir(parents=True, exist_ok=True)
    sheet.save(target)


def make_atlas(items: list[dict], root: Path, name: str) -> dict:
    """Range des exports dans un atlas avec marges transparentes ; note les métriques séparément."""
    x = y = ATLAS_PADDING
    row_height = 0
    placements = []
    for item in items:
        image = item["atlas_image"]
        if x + image.width + ATLAS_PADDING > ATLAS_WIDTH:
            x, y, row_height = ATLAS_PADDING, y + row_height + 2 * ATLAS_PADDING, 0
        placements.append((item, x, y))
        x += image.width + 2 * ATLAS_PADDING
        row_height = max(row_height, image.height)
    height = y + row_height + ATLAS_PADDING
    atlas = Image.new("RGBA", (ATLAS_WIDTH, height))
    entries = []
    for item, left, top in placements:
        image = item["atlas_image"]
        atlas.paste(image, (left, top))
        entries.append({key: value for key, value in item.items() if key != "atlas_image"} |
                       {"atlas_rect": [left, top, image.width, image.height]})
    path = root / "atlases" / f"{name}.png"
    path.parent.mkdir(parents=True, exist_ok=True)
    atlas.save(path)
    return {"image": path.relative_to(root).as_posix(), "width": ATLAS_WIDTH, "height": height,
            "scale": ATLAS_SCALE, "padding": ATLAS_PADDING, "entries": entries}


def build_fonts(fonts: list[dict], palette: np.ndarray, root: Path) -> dict:
    """Reconstruit tous les codes présents, conserve les absences et crée les atlas."""
    baseline = next(font for font in fonts if font["name"] == "red_lite")
    manifests, rows = {}, []
    for font in fonts:
        name, height, payload = font["name"], font["glyph_height"], font["payload"]
        directory = root / "fonts" / name
        directory.mkdir(parents=True, exist_ok=True)
        items, sheet_items = [], []
        for index in range(GLYPH_COUNT):
            code = index + FIRST_CODE
            offset = struct.unpack_from("<i", payload, 12 + 4 * index)[0]
            width = struct.unpack_from("<h", payload, 1676 + 2 * index)[0]
            status = "not_applicable" if offset == -1 else "metrics_only"
            if code in font["glyphs"]:
                indices = font["glyphs"][code]
                stem = f"glyph_{code:04x}"
                geometry = baseline["glyphs"].get(code)
                if geometry is not None and geometry.shape != indices.shape:
                    geometry = None
                svg, status = glyph_svg(indices, palette, name, code, geometry,
                                         root / "overrides" / name / f"{stem}.svg")
                (directory / f"{stem}.svg").write_text(svg, encoding="utf-8")
                hd = render_svg(svg, width, height, EXPORT_SCALE)
                # La grande présentation du A validé reste inchangée ; l'atlas est un export séparé.
                if status == "approved_v1":
                    hd = render_svg(svg, width, height, 80)
                hd.save(directory / f"{stem}.png")
                original = palette_image(indices, palette, not name.startswith(("red_", "blue")))
                reference = root / "references" / name / f"{stem}.png"
                reference.parent.mkdir(parents=True, exist_ok=True)
                original.save(reference)
                items.append({"source_code": code, "logical_width": width, "logical_height": height,
                              "svg": f"fonts/{name}/{stem}.svg", "png": f"fonts/{name}/{stem}.png",
                              "status": status, "atlas_image": render_svg(svg, width, height, ATLAS_SCALE)})
                sheet_items.append((f"0x{code:02X} — original / SVG", original, hd))
            rows.append([font["source"], f"0x{code:02X}", width, height, offset,
                         "present" if offset != -1 else "absent", status])
        make_sheet(sheet_items, root / "previews" / f"{name}_comparison.png")
        manifests[name] = {key: value for key, value in font.items() if key not in ("payload", "glyphs")}
        manifests[name]["atlas"] = make_atlas(items, root, name)
        manifests[name]["metrics"] = [{"source_code": index + FIRST_CODE,
            "width": struct.unpack_from("<h", payload, 1676 + index * 2)[0],
            "present": struct.unpack_from("<i", payload, 12 + index * 4)[0] != -1} for index in range(GLYPH_COUNT)]
        print(f"Police {name}: {len(items)} SVG et PNG", flush=True)
    with (root / "inventory" / "glyphs.csv").open("w", newline="", encoding="utf-8") as stream:
        writer = csv.writer(stream)
        writer.writerow(["source_font", "source_code", "source_width", "source_height", "source_pixel_offset", "source_presence", "vector_status"])
        writer.writerows(rows)
    return manifests


def capsule_svg(indices: np.ndarray, palette: np.ndarray, color: str, name: str) -> str:
    """Reconstruit les capsules par arcs concentriques communs à tous les raccords."""
    width = indices.shape[1]
    left_side = "left" in name
    mirrored = not left_side
    # La position des arcs suit exactement les décalages des tables du moteur.
    if name.startswith("top_"):
        centers = [(16.0 if left_side else 0.0, 18.5)]
    elif name.startswith("bottom_"):
        centers = [(16.0 if left_side else 0.0, -.5)]
    elif "edge" in name:
        index = int(name.rsplit("_", 1)[1])
        split = 13 if left_side else 15
        base = 32.0 if left_side else 0.0
        direction = -1 if left_side else 1
        # Les tables gauches décalent la moitié basse avant le pivot ; les droites la haute.
        if left_side:
            upper = base if index <= split else base + direction * (index - split)
            lower = base + direction * index if index <= split else base
        else:
            upper = base + index if index <= split else base
            lower = base if index <= split else base + index - split
        centers = [(upper, -.5), (lower, 18.5)]
    else:
        edge_center = 13.0 if left_side else 3.0
        far_center = -100.0 if left_side else 100.0
        centers = [(far_center, -.5), (edge_center, 18.5)] if "far" in name else [(edge_center, -.5), (far_center, 18.5)]

    def half_capsule(cx: float, cy: float, rx: float, ry: float) -> str:
        """Trace un demi-disque prolongé jusqu'au corps extensible de la capsule."""
        if mirrored:
            return (f'M {cx} {cy-ry} A {rx} {ry} 0 0 1 {cx} {cy+ry} '
                    f'H -120 V {cy-ry} Z')
        return (f'M {cx} {cy-ry} A {rx} {ry} 0 0 0 {cx} {cy+ry} '
                f'H 150 V {cy-ry} Z')

    layers = [(14.2, 11.5, "#242424"), (13, 10.5, "#fff"), (11.7, 9.5, "#000"),
              (10.4, 8.5, "#fff"), (9.1, 7.5, "#b50000" if color == "red" else "#1985bc")]
    content = "".join(f'<path fill="{fill}" d="' + " ".join(half_capsule(cx, cy, rx, ry) for cx, cy in centers) + '"/>'
                      for rx, ry, fill in layers)
    for cx, cy in centers:
        for upper, ry, fill in ((True, 6.0, "#ce1102" if color == "red" else "#32a1d9"),
                                (False, 7.0, "#911601" if color == "red" else "#00689f")):
            end_y = cy - ry if upper else cy + ry
            start_x = cx + 7.8 if mirrored else cx - 7.8
            sweep = int(upper != mirrored)
            content += (f'<path fill="none" stroke="{fill}" stroke-width="1" '
                        f'd="M {start_x} {cy} A 7.8 {ry} 0 0 {sweep} {cx} {end_y} '
                        f'H {-120 if mirrored else 150}"/>')
    return svg_document(width, 19, content, f"Capsule {color} — {name}")


def build_capsules(game: Path, palette: np.ndarray, root: Path) -> dict:
    """Produit les 132 blocs et les deux profils, dans l'orientation du moteur."""
    inventory_path = root / "inventory" / "capsules.json"
    inventory = json.loads(inventory_path.read_text(encoding="utf-8"))
    source = next(path for path in game.iterdir() if path.name.lower() == "menubkg.dat")
    payload = source.read_bytes()
    if len(payload) != 37720:
        raise ValueError("MenuBkg.dat : disposition inconnue")
    mapping = np.arange(256, dtype=np.uint8)
    for original, remapped in [(193,245), (195,189), (196,190), (213,180), (214,187), (253,188), (192,189), (194,244)]:
        mapping[original] = remapped
    results = {}
    for color in ("red", "blue"):
        directory = root / "capsules" / color
        directory.mkdir(parents=True, exist_ok=True)
        items, sheet_items = [], []
        for block in inventory["blocks"]:
            width, height, offset, name = block["width"], block["height"], block["offset"], block["id"]
            indices = np.frombuffer(payload[offset:offset + width * height], dtype=np.uint8).reshape(height, width)[::-1]
            svg = capsule_svg(indices, palette, color, name)
            override = root / "overrides" / "capsules" / color / f"{name}.svg"
            if override.exists():
                svg = override.read_text(encoding="utf-8")
            (directory / f"{name}.svg").write_text(svg, encoding="utf-8")
            hd = render_svg(svg, width, height, EXPORT_SCALE)
            hd.save(directory / f"{name}.png")
            reference = palette_image(mapping[indices] if color == "blue" else indices, palette, True)
            reference_path = root / "references" / f"capsules_{color}" / f"{name}.png"
            reference_path.parent.mkdir(parents=True, exist_ok=True)
            reference.save(reference_path)
            block[f"{color}_status"] = "vectorized_pending_review"
            items.append({"id": name, "source_offset": offset, "logical_width": width, "logical_height": height,
                          "svg": f"capsules/{color}/{name}.svg", "png": f"capsules/{color}/{name}.png",
                          "atlas_image": render_svg(svg, width, height, ATLAS_SCALE)})
            sheet_items.append((f"{name} — original / SVG", reference, hd))
        fill_indices = np.frombuffer(payload[37696:37720], dtype=np.uint8)
        fill_rgb = palette[mapping[fill_indices] if color == "blue" else fill_indices]
        strips = "".join(f'<rect y="{index}" width="1" height="1" fill="#{red:02x}{green:02x}{blue:02x}"/>'
                         for index, (red, green, blue) in enumerate(fill_rgb))
        svg = svg_document(1, 24, strips, f"Profil de remplissage {color}")
        (directory / "fill.svg").write_text(svg, encoding="utf-8")
        render_svg(svg, 1, 24, EXPORT_SCALE).save(directory / "fill.png")
        inventory["fill"][f"{color}_status"] = "exported_exact_profile"
        results[color] = make_atlas(items, root, f"capsules_{color}")
        make_sheet(sheet_items, root / "previews" / f"capsules_{color}_comparison.png")
    save_json(inventory_path, inventory)
    print("Capsules : 132 SVG et PNG, deux profils", flush=True)
    return results


def validate(root: Path) -> dict:
    """Contrôle les livrables, leurs métriques et la présence de véritables tracés."""
    manifest = json.loads((root / "manifest.json").read_text(encoding="utf-8"))
    errors, counts = [], Counter()
    for section in manifest["fonts"].values():
        atlas = section["atlas"]
        image = Image.open(root / atlas["image"])
        if image.size != (atlas["width"], atlas["height"]):
            errors.append(atlas["image"])
        for entry in atlas["entries"]:
            counts["glyphs"] += 1
            for extension in ("svg", "png"):
                path = root / entry[extension]
                if not path.is_file():
                    errors.append(str(path))
            svg = (root / entry["svg"]).read_text(encoding="utf-8")
            ET.fromstring(svg)
            if "<image" in svg or "<text" in svg:
                errors.append(entry["svg"] + ": raster ou police externe")
            glyph = Image.open(root / entry["png"])
            if glyph.mode != "RGBA" or glyph.getchannel("A").getextrema()[0] != 0:
                errors.append(entry["png"] + ": alpha")
    for color, atlas in manifest["capsules"].items():
        for entry in atlas["entries"]:
            counts["capsule_blocks"] += 1
            ET.parse(root / entry["svg"])
            image = Image.open(root / entry["png"])
            if image.size != (entry["logical_width"] * EXPORT_SCALE, entry["logical_height"] * EXPORT_SCALE):
                errors.append(entry["png"] + ": dimensions")
    report = {"counts": dict(counts), "errors": errors, "visual_review": "pending",
              "note": "La validation technique ne vaut pas validation artistique."}
    save_json(root / "validation.json", report)
    if errors:
        raise ValueError("\n".join(errors))
    return report


def main() -> None:
    """Construit ou vérifie les livrables, sans modifier les fichiers originaux du jeu."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--game-dir", type=Path)
    parser.add_argument("--output", type=Path, default=Path("assets/hd_ui"))
    parser.add_argument("--validate-only", action="store_true")
    parser.add_argument("--font", help="Une seule police, par exemple red_lite")
    parser.add_argument("--code", type=lambda code: int(code, 0), help="Un seul code source, par exemple 0x42")
    parser.add_argument("--draft-batch", action="store_true", help="Préparation en lot, uniquement dans drafts/")
    args = parser.parse_args()
    root = args.output
    if args.validate_only:
        print(json.dumps(validate(root), indent=2))
        return
    if args.game_dir is None:
        parser.error("--game-dir est requis pour reconstruire les références")
    root.mkdir(parents=True, exist_ok=True)
    palette_path = next(path for path in args.game_dir.iterdir() if path.name.lower() == "sys.col")
    palette = np.frombuffer(palette_path.read_bytes()[8:776], dtype=np.uint8).reshape(256, 3)
    fonts = read_fonts(args.game_dir)
    if not args.draft_batch:
        if args.font is None or args.code is None:
            parser.error("Traitement unitaire : préciser --font et --code. Les lots sont réservés à --draft-batch.")
        current_path = root / "inventory" / "current_glyph.json"
        if current_path.exists():
            current = json.loads(current_path.read_text(encoding="utf-8"))
            if (current.get("status") == "pending_individual_review" and
                    (current["font"], current["source_code"]) != (args.font, args.code)):
                parser.error("Le glyphe en cours attend la validation utilisateur. Le corriger ou enregistrer sa validation avant de passer au suivant.")
        font = next((font for font in fonts if font["name"] == args.font), None)
        if font is None or args.code not in font["glyphs"]:
            parser.error("Police ou glyphe avec pixels introuvable")
        indices = font["glyphs"][args.code]
        baseline = next(font for font in fonts if font["name"] == "red_lite")
        geometry = baseline["glyphs"].get(args.code)
        if geometry is not None and geometry.shape != indices.shape:
            geometry = None
        stem = f"glyph_{args.code:04x}"
        svg, status = glyph_svg(indices, palette, args.font, args.code, geometry,
                               root / "overrides" / args.font / f"{stem}.svg")
        directory = root / "fonts" / args.font
        directory.mkdir(parents=True, exist_ok=True)
        target = directory / f"{stem}.svg"
        if target.exists() and args.font == "red_lite" and args.code == 65:
            print("A validé conservé ; aucune modification.")
            return
        target.write_text(svg, encoding="utf-8")
        height, width = indices.shape
        hd = render_svg(svg, width, height, 80)
        hd.save(target.with_suffix(".png"))
        original = palette_image(indices, palette, False)
        make_sheet([(f"0x{args.code:02X} — original / SVG", original, hd)],
                   root / "previews" / args.font / f"{stem}_comparison.png")
        from review_hd_glyph import review
        review_target = root / "reviews" / args.font / stem
        review_report = review(args.game_dir, args.font, args.code, target, review_target)
        save_json(root / "inventory" / "current_glyph.json", {
            "font": args.font, "source_code": args.code, "source_sha256": font["sha256"],
            "logical_width": width, "logical_height": height,
            "status": "pending_individual_review", "construction": status,
            "automatic_check": review_report["automatic_status"],
            "alerts": review_report["alerts"],
            "review_html": review_target.with_suffix(".html").relative_to(root).as_posix(),
            "review_png": review_target.with_suffix(".png").relative_to(root).as_posix(),
            "review_report": review_target.with_suffix(".json").relative_to(root).as_posix(),
            "svg": target.relative_to(root).as_posix(), "png": target.with_suffix(".png").relative_to(root).as_posix()})
        print(f"Un seul glyphe produit : {args.font}, code 0x{args.code:02X} ; validation individuelle en attente.")
        return
    # Un lot est une préparation, jamais une validation de la production.
    import shutil
    draft_root = root / "drafts"
    (draft_root / "inventory").mkdir(parents=True, exist_ok=True)
    shutil.copyfile(root / "inventory/capsules.json", draft_root / "inventory/capsules.json")
    root = draft_root
    font_manifests = build_fonts(fonts, palette, root)
    capsule_manifests = build_capsules(args.game_dir, palette, root)
    save_json(root / "manifest.json", {"format_version": 1, "export_scale": EXPORT_SCALE,
        "atlas_scale": ATLAS_SCALE, "tools": {name: version(name) for name in ("vtracer", "resvg-py", "Pillow", "numpy")},
        "palette": {"source": "SYS.COL", "sha256": hashlib.sha256(palette_path.read_bytes()).hexdigest()},
        "fonts": font_manifests, "capsules": capsule_manifests})
    save_json(root / "inventory" / "encoding.json", {"source": "game/text/ft_text.c, s_font_accents; à vérifier avant usage Unicode", "accents": ACCENTS})
    print(json.dumps(validate(root), indent=2))


if __name__ == "__main__":
    main()
