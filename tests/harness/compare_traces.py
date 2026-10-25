"""Compare deux traces du harnais (oracle et recomp, ou deux exécutions du même jeu).

Chaque ligne décrit une image copiée vers l'écran : tick, somme de contrôle de l'image et de la
palette, taille, temps de course et position (x, y, z) des voitures en doubles bruts.

usage : python compare_traces.py <trace_a> <trace_b> [--tolerance 0] [--max 10]
Images et palettes doivent être identiques ; les flottants le sont aussi, sauf tolérance donnée
(écart absolu en unités du monde ou en secondes). Code de sortie : 0 si les traces concordent.
"""
from __future__ import annotations

import argparse
import pathlib
import struct


def parse_line(line: str) -> dict:
    words = line.split()
    fields = {"frame": int(words[1]), "tick": int(words[3]), "image": words[5],
              "palette": words[7], "size": words[9], "race": words[11], "cars": []}
    values = words[14:]
    fields["cars"] = [values[index:index + 3] for index in range(0, len(values), 3)]
    return fields


def as_double(bits: str) -> float:
    return struct.unpack("<d", struct.pack("<Q", int(bits, 16)))[0]


def differences(a: dict, b: dict, tolerance: float) -> list[str]:
    found = []
    for key in ("tick", "size", "image", "palette"):
        if a[key] != b[key]:
            found.append(f"{key} {a[key]} / {b[key]}")
    pairs = [("course", a["race"], b["race"])]
    if len(a["cars"]) != len(b["cars"]):
        found.append(f"voitures {len(a['cars'])} / {len(b['cars'])}")
    for index, (car_a, car_b) in enumerate(zip(a["cars"], b["cars"])):
        pairs += [(f"voiture {index} {axis}", x, y) for axis, x, y in zip("xyz", car_a, car_b)]
    for name, x, y in pairs:
        if x != y and abs(as_double(x) - as_double(y)) > tolerance:
            found.append(f"{name} {as_double(x)!r} / {as_double(y)!r}")
    return found


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("trace_a", type=pathlib.Path)
    parser.add_argument("trace_b", type=pathlib.Path)
    parser.add_argument("--tolerance", type=float, default=0.0)
    parser.add_argument("--max", type=int, default=10, help="nombre d'images différentes affichées")
    options = parser.parse_args()
    lines = [[parse_line(line) for line in path.read_text(encoding="ascii").splitlines()
              if line.startswith("frame ")] for path in (options.trace_a, options.trace_b)]
    shown = 0
    differing = 0
    first = None
    for a, b in zip(*lines):
        found = differences(a, b, options.tolerance)
        if found:
            differing += 1
            first = first or a
            if shown < options.max:
                print(f"image {a['frame']} (tick {a['tick']}) : " + " ; ".join(found[:6]))
                shown += 1
    if len(lines[0]) != len(lines[1]):
        print(f"nombre d'images : {len(lines[0])} / {len(lines[1])}")
    common = min(len(lines[0]), len(lines[1]))
    print(f"{common - differing} images identiques sur {common}, {differing} différentes")
    if first is not None:
        print(f"première différence : image {first['frame']} (tick {first['tick']})")
    return 0 if differing == 0 and len(lines[0]) == len(lines[1]) else 1


if __name__ == "__main__":
    raise SystemExit(main())
