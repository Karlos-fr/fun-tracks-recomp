"""Banc d'essai du rendu 3D (docs/RECOMP_LAYER_PLAN.md, étape 0).

Rejoue les scénarios de tests/render avec le moteur WebGPU en 3D, en écran large, et compare les
captures d'écran (commande « image » des scénarios) à des références prises sur ce poste ; puis, au
choix, enchaîne des courses (course, QUIT, autre course) pour chercher un plantage.

usage :
  python tests/render/render_check.py --game <dossier du jeu> [--recomp <exe>]
         [--update] [--only <scénario>] [--stress <n>]

Références et résultats : build/render_check/ (jamais versionnés : ce sont des images du jeu).
--update prend les captures comme nouvelles références (écart voulu, à dire dans le commit).
Code de sortie : 0 si toutes les captures sont égales à leur référence et qu'aucune partie n'a planté.
"""
from __future__ import annotations

import argparse
import os
import pathlib
import shutil
import struct
import subprocess
import sys

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(ROOT / "tests" / "harness"))
import harness_script as hs  # noqa: E402

DEFAULT_RECOMP = ROOT / "build" / "windows-x86" / "Release" / "fun_tracks_recomp.exe"
WORK = ROOT / "build" / "render_check"
WINDOW_SIZE = "1280x720"


def run_game(exe: pathlib.Path, scenario: pathlib.Path, game: pathlib.Path, output: pathlib.Path,
             screenshots: pathlib.Path | None) -> tuple[int, str]:
    """Joue un scénario en 3D ; rend le code de sortie et le journal de plantage (vide sinon)."""
    output.mkdir(parents=True, exist_ok=True)
    crash_log = output / "crash.txt"
    crash_log.unlink(missing_ok=True)
    environment = dict(os.environ, __COMPAT_LAYER="DWM8And16BitMitigation",
                       FT_HARNESS_SCRIPT=str(scenario), FT_HARNESS_OUTPUT=str(output),
                       FT_RENDER_ENGINE="webgpu", FT_RENDER_3D="1", FT_WINDOW_SIZE=WINDOW_SIZE,
                       FT_CRASH_LOG=str(crash_log))
    environment.pop("FT_RENDER_SCREENSHOT_EVERY", None)
    if screenshots is not None:
        shutil.rmtree(screenshots, ignore_errors=True)
        screenshots.mkdir(parents=True)
        environment["FT_RENDER_SCREENSHOT"] = str(screenshots)
    else:
        environment.pop("FT_RENDER_SCREENSHOT", None)
    with hs.game_lock(), hs.fresh_saves(game):
        result = subprocess.run([str(exe)], cwd=game, env=environment, timeout=3600)
    log = crash_log.read_text(encoding="utf-8", errors="replace") if crash_log.is_file() else ""
    return result.returncode, log


def read_bmp(path: pathlib.Path) -> tuple[int, int, bytes]:
    """BMP 24 bits écrit par le moteur WebGPU : largeur, hauteur, lignes de haut en bas (BGR)."""
    data = path.read_bytes()
    offset = struct.unpack_from("<I", data, 10)[0]
    width, height = struct.unpack_from("<ii", data, 18)
    row_bytes = (width * 3 + 3) & ~3
    rows = [data[offset + y * row_bytes: offset + y * row_bytes + width * 3] for y in range(height)]
    return width, height, b"".join(reversed(rows))


def write_bmp(path: pathlib.Path, width: int, height: int, pixels: bytes) -> None:
    """Écrit une image BMP 24 bits (pixels BGR ligne après ligne, du haut vers le bas)."""
    row_bytes = (width * 3 + 3) & ~3
    padding = b"\0" * (row_bytes - width * 3)
    body = b"".join(pixels[y * width * 3:(y + 1) * width * 3] + padding for y in reversed(range(height)))
    header = struct.pack("<2sIHHI", b"BM", 54 + len(body), 0, 0, 54)
    info = struct.pack("<IiiHHIIiiII", 40, width, height, 1, 24, 0, len(body), 0, 0, 0, 0)
    path.write_bytes(header + info + body)


def compare(capture: pathlib.Path, reference: pathlib.Path, difference: pathlib.Path) -> str | None:
    """None si les deux images sont égales ; sinon une ligne de résumé et une image des écarts."""
    width, height, a = read_bmp(capture)
    ref_width, ref_height, b = read_bmp(reference)
    if (width, height) != (ref_width, ref_height):
        return f"taille {width}x{height} au lieu de {ref_width}x{ref_height}"
    if a == b:
        return None
    changed = 0
    total = 0
    marks = bytearray(len(a))
    for index in range(0, len(a), 3):
        delta = max(abs(a[index + c] - b[index + c]) for c in range(3))
        if delta:
            changed += 1
            total += delta
            marks[index + 2] = 255
        else:
            grey = (a[index] + a[index + 1] + a[index + 2]) // 9
            marks[index:index + 3] = bytes((grey, grey, grey))
    write_bmp(difference, width, height, bytes(marks))
    return f"{changed * 100.0 / (width * height):.3f} % des pixels, écart moyen {total / changed:.1f}"


def check_scenario(scenario: pathlib.Path, args: argparse.Namespace) -> bool:
    """Joue un scénario et compare ses captures aux références (ou les prend avec --update) ;
    rend True si toutes sont égales et que le jeu ne s'est pas arrêté sur une erreur."""
    name = scenario.stem
    output = WORK / "runs" / name
    shots = output / "shots"
    code, crash = run_game(args.recomp, scenario, args.game, output, shots)
    if code != 0:
        print(f"{name} : PLANTAGE (code {code})\n{crash}")
        return False
    captures = sorted(shots.glob("screen_*.bmp"))
    expected = sum(1 for line in scenario.read_text(encoding="utf-8").splitlines()
                   if line.split()[1:2] == ["image"])
    if len(captures) != expected:
        print(f"{name} : {len(captures)} captures au lieu de {expected}")
        return False
    references = WORK / "refs" / name
    if args.update:
        shutil.rmtree(references, ignore_errors=True)
        references.mkdir(parents=True)
        for index, capture in enumerate(captures):
            shutil.copyfile(capture, references / f"{index:02d}.bmp")
        print(f"{name} : {len(captures)} références prises")
        return True
    ok = True
    for index, capture in enumerate(captures):
        reference = references / f"{index:02d}.bmp"
        if not reference.is_file():
            print(f"{name} #{index:02d} : pas de référence (lancer avec --update)")
            ok = False
            continue
        difference = output / f"diff_{index:02d}.bmp"
        difference.unlink(missing_ok=True)
        result = compare(capture, reference, difference)
        if result is not None:
            print(f"{name} #{index:02d} ({capture.name}) : {result} -> {difference}")
            ok = False
    if ok:
        print(f"{name} : {len(captures)} captures égales")
    return ok


def stress_scenario(run: int) -> str:
    """Course sur un circuit, QUIT, puis course sur un autre : instants et circuits variés."""
    lines = ["0 unlock", "0 autopilot", "0 language en"]

    def key(tick: int, name: str) -> None:
        """Ajoute l'appui d'une touche au tick donné et son relâchement quatre ticks plus tard."""
        lines.extend([f"{tick} press {name}", f"{tick + 4} release {name}"])

    for tick in (250, 340, 410, 480, 560):
        key(tick, "RETURN")
    key(445, "DOWN")
    tick = 600
    for _ in range(run % 7):
        key(tick, "DOWN")
        tick += 35
    key(tick + 30, "RETURN")
    quit_tick = 1700 + (run * 37) % 300
    for offset, name in ((0, "ESCAPE"), (40, "DOWN"), (60, "DOWN"), (90, "RETURN"), (130, "Y"),
                         (400, "RETURN"), (470, "RETURN"), (540, "RETURN")):
        key(quit_tick + offset, name)
    tick = quit_tick + 580
    for _ in range((run * 3) % 7):
        key(tick, "UP")
        tick += 35
    key(tick + 30, "RETURN")
    lines.append(f"{tick + 500} end")
    return "\n".join(sorted(lines, key=lambda line: int(line.split()[0]))) + "\n"


def stress(count: int, args: argparse.Namespace) -> bool:
    """Joue count enchaînements (course, QUIT, autre course) ; rend True si aucun n'a planté."""
    output = WORK / "stress"
    output.mkdir(parents=True, exist_ok=True)
    crashes = 0
    for run in range(count):
        scenario = output / f"stress_{run:03d}.txt"
        scenario.write_text(stress_scenario(run), encoding="utf-8")
        code, crash = run_game(args.recomp, scenario, args.game, output / f"run_{run:03d}", None)
        if code != 0:
            crashes += 1
            print(f"enchaînement {run} : PLANTAGE (code {code})\n{crash}")
    print(f"enchaînements : {count - crashes} sur {count} sans plantage")
    return crashes == 0


def main() -> int:
    """Lit les arguments, joue le banc et les enchaînements demandés ; rend 0 si tout passe."""
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--game", type=pathlib.Path, required=True)
    parser.add_argument("--recomp", type=pathlib.Path, default=DEFAULT_RECOMP)
    parser.add_argument("--update", action="store_true")
    parser.add_argument("--only")
    parser.add_argument("--stress", type=int, default=0)
    args = parser.parse_args()
    ok = True
    for scenario in sorted(HERE.glob("*.txt")):
        if args.only is None or scenario.stem == args.only:
            ok = check_scenario(scenario, args) and ok
    if args.stress > 0:
        ok = stress(args.stress, args) and ok
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
