"""Grilles de départ de l'original 3dfx et de la recomp, côte à côte (docs/3DFX_PLAN.md).

Course simple sur chaque circuit demandé, voiture par défaut : l'original est piloté au clavier
(original_driver.py, depuis une copie du dossier du jeu), la recomp par un scénario du banc de rendu
en 3D, 4:3. La grille, pendant le compte à rebours, est la même scène des deux côtés. Les images
vont dans build/3dfx/grids (hors du dépôt) : original, recomp, et les deux côte à côte.

    python tools/3dfx/compare_grids.py --game <dossier du jeu> --copy <copie pour l'original>
        [--tracks 0 1 2] [--options "eclairage dynamique" ...] [--name essai]
"""
from __future__ import annotations

import argparse
import pathlib
import shutil
import struct
import sys

from PIL import Image

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(ROOT / "tests" / "render"))
sys.path.insert(0, str(HERE))
import original_driver  # noqa: E402
import render_check  # noqa: E402

#: Noms des circuits, dans l'ordre de la page des circuits.
TRACKS = ["moosejaw_falls", "gold_rush", "snake_island", "lost_ruins", "yodel_peaks", "cape_thor", "tokyo_bullet"]
#: Taille de l'écran de l'original 3dfx (640 × 400) ; hauteur commune des images comparées.
SIZE = (640, 400)


#: fun_win.btz : choix courant de chaque page de menu (FtSettings.menu_option_values, docs du jeu :
#: game/settings/settings_file.h), et rangs des pages du mode de jeu et des circuits.
MENU_VALUES_OFFSET = 0x507
MODE_PAGE = 3
TRACK_PAGE = 6
#: Entrées des pages : quatre modes, sept circuits ; COURSE UNIQUE est le deuxième mode.
MODE_COUNT = 4
SINGLE_RACE = 1


def saved_choice(game: pathlib.Path, page: int) -> int:
    """Choix enregistré d'une page de menu dans la sauvegarde du jeu (l'original la reprend)."""
    data = (game / "fun_win.btz").read_bytes()
    return struct.unpack_from("<i", data, MENU_VALUES_OFFSET + 4 * page)[0]


def presses(start: int, target: int, count: int) -> list[str]:
    """Appuis sur Bas d'une entrée à une autre (les listes de l'original bouclent)."""
    return ["1 touche DOWN"] * ((target - start) % count)


def original_program(track: int, game: pathlib.Path) -> list[str]:
    """Programme de l'original : titre, JEU EN SOLO, COURSE UNIQUE, voiture, circuit, grille. Les pages
    reprennent le choix enregistré dans fun_win.btz ; chacune ignore les touches pendant sa transition
    d'entrée : trois secondes avant d'y appuyer."""
    lines = ["6 touche ESCAPE", "3 touche ESCAPE", "3 touche RETURN", "2 image page_mode_before"]
    lines += presses(saved_choice(game, MODE_PAGE), SINGLE_RACE, MODE_COUNT)
    lines += ["1 image page_mode", "0.5 touche RETURN", "3 touche RETURN", "3 image page_track_before"]
    lines += presses(saved_choice(game, TRACK_PAGE), track, len(TRACKS))
    # Le chargement dure quelques secondes ; la grille reste à l'arrêt pendant le compte à rebours.
    lines += ["1 image page_track", "0.5 touche RETURN", "4.0 image grid_a", "0.5 image grid_b",
              "0.5 image grid_c", "0.5 fin"]
    return lines


def recomp_scenario(track: int, options: list[str]) -> str:
    """Scénario du banc : le même parcours des menus, puis la grille."""
    lines = ["# compare_grids.py : grille de départ", "0 language fr", "0 option format 4:3"]
    # Circuits bonus ouverts, comme la sauvegarde de la copie de l'original (original_driver).
    lines += ["0 unlock"]
    lines += [f"0 option {option}" for option in options]
    lines += ["250 press RETURN", "254 release RETURN", "340 press RETURN", "344 release RETURN",
              "410 press RETURN", "414 release RETURN", "445 press DOWN", "449 release DOWN",
              "480 press RETURN", "484 release RETURN", "560 press RETURN", "564 release RETURN"]
    for index in range(track):
        lines += [f"{600 + 35 * index} press DOWN", f"{604 + 35 * index} release DOWN"]
    start = 600 + 35 * track + 65
    lines += [f"{start} press RETURN", f"{start + 4} release RETURN"]
    # Après l'ouverture en cercle, pendant le compte à rebours.
    lines += [f"{start + offset} image" for offset in (110, 120, 130)]
    lines += [f"{start + 133} end"]
    return "\n".join(lines) + "\n"


def visible_part(path: pathlib.Path) -> Image.Image:
    """L'image sans ses bandes noires (format 4:3 dans une fenêtre large), à la hauteur commune."""
    image = Image.open(path).convert("RGB")
    box = image.convert("L").point(lambda value: 255 if value > 8 else 0).getbbox() or (0, 0, *image.size)
    image = image.crop(box)
    return image.resize((round(image.width * SIZE[1] / image.height), SIZE[1]))


def side_by_side(left: pathlib.Path, right: pathlib.Path, output: pathlib.Path) -> None:
    """Pose les deux images à la même hauteur, chacune dans ses proportions, côte à côte."""
    images = [visible_part(path) for path in (left, right)]
    sheet = Image.new("RGB", (images[0].width + images[1].width + 8, SIZE[1]), (32, 32, 32))
    sheet.paste(images[0], (0, 0))
    sheet.paste(images[1], (images[0].width + 8, 0))
    sheet.save(output)


def main() -> None:
    """Capture les grilles demandées des deux côtés et les compose."""
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--game", type=pathlib.Path, required=True, help="dossier du jeu (recomp)")
    parser.add_argument("--copy", type=pathlib.Path, required=True, help="copie du dossier du jeu (original)")
    parser.add_argument("--tracks", type=int, nargs="*", default=list(range(len(TRACKS))))
    parser.add_argument("--options", nargs="*", default=[], help="réglages de la recomp (« eclairage dynamique »)")
    parser.add_argument("--name", default="base", help="nom de la série côté recomp")
    parser.add_argument("--skip-original", action="store_true", help="garder les images de l'original")
    parser.add_argument("--skip-recomp", action="store_true", help="garder les images de la recomp")
    arguments = parser.parse_args()
    exe = ROOT / "build" / "windows-x86" / "Release" / "fun_tracks_recomp.exe"
    for track in arguments.tracks:
        folder = ROOT / "build" / "3dfx" / "grids" / TRACKS[track]
        folder.mkdir(parents=True, exist_ok=True)
        if not arguments.skip_original:
            for attempt in range(2):
                try:
                    original_driver.run(arguments.copy, original_program(track, arguments.game), folder / "original",
                                        arguments.game, unlocked=True)
                    break
                except SystemExit as error:
                    print(TRACKS[track], ": nouvel essai de l'original :", error)
        work = folder / f"recomp_{arguments.name}"
        if arguments.skip_recomp:
            shots = sorted((work / "shots").glob("screen_*.bmp"))
            side_by_side(folder / "original" / "grid_a.png", shots[0], folder / f"compare_{arguments.name}.png")
            continue
        shutil.rmtree(work, ignore_errors=True)
        work.mkdir()
        scenario = work / "scenario.txt"
        scenario.write_text(recomp_scenario(track, arguments.options), encoding="utf-8")
        code, log = render_check.run_game(exe, scenario, arguments.game, work, work / "shots")
        shots = sorted((work / "shots").glob("screen_*.bmp"))
        if code != 0 or not shots:
            raise SystemExit(f"{TRACKS[track]} : la recomp a échoué (code {code}) {log[:200]}")
        side_by_side(folder / "original" / "grid_a.png", shots[0], folder / f"compare_{arguments.name}.png")
        print(TRACKS[track], "->", folder / f"compare_{arguments.name}.png")


if __name__ == "__main__":
    main()
