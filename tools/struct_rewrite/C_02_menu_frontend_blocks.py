"""Étape 4 (périmètre C) : accès aux huit blocs de la séquence des menus lus seulement par le rendu
des menus (types dans legacy/game/renderer/menu_frontend_state.h).

usage : python tools/struct_rewrite/C_02_menu_frontend_blocks.py
Remplacements textuels exacts, chacun vérifié présent ; à appliquer après la table
docs/renames/C_07_menu_frontend_blocks.csv.
"""
from __future__ import annotations

import pathlib

ROOT = pathlib.Path(__file__).resolve().parents[2]

FRONTEND = [
    ("    long record_offset;\n", "    long pad_index;\n"),
    ("            record_offset = 0;\n", "            pad_index = 0;\n"),
    ("                record_offset += 4;\n", "                ++pad_index;\n"),
    ("*(long *)(void *)(g_menu_pad_button_latches + record_offset + 8)",
     "g_menu_pad_button_latches.is_back_held[pad_index]"),
    ("*(long *)(void *)(g_menu_pad_button_latches + record_offset)",
     "g_menu_pad_button_latches.is_confirm_held[pad_index]"),
    ("*(long *)(void *)(g_menu_pad_axis_latches + record_offset + 8)",
     "g_menu_pad_axis_latches.is_vertical_held[pad_index]"),
    ("*(long *)(void *)(g_menu_pad_axis_latches + record_offset)",
     "g_menu_pad_axis_latches.is_horizontal_held[pad_index]"),
    ("#define FT_FRONTEND_SELECTED_TRACK FT_LONG_IN(g_menu_applied_cd_track_setting, 0)\n", ""),
    ("FT_FRONTEND_SELECTED_TRACK", "g_menu_applied_cd_track_setting"),
    ("#define FT_FRONTEND_FRAME_COUNT FT_LONG_IN(g_menu_frame_count, 0)\n", ""),
    ("FT_FRONTEND_FRAME_COUNT = FT_FRONTEND_FRAME_COUNT + 1;", "++g_menu_frame_count;"),
    ("#define g_FtAlias_g_FtObservedAbsoluteData_004BE86C_004BE870 \\\n"
     "    (*(FtAddress32 *)(void *)((unsigned char *)g_menu_color_table + 4))\n", ""),
    ("g_FtAlias_g_FtObservedAbsoluteData_004BE86C_004BE870", "g_menu_color_table.allocation"),
    ("FT_ADDRESS_IN(g_menu_color_table, 0)", "g_menu_color_table.table"),
    ("FT_ADDRESS_IN(g_menu_color_table, 4)", "g_menu_color_table.allocation"),
    ("FT_ADDRESS_IN(g_menu_palette_resources, 0)", "g_menu_palette_resources.palette"),
    ("((unsigned long *)(void *)(g_menu_palette_resources + 4))",
     "(g_menu_palette_resources.sprite_handles)"),
    ("FT_ADDRESS_IN(g_menu_ign_logo_picture, 0)", "g_menu_ign_logo_picture"),
    ("FT_ADDRESS_IN(g_menu_flags_picture, 0)", "g_menu_flags_picture"),
]

INITIALIZE = [
    ("#define FT_MENU_FRAME_COUNT (*(long *)g_menu_frame_count)\n", ""),
    ("FT_MENU_FRAME_COUNT = index;", "g_menu_frame_count = index;"),
    ("#define FT_MENU_ALLOC_D FT_ADDRESS_IN(g_menu_palette_resources, 0)\n", ""),
    ("FT_MENU_ALLOC_D", "g_menu_palette_resources.palette"),
    ("#define FT_MENU_ALLOC_F FT_ADDRESS_IN(g_menu_ign_logo_picture, 0)\n", ""),
    ("FT_MENU_ALLOC_F", "g_menu_ign_logo_picture"),
    ("#define FT_MENU_ALLOC_H FT_ADDRESS_IN(g_menu_flags_picture, 0)\n", ""),
    ("FT_MENU_ALLOC_H", "g_menu_flags_picture"),
    ("/* Five renderer handles at 004BE618, released by ft_gfx_shutdown_game_runtime_resources. */\n"
     "#define FT_MENU_RENDER_HANDLES ((long *)(void *)(g_menu_palette_resources + 4))\n", ""),
    ("FT_MENU_RENDER_HANDLES[index]", "g_menu_palette_resources.sprite_handles[index]"),
    ("#define FT_MENU_FIELD_004BE5E0 FT_LONG_IN(g_menu_pad_axis_latches, 0)\n"
     "#define FT_MENU_FIELD_004BE5E4 FT_LONG_IN(g_menu_pad_axis_latches, 4)\n"
     "#define FT_MENU_FIELD_004BE5E8 FT_LONG_IN(g_menu_pad_axis_latches, 8)\n"
     "#define FT_MENU_FIELD_004BE5EC FT_LONG_IN(g_menu_pad_axis_latches, 12)\n", ""),
    ("#define FT_MENU_FIELD_004BE830 FT_LONG_IN(g_menu_pad_button_latches, 0)\n"
     "#define FT_MENU_FIELD_004BE834 FT_LONG_IN(g_menu_pad_button_latches, 4)\n"
     "#define FT_MENU_FIELD_004BE838 FT_LONG_IN(g_menu_pad_button_latches, 8)\n"
     "#define FT_MENU_FIELD_004BE83C FT_LONG_IN(g_menu_pad_button_latches, 12)\n", ""),
    ("    (*(long *)&FT_MENU_FIELD_004BE5E0) = 0;\n"
     "    (*(long *)&FT_MENU_FIELD_004BE5E4) = 0;\n"
     "    (*(long *)&FT_MENU_FIELD_004BE5E8) = 0;\n"
     "    (*(long *)&FT_MENU_FIELD_004BE5EC) = 0;\n",
     "    g_menu_pad_axis_latches.is_horizontal_held[0] = 0;\n"
     "    g_menu_pad_axis_latches.is_horizontal_held[1] = 0;\n"
     "    g_menu_pad_axis_latches.is_vertical_held[0] = 0;\n"
     "    g_menu_pad_axis_latches.is_vertical_held[1] = 0;\n"),
    ("    FT_MENU_FIELD_004BE830 = 0;\n"
     "    FT_MENU_FIELD_004BE834 = 0;\n"
     "    FT_MENU_FIELD_004BE838 = 0;\n"
     "    FT_MENU_FIELD_004BE83C = 0;\n",
     "    g_menu_pad_button_latches.is_confirm_held[0] = 0;\n"
     "    g_menu_pad_button_latches.is_confirm_held[1] = 0;\n"
     "    g_menu_pad_button_latches.is_back_held[0] = 0;\n"
     "    g_menu_pad_button_latches.is_back_held[1] = 0;\n"),
    ("FT_LONG_IN(g_menu_applied_cd_track_setting, 0) = -99;",
     "g_menu_applied_cd_track_setting = FT_MENU_CD_TRACK_SETTING_NONE;"),
]

FILES = {
    "legacy/game/renderer/update_frontend_sequence_frame.cpp": FRONTEND,
    "legacy/game/renderer/initialize_menu_resources_and_state.cpp": INITIALIZE,
}


def main() -> None:
    for relative, replacements in FILES.items():
        path = ROOT / relative
        raw = path.read_bytes().decode("utf-8")
        newline = "\r\n" if "\r\n" in raw else "\n"
        text = raw.replace("\r\n", "\n")
        for old, new in replacements:
            if old not in text:
                raise SystemExit(f"{relative} : introuvable : {old!r}")
            text = text.replace(old, new)
        path.write_bytes(text.replace("\n", newline).encode("utf-8"))
        print(f"{len(replacements):4d}  {relative}")


if __name__ == "__main__":
    main()
