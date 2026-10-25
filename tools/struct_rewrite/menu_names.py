"""Propose les noms des données des menus (pages, éléments, légendes, champs de valeur).

usage : python tools/struct_rewrite/menu_names.py <sortie.csv>

Les six banques de langue (0 anglais, 1 allemand, 2 italien, 3 espagnol, 4 suédois, 5 français) ont
chacune une table de 128 écrans (g_menu_object_bank_storage<b>) dont l'indice est l'identifiant
d'écran ; la table des transitions (0x004909E0) relie ces écrans aux choix des menus, d'où le rôle
de chaque page (SCREENS). Les éléments sont nommés d'après leur libellé anglais (ITEM_NAMES).
"""
from __future__ import annotations

import csv
import pathlib
import re
import sys

SOURCE = pathlib.Path(__file__).resolve().parents[2] / "legacy/game/application/process_main_menu_input_and_state.cpp"
LANGUAGES = ("en", "de", "it", "es", "sv", "fr")
# Identifiant d'écran (indice des tables de 128) → rôle de la page.
SCREENS = {
    0: "multiplayer", 1: "main", 2: "best_times", 4: "options", 5: "network_role",
    16: "game_mode", 20: "display_options", 21: "sound_options", 22: "player1_options",
    23: "player2_options", 24: "race_options", 38: "player1_keys", 39: "player2_keys",
    48: "player1_car", 49: "player2_car", 54: "player1_joystick_calibration",
    55: "player2_joystick_calibration", 70: "player1_pedals_calibration",
    71: "player2_pedals_calibration", 96: "track", 112: "network_session",
    116: "quit_confirmation", 117: "restore_settings_confirmation",
    118: "reset_ghost_confirmation",
}
# Libellé anglais d'un élément → nom.
ITEM_NAMES = {
    "ACC.": "accelerate", "PERSP. POLY": "perspective_polygons", "AUTO ACC": "auto_accelerate",
    "GFX OPTIONS": "display_options", "MIP MAPPING": "mip_mapping", "SFX VOLUME": "sfx_volume",
    "KEYBOARD CONFIG": "keyboard_configuration", "JOYSTICK CALIB": "joystick_calibration",
    "PEDALS CALIB": "pedals_calibration", "PURSUE MODE": "pursuit_mode",
    "PLAYER 1 OPTIONS": "player1_options", "PLAYER 2 OPTIONS": "player2_options",
    "GAME OPTIONS": "race_options",
}
# Page des circuits : ses éléments affichent les noms par des pointeurs, dans cet ordre.
TRACK_ITEMS = ("moosejaw_falls", "gold_rush", "snake_island", "lost_ruins", "yodel_peaks",
               "cape_thor", "tokyo_bullet")


def snake(label: str) -> str:
    return ITEM_NAMES.get(label) or re.sub(r"[^a-z0-9]+", "_", label.lower()).strip("_")


def definitions(text: str):
    pattern = re.compile(r"^(FtMenuTextElement|FtMenuValueField|FtMenuItem|FtMenuObjectRecord)"
                         r"\s+(\*?)(\w+)(\[\d*\])? = \{(.*?)\};", re.S | re.M)
    return [(m.group(1) + m.group(2), m.group(3), m.group(5)) for m in pattern.finditer(text)]


def main() -> int:
    text = SOURCE.read_text(encoding="utf-8", errors="replace")
    defs = definitions(text)
    texts = {name: re.findall(r'"([^"]*)"', body) for kind, name, body in defs if kind == "FtMenuTextElement"}
    items = {name: [[part.strip() for part in row.split(",")] for row in re.findall(r"\{([^{}]*)\}", body)]
             for kind, name, body in defs if kind == "FtMenuItem"}
    records = {name: body for kind, name, body in defs if kind == "FtMenuObjectRecord"}
    record_arrays = {name: [[p.strip() for p in row.split(",")] for row in re.findall(r"\{([^{}]*)\}", body)]
                     for kind, name, body in defs if kind == "FtMenuObjectRecord" and "{" in body}
    storages = {name: [entry.strip() for entry in re.sub(r"/\*.*?\*/", " ", body, flags=re.S).split(",")]
                for kind, name, body in defs if kind == "FtMenuObjectRecord*"}
    renames = {}

    def add(old, new):
        if old in renames and renames[old] != new:
            print("conflit :", old, renames[old], new)
        renames[old] = new

    # Libellés anglais des éléments, page par page, pour nommer les autres langues à l'identique.
    english_items = {}
    for bank in range(6):
        storage = storages[f"g_menu_object_bank_storage{bank}"]
        storage = [entry for entry in storage if entry]
        language = LANGUAGES[bank]
        add(f"g_menu_object_bank_storage{bank}", f"g_menu_{language}_screens")
        if bank:
            add(f"g_menu_object_bank{bank}_records", f"g_menu_{language}_pages")
        for screen, entry in enumerate(storage):
            if entry == "0":
                continue
            page = SCREENS.get(screen)
            if page is None:
                print("écran sans rôle :", bank, screen, entry)
                continue
            if bank == 0:
                record = entry.lstrip("&")
                add(record, f"g_menu_en_{page}")
                body = records[record]
                items_name = [p.strip() for p in body.split(",")][4]
            else:
                index = int(re.search(r"\[(\d+)\]", entry).group(1))
                items_name = record_arrays[f"g_menu_object_bank{bank}_records"][index][4]
            add(items_name, f"g_menu_{language}_{page}_items")
            for position, row in enumerate(items[items_name]):
                captions, value_field = row[3], row[6].lstrip("&")
                if bank == 0:
                    label = (texts.get(captions) or [None])[0]
                    if page == "track":
                        english_items[(page, position)] = TRACK_ITEMS[position]
                    elif label:
                        english_items[(page, position)] = snake(label)
                    elif captions != "0" or value_field != "0":
                        raise SystemExit(f"élément sans libellé : {page} {position}")
                    else:
                        continue
                item = english_items.get((page, position))
                if item is None:
                    if captions != "0" or value_field != "0":
                        raise SystemExit(f"élément sans équivalent anglais : {language} {page} {position}")
                    continue
                # Les trois confirmations partagent leurs légendes Oui et Non.
                owner = "confirmation" if page.endswith("_confirmation") else page
                if captions != "0":
                    add(captions, f"g_menu_{language}_{owner}_{item}_captions")
                if value_field != "0":
                    add(value_field, f"g_menu_{language}_{page}_{item}_value_field")
    add("g_app_default_menu_object", "g_menu_language_page")
    add("g_app_default_menu_object_items", "g_menu_language_items")
    with open(sys.argv[1], "w", encoding="utf-8", newline="") as handle:
        writer = csv.writer(handle, lineterminator="\n")
        writer.writerow(("old", "new"))
        writer.writerows(sorted(renames.items()))
    leftover = [name for name in texts if name not in renames]
    print(f"{len(renames)} noms ; tables de textes sans élément : {len(leftover)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
