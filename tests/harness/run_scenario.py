"""Joue un scénario sur la recomp (harnais intégré) et, au choix, sur l'EXE oracle, puis compare.

usage :
  python run_scenario.py <scénario> --game <dossier du jeu> --output <dossier>
         [--recomp <fun_tracks_recomp.exe>] [--oracle <exe> [--oracle-map <fichier.map>]]
         [--baseline <trace.txt>]

Dans <dossier> : recomp/ (trace et images de la recomp), oracle/ (celles de l'oracle).
--baseline compare la trace de la recomp à une trace de référence de la recomp (non-régression
exacte) ; --oracle la compare à l'oracle (EXE du decomp), écarts flottants signalés à part.
Code de sortie : 0 si toutes les comparaisons demandées concordent.
"""
from __future__ import annotations

import argparse
import os
import pathlib
import subprocess
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import harness_script as hs  # noqa: E402

HERE = pathlib.Path(__file__).resolve().parent
DEFAULT_RECOMP = HERE.parents[1] / "build" / "windows-x86" / "Release" / "fun_tracks_recomp.exe"


def run_recomp(exe: pathlib.Path, scenario: pathlib.Path, game: pathlib.Path,
               output: pathlib.Path) -> None:
    output.mkdir(parents=True, exist_ok=True)
    # Une trace d'un lancement précédent ne doit jamais passer pour celle de ce lancement.
    trace = output / "trace.txt"
    trace.unlink(missing_ok=True)
    environment = dict(os.environ, __COMPAT_LAYER="DWM8And16BitMitigation",
                       FT_HARNESS_SCRIPT=str(scenario), FT_HARNESS_OUTPUT=str(output))
    with hs.game_lock(), hs.fresh_saves(game):
        result = subprocess.run([str(exe)], cwd=game, env=environment, timeout=3600)
    if result.returncode != 0:
        raise SystemExit(f"recomp : code de sortie {result.returncode}")
    end_tick = next(int(line.split()[0]) for line in scenario.read_text(encoding="utf-8").splitlines()
                    if line.split()[1:2] == ["end"])
    frames = [line.split() for line in trace.read_text(encoding="utf-8").splitlines()
              if line.startswith("frame ")] if trace.is_file() else []
    if not frames or int(frames[-1][3]) < end_tick - 100:
        raise SystemExit("recomp : la partie s'est arrêtée avant la fin du scénario "
                         "(trace absente ou trop courte)")


def compare(trace_a: pathlib.Path, trace_b: pathlib.Path, title: str) -> bool:
    print(f"== {title}", flush=True)
    result = subprocess.run([sys.executable, str(HERE / "compare_traces.py"), str(trace_a),
                             str(trace_b)])
    return result.returncode == 0


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("scenario", type=pathlib.Path)
    parser.add_argument("--game", type=pathlib.Path, required=True)
    parser.add_argument("--output", type=pathlib.Path, required=True)
    parser.add_argument("--recomp", type=pathlib.Path, default=DEFAULT_RECOMP)
    parser.add_argument("--oracle", type=pathlib.Path)
    parser.add_argument("--oracle-map", type=pathlib.Path)
    parser.add_argument("--baseline", type=pathlib.Path)
    options = parser.parse_args()
    scenario = options.scenario.resolve()
    output = options.output.resolve()

    print("== recomp", flush=True)
    run_recomp(options.recomp.resolve(), scenario, options.game.resolve(), output / "recomp")
    is_ok = True
    if options.oracle:
        print("== oracle", flush=True)
        command = [sys.executable, str(HERE / "oracle_driver.py"), str(options.oracle),
                   "--scenario", str(scenario), "--output", str(output / "oracle"),
                   "--game", str(options.game)]
        if options.oracle_map:
            command += ["--map", str(options.oracle_map)]
        subprocess.run(command, check=True)
        is_ok &= compare(output / "oracle" / "trace.txt", output / "recomp" / "trace.txt",
                         "recomp face à l'oracle")
    if options.baseline:
        is_ok &= compare(options.baseline, output / "recomp" / "trace.txt",
                         "recomp face à sa référence")
    return 0 if is_ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
