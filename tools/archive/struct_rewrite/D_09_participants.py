"""Agent D, lot 9 : les vues partielles du participant de course deviennent FtRaceParticipant.

usage : python tools/struct_rewrite/D_09_participants.py [--dry-run]

Pour chaque fichier d'application/ : le type partiel est remplacé par FtRaceParticipant
(application/race_participant.h) et ses champs par les champs nommés. Le remplacement des champs
se limite aux expressions données (préfixe), pour ne pas toucher les champs homonymes d'autres
structures du même fichier. Les définitions des types partiels sont retirées des en-têtes à la main.
"""
from __future__ import annotations

import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2] / "legacy" / "game" / "application"

KEYS = {"key_1c": "key_bindings[FT_RACE_KEY_LEFT]", "key_1d": "key_bindings[FT_RACE_KEY_RIGHT]",
        "key_1e": "key_bindings[FT_RACE_KEY_ACCELERATE]", "key_1f": "key_bindings[FT_RACE_KEY_BRAKE]",
        "key_20": "key_bindings[FT_RACE_KEY_GEAR_UP]", "key_21": "key_bindings[FT_RACE_KEY_GEAR_DOWN]",
        "key_22": "key_bindings[FT_RACE_KEY_TURBO]", "key_23": "key_bindings[FT_RACE_KEY_REAR_VIEW]"}

# (fichier, type partiel, préfixe d'accès (regex), {ancien champ: nouveau})
RULES = [
    ("race_loading.c", "FtRaceParticipantRecord", r"FT_PARTICIPANT\(record_offset\)->",
     {"value_08": "input_device", "value_0c": "gearbox", "value_10": "direction_change_counter",
      "value_14": "direction_change_threshold", "value_18": "auto_accelerate",
      "display_code": "key_bindings", "display_name": "name"}),
    ("race_loading.c", "FtVehicleParticipantPartial", r"participant->",
     {"vehicle_id_00": "vehicle_id", "control_type_04": "control_type", "display_code_3c": "name"}),
    ("race_presentation.c", "FtRaceFrameParticipantPartial", r"(?:->|\.)",
     {"viewport_left_2c": "view_left", "viewport_top_30": "view_top",
      "viewport_right_34": "view_right", "viewport_bottom_38": "view_bottom"}),
    ("race_presentation.c", "FtRaceParticipantRenderRegion", r"(?:->|\.)",
     {"left_2c": "view_left", "top_30": "view_top", "right_34": "view_right", "bottom_38": "view_bottom"}),
    ("render_debug_telemetry.c", "FtDebugTelemetryParticipant", r"FT_TELEMETRY_FT_TRACK_RECORD->",
     {"field_04": "control_type"}),
    ("format_race_time.c", "FtRaceParticipant40960", r"participant->",
     {"field_2c": "view_left", "field_30": "view_top", "field_34": "view_right", "field_38": "view_bottom"}),
    ("timed_messages.c", "FtTimedMessageParticipantView", r"(?:->|\.)",
     {"left_2c": "view_left", "right_34": "view_right", "top_38": "view_bottom"}),
    ("update_frame_and_race_timers.c", "FtRaceParticipantControlPartial", r"(?:->|\.)",
     {"control_mode_08": "input_device"}),
    ("process_race_frame_input_and_state.c", "FtActiveParticipantControl21BC0", r"FT_ACTIVE_PARTICIPANT21BC0->",
     dict({"control_mode_08": "input_device", "field_0c": "gearbox", "field_18": "auto_accelerate",
           "last_key_24": "last_steering_key", "last_key_28": "last_gear_key"}, **KEYS)),
    ("handle_race_elimination.c", "FtRaceEliminationParticipant23620", r"FT_PARTICIPANTS_23620\[[^\]]+\]\.",
     {"field_04": "control_type", "text_3c": "name"}),
    ("game_lifecycle_graphics.c", "FtMultiplayerParticipantPartial", r"(?:->|\.)", {}),
]
SPECIAL = [
    ("render_debug_telemetry.c", "FT_TELEMETRY_FT_TRACK_RECORD->field_50",
     "FT_TELEMETRY_FT_TRACK_RECORD[1].control_type"),
]


def main() -> int:
    dry_run = "--dry-run" in sys.argv
    by_file: dict[str, list] = {}
    for rule in RULES:
        by_file.setdefault(rule[0], []).append(rule)
    for name, rules in by_file.items():
        path = ROOT / name
        raw = path.read_bytes().decode("utf-8")
        text = raw
        for _, old_type, prefix, fields in rules:
            for old, new in fields.items():
                text = re.sub("(" + prefix + r")" + re.escape(old) + r"\b", lambda m, new=new: m.group(1) + new, text)
            text = re.sub(r"\b" + re.escape(old_type) + r"\b", "FtRaceParticipant", text)
        for special_file, old, new in SPECIAL:
            if special_file == name:
                text = text.replace(old, new)
        if text != raw:
            include = '#include "application/race_participant.h"'
            if include not in text:
                first = re.search(r'^#include[^\n]*\n', text, re.M)
                text = text[:first.end()] + include + ("\r\n" if "\r\n" in text else "\n") + text[first.end():]
            print(f"{name}: réécrit")
            if not dry_run:
                path.write_bytes(text.encode("utf-8"))
    return 0


if __name__ == "__main__":
    sys.exit(main())
