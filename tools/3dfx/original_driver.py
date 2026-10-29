"""Pilote l'original fun_3dfx.exe au clavier et capture l'écran (docs/3DFX_PLAN.md).

L'original ne suit pas le harnais : il est lancé depuis une copie du dossier du jeu (jamais le
dossier d'origine), reçoit des touches comme un vrai clavier (codes de scan, lus par DirectInput) et
l'écran entier est capturé ; le jeu passe l'écran en 640 × 400. Les images tirées des données du jeu
restent hors du dépôt (build/).

Programme : une étape par ligne, « attente_en_secondes action [argument] » ; « # » commente.
  touche NOM           appui court (RETURN, ESCAPE, UP, DOWN, LEFT, RIGHT, P, SPACE…)
  tenir NOM SECONDES   touche tenue
  enfoncer NOM         touche enfoncée jusqu'à « relacher NOM » (captures possibles entre les deux)
  relacher NOM         touche relâchée
  image NOM            capture de l'écran dans NOM.png
  fin                  arrêt du jeu
"""
from __future__ import annotations

import argparse
import ctypes
import ctypes.wintypes as wintypes
import hashlib
import pathlib
import shutil
import struct
import subprocess
import time

from PIL import ImageGrab

#: Empreinte de l'édition 3dfx étudiée (docs/analysis/3dfx).
EXPECTED_SHA256 = "dd1897c5f62c9cce90f6895b2610d37dc4bff5134f02de4cbf046e6cf3123643"
#: Codes de scan des touches utiles.
SCANCODES = {"ESCAPE": 0x01, "RETURN": 0x1C, "UP": 0x48, "DOWN": 0x50, "LEFT": 0x4B, "RIGHT": 0x4D,
             "P": 0x19, "SPACE": 0x39, "A": 0x1E, "Z": 0x2C, "Q": 0x10, "W": 0x11}


#: Flèches : touches virtuelles de Windows.
VIRTUAL_KEYS = {"UP": 0x26, "DOWN": 0x28, "LEFT": 0x25, "RIGHT": 0x27}

INPUT_KEYBOARD = 1
KEYEVENTF_EXTENDEDKEY = 0x0001
KEYEVENTF_KEYUP = 0x0002
KEYEVENTF_SCANCODE = 0x0008


class _KeyboardInput(ctypes.Structure):
    _fields_ = [("wVk", wintypes.WORD), ("wScan", wintypes.WORD), ("dwFlags", wintypes.DWORD),
                ("time", wintypes.DWORD), ("dwExtraInfo", ctypes.c_size_t)]


class _Input(ctypes.Structure):
    class _Union(ctypes.Union):
        _fields_ = [("ki", _KeyboardInput), ("padding", ctypes.c_byte * 32)]

    _anonymous_ = ("u",)
    _fields_ = [("type", wintypes.DWORD), ("u", _Union)]


def send_key(name: str, is_down: bool) -> None:
    """Envoie l'appui ou le relâchement d'une touche, comme un clavier : les flèches en touches
    virtuelles de Windows (les menus du jeu les lisent ainsi), les autres par leur code de scan."""
    event = _Input(type=INPUT_KEYBOARD)
    if name in VIRTUAL_KEYS:
        flags = KEYEVENTF_EXTENDEDKEY | (0 if is_down else KEYEVENTF_KEYUP)
        event.ki = _KeyboardInput(VIRTUAL_KEYS[name], SCANCODES[name], flags, 0, 0)
    else:
        flags = KEYEVENTF_SCANCODE | (0 if is_down else KEYEVENTF_KEYUP)
        event.ki = _KeyboardInput(0, SCANCODES[name], flags, 0, 0)
    ctypes.windll.user32.SendInput(1, ctypes.byref(event), ctypes.sizeof(_Input))


def check_game(game: pathlib.Path) -> pathlib.Path:
    """Rend l'exe 3dfx de la copie du jeu, après contrôle de son empreinte."""
    exe = next(path for path in game.iterdir() if path.name.lower() == "fun_3dfx.exe")
    if hashlib.sha256(exe.read_bytes()).hexdigest() != EXPECTED_SHA256:
        raise SystemExit(f"{exe} : version inconnue de fun_3dfx.exe")
    return exe


#: Durée d'un appui court, en secondes : assez pour que le jeu le lise à son rythme.
KEY_PRESS = 0.2
#: Pause après l'arrêt de l'original, avant un nouveau lancement, en secondes.
RESTART_DELAY = 4.0
#: Sauvegardes de l'original : le jeu y garde ses choix des menus (circuit, voiture) et ses fantômes.
SAVES = ("fun_win.btz",)


#: fun_win.btz (game/settings/settings_file.h) : voitures bonus débloquées, et dernière voiture bonus.
UNLOCKED_BONUS_CAR_COUNT_OFFSET = 0x587
LAST_BONUS_CAR_UNLOCKED_OFFSET = 0x58B


def restore_saves(game: pathlib.Path, pristine: pathlib.Path, unlocked: bool = False) -> None:
    """Remet les sauvegardes de la copie à celles du dossier d'origine (lu, jamais écrit) : chaque
    lancement part des mêmes choix des menus. Avec unlocked, la sauvegarde de la copie a tout
    d'ouvert (circuits et voitures bonus), comme la commande « unlock » du harnais."""
    for name in SAVES:
        shutil.copyfile(pristine / name, game / name)
    if unlocked:
        save = bytearray((game / "fun_win.btz").read_bytes())
        struct.pack_into("<i", save, UNLOCKED_BONUS_CAR_COUNT_OFFSET, 3)
        struct.pack_into("<i", save, LAST_BONUS_CAR_UNLOCKED_OFFSET, 1)
        (game / "fun_win.btz").write_bytes(save)


def run(game: pathlib.Path, program: list[str], output: pathlib.Path, pristine: pathlib.Path | None = None,
        unlocked: bool = False) -> None:
    """Lance l'original, déroule le programme puis l'arrête ; avec pristine, repart de ses sauvegardes
    (tout ouvert avec unlocked)."""
    exe = check_game(game)
    if pristine is not None:
        restore_saves(game, pristine, unlocked)
    output.mkdir(parents=True, exist_ok=True)
    steps = [line.split() for line in program if line.strip() and not line.lstrip().startswith("#")]
    process = subprocess.Popen([str(exe)], cwd=game)
    try:
        for step in steps:
            time.sleep(float(step[0]))
            if process.poll() is not None:
                raise SystemExit(f"le jeu s'est arrêté (code {process.returncode})")
            action = step[1]
            if action == "touche":
                send_key(step[2], True)
                time.sleep(KEY_PRESS)
                send_key(step[2], False)
            elif action == "tenir":
                send_key(step[2], True)
                time.sleep(float(step[3]))
                send_key(step[2], False)
            elif action == "enfoncer":
                send_key(step[2], True)
            elif action == "relacher":
                send_key(step[2], False)
            elif action == "image":
                ImageGrab.grab(all_screens=True).save(output / f"{step[2]}.png")
            elif action == "fin":
                break
            else:
                raise SystemExit(f"action inconnue : {action}")
    finally:
        if process.poll() is None:
            process.kill()
        # L'écran revient de son mode 640 × 400 : un lancement trop proche fait planter l'original.
        time.sleep(RESTART_DELAY)


def main() -> None:
    """Lit la copie du jeu, le programme et le dossier des images."""
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--game", type=pathlib.Path, required=True, help="copie du dossier du jeu")
    parser.add_argument("--program", type=pathlib.Path, required=True)
    parser.add_argument("--output", type=pathlib.Path, required=True)
    parser.add_argument("--pristine", type=pathlib.Path, help="dossier d'origine du jeu, d'où reprendre les sauvegardes")
    parser.add_argument("--unlocked", action="store_true", help="circuits et voitures bonus ouverts (avec --pristine)")
    arguments = parser.parse_args()
    run(arguments.game, arguments.program.read_text(encoding="utf-8").splitlines(), arguments.output,
        arguments.pristine, arguments.unlocked)


if __name__ == "__main__":
    main()
