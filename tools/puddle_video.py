"""Monte deux captures du harnais en vidéo comparative synchronisée.

Usage : python tools/puddle_video.py --before <captures> --after <captures>
        --output <comparatif.mp4> [--crop x,y,largeur,hauteur]

Les dossiers doivent contenir les BMP et frames.txt produits par le moteur. La
durée suit l'horloge du jeu, indépendamment du temps passé à calculer les images.
Dépendances : Pillow, ffmpeg dans PATH.
"""

from __future__ import annotations

import argparse
import bisect
import math
from pathlib import Path
import shutil
import subprocess

from PIL import Image, ImageDraw, ImageFont


PANEL_SIZE = (960, 540)
HEADER_HEIGHT = 72
FOOTER_HEIGHT = 44


def read_frames(directory: Path) -> list[tuple[int, Path]]:
    """Lit les captures existantes dans l'ordre de l'horloge en millisecondes."""
    frames = []
    for line in (directory / "frames.txt").read_text(encoding="utf-8").splitlines():
        frame, clock = map(int, line.split())
        path = directory / f"screen_{frame:06d}.bmp"
        if not path.is_file():
            raise ValueError(f"Capture absente : {path}")
        frames.append((clock, path))
    if len(frames) < 2:
        raise ValueError(f"Au moins deux captures sont nécessaires : {directory}")
    if any(a[0] >= b[0] for a, b in zip(frames, frames[1:])):
        raise ValueError(f"Horloge non strictement croissante : {directory}")
    return frames


def load_font(size: int) -> ImageFont.FreeTypeFont | ImageFont.ImageFont:
    """Charge une police lisible, avec repli sur la police de Pillow."""
    for name in ("C:/Windows/Fonts/arial.ttf", "DejaVuSans.ttf"):
        try:
            return ImageFont.truetype(name, size)
        except OSError:
            pass
    return ImageFont.load_default(size=size)


def make_layout(caption: str, before_label: str, after_label: str) -> Image.Image:
    """Prépare les légendes hors des images du jeu."""
    width = PANEL_SIZE[0] * 2
    height = HEADER_HEIGHT + PANEL_SIZE[1] + FOOTER_HEIGHT
    layout = Image.new("RGB", (width, height), (14, 19, 26))
    draw = ImageDraw.Draw(layout)
    for x, label, color in ((24, before_label, (214, 220, 229)),
                            (PANEL_SIZE[0] + 24, after_label, (97, 213, 243))):
        draw.text((x, 20), label, font=load_font(28), fill=color)
    draw.text((24, HEADER_HEIGHT + PANEL_SIZE[1] + 10), caption,
              font=load_font(20), fill=(187, 197, 209))
    return layout


def load_panel(path: Path, crop: tuple[int, int, int, int] | None) -> Image.Image:
    """Charge une capture et applique le même cadrage aux deux côtés."""
    with Image.open(path) as source:
        image = source.convert("RGB")
    if crop is not None:
        x, y, width, height = crop
        if min(x, y) < 0 or min(width, height) <= 0 or x + width > image.width or y + height > image.height:
            raise ValueError(f"Recadrage hors de l'image : {path}")
        image = image.crop((x, y, x + width, y + height))
    ratio = min(PANEL_SIZE[0] / image.width, PANEL_SIZE[1] / image.height)
    resized = image.resize((round(image.width * ratio), round(image.height * ratio)), Image.Resampling.LANCZOS)
    panel = Image.new("RGB", PANEL_SIZE, (0, 0, 0))
    panel.paste(resized, ((PANEL_SIZE[0] - resized.width) // 2, (PANEL_SIZE[1] - resized.height) // 2))
    return panel


def main() -> None:
    """Vérifie la synchronisation et encode le comparatif avec FFmpeg."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--before", required=True, type=Path)
    parser.add_argument("--after", required=True, type=Path)
    parser.add_argument("--output", required=True, type=Path)
    parser.add_argument("--fps", type=int, default=30)
    parser.add_argument("--crop", help="x,y,largeur,hauteur dans les captures originales")
    parser.add_argument("--start", type=float, default=0, help="Début en secondes après la première capture")
    parser.add_argument("--duration", type=float, help="Durée maximale du passage en secondes")
    parser.add_argument("--before-label", default="AVANT · rendu actuel")
    parser.add_argument("--after-label", default="APRÈS · eau avec profondeur")
    parser.add_argument("--caption", default="Même parcours · même caméra · même horloge de simulation")
    args = parser.parse_args()
    ffmpeg = shutil.which("ffmpeg")
    if ffmpeg is None:
        parser.error("ffmpeg doit être installé et présent dans PATH")
    if not 1 <= args.fps <= 120:
        parser.error("--fps doit être compris entre 1 et 120")
    if not math.isfinite(args.start) or args.start < 0:
        parser.error("--start doit être positif ou nul")
    if args.duration is not None and (not math.isfinite(args.duration) or args.duration <= 0):
        parser.error("--duration doit être strictement positif")
    try:
        crop = tuple(map(int, args.crop.split(","))) if args.crop else None
        if crop is not None and len(crop) != 4:
            raise ValueError("--crop attend quatre entiers")
        before = read_frames(args.before)
        after = read_frames(args.after)
        clocks = [frame[0] for frame in before]
        if clocks != [frame[0] for frame in after]:
            raise ValueError("Les deux séquences ne partagent pas exactement les mêmes instants")
        first_before = load_panel(before[0][1], crop)
        first_after = load_panel(after[0][1], crop)
    except (OSError, ValueError) as error:
        parser.error(str(error))
    layout = make_layout(args.caption, args.before_label, args.after_label)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    final_step_ms = clocks[-1] - clocks[-2]
    start_clock = clocks[0] + args.start * 1000
    duration_ms = clocks[-1] + final_step_ms - start_clock
    if args.duration is not None:
        duration_ms = min(duration_ms, args.duration * 1000)
    if duration_ms <= 0:
        parser.error("Le début demandé dépasse la durée des captures")
    frame_count = math.ceil(duration_ms * args.fps / 1000)
    command = [ffmpeg, "-hide_banner", "-loglevel", "error", "-y", "-f", "rawvideo",
               "-pixel_format", "rgb24", "-video_size", f"{layout.width}x{layout.height}",
               "-framerate", str(args.fps), "-i", "pipe:0", "-an", "-c:v", "libx264",
               "-preset", "medium", "-crf", "18", "-pix_fmt", "yuv420p", "-movflags",
               "+faststart", str(args.output)]
    process = subprocess.Popen(command, stdin=subprocess.PIPE)
    previous_index = -1
    panels = (first_before, first_after)
    try:
        for frame in range(frame_count):
            clock = start_clock + frame * 1000 / args.fps
            index = max(0, bisect.bisect_right(clocks, clock) - 1)
            if index != previous_index:
                panels = (load_panel(before[index][1], crop), load_panel(after[index][1], crop))
                previous_index = index
            canvas = layout.copy()
            canvas.paste(panels[0], (0, HEADER_HEIGHT))
            canvas.paste(panels[1], (PANEL_SIZE[0], HEADER_HEIGHT))
            process.stdin.write(canvas.tobytes())
    except BaseException:
        process.stdin.close()
        process.wait()
        raise
    process.stdin.close()
    if process.wait() != 0:
        raise SystemExit("Échec de l'encodage FFmpeg")
    print(f"{args.output} : {frame_count} images, {duration_ms / 1000:.2f} s, synchronisation vérifiée")


if __name__ == "__main__":
    main()
