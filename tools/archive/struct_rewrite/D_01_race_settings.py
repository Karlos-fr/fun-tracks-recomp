"""Agent D, lot 1 : réglages recopiés au départ de la course (0x00418C70) et état de course voisin.

usage : python tools/struct_rewrite/D_01_race_settings.py [--dry-run]
Table des noms : docs/renames/D_01_race_settings.csv (renommages simples par tools/rename_symbols.py).
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from D_layout import Block, Field, main_for  # noqa: E402

LINKS = "reconstruction/global_data_links.h"

BLOCKS = [
    Block("g_FtObservedAbsoluteData_00525E68", "", "", LINKS, split=True, fields=[
        Field("g_race_has_perspective_polygons", 0x00, "int32_t"),
        Field("g_race_track_effect_emitters", 0x04, "FtAddress32"),
        Field("g_race_result_order", 0x08, "int32_t", [8]),
        Field("g_race_unused_after_result_order", 0x28, "int32_t"),
    ]),
    Block("g_FtObservedAbsoluteData_00552E58", "g_race_has_skid_marks", "int32_t", LINKS, old_is_array=True),
    Block("g_FtObservedAbsoluteData_00553084", "g_race_has_obstacles", "int32_t", LINKS),
    Block("g_FtObservedAbsoluteData_00563DBC", "g_race_is_sound_effects_enabled", "int32_t", LINKS),
    Block("g_FtObservedAbsoluteData_0054F958", "g_race_sound_mixer_scale_row_count", "int32_t", LINKS),
    Block("g_FtObservedAbsoluteData_00527F20", "g_race_sound_mixer_second_word", "int32_t", LINKS),
    Block("g_FtObservedAbsoluteData_00553068", "g_race_is_ghost_car_enabled", "int32_t",
          LINKS),
    Block("g_FtObservedAbsoluteData_0058A434", "", "", LINKS, split=True, fields=[
        Field("g_race_observed_car_index", 0x00, "int32_t"),
        Field("g_race_sound_effects_volume", 0x04, "int32_t"),
    ]),
    Block("g_FtObservedAbsoluteData_0054F988", "", "", LINKS, split=True, fields=[
        Field("g_race_retry_or_quit_choice", 0x00, "int32_t"),
        Field("g_race_player_view_count", 0x04, "int32_t"),
    ]),
    Block("g_FtObservedAbsoluteData_00563C64", "", "", LINKS, split=True, fields=[
        Field("g_race_unread_reset_value", 0x00, "int32_t"),
        Field("g_race_world_object_kind_table", 0x04, "FtAddress32"),
        Field("g_race_view_size_index", 0x08, "int32_t"),
    ]),
    Block("g_FtObservedAbsoluteData_00563BD0", "", "", LINKS, split=True, fields=[
        Field("g_race_animated_object_step_accumulator", 0x00, "double"),
        Field("g_race_panel_secondary_picture", 0x08, "FtAddress32"),
        Field("g_race_panel_picture", 0x0C, "FtAddress32"),
        Field("g_race_has_smoke", 0x10, "int32_t"),
    ]),
    Block("g_FtObservedAbsoluteData_005530D0", "g_race_sound_initialization_config",
          "FtSoundInitializationConfigPartial", LINKS, fields=[
        Field("field_00", 0x00, "uint32_t"),
        Field("field_04", 0x04, "uint32_t"),
        Field("field_08", 0x08, "uint16_t"),
    ]),
]

if __name__ == "__main__":
    sys.exit(main_for(BLOCKS))
