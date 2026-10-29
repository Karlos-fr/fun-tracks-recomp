"""Mesure les sauts d'une voiture dans la trace du harnais (docs/NETWORK_PLAN.md, étape 4).

La trace écrit, à chaque image, la position (x, y, z) de chaque voiture. Pour une voiture
distante vue chez un invité, un paquet en retard ou perdu se voit comme un saut : un déplacement
d'une image très différent de celui des images voisines. L'outil compte ces sauts sur les images
de course où la voiture roule.

    python tools/net/remote_motion.py <trace.txt> [--car 1] [--threshold 3]
    python tools/net/remote_motion.py <journal> --log [--car 1]

Avec --log, le fichier est le journal des positions affichées (FT_NET_MOTION_LOG, lissage des
voitures distantes, game/application/remote_car_smoothing.c) au lieu de la trace du harnais.
"""
from __future__ import annotations

import argparse
import math
import pathlib
import struct


def decode(hex_text: str) -> float:
    """Double écrit en hexadécimal (ses huit octets, poids fort en tête)."""
    return struct.unpack(">d", bytes.fromhex(hex_text))[0]


def positions(trace: pathlib.Path, car: int) -> list[tuple[float, float, float]]:
    """Positions de la voiture à chaque image de course (une par tick : les images répétées sont
    ignorées)."""
    result = []
    last_tick = None
    for line in trace.read_text(encoding="utf-8").splitlines():
        words = line.split()
        if not words or words[0] != "frame" or "cars" not in words:
            continue
        tick = int(words[3])
        count = int(words[words.index("cars") + 1])
        if count <= car or tick == last_tick:
            continue
        last_tick = tick
        first = words.index("cars") + 2 + 3 * car
        result.append(tuple(decode(text) for text in words[first:first + 3]))
    return result


def logged_positions(log: pathlib.Path, car: int) -> list[tuple[float, float, float]]:
    """Positions affichées de la voiture, une par image (journal FT_NET_MOTION_LOG)."""
    result = []
    for line in log.read_text(encoding="utf-8").splitlines():
        words = line.split()
        if len(words) == 4 and int(words[0]) == car:
            result.append((float(words[1]), float(words[2]), float(words[3])))
    return result


def main() -> None:
    """Affiche le nombre de sauts et le plus grand écart d'un déplacement à la moyenne voisine."""
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("trace", type=pathlib.Path)
    parser.add_argument("--car", type=int, default=1)
    parser.add_argument("--log", action="store_true", help="le fichier est un journal FT_NET_MOTION_LOG")
    parser.add_argument("--threshold", type=float, default=3.0,
                        help="saut : écart à la moyenne des déplacements voisins, en fois cette moyenne")
    arguments = parser.parse_args()
    points = (logged_positions if arguments.log else positions)(arguments.trace, arguments.car)
    steps = [math.dist(points[index], points[index + 1]) for index in range(len(points) - 1)]
    jumps = 0
    moving = 0
    worst = 0.0
    above_one = 0
    for index in range(2, len(steps) - 2):
        neighbours = (steps[index - 2] + steps[index - 1] + steps[index + 1] + steps[index + 2]) / 4
        if neighbours < 1.0:
            continue
        moving += 1
        deviation = abs(steps[index] - neighbours) / neighbours
        worst = max(worst, deviation)
        above_one += deviation > 1.0
        if deviation > arguments.threshold:
            jumps += 1
    print(f"images en mouvement {moving}, écarts > 1 : {above_one}, sauts {jumps}, plus grand écart {worst:.1f}")


if __name__ == "__main__":
    main()
