"""Construit le paquet PortMaster de Fun Tracks (docs/LINUX_HANDHELD_PLAN.md, étape 5).

Usage : python tools/linux/package_portmaster.py <capture d'une course> [--output <dossier>]

Le paquet reprend packaging/portmaster/funtracks/ (script de lancement, port.json, gameinfo.xml,
README, réglages de départ), l'exécutable ARM 64 bits de build/linux-release/ (produit par
tools/linux/build_release.sh) et la capture, mise à 640 × 480 (4:3) : elle montre le jeu d'origine,
elle n'est donc pas versionnée et se refait avec le harnais (une image d'une course).
Sortie : <dossier>/funtracks/ (dossier à proposer à PortMaster-New) et <dossier>/funtracks.zip
(installable à la main dans le dossier ports/ d'une console).
"""
import argparse
import pathlib
import shutil
import stat
import zipfile

from PIL import Image

ROOT = pathlib.Path(__file__).resolve().parents[2]
SOURCE = ROOT / "packaging" / "portmaster" / "funtracks"
EXECUTABLE = ROOT / "build" / "linux-release" / "funtracks.aarch64"


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("screenshot", type=pathlib.Path)
    parser.add_argument("--output", type=pathlib.Path, default=ROOT / "build" / "portmaster")
    options = parser.parse_args()
    if not EXECUTABLE.exists():
        print(f"Exécutable absent : {EXECUTABLE} (tools/linux/build_release.sh linux-arm64)")
        return 1

    port = options.output / "funtracks"
    if port.exists():
        shutil.rmtree(port)
    shutil.copytree(SOURCE, port)
    # Fins de ligne Linux : une copie de travail Windows (core.autocrlf) a des CRLF, qui empêchent le
    # script de lancement de s'exécuter sur la console.
    for text_file in port.rglob("*"):
        if text_file.suffix.lower() in (".sh", ".json", ".md", ".ini", ".xml", ".txt"):
            text_file.write_bytes(text_file.read_bytes().replace(b"\r\n", b"\n"))
    shutil.copy2(EXECUTABLE, port / "funtracks" / "funtracks.aarch64")
    (port / "funtracks" / "gamedata").mkdir(exist_ok=True)
    (port / "funtracks" / "gamedata" / "PUT_GAME_FILES_HERE.txt").write_text(
        "Copy here the content of your game folder (Fun Tracks, Ignition or Bleifuss Fun: LEVELS, CARS..."
        ", or the folder installed by GOG or Steam), or an image of the game CD (.cue with its .bin, or .iso).\n",
        encoding="utf-8", newline="\n")

    # Capture : l'image 320 × 200 du jeu, montrée en 4:3 comme sur l'écran de 1997.
    image = Image.open(options.screenshot).convert("RGB").resize((640, 480), Image.NEAREST)
    image.save(port / "screenshot.png")
    image.save(port / "funtracks" / "screenshot.png")

    # Zip : le script et le dossier du port à la racine, comme dans ports/ d'une console ; droits
    # d'exécution gardés pour le script et le jeu.
    archive = options.output / "funtracks.zip"
    with zipfile.ZipFile(archive, "w", zipfile.ZIP_DEFLATED) as output:
        for path in sorted(port.rglob("*")):
            if path.is_dir() or path.parent == port and path.name not in ("Fun Tracks.sh",):
                continue
            info = zipfile.ZipInfo.from_file(path, path.relative_to(port).as_posix())
            is_program = path.suffix in (".sh", ".aarch64")
            info.external_attr = ((0o755 if is_program else 0o644) | stat.S_IFREG) << 16
            info.compress_type = zipfile.ZIP_DEFLATED
            output.writestr(info, path.read_bytes())
    print(f"{port}\n{archive}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
