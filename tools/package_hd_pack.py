"""Construit les archives du pack de textures HD d'une version alpha (docs/RELEASE.md).

Usage : python tools/package_hd_pack.py [--output <dossier>]

Les archives reprennent packs/fun-tracks-hd/ (sans son cache .cache, que le jeu refait) sous le
chemin packs/fun-tracks-hd/ : décompressées dans le dossier du jeu, elles y posent le pack. Les PNG,
déjà compressés, sont rangés tels quels. Le pack a sa propre version, lue dans son README.md
(« Version **A.B.C-alpha** ») : sortie <dossier>/FunTracks-hd-pack-A.B.C-alpha.zip.

GitHub refuse un fichier joint de plus de 2 Gio : au-delà de LIMIT, le pack est coupé en parties
-part1, -part2…, sans jamais séparer un circuit. La première partie porte l'interface et les
premiers circuits, dans l'ordre du jeu ; toutes se décompressent au même endroit.
"""
import argparse
import pathlib
import re
import zipfile

ROOT = pathlib.Path(__file__).resolve().parents[1]
PACK = ROOT / "packs" / "fun-tracks-hd"
LIMIT = 1900 * 1024 * 1024
TRACKS = ["Canada", "USA", "Carib", "Brazil", "Austria", "Iceland", "Japan"]


def pack_files() -> list[tuple[str, list[pathlib.Path]]]:
    """Fichiers du pack groupés par bloc insécable : l'interface, puis un bloc par circuit.

    @return Liste (nom du bloc, fichiers) dans l'ordre du jeu.
    """
    groups: dict[str, list[pathlib.Path]] = {}
    for path in sorted(PACK.rglob("*")):
        relative = path.relative_to(PACK)
        if not path.is_file() or relative.parts[0] == ".cache":
            continue
        key = relative.parts[1] if relative.parts[0] == "LEVELS" and len(relative.parts) > 2 else ""
        groups.setdefault(key, []).append(path)
    order = [""] + TRACKS + sorted(k for k in groups if k not in TRACKS and k)
    return [(key, groups[key]) for key in order if key in groups]


def split(groups: list[tuple[str, list[pathlib.Path]]]) -> list[list[pathlib.Path]]:
    """Range les blocs, dans l'ordre, en parties d'au plus LIMIT octets (un bloc trop gros reste seul).

    @param groups Blocs rendus par pack_files.
    @return Fichiers de chaque partie.
    """
    parts: list[list[pathlib.Path]] = [[]]
    size = 0
    for _, files in groups:
        group_size = sum(path.stat().st_size for path in files)
        if parts[-1] and size + group_size > LIMIT:
            parts.append([])
            size = 0
        parts[-1].extend(files)
        size += group_size
    return parts


def main() -> int:
    """Écrit les archives ; rend 0, ou 1 si le pack manque.

    @return Code de sortie.
    """
    parser = argparse.ArgumentParser()
    parser.add_argument("--output", type=pathlib.Path, default=ROOT / "build" / "release")
    options = parser.parse_args()
    if not (PACK / "README.md").exists():
        print(f"{PACK} absent ou sans README.md")
        return 1
    version = re.search(r"^Version \*\*([^*]+)\*\*", (PACK / "README.md").read_text(encoding="utf-8"), re.M).group(1)
    parts = split(pack_files())
    options.output.mkdir(parents=True, exist_ok=True)
    for number, files in enumerate(parts, 1):
        suffix = f"-part{number}" if len(parts) > 1 else ""
        output = options.output / f"FunTracks-hd-pack-{version}{suffix}.zip"
        with zipfile.ZipFile(output, "w") as archive:
            for path in files:
                relative = path.relative_to(PACK).as_posix()
                method = zipfile.ZIP_STORED if path.suffix.lower() == ".png" else zipfile.ZIP_DEFLATED
                archive.write(path, f"packs/fun-tracks-hd/{relative}", compress_type=method)
        print(f"{output} : {len(files)} fichiers, {output.stat().st_size // (1024 * 1024)} Mo")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
