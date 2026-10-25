"""Agent D, lot 6 : tables des voitures et du score (update_script_player_object_transforms.c),
zones de contact du lecteur de transformations.

usage : python tools/struct_rewrite/D_06_vehicle_tables.py [--dry-run]
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from D_layout import Block, Field, main_for  # noqa: E402

H = "reconstruction/global_data_links.h"


def scalar(old, new, ctype="int32_t", **kw):
    return Block(old, new, ctype, H, **kw)


def table(old, new, ctype, count, **kw):
    return Block(old, new, ctype, H, fields=[Field("", 0, ctype, [count])], **kw)


def split(old, *fields, **kw):
    return Block(old, "", "", H, split=True, fields=list(fields), **kw)


BLOCKS = [
    table("g_FtObservedInitializedBlock_00492348", "g_sim_computer_car_power_by_model", "double", 11),
    scalar("g_FtObservedAbsoluteData_004923A0", "g_sim_player_car_power_factor", "double"),
    scalar("g_FtObservedAbsoluteData_00492404", "g_sim_player_car_effect_coefficient", "int32_t",
           old_elem="long", old_is_array=False),
    split("g_FtObservedInitializedBlock_004924F8",
          Field("g_sim_car_effect_rate_by_model", 0x00, "double", [12]),
          Field("g_sim_car_drive_profiles", 0x60, "int32_t", [33, 8])),
    split("g_FtObservedAbsoluteData_00492978",
          Field("g_sim_player_drive_profiles", 0x00, "int32_t", [3, 8]),
          Field("g_sim_player_difficulty_power", 0x60, "double", [4]), old_elem="char"),
    split("g_FtObservedInitializedBlock_004929F8",
          Field("g_sim_computer_difficulty_power", 0x00, "double", [4]),
          Field("g_race_points_by_place", 0x20, "int32_t", [6]),
          Field("g_race_unused_score_table", 0x38, "int32_t", [4, 7]),
          Field("g_script_player_segment_edges", 0xA8, "int32_t", [16])),
    table("g_FtObservedAbsoluteData_004C4B50", "g_script_player_contact_z", "double", 8),
    table("g_FtObservedAbsoluteData_004C4B90", "g_script_player_contact_x", "double", 8),
    table("g_FtObservedAbsoluteData_004C4BD0", "g_script_player_animation_contact_z", "double", 8),
    table("g_FtObservedAbsoluteData_004C4C10", "g_script_player_animation_contact_x", "double", 8),
]

if __name__ == "__main__":
    sys.exit(main_for(BLOCKS))
