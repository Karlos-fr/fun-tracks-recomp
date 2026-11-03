"""Banc des éditions du jeu (docs/EDITIONS_PLAN.md, étape 5).

Prépare, à partir des images de CD et des paquets relevés dans data/edition-research (hors Git), des
dossiers de jeu dans data/edition-bench (hors Git aussi), puis y joue des scénarios du harnais avec la
recomp et résume : démarrage, fichiers manquants, plantages, images produites.

Dossiers préparés, pour chaque CD :
  <cd>-image      la feuille .cue et ses .bin seuls : tout est lu dans l'image (ft_cd_image) ;
  <cd>-installed  les fichiers du jeu copiés du CD, comme l'installateur Windows (sans DirectX,
                  manuels, installateurs ni exécutables).
Pour GOG : gog-deployed, le dossier installé par le paquet (version DOS, game.gog et game.ins), et
gog-dos-only, le même sans l'image (installation DOS seule : variantes DEFAULT2.PSQ, TEST2.PFM).

usage :
  python tools/edition_bench.py prepare
  python tools/edition_bench.py run [--exe build/windows-x64/Release/fun_tracks_recomp.exe]
                                    [--scenarios track0,menus_tour] [--only gog-deployed,...]
"""
import argparse
import os
import pathlib
import shutil
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
RESEARCH = ROOT / 'data' / 'edition-research'
BENCH = ROOT / 'data' / 'edition-bench'
SCENARIOS = ROOT / 'tests' / 'harness' / 'scenarios'
BENCH_SCENARIOS = ROOT / 'tests' / 'harness' / 'edition_scenarios'

# Images de CD relevées : nom du banc et piste de données (.bin, secteurs bruts).
CD_IMAGES = {
    'ignition-eu': 'ignition-europe-original.bin',
    'ignition-eu-reissue': 'Ignition (Europe) (En,Es,It,Sv) (Rerelease).bin',
    'ignition-us-reissue': 'ignition-usa-rerelease.bin',
    'bleifuss-de': 'bleifuss-de-data-track.bin',
}
GOG_EXTRACTED = RESEARCH / 'gog-windows-1.0-extracted'
# Ce que l'installateur Windows ne copie pas.
SKIPPED_DIRECTORIES = {'directx', 'manual', 'ereg', 'brdemo'}
SKIPPED_EXTENSIONS = {'.exe', '.dll', '.bat', '.ico'}
SKIPPED_FILES = {'autorun.inf', 'install.pic', 'install.tab', 'readme.txt', 'vielogo.tga'}
GOG_SKIPPED = {'__redist', '__support', 'app', 'commonappdata', 'tmp', 'dosbox'}


def link_or_copy(source, target):
    """Lien physique quand le volume le permet (images de plusieurs centaines de Mo), sinon copie."""
    target.parent.mkdir(parents=True, exist_ok=True)
    if target.exists():
        return
    try:
        os.link(source, target)
    except OSError:
        shutil.copyfile(source, target)


def iso_reader(path):
    """Lecteur ISO 9660 d'un .bin (Mode 1/2352) ou d'un .iso : rend (lecture d'étendue, racine)."""
    image = path.open('rb')
    image.seek(16 * 2048)
    plain = image.read(6) == b'\x01CD001'
    stride, offset = (2048, 0) if plain else (2352, 16)

    def read_extent(lba, size):
        image.seek(lba * stride)
        raw = image.read(((size + 2047) // 2048) * stride)
        data = raw if plain else b''.join(raw[i + offset:i + offset + 2048] for i in range(0, len(raw), stride))
        return data[:size]

    descriptor = read_extent(16, 2048)
    root = (int.from_bytes(descriptor[158:162], 'little'), int.from_bytes(descriptor[166:170], 'little'))
    return read_extent, root


def walk_image(read_extent, extent, size, prefix=''):
    """Fichiers du volume : (chemin, étendue, taille)."""
    data = read_extent(extent, size)
    position = 0
    while position < len(data):
        length = data[position]
        if length == 0:
            position = (position // 2048 + 1) * 2048
            continue
        record = data[position:position + length]
        name_length = record[32]
        name = record[33:33 + name_length]
        position += length
        if name in (b'\x00', b'\x01'):
            continue
        text = name.decode('latin1').split(';')[0].rstrip('.')
        child_extent = int.from_bytes(record[2:6], 'little')
        child_size = int.from_bytes(record[10:14], 'little')
        if record[25] & 2:
            yield from walk_image(read_extent, child_extent, child_size, prefix + text + '/')
        else:
            yield prefix + text, child_extent, child_size


def is_installed(path):
    """Le fichier fait-il partie d'une installation Windows ?"""
    parts = path.lower().split('/')
    if parts[0] in SKIPPED_DIRECTORIES or parts[-1] in SKIPPED_FILES:
        return False
    return pathlib.PurePosixPath(parts[-1]).suffix not in SKIPPED_EXTENSIONS


def prepare():
    for name, image_name in CD_IMAGES.items():
        source = RESEARCH / image_name
        if not source.exists():
            print(f'{name} : {source} absent, ignoré')
            continue
        image_dir = BENCH / f'{name}-image'
        # Piste de données seule (les pistes audio ne sont pas relevées) : une feuille .cue minimale la
        # décrit (Mode 1, secteurs bruts), comme celle d'une sauvegarde du CD.
        data = source
        link_or_copy(source, image_dir / source.name)
        cue_lines = [f'FILE "{source.name}" BINARY', '  TRACK 01 MODE1/2352', '    INDEX 01 00:00:00', '']
        (image_dir / (name + '.cue')).write_text('\n'.join(cue_lines), encoding='latin1')
        installed = BENCH / f'{name}-installed'
        read_extent, root = iso_reader(data)
        count = 0
        for path, extent, size in walk_image(read_extent, *root):
            if not is_installed(path):
                continue
            target = installed / path
            if not target.exists():
                target.parent.mkdir(parents=True, exist_ok=True)
                target.write_bytes(read_extent(extent, size))
            count += 1
        print(f'{name} : image et {count} fichiers installés')
    if GOG_EXTRACTED.exists():
        count = 0
        for source in GOG_EXTRACTED.rglob('*'):
            relative = source.relative_to(GOG_EXTRACTED)
            if not source.is_file() or relative.parts[0].lower() in GOG_SKIPPED:
                continue
            link_or_copy(source, BENCH / 'gog-deployed' / relative)
            # Installation DOS seule : le même dossier sans l'image du CD (variantes DOS des fichiers).
            if relative.name.lower() not in ('game.gog', 'game.ins'):
                link_or_copy(source, BENCH / 'gog-dos-only' / relative)
            count += 1
        print(f'gog-deployed et gog-dos-only : {count} fichiers')


def run(exe, scenarios, only):
    exe = (ROOT / exe).resolve()
    results = []
    for folder in sorted(p for p in BENCH.iterdir() if p.is_dir() and not p.name.startswith('_')):
        if only and folder.name not in only:
            continue
        for scenario in scenarios:
            script = BENCH_SCENARIOS / f'{scenario}.txt'
            if not script.exists():
                script = SCENARIOS / f'{scenario}.txt'
            output = BENCH / '_runs' / folder.name / scenario
            shutil.rmtree(output, ignore_errors=True)
            output.mkdir(parents=True)
            # Sauvegardes d'une partie précédente (comme le harnais, harness_script.SAVE_FILES).
            for leftover in ('fun_win.btz', 'ign_win.btz', 'Default.fil'):
                (folder / leftover).unlink(missing_ok=True)
            environment = dict(os.environ, FT_HARNESS_SCRIPT=str(script), FT_HARNESS_OUTPUT=str(output),
                               FT_CRASH_LOG=str(output / 'crash.txt'))
            try:
                completed = subprocess.run([str(exe)], cwd=folder, env=environment, capture_output=True,
                                           text=True, encoding='utf-8', errors='replace', timeout=900)
                code = completed.returncode
                log = completed.stdout + completed.stderr
            except subprocess.TimeoutExpired:
                code, log = 'délai', ''
            (output / 'log.txt').write_text(log, encoding='utf-8')
            images = len(list(output.glob('frame_*.bmp')))
            missing = [line for line in log.splitlines() if 'introuvable' in line or 'cannot be found' in line]
            crashed = (output / 'crash.txt').exists()
            results.append((folder.name, scenario, code, images, crashed, missing[:1]))
            print(f'{folder.name:28} {scenario:14} code={code} images={images} plantage={"oui" if crashed else "non"}'
                  f'{" manque : " + missing[0] if missing else ""}', flush=True)
    return results


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('action', choices=['prepare', 'run'])
    parser.add_argument('--exe', default='build/windows-x64/Release/fun_tracks_recomp.exe')
    parser.add_argument('--scenarios', default='menus_tour,track0,track3')
    parser.add_argument('--only', default='')
    args = parser.parse_args()
    if args.action == 'prepare':
        prepare()
    else:
        run(args.exe, args.scenarios.split(','), set(filter(None, args.only.split(','))))


if __name__ == '__main__':
    sys.exit(main())
