"""Construit l'archive du pack de textures HD d'une version alpha (docs/RELEASE.md).

Usage : python tools/package_hd_pack.py [--output <dossier>]

L'archive reprend packs/fun-tracks-hd/ (sans son cache .cache, que le jeu refait) sous le chemin
packs/fun-tracks-hd/ : décompressée dans le dossier du jeu, elle y pose le pack. Les PNG, déjà
compressés, sont rangés tels quels. Le pack a sa propre version, lue dans son README.md (« Version
**A.B.C-alpha** ») : sortie <dossier>/FunTracks-hd-pack-A.B.C-alpha.zip.
"""
import argparse
import pathlib
import re
import zipfile

ROOT = pathlib.Path(__file__).resolve().parents[1]
PACK = ROOT / "packs" / "fun-tracks-hd"


def main() -> int:
    """Écrit l'archive ; rend 0, ou 1 si le pack manque.

    @return Code de sortie.
    """
    parser = argparse.ArgumentParser()
    parser.add_argument("--output", type=pathlib.Path, default=ROOT / "build" / "release")
    options = parser.parse_args()
    if not (PACK / "README.md").exists():
        print(f"{PACK} absent ou sans README.md")
        return 1
    version = re.search(r"^Version \*\*([^*]+)\*\*", (PACK / "README.md").read_text(encoding="utf-8"), re.M).group(1)
    output = options.output / f"FunTracks-hd-pack-{version}.zip"
    output.parent.mkdir(parents=True, exist_ok=True)
    count = 0
    with zipfile.ZipFile(output, "w") as archive:
        for path in sorted(PACK.rglob("*")):
            relative = path.relative_to(PACK)
            if not path.is_file() or relative.parts[0] == ".cache":
                continue
            method = zipfile.ZIP_STORED if path.suffix.lower() == ".png" else zipfile.ZIP_DEFLATED
            archive.write(path, (pathlib.PurePosixPath("packs/fun-tracks-hd") / relative.as_posix()).as_posix(),
                          compress_type=method)
            count += 1
    print(f"{output} : {count} fichiers, {output.stat().st_size // (1024 * 1024)} Mo")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
