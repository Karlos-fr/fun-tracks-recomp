"""Lecture des scénarios du harnais et format commun des traces.

Un scénario est un fichier texte, une commande par ligne, repérée par son numéro de tick (un tick
= une lecture de l'horloge du jeu, soit une image de la boucle principale) :

    # commentaire
    120 press RETURN      touche enfoncée, livrée à la prochaine lecture du clavier
    124 release RETURN    touche relâchée
    600 image             enregistrer l'image affichée au premier tick >= 600
    2400 end              arrêter le jeu à ce tick
    0 autopilot           voiture du joueur conduite par l'IA du jeu (recomp seulement)
    0 unlock              circuits et voitures bonus ouverts (recomp seulement)
    0 language en         langue imposée au jeu (recomp seulement ; « fr » par défaut)
    0 host HOTE           partie en réseau créée, nom du joueur facultatif (recomp seulement)
    0 join 127.0.0.1 BOB  partie en réseau rejointe, nom facultatif (recomp seulement)
    0 net_delay 150       retard ajouté à chaque paquet envoyé, en ms (recomp seulement)
    0 net_loss 2          paquets sans garantie perdus, en pour cent (recomp seulement)

Le module C (ft_harness.c) lit le même format ; les deux tables de touches doivent rester égales.
"""
from __future__ import annotations

import contextlib
import dataclasses
import pathlib
import shutil
import struct
import zlib

# Durée d'un tick en millisecondes : 28 ms donnent 1,008 unité d'horloge du jeu (1/36 s), donc
# une avance de la simulation à chaque image.
TICK_MILLISECONDS = 28

# Codes DirectInput (DIK_*) des touches utiles au jeu.
KEY_CODES = {
    "ESCAPE": 0x01, "1": 0x02, "2": 0x03, "3": 0x04, "4": 0x05, "5": 0x06, "6": 0x07, "7": 0x08,
    "8": 0x09, "9": 0x0A, "0": 0x0B, "BACKSPACE": 0x0E, "TAB": 0x0F,
    "Q": 0x10, "W": 0x11, "E": 0x12, "R": 0x13, "T": 0x14, "Y": 0x15, "U": 0x16, "I": 0x17,
    "O": 0x18, "P": 0x19, "RETURN": 0x1C, "LCONTROL": 0x1D, "A": 0x1E, "S": 0x1F, "D": 0x20,
    "F": 0x21, "G": 0x22, "H": 0x23, "J": 0x24, "K": 0x25, "L": 0x26, "LSHIFT": 0x2A, "Z": 0x2C,
    "X": 0x2D, "C": 0x2E, "V": 0x2F, "B": 0x30, "N": 0x31, "M": 0x32, "RSHIFT": 0x36,
    "SPACE": 0x39, "F1": 0x3B, "F2": 0x3C, "F3": 0x3D, "F4": 0x3E, "F5": 0x3F, "F6": 0x40,
    "F7": 0x41, "F8": 0x42, "F9": 0x43, "F10": 0x44, "UP": 0xC8, "LEFT": 0xCB, "RIGHT": 0xCD,
    "DOWN": 0xD0, "KP_PLUS": 0x4E,
}

TRACE_HEADER = "# fun-tracks-harness 1"

# Fichiers que le jeu écrit dans son dossier : meilleurs temps, réglages et derniers choix
# (fun_win.btz), profil (Default.fil). Absents, le jeu les recrée par défaut au démarrage.
SAVE_FILES = ("fun_win.btz", "Default.fil")


@contextlib.contextmanager
def game_lock():
    """Une seule partie à la fois sur le poste (le jeu ne tourne pas en deux exemplaires et les
    parties partagent les fichiers de sauvegarde). Les autres attendent leur tour. Verrou de
    msvcrt sous Windows, de fcntl ailleurs (Linux, docs/LINUX_HANDHELD_PLAN.md)."""
    import os
    import tempfile
    import time
    path = os.path.join(tempfile.gettempdir(), "fun_tracks_harness.lock")
    handle = open(path, "a+b")
    if os.name == "nt":
        import msvcrt
        while True:
            try:
                handle.seek(0)
                msvcrt.locking(handle.fileno(), msvcrt.LK_NBLCK, 1)
                break
            except OSError:
                time.sleep(1)
    else:
        import fcntl
        fcntl.flock(handle.fileno(), fcntl.LOCK_EX)
    try:
        yield
    finally:
        if os.name == "nt":
            handle.seek(0)
            msvcrt.locking(handle.fileno(), msvcrt.LK_UNLCK, 1)
        else:
            fcntl.flock(handle.fileno(), fcntl.LOCK_UN)
        handle.close()


@contextlib.contextmanager
def fresh_saves(game: pathlib.Path):
    """Joue une partie sans fichiers de sauvegarde, puis remet ceux de l'installation.

    Sans cela, une partie dépendrait des précédentes (un changement de voiture est mémorisé).
    """
    kept = {}
    for name in SAVE_FILES:
        path = game / name
        if path.exists():
            kept[name] = path.read_bytes()
            path.unlink()
    try:
        yield
    finally:
        for name in SAVE_FILES:
            path = game / name
            if name in kept:
                path.write_bytes(kept[name])
            elif path.exists():
                path.unlink()


@dataclasses.dataclass
class KeyEvent:
    tick: int
    code: int
    is_pressed: bool


@dataclasses.dataclass
class Scenario:
    key_events: list[KeyEvent]
    image_ticks: list[int]
    end_tick: int
    is_autopilot: bool = False
    language: str = "fr"


def load_scenario(path: pathlib.Path) -> Scenario:
    key_events: list[KeyEvent] = []
    image_ticks: list[int] = []
    end_tick = None
    is_autopilot = False
    language = "fr"
    for number, raw in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        words = raw.split("#", 1)[0].split()
        if not words:
            continue
        tick = int(words[0])
        command = words[1] if len(words) > 1 else ""
        if command in ("press", "release") and len(words) == 3 and words[2] in KEY_CODES:
            key_events.append(KeyEvent(tick, KEY_CODES[words[2]], command == "press"))
        elif command == "image" and len(words) == 2:
            image_ticks.append(tick)
        elif command == "end" and len(words) == 2:
            end_tick = tick
        elif command == "autopilot" and len(words) == 2:
            is_autopilot = True
        elif command == "unlock" and len(words) == 2:
            pass  # lu par le harnais intégré de la recomp
        elif ((command == "host" and len(words) in (2, 3)) or (command == "join" and len(words) in (3, 4))
              or (command in ("net_delay", "net_loss") and len(words) == 3)):
            pass  # lu par le harnais intégré de la recomp
        elif command == "language" and len(words) == 3:
            language = words[2]
        else:
            raise ValueError(f"{path}:{number}: commande inconnue : {raw.strip()}")
    if end_tick is None:
        raise ValueError(f"{path}: commande « end » absente")
    key_events.sort(key=lambda event: event.tick)
    return Scenario(key_events, sorted(image_ticks), end_tick, is_autopilot, language)


def double_bits(value: bytes) -> str:
    """Les 8 octets d'un double en hexadécimal (comparaison exacte des flottants)."""
    return f"{struct.unpack('<Q', value)[0]:016x}"


def visible_image_crc(pixels: bytes, palette: bytes) -> int:
    """CRC-32 de l'image telle qu'elle s'affiche : plan rouge, puis vert, puis bleu.

    Deux images aux indices différents mais aux mêmes couleurs ont la même somme : par exemple
    une image de mémoire non initialisée montrée sous une palette uniforme (fondu au blanc).
    """
    crc = 0
    for channel in range(3):
        crc = zlib.crc32(pixels.translate(palette[channel::3]), crc)
    return crc


def format_frame_line(frame: int, tick: int, pixels: bytes, palette: bytes, width: int,
                      height: int, race_seconds: bytes, cars: list[bytes]) -> str:
    """Une ligne de trace ; ft_harness.c écrit exactement la même."""
    parts = [f"frame {frame} tick {tick} image {visible_image_crc(pixels, palette):08x}",
             f"palette {zlib.crc32(palette):08x} size {width}x{height}",
             f"race {double_bits(race_seconds)} cars {len(cars)}"]
    for car in cars:
        parts.append(" ".join(double_bits(car[offset:offset + 8]) for offset in (0, 8, 16)))
    return " ".join(parts)


def write_bmp(path: pathlib.Path, pixels: bytes, palette: bytes, width: int, height: int) -> None:
    """Image 8 bits avec sa palette (RGB sur 768 octets), lignes de haut en bas."""
    row = (width + 3) & ~3
    header_size = 14 + 40 + 1024
    out = bytearray(b"BM" + struct.pack("<IHHI", header_size + row * height, 0, 0, header_size))
    out += struct.pack("<IiiHHIIiiII", 40, width, -height, 1, 8, 0, row * height, 0, 0, 256, 0)
    for index in range(256):
        red, green, blue = palette[index * 3:index * 3 + 3]
        out += bytes((blue, green, red, 0))
    for y in range(height):
        out += pixels[y * width:(y + 1) * width] + bytes(row - width)
    path.write_bytes(bytes(out))
