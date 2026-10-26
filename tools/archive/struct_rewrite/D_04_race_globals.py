"""Agent D, lot 4 : blocs de course de global_data_links.c (état de course, météo, interface).

usage : python tools/struct_rewrite/D_04_race_globals.py [--dry-run]
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from D_layout import Block, Field, main_for  # noqa: E402

H = "reconstruction/global_data_links.h"


def scalar(old, new, ctype="int32_t"):
    return Block(old, new, ctype, H)


def table(old, new, ctype, count):
    return Block(old, new, ctype, H, fields=[Field("", 0, ctype, [count])])


def split(old, *fields):
    return Block(old, "", "", H, split=True, fields=list(fields))


BLOCKS = [
    split("g_FtObservedAbsoluteData_00525E18",
          Field("g_race_unused_before_presentation_pulse", 0x00, "int32_t", [5]),
          Field("g_race_presentation_pulse", 0x14, "float"),
          Field("g_sim_snow_sway_phase_by_camera", 0x18, "double", [2])),
    scalar("g_FtObservedAbsoluteData_00525E44", "g_race_ghost_time_cs"),
    table("g_FtObservedAbsoluteData_0058A450", "g_race_ghost_driver_name", "char", 16),
    table("g_FtObservedAbsoluteData_00527F40", "g_race_finish_banner_timers", "int32_t", 11),
    scalar("g_FtObservedAbsoluteData_0054F904", "g_sim_collision_object_table", "FtAddress32"),
    split("g_FtObservedAbsoluteData_0054F974",
          Field("g_race_level_texture_size", 0x00, "int32_t"),
          Field("g_race_is_score_table_visible", 0x04, "int32_t")),
    scalar("g_FtObservedAbsoluteData_0054F9A0", "g_race_simulation_step_accumulator", "double"),
    scalar("g_FtObservedAbsoluteData_0054F9D0", "g_race_result_reveal_row"),
    scalar("g_FtObservedAbsoluteData_00552F18", "g_race_session_stage"),
    scalar("g_FtObservedAbsoluteData_00553030", "g_sim_weather_spatial_owners", "FtAddress32"),
    table("g_FtObservedAbsoluteData_005530F0", "g_race_level_texture_addresses", "FtAddress32", 50),
    table("g_FtObservedAbsoluteData_005531C0", "g_race_hud_slot_triggered", "int32_t", 4),
    table("g_FtObservedAbsoluteData_00553300", "g_race_wheel_offsets_z", "int32_t", 44),
    table("g_FtObservedAbsoluteData_005533B0", "g_race_wheel_offsets_x", "int32_t", 44),
    split("g_FtObservedAbsoluteData_00553780",
          Field("g_race_hud_configuration", 0x00, "FtAddress32"),
          Field("g_race_track_section_table", 0x04, "FtAddress32"),
          Field("g_race_car_name_objects", 0x08, "FtAddress32")),
    scalar("g_FtObservedAbsoluteData_00563BF8", "g_race_panel_picture_pitch"),
    split("g_FtObservedAbsoluteData_00563C14",
          Field("g_race_editor_mode", 0x00, "int32_t"),
          Field("g_race_last_key_code", 0x04, "int32_t")),
    split("g_FtObservedAbsoluteData_00563C30",
          Field("g_sim_weather_secondary_bounds", 0x00, "FtAddress32"),
          Field("g_race_level_info", 0x04, "FtAddress32"),
          Field("g_race_hud_sequence_state", 0x08, "int32_t")),
    split("g_FtObservedAbsoluteData_00563C58",
          Field("g_race_render_target_descriptor", 0x00, "FtAddress32"),
          Field("g_race_editor_car_index", 0x04, "int32_t")),
    table("g_FtObservedAbsoluteData_00563D00", "g_race_track_scores", "int32_t", 8),
    table("g_FtObservedAbsoluteData_00563D28", "g_sim_precipitation_offset_x_by_camera", "int32_t", 2),
    table("g_FtObservedAbsoluteData_00563D38", "g_sim_precipitation_offset_y_by_camera", "int32_t", 2),
    split("g_FtObservedAbsoluteData_00563D44",
          Field("g_race_network_sync_car_index", 0x00, "int32_t"),
          Field("g_race_animated_object_clock", 0x04, "double"),
          Field("g_race_signs_picture", 0x0C, "FtAddress32")),
    scalar("g_FtObservedAbsoluteData_00563D8C", "g_race_end_request"),
    scalar("g_FtObservedAbsoluteData_00563D94", "g_race_panel_layout", "FtAddress32"),
    scalar("g_FtObservedAbsoluteData_00563DAC", "g_sim_car_mesh_point_table", "FtAddress32"),
    split("g_FtObservedAbsoluteData_00563E08",
          Field("g_race_result_reveal_width", 0x00, "int32_t"),
          Field("g_race_unused_after_reveal_width", 0x04, "int32_t")),
    scalar("g_FtObservedAbsoluteData_0058C8A8", "g_race_ghost_car_sound_handle"),
    scalar("g_FtObservedAbsoluteData_005A20E0", "g_race_next_track_index"),
    scalar("g_FtObservedAbsoluteData_005C53A8", "g_render_world_object_filter"),
    table("g_FtObservedAbsoluteData_005D4D44", "g_game_unused_bss_tail", "int32_t", 3),
    split("g_FtObservedAbsoluteData_004C5488",
          Field("g_track_geometry_table_by_track", 0x00, "int16_t", [8]),
          Field("g_sim_track_collision_results", 0x10, "int32_t", [16]),
          Field("g_sim_track_collision_positions_x", 0x50, "int32_t", [10])),
]

if __name__ == "__main__":
    sys.exit(main_for(BLOCKS))
