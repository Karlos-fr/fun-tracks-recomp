"""Plusieurs exemplaires du jeu sur ce PC : un hôte et un ou plusieurs invités (docs/NETWORK_PLAN.md).

Chacun joue son scénario du harnais (moteur logiciel par défaut, ou 3D avec --3d). Dans
tools/net/scenarios : host_race et guest_race passent par les commandes « 0 host [nom] » et
« 0 join 127.0.0.1 [nom] » ; lobby_host, lobby_guest_found (partie trouvée sur le réseau local) et
lobby_guest_address (adresse composée à la manette) passent par le salon des menus. --guest se
répète, un invité par scénario. Les images du harnais vont dans <sortie>/host et <sortie>/guestN.
Chaque invité joue sur une copie temporaire du jeu, comme un autre PC : le jeu garde ses réglages
(fun_win.btz) dans son dossier, et les exemplaires ne doivent pas se les échanger. La commande
« autopilot » ne convient qu'à l'hôte : chez un invité, une voiture de l'IA est conduite par l'hôte.

    python tools/net/net_games.py --game <dossier du jeu> --host <scénario> --guest <scénario>
        [--guest <scénario> ...] --output <dossier> [--3d] [--delay 1.0]
"""
from __future__ import annotations

import argparse
import os
import pathlib
import shutil
import subprocess
import sys
import tempfile
import time

ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tests" / "harness"))
import harness_script as hs  # noqa: E402


def launch(exe: pathlib.Path, game: pathlib.Path, scenario: pathlib.Path, output: pathlib.Path,
           is_3d: bool) -> subprocess.Popen:
    """Lance un exemplaire du jeu sur son scénario."""
    shutil.rmtree(output, ignore_errors=True)
    output.mkdir(parents=True)
    environment = dict(os.environ, __COMPAT_LAYER="DWM8And16BitMitigation",
                       FT_HARNESS_SCRIPT=str(scenario.resolve()), FT_HARNESS_OUTPUT=str(output))
    if is_3d:
        environment.update(FT_RENDER_ENGINE="webgpu", FT_RENDER_3D="1", FT_WINDOW_SIZE="1280x720",
                           FT_RENDER_SCREENSHOT=str(output / "shots"))
        (output / "shots").mkdir()
    return subprocess.Popen([str(exe)], cwd=game, env=environment)


def main() -> None:
    """Lance l'hôte, puis chaque invité, et les attend tous."""
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--game", type=pathlib.Path, required=True)
    parser.add_argument("--host", type=pathlib.Path, required=True)
    parser.add_argument("--guest", type=pathlib.Path, action="append", required=True)
    parser.add_argument("--output", type=pathlib.Path, required=True)
    parser.add_argument("--3d", dest="is_3d", action="store_true")
    parser.add_argument("--delay", type=float, default=1.0, help="secondes entre deux lancements")
    parser.add_argument("--exe", type=pathlib.Path,
                        default=ROOT / "build" / "windows-x86" / "Release" / "fun_tracks_recomp.exe")
    arguments = parser.parse_args()
    with hs.game_lock(), hs.fresh_saves(arguments.game), tempfile.TemporaryDirectory() as copy:
        games = []
        for number in range(1, len(arguments.guest) + 1):
            games.append(pathlib.Path(copy) / f"game{number}")
            shutil.copytree(arguments.game, games[-1])
        processes = [launch(arguments.exe, arguments.game, arguments.host, arguments.output / "host",
                            arguments.is_3d)]
        for number, (game, scenario) in enumerate(zip(games, arguments.guest), 1):
            time.sleep(arguments.delay)
            processes.append(launch(arguments.exe, game, scenario, arguments.output / f"guest{number}",
                                    arguments.is_3d))
        codes = [process.wait(timeout=3600) for process in processes]
    print("codes", codes)


if __name__ == "__main__":
    main()
