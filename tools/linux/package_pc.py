"""Construit l'archive de la version Linux pour PC (x86_64) d'une version alpha (docs/RELEASE.md).

Usage : python tools/linux/package_pc.py [--output <dossier>]

L'archive reprend packaging/linux/ (lanceur FunTracks.sh, réglages de départ) et l'exécutable
build/linux-release/funtracks.x86_64 (produit par tools/linux/build_release.sh), renommé
FunTracks.x86_64. Le jeu lit ses fichiers dans le dossier courant : le lanceur s'y place avant de
démarrer. Sortie : <dossier>/FunTracks-X.Y.Z-alpha-linux-x64.tar.gz (droits d'exécution gardés).
"""
import argparse
import io
import pathlib
import re
import tarfile
import time

ROOT = pathlib.Path(__file__).resolve().parents[2]
SOURCE = ROOT / "packaging" / "linux"
EXECUTABLE = ROOT / "build" / "linux-release" / "funtracks.x86_64"


def add(archive: tarfile.TarFile, name: str, data: bytes, mode: int) -> None:
    """Ajoute un fichier à l'archive.

    @param archive Archive ouverte en écriture.
    @param name Nom du fichier dans l'archive.
    @param data Contenu.
    @param mode Droits du fichier (0o755 pour un exécutable).
    @return Rien.
    """
    info = tarfile.TarInfo(name)
    info.size = len(data)
    info.mode = mode
    info.mtime = int(time.time())
    archive.addfile(info, io.BytesIO(data))


def main() -> int:
    """Écrit l'archive ; rend 0, ou 1 si l'exécutable manque.

    @return Code de sortie.
    """
    parser = argparse.ArgumentParser()
    parser.add_argument("--output", type=pathlib.Path, default=ROOT / "build" / "linux-release")
    options = parser.parse_args()
    if not EXECUTABLE.exists():
        print(f"{EXECUTABLE} absent : lancer d'abord tools/linux/build_release.sh linux-x64")
        return 1
    version = re.search(r"project\(FunTracks VERSION (\S+)", (ROOT / "CMakeLists.txt").read_text()).group(1)
    output = options.output / f"FunTracks-{version}-alpha-linux-x64.tar.gz"
    output.parent.mkdir(parents=True, exist_ok=True)
    with tarfile.open(output, "w:gz") as archive:
        add(archive, "FunTracks.sh", (SOURCE / "FunTracks.sh").read_bytes().replace(b"\r\n", b"\n"), 0o755)
        add(archive, "FunTracks.x86_64", EXECUTABLE.read_bytes(), 0o755)
        add(archive, "fun_tracks_recomp.ini",
            (SOURCE / "fun_tracks_recomp.ini").read_bytes().replace(b"\r\n", b"\n"), 0o644)
    print(output)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
