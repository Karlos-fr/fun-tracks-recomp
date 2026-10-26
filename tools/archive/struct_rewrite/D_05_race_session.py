"""Agent D, lot 5 : blocs de race_session.c, race_presentation.c et render_race_hud_status.c.

usage : python tools/struct_rewrite/D_05_race_session.py [--dry-run]
Les grands tampons de simulation gardent leur type d'octets : docs/renames/D_05_race_session.csv.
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
    split("g_FtObservedAbsoluteData_005285C4",
          Field("g_race_split_view_width", 0x00, "int32_t"),
          Field("g_race_is_prompt_active", 0x04, "int32_t"),
          Field("g_race_panel_resource_pitch", 0x08, "int32_t"),
          Field("g_race_is_lightning_flash", 0x0C, "int32_t")),
    table("g_FtObservedAbsoluteData_005285E0", "g_race_resource_handles", "FtAddress32", 134),
    scalar("g_FtObservedAbsoluteData_0054F948", "g_race_car_update_accumulator", "double"),
    scalar("g_FtObservedAbsoluteData_005531B8", "g_race_is_second_half_step"),
    table("g_FtObservedAbsoluteData_0054F9D8", "g_race_editor_saved_camera_position", "int32_t", 3),
    table("g_FtObservedAbsoluteData_00553098", "g_race_editor_saved_camera_angles", "int32_t", 3),
    split("g_FtObservedAbsoluteData_0055303C",
          Field("g_race_unused_before_result_scores", 0x00, "int32_t"),
          Field("g_race_result_scores", 0x04, "int32_t", [9])),
    split("g_FtObservedAbsoluteData_00553070",
          Field("g_race_revealed_result_rows", 0x00, "int32_t"),
          Field("g_track_relevant_section_count", 0x04, "int32_t"),
          Field("g_sim_world_object_sound_table", 0x08, "FtAddress32")),
    scalar("g_FtObservedAbsoluteData_00563BEC", "g_race_editor_camera_roll"),
    scalar("g_FtObservedAbsoluteData_00563C40", "g_race_editor_camera_offset_y", "double"),
    scalar("g_FtObservedAbsoluteData_00563C48", "g_race_editor_camera_offset_x", "double"),
    scalar("g_FtObservedAbsoluteData_00563C50", "g_race_editor_camera_offset_z", "double"),
    split("g_FtObservedAbsoluteData_00563D70",
          Field("g_race_sprite_scale", 0x00, "float"),
          Field("g_race_sprite_rotation", 0x04, "float")),
    split("g_FtOpaqueZeroFillRegion_00552D90",
          Field("g_race_hud_slot_x", 0x00, "int32_t", [24]),
          Field("g_race_hud_slot_y", 0x60, "int32_t", [20])),
]

if __name__ == "__main__":
    sys.exit(main_for(BLOCKS))
