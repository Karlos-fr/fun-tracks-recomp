"""Réécrit les accès par décalage aux deux copies des réglages (FtSettings, game_settings.h).

usage : python tools/struct_rewrite/settings_fields.py [--dry-run]

Formes traitées : *(T *)(NOM + d), ((T *)(NOM + d))[i], (T *)(NOM + d), FT_LONG_IN((NOM + a), b),
avec (NOM + a) + b ramené à NOM + (a + b). Ce qui reste est signalé par le compilateur (une
structure ne s'additionne pas à un entier) et se corrige à la main.
"""
from __future__ import annotations

import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2] / "legacy"
NAMES = {"g_FtObservedAbsoluteData_004BF580": "g_settings_menu", "g_FtFunWinBtzBuffer": "g_settings_race"}
INT_TYPES = {"long", "int", "int32_t", "signed long", "signed int"}
UNSIGNED_TYPES = {"unsigned long", "uint32_t", "unsigned int", "unsigned"}
BYTE_TYPES = {"char", "unsigned char", "uint8_t", "signed char"}

# (nom, décalage, taille d'un élément, dimensions)
FIELDS = [
    ("version", 0x000, 4, []), ("is_two_players", 0x004, 4, []), ("game_mode", 0x008, 4, []),
    ("difficulty", 0x00C, 4, []), ("is_ghost_car_enabled", 0x010, 4, []),
    ("has_obstacles", 0x014, 4, []), ("unused_after_obstacles", 0x018, 4, []),
    ("participant_cars", 0x01C, 4, [8]), ("unused_after_cars", 0x03C, 4, []),
    ("player_cars", 0x040, 4, [2]), ("participant_gearboxes", 0x048, 4, [8]),
    ("player2_gearbox", 0x068, 4, []), ("participant_names", 0x06C, 1, [8, 15]),
    ("player2_name", 0x0E4, 1, [15]), ("track_index", 0x0F3, 4, []), ("cd_track", 0x0F7, 4, []),
    ("is_cd_music_enabled", 0x0FB, 4, []), ("sfx_volume", 0x0FF, 4, []),
    ("screen_size", 0x103, 4, []), ("view_size_index", 0x107, 4, []), ("resolution", 0x10B, 4, []),
    ("has_perspective_polygons", 0x10F, 4, []), ("has_skid_marks", 0x113, 4, []),
    ("has_smoke", 0x117, 4, []), ("unused_after_smoke", 0x11B, 4, [2]),
    ("player_controls", 0x123, 4, [2]), ("player_auto_accelerate", 0x12B, 4, [2]),
    ("participant_order", 0x133, 4, [8]), ("participant_count", 0x153, 4, []),
    ("unused_after_participant_count", 0x157, 4, []), ("is_mip_mapping_enabled", 0x15B, 4, []),
    ("participant_controls", 0x15F, 4, [8]), ("key_bindings", 0x17F, 1, [2, 8]),
    ("unused_after_key_bindings", 0x18F, 4, [2]), ("network_mode", 0x197, 4, []),
    ("unused_texts", 0x19B, 1, [2, 15]), ("unused_after_texts", 0x1B9, 1, [6]), ("menu_option_values", 0x507, 4, [25]),
    ("unused_after_menu_values", 0x56B, 4, [5]), ("records_view_track", 0x57F, 4, []),
    ("records_view_kind", 0x583, 4, []), ("unlocked_bonus_car_count", 0x587, 4, []),
    ("is_last_bonus_car_unlocked", 0x58B, 4, []), ("cleared_on_menu_reset", 0x58F, 4, []),
    ("language", 0x593, 4, []),
]
RECORDS = 0x1BF


def element(offset: int) -> tuple[str, int] | None:
    """Chemin de l'élément qui commence à offset, et la taille de cet élément."""
    if RECORDS <= offset < 0x507:
        track, rest = divmod(offset - RECORDS, 120)
        table, rest = divmod(rest, 60)
        part = ("race", "lap")[table]
        if rest < 20:
            row, byte = divmod(rest, 4)
            return f"track_records[{track}].{part}.names[{row}][{byte}]", 1
        row, byte = divmod(rest - 20, 8)
        return (f"track_records[{track}].{part}.times_s[{row}]", 8) if byte == 0 else None
    for name, base, size, dims in FIELDS:
        count = 1
        for dim in dims:
            count *= dim
        if base <= offset < base + size * count:
            index, byte = divmod(offset - base, size)
            if byte:
                return None
            path = name
            for position, dim in enumerate(dims):
                stride = 1
                for later in dims[position + 1:]:
                    stride *= later
                path += f"[{index // stride}]"
                index %= stride
            return path, size
    return None


def value_expression(variable: str, offset: int, access_type: str) -> str | None:
    found = element(offset)
    if not found:
        return None
    path, size = found
    access_type = " ".join(access_type.split())
    if size == 4 and access_type in INT_TYPES:
        return f"{variable}.{path}"
    if size == 4 and access_type in UNSIGNED_TYPES:
        return f"(*(uint32_t *)&{variable}.{path})"
    if size == 1 and access_type in BYTE_TYPES:
        return f"(*({access_type} *)&{variable}.{path})"
    if size == 8 and access_type == "double":
        return f"{variable}.{path}"
    return None


NUM = r"(0x[0-9A-Fa-f]+|\d+)"
TYPE = r"(unsigned\s+long|unsigned\s+int|unsigned\s+char|signed\s+char|signed\s+long|signed\s+int|unsigned|long|int|int32_t|uint32_t|char|uint8_t|double)"


def rewrite(text: str, old: str, new: str) -> tuple[str, int]:
    count = 0
    name = re.escape(old)
    # (NOM + a) + b  ->  NOM + (a + b)
    while True:
        text, n = re.subn(r"\(\s*" + name + r"\s*\+\s*" + NUM + r"\s*\)\s*\+\s*" + NUM + r"\b",
                          lambda m: f"{old} + {int(m.group(1), 0) + int(m.group(2), 0):#x}", text)
        if not n:
            break
    # FT_LONG_IN((NOM + a), b) et FT_LONG_IN(NOM, b)
    def macro(m):
        nonlocal count
        offset = int(m.group(1) or "0", 0) + int(m.group(2), 0)
        expression = value_expression(new, offset, "long")
        if expression is None:
            return m.group(0)
        count += 1
        return expression
    text = re.sub(r"\bFT_LONG_IN\(\s*\(?\s*" + name + r"\s*(?:\+\s*" + NUM + r")?\s*\)?\s*,\s*" + NUM + r"\s*\)",
                  macro, text)
    # ((T *)(NOM + d))[i]
    def indexed(m):
        nonlocal count
        access_type, offset, index = m.group(1), int(m.group(2), 0), m.group(3).strip()
        found = element(offset)
        if not found:
            return m.group(0)
        path, size = found
        type_size = 1 if " ".join(access_type.split()) in BYTE_TYPES else 8 if access_type == "double" else 4
        if type_size != size or not path.endswith("[0]"):
            return m.group(0)
        count += 1
        base = path[:-3]
        return f"{new}.{base}[{index}]"
    text = re.sub(r"\(\s*\(\s*" + TYPE + r"\s*\*\s*\)\s*\(\s*" + name + r"\s*\+\s*" + NUM + r"\s*\)\s*\)\s*\[([^\[\]]+)\]",
                  indexed, text)
    # *(T *)(void *)(NOM + d), avec ou sans parenthèses autour
    def value(m):
        nonlocal count
        expression = value_expression(new, int(m.group(2), 0), m.group(1))
        if expression is None:
            return m.group(0)
        count += 1
        return expression
    text = re.sub(r"\(\s*\*\s*\(\s*" + TYPE + r"\s*\*\s*\)\s*(?:\(\s*void\s*\*\s*\)\s*)?\(\s*" + name + r"\s*\+\s*" + NUM + r"\s*\)\s*\)",
                  value, text)
    text = re.sub(r"\*\s*\(\s*" + TYPE + r"\s*\*\s*\)\s*(?:\(\s*void\s*\*\s*\)\s*)?\(\s*" + name + r"\s*\+\s*" + NUM + r"\s*\)",
                  value, text)
    # (T *)(NOM + d)  ->  (T *)&NOM.chemin
    def pointer(m):
        nonlocal count
        found = element(int(m.group(2), 0))
        if not found:
            return m.group(0)
        count += 1
        return f"({m.group(1)} *)&{new}.{found[0]}"
    text = re.sub(r"\(\s*" + TYPE + r"\s*\*\s*\)\s*\(\s*" + name + r"\s*\+\s*" + NUM + r"\s*\)", pointer, text)
    return text, count


def main() -> int:
    dry_run = "--dry-run" in sys.argv
    total = 0
    for path in sorted(ROOT.rglob("*")):
        if path.suffix not in (".c", ".cpp", ".h"):
            continue
        raw = path.read_bytes().decode("utf-8")
        newline = "\r\n" if "\r\n" in raw else "\n"
        text = raw.replace("\r\n", "\n")
        changed = 0
        for old, new in NAMES.items():
            text, count = rewrite(text, old, new)
            changed += count
        if changed:
            total += changed
            print(f"{changed:4d}  {path.relative_to(ROOT).as_posix()}")
            if not dry_run:
                path.write_bytes(text.replace("\n", newline).encode("utf-8"))
    print(f"{total} accès réécrits")
    return 0


if __name__ == "__main__":
    sys.exit(main())
