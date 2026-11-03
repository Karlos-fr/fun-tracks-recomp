"""Génère game/application/game_edition_table.c : les éditions reconnues par la recomp et leur fichier témoin.

Lit les inventaires docs/editions/all-files.csv (relevé de Codex, docs/EDITION_FILE_INVENTORY.md). Une
édition se reconnaît à la première partie de la troisième introduction, qui change de nom ou de taille
d'une famille à l'autre (Fun Tracks, Bleifuss Fun, Ignition) ; les CD d'une même famille la partagent.

usage : python tools/gen_edition_table.py [--check]
"""
import argparse
import csv
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
INVENTORY = ROOT / 'docs' / 'editions' / 'all-files.csv'
OUTPUT = ROOT / 'game' / 'application' / 'game_edition_table.c'

# Familles relevées : inventaire de référence, nom affiché, fichier des réglages de l'exécutable d'origine.
FAMILIES = [
    ('fr-local-installation', 'Fun Tracks', 'fun_win.btz'),
    ('bleifuss-de-cd', 'Bleifuss Fun', 'fun_win.btz'),
    ('ignition-europe-original-cd', 'Ignition', 'ign_win.btz'),
]
WITNESSES = ['baltazar/data/fun3_0.cdp', 'baltazar/data/ign3_0.cdp']


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--check', action='store_true', help='vérifie que le fichier généré est à jour')
    args = parser.parse_args()
    sizes = {}
    for row in csv.DictReader(INVENTORY.open(encoding='utf-8')):
        path = row['path'].replace('\\', '/').lower()
        if path in WITNESSES:
            sizes[(row['edition'], path)] = int(row['size'])
    lines = [
        '/**',
        ' * @file game_edition_table.c',
        ' * @brief Éditions reconnues par la recomp (voir game_edition.h). Fichier généré par',
        ' * tools/gen_edition_table.py depuis docs/editions/all-files.csv : ne pas modifier à la main.',
        ' *',
        ' * Origine : aucune ; ajout de la recomp (docs/EDITIONS_PLAN.md, brique 3).',
        ' */',
        '#include "game/application/game_edition.h"',
        '',
        '/** Éditions connues : fichier témoin (première partie de la troisième introduction) et sa taille. */',
        'const FtGameEditionInfo g_game_editions[] = {',
    ]
    for edition, name, settings in FAMILIES:
        found = [(path, sizes[(edition, path)]) for path in WITNESSES if (edition, path) in sizes]
        if len(found) != 1:
            sys.exit(f'{edition} : un seul témoin attendu, trouvé {found}')
        path, size = found[0]
        game_path = path.replace('/', '\\\\')
        lines.append(f'    {{ "{name}", "{game_path}", {size}, "{settings}" }},')
    lines += ['};', '', '/** Nombre d\'éditions connues. */',
              'const int g_game_edition_count = (int)(sizeof(g_game_editions) / sizeof(g_game_editions[0]));', '']
    text = '\n'.join(lines)
    if args.check:
        if OUTPUT.read_text(encoding='utf-8') != text:
            sys.exit('game_edition_table.c pas à jour : lancer python tools/gen_edition_table.py')
        print('à jour')
        return
    OUTPUT.write_text(text, encoding='utf-8')
    print(OUTPUT.relative_to(ROOT))


if __name__ == '__main__':
    main()
