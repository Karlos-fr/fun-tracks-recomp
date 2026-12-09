"""Contrôle aller-retour HD → résolution native → pixels originaux.

Origine : aucune ; ajout de la recomp. Le fond vient du profil de capsule,
jamais du glyphe cible. Une égalité exacte est déclarée uniquement lorsque
tous les pixels RGB sont identiques après le rendu défini dans le rapport.
"""

from __future__ import annotations

import argparse
import io
import json
from pathlib import Path
import struct
import xml.etree.ElementTree as ET

import numpy as np
from PIL import Image, ImageDraw
import resvg_py

NATIVE_SCALE = 32
MENU_BACKGROUND_OFFSET = 37696
TEXT_OFFSET_IN_FILL = 4


def load_reference(game: Path, font: str, code: int) -> tuple[Image.Image, Image.Image, np.ndarray]:
    """Charge le bitmap cible et le fond indépendant issu du profil de capsule."""
    path = next(path for path in game.rglob("*") if path.suffix.lower() == ".lft" and path.stem.lower() == font)
    payload = path.read_bytes()
    glyph = code - 32
    if not 0 <= glyph < 224:
        raise ValueError("Code source hors des tables LFT")
    width = struct.unpack_from("<h", payload, 1676 + glyph * 2)[0]
    height = struct.unpack_from("<H", payload, 10)[0]
    offset = struct.unpack_from("<i", payload, 12 + glyph * 4)[0]
    if width <= 0 or offset < 0:
        raise ValueError("Glyphe absent ou sans pixels")
    palette_path = next(path for path in game.iterdir() if path.name.lower() == "sys.col")
    palette = np.frombuffer(palette_path.read_bytes()[8:776], dtype=np.uint8).reshape(256, 3)
    indices = np.frombuffer(payload[2124 + offset:2124 + offset + width * height], dtype=np.uint8).reshape(height, width)
    reference = Image.fromarray(palette[indices])
    if not font.startswith(("red_", "blue")) or height != 15:
        raise ValueError("Le fond automatique est défini pour les six variantes des capsules ; fournir un contrat adapté pour les autres polices.")
    background_path = next(path for path in game.iterdir() if path.name.lower() == "menubkg.dat")
    profile = np.frombuffer(background_path.read_bytes()[MENU_BACKGROUND_OFFSET:MENU_BACKGROUND_OFFSET + 24], dtype=np.uint8)
    rows = profile[TEXT_OFFSET_IN_FILL:TEXT_OFFSET_IN_FILL + height].copy()
    if font.startswith("blue"):
        remap = {193:245, 195:189, 196:190, 213:180, 214:187, 253:188, 192:189, 194:244}
        rows = np.array([remap.get(int(index), int(index)) for index in rows], dtype=np.uint8)
    background = Image.fromarray(np.repeat(palette[rows, None, :], width, axis=1))
    return reference, background, palette


def quantize_palette(rgb: np.ndarray, palette: np.ndarray) -> np.ndarray:
    """Applique la même recherche de couleur pour tous les pixels, sans consulter la cible."""
    flat = rgb.reshape(-1, 3).astype(np.int32)
    colors = palette.astype(np.int32)
    distances = ((flat[:, None] - colors[None]) ** 2).sum(axis=2)
    return palette[distances.argmin(axis=1)].reshape(rgb.shape)


def render_native_float(svg: str, background: Image.Image, scale: int = NATIVE_SCALE) -> tuple[np.ndarray, Image.Image]:
    """Compose et moyenne en flottants pour éviter les arrondis intermédiaires par axe."""
    width, height = background.size
    view_box = [float(value) for value in ET.fromstring(svg).attrib.get("viewBox", "").split()]
    if view_box != [0, 0, width, height]:
        raise ValueError("La cellule SVG doit correspondre exactement à celle de l'original")
    hd = Image.open(io.BytesIO(resvg_py.svg_to_bytes(
        svg_string=svg, width=width * scale, height=height * scale))).convert("RGBA")
    rgba = np.asarray(hd).astype(float)
    alpha = rgba[:, :, 3:4] / 255
    base = np.asarray(background.resize(hd.size, Image.Resampling.NEAREST)).astype(float)
    canvas = rgba[:, :, :3] * alpha + base * (1 - alpha)
    native = canvas.reshape(height, scale, width, scale, 3).mean(axis=(1, 3))
    return native, hd


def render_native(svg: str, background: Image.Image, scale: int = NATIVE_SCALE) -> tuple[np.ndarray, Image.Image]:
    """Réduit par surface, puis arrondit une seule fois les canaux natifs à huit bits."""
    native, hd = render_native_float(svg, background, scale)
    return np.clip(np.floor(native + .5), 0, 255).astype(np.uint8), hd


def compare_rgb(reference: np.ndarray, candidate: np.ndarray) -> dict:
    """Compte chaque pixel et canal différent ; aucune tolérance ne transforme un écart en zéro."""
    if reference.shape != candidate.shape:
        raise ValueError("Les deux images doivent avoir exactement les mêmes dimensions")
    difference = candidate.astype(np.int32) - reference.astype(np.int32)
    changed = np.any(difference != 0, axis=2)
    return {"exact_match": not bool(changed.any()), "different_pixels": int(changed.sum()),
            "total_pixels": int(changed.size), "different_channels": int(np.count_nonzero(difference)),
            "rgb_mae": float(np.abs(difference).mean()), "rgb_mse": float((difference ** 2).mean()),
            "max_channel_error": int(np.abs(difference).max())}


def evaluate(svg: str, reference: Image.Image, background: Image.Image, palette: np.ndarray,
             scale: int = NATIVE_SCALE) -> tuple[dict, np.ndarray, np.ndarray, Image.Image]:
    """Évalue le rendu brut et le rendu quantifié ; les deux résultats restent distincts."""
    native, hd = render_native(svg, background, scale)
    quantized = quantize_palette(native, palette)
    report = {"raw_rgb": compare_rgb(np.asarray(reference), native),
              "palette_rgb": compare_rgb(np.asarray(reference), quantized),
              "contract": {"hd_scale": scale, "reduction": "moyenne surfacique en flottants, arrondi unique à 8 bits",
                           "alpha": "composition sRGB avant réduction", "background": "MenuBkg.dat, profil de remplissage, lignes 4 à 18",
                           "quantization": "palette SYS.COL, distance RGB euclidienne ; aucune donnée de la cible",
                           "alignment": "cellule originale sans recalage ni recadrage"},
              "approval": "pending_user_validation"}
    return report, native, quantized, hd


def save_comparison(target: Path, report: dict, reference: Image.Image, native: np.ndarray,
                    quantized: np.ndarray, hd: Image.Image) -> None:
    """Enregistre la preuve visuelle et numérique, sans modifier la source SVG."""
    target.parent.mkdir(parents=True, exist_ok=True)
    target.with_suffix(".json").write_text(json.dumps(report, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    reference.save(target.with_name(target.name + "_reference.png"))
    Image.fromarray(native).save(target.with_name(target.name + "_native.png"))
    Image.fromarray(quantized).save(target.with_name(target.name + "_native_palette.png"))
    hd.save(target.with_name(target.name + "_hd.png"))
    difference = np.abs(native.astype(int) - np.asarray(reference).astype(int))
    heat = np.zeros_like(native)
    heat[:, :, 0] = np.minimum(255, difference.max(axis=2) * 4)
    heat[:, :, 1] = np.where(difference.max(axis=2) == 0, 100, 0)
    width, height = reference.size
    scale, title_height = 32, 40
    board = Image.new("RGB", (width * scale * 3, height * scale + title_height), "#20212a")
    draw = ImageDraw.Draw(board)
    for index, (title, image) in enumerate((("Original", reference), ("HD reduit : rendu brut", Image.fromarray(native)),
                                            ("Ecarts : rouge / egal : vert", Image.fromarray(heat)))):
        x = index * width * scale
        draw.text((x + 8, 12), title, fill="white")
        board.paste(image.resize((width * scale, height * scale), Image.Resampling.NEAREST), (x, title_height))
    board.save(target.with_suffix(".png"))


def main() -> None:
    """Expose la comparaison exacte pour un seul glyphe et une seule proposition HD."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--game-dir", type=Path, required=True)
    parser.add_argument("--font", required=True)
    parser.add_argument("--code", type=lambda value: int(value, 0), required=True)
    parser.add_argument("--svg", type=Path)
    parser.add_argument("--output", type=Path)
    parser.add_argument("--scale", type=int, default=NATIVE_SCALE)
    args = parser.parse_args()
    if args.scale < 2 or args.scale > 128:
        parser.error("Le facteur HD doit être compris entre 2 et 128")
    stem = f"glyph_{args.code:04x}"
    svg_path = args.svg or Path("assets/hd_ui/fonts") / args.font / (stem + ".svg")
    target = args.output or Path("assets/hd_ui/roundtrip") / args.font / stem
    reference, background, palette = load_reference(args.game_dir, args.font, args.code)
    report, native, quantized, hd = evaluate(svg_path.read_text(encoding="utf-8"), reference, background, palette, args.scale)
    report.update({"font": args.font, "code": args.code, "svg": svg_path.as_posix()})
    save_comparison(target, report, reference, native, quantized, hd)
    print(json.dumps({"raw_rgb": report["raw_rgb"], "palette_rgb": report["palette_rgb"]}, indent=2))


if __name__ == "__main__":
    main()
