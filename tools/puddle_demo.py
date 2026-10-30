"""Capture la démo de flaques dans le moteur du jeu ; restaure sauvegardes et réglages."""
from __future__ import annotations

import argparse
import os
import shutil
from pathlib import Path
import subprocess
import sys
import time

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tests" / "harness"))
import harness_script as hs


def scenario(video: bool, night: bool) -> str:
    """Même parcours et mêmes instants de capture pour tous les modes."""
    source = (ROOT / "tests/render/snake_island.txt").read_text(encoding="utf-8")
    lines = [line for line in source.splitlines() if line and not line.startswith("#")
             and " image" not in line and int(line.split()[0]) < 1450]
    lines += ["0 option lighting dynamic", "0 option reflections full",
              "0 option weather rain", f"0 option time_of_day {'night' if night else 'day'}",
              "0 option weather_camera no", "0 option rain_ripples no",
              "0 option filtering smooth", "0 option mipmaps yes", "0 option relief yes",
              "0 option antialiasing msaa4", "0 option textures original"]
    ticks = range(840, 1400, 2) if video else (850, 950, 1100, 1250, 1380)
    lines += [f"{tick} image" for tick in ticks]
    lines += ["1420 end"]
    return "\n".join(sorted(lines, key=lambda line: int(line.split()[0]))) + "\n"


def main() -> int:
    """Lance les variantes demandées sous verrou, dans des processus séparés."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--game", type=Path, required=True)
    parser.add_argument("--exe", type=Path, default=ROOT / "build/windows-x64/Release/fun_tracks_recomp.exe")
    parser.add_argument("--output", type=Path, default=ROOT / "build/puddle_demo")
    parser.add_argument("--modes", nargs="+", choices=("before", "volume", "empty", "depth"),
                        default=["before", "volume", "empty", "depth"])
    parser.add_argument("--video", action="store_true")
    parser.add_argument("--night", action="store_true")
    parser.add_argument("--camera", help="FT_CAR_VIEWER, par exemple 0,180,12,2.5,0")
    parser.add_argument("--fill", type=float, default=0.90)
    args = parser.parse_args()
    game, output = args.game.resolve(), args.output.resolve()
    if not 0 <= args.fill <= 1:
        parser.error("--fill doit être entre 0 et 1")
    output.mkdir(parents=True, exist_ok=True)
    script = output / "scenario.txt"
    script.write_text(scenario(args.video, args.night), encoding="utf-8")
    # Figer le binaire pour toutes les variantes ; les builds restent possibles pendant la capture.
    binary = output / "fun_tracks_puddle_demo.exe"
    shutil.copy2(args.exe.resolve(), binary)
    for mode in args.modes:
        run = output / mode
        shots = run / "shots"
        shots.mkdir(parents=True, exist_ok=True)
        for capture in shots.glob("screen_*.bmp"):
            capture.unlink()
        (shots / "frames.txt").unlink(missing_ok=True)
        environment = dict(os.environ, FT_HARNESS_SCRIPT=str(script), FT_HARNESS_OUTPUT=str(run),
                           FT_RENDER_ENGINE="webgpu", FT_RENDER_3D="1", FT_WINDOW_SIZE="1280x720",
                           FT_RENDER_SCREENSHOT=str(shots), FT_RENDER_PUDDLE_DEMO=mode,
                           FT_RENDER_PUDDLE_FILL=str(args.fill), FT_CRASH_LOG=str(run / "crash.txt"),
                           __COMPAT_LAYER="DWM8And16BitMitigation")
        for key in ("FT_RENDER_SCREENSHOT_EVERY", "FT_CAR_VIEWER", "FT_RENDER_SSR_VIEW", "FT_RENDER_MATERIAL_VIEW"):
            environment.pop(key, None)
        if args.camera:
            environment["FT_CAR_VIEWER"] = args.camera
        started = time.monotonic()
        with hs.game_lock(), hs.fresh_saves(game):
            settings = game / "fun_tracks_recomp.ini"
            original = settings.read_bytes() if settings.exists() else None
            try:
                with (run / "game.log").open("w", encoding="utf-8") as log:
                    result = subprocess.run([str(binary)], cwd=game, env=environment,
                                            stdout=log, stderr=subprocess.STDOUT, timeout=300)
            finally:
                if original is None:
                    settings.unlink(missing_ok=True)
                else:
                    settings.write_bytes(original)
        captures = list(shots.glob("screen_*.bmp"))
        print(f"{mode}: {len(captures)} captures, {time.monotonic() - started:.1f}s, code {result.returncode}", flush=True)
        if result.returncode != 0 or not captures:
            print((run / "game.log").read_text(encoding="utf-8", errors="replace")[-6000:])
            return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
