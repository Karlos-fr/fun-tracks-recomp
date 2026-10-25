"""Agent D, lot 2 : données de game_lifecycle_graphics.c (cycle de vie, tables de course initialisées).

usage : python tools/struct_rewrite/D_02_game_lifecycle.py [--dry-run]
Renommages simples : docs/renames/D_02_game_lifecycle.csv (tools/rename_symbols.py), à appliquer après.
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from D_layout import Block, Field, main_for  # noqa: E402

HEADER = "reconstruction/global_data_links.h"

BLOCKS = [
    Block("g_FtObservedAbsoluteData_00494990", "", "", HEADER, split=True, fields=[
        Field("g_game_debug_forces_car_effects", 0x00, "int32_t"),
        Field("g_game_debug_frame_rate_enabled", 0x04, "int32_t"),
        Field("g_game_unread_level_surface_flag", 0x08, "int32_t"),
    ]),
    Block("g_FtObservedInitializedBlock_00497290", "g_race_participant_start_order", "int32_t", HEADER,
          fields=[Field("", 0, "int32_t", [8])]),
    Block("g_FtObservedAbsoluteData_004974D8", "g_race_panel_layout_s", "int32_t", HEADER,
          fields=[Field("", 0, "int32_t", [144])]),
    Block("g_FtObservedAbsoluteData_00497718", "g_race_panel_layout_n", "int32_t", HEADER,
          fields=[Field("", 0, "int32_t", [144])]),
    Block("g_FtObservedAbsoluteData_00497958", "", "", HEADER, split=True, fields=[
        Field("g_race_panel_layout_h", 0x000, "int32_t", [144]),
        Field("g_race_default_render_target_descriptor", 0x240, "int32_t", [4]),
    ]),
    Block("g_FtObservedAbsoluteData_00497C08", "g_race_hud_configuration_s", "int32_t", HEADER,
          fields=[Field("", 0, "int32_t", [28])]),
    Block("g_FtObservedAbsoluteData_00497C78", "g_race_hud_configuration_n", "int32_t", HEADER,
          fields=[Field("", 0, "int32_t", [28])]),
    Block("g_FtObservedAbsoluteData_00497CE8", "", "", HEADER, split=True, fields=[
        Field("g_race_hud_configuration_h", 0x000, "int32_t", [28]),
        Field("g_race_sign_icon_order_by_difficulty", 0x070, "int32_t", [4, 20]),
        Field("g_race_default_cd_track_by_track", 0x1B0, "int32_t", [8]),
        Field("g_race_track_fill_colours", 0x1D0, "int32_t", [8]),
        Field("g_sim_collision_object_sprite_frames", 0x1F0, "int32_t", [20]),
        Field("g_sim_type7_object_sprite_frames", 0x240, "int32_t", [44]),
    ]),
    Block("g_FtObservedInitializedBlock_00498388", "", "", HEADER, split=True, fields=[
        Field("g_sim_car_particle_frames", 0x00, "int32_t", [2, 16]),
        Field("g_sim_unused_particle_frame", 0x80, "int32_t", [4]),
        Field("g_sim_single_particle_frame", 0x90, "int32_t", [4]),
        Field("g_world_lens_flare_object_descriptor", 0xA0, "int32_t", [12]),
    ]),
    Block("g_FtObservedAbsoluteData_00498458", "g_race_unread_viewport_extents", "int32_t", HEADER,
          fields=[Field("", 0, "int32_t", [2])]),
    Block("g_FtObservedInitializedBlock_00498480", "", "", HEADER, split=True, old_elem="long", fields=[
        Field("g_race_track_order_by_difficulty", 0x00, "int32_t", [4, 7]),
        Field("g_race_unused_after_track_order", 0x70, "int32_t", [10]),
    ]),
]

if __name__ == "__main__":
    sys.exit(main_for(BLOCKS))
