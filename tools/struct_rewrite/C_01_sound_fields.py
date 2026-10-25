"""Étape 4 (périmètre C) : noms des champs des structures du son (legacy/common/audio/audio.h).

usage : python tools/struct_rewrite/C_01_sound_fields.py

Les champs field_XX sont nommés dans les seuls accès à FtAudioSoundRequest, FtAudioVoice et
FtAudioSystemConfig : chaque fichier listé a ses préfixes d'accès (variable ou macro de ce type),
pour ne pas toucher aux champs homonymes d'autres structures.
"""
from __future__ import annotations

import pathlib
import re

ROOT = pathlib.Path(__file__).resolve().parents[2]

REQUEST = {
    "lookup_key_00": "bank_index",
    "lookup_key_04": "block_index",
    "lookup_key_08": "resource_index",
    "field_0c": "loop_count",
    "attenuated_field_10": "volume",
    "field_14": "playback_rate_hz",
    "field_18": "priority_bias",
    "field_1c": "is_kept_when_finished",
}
VOICE = {
    "resource_00": "resource",
    "field_04": "sample_position",
    "field_08": "sample_position_fraction",
    "field_0c": "volume",
    "field_10": "playback_rate_hz",
    "field_14": "loops_left",
    "field_18": "priority_bias",
    "field_1c": "is_kept_when_finished",
    "next_20": "next",
}
CONFIG = {
    "field_00": "output_lead_frame_count",
    "field_04": "unread_setting",
    "field_08": "mixed_voice_count",
}

# fichier -> liste de (préfixe d'accès en regex, table des champs)
ACCESSES = {
    "legacy/engine/audio/sound_runtime.c": [
        (r"\brequest->", REQUEST), (r"\bvoice->", VOICE), (r"\bconfig->", CONFIG)],
    "legacy/engine/audio/sound_backend.c": [
        (r"\bvoice->", VOICE), (r"\bprevious->", VOICE), (r"\bFT_CURRENT_VOICE->", VOICE),
        (r"\bvoices\[[^\]]+\]->", VOICE)],
    "legacy/game/audio/positional_sound.c": [(r"\bFT_SOUND_REQUEST\.", REQUEST)],
    "legacy/game/renderer/configure_current_display_mode.c": [
        (r"\bFT_NON_POSITIONAL_SOUND_REQUEST\.", REQUEST),
        (r"\bg_menu_sound_initialization_field00\.", CONFIG)],
    "legacy/game/simulation/update_car_looping_sound_voices.c": [(r"\bvoice->", VOICE)],
    "legacy/game/simulation/update_world_object_sound_voices.c": [(r"\bvoice->", VOICE)],
    "legacy/game/simulation/update_active_car_simulation.c": [(r"\bvoice->", VOICE)],
    "legacy/game/simulation/update_active_car_sound_response.c": [(r"\bvoice->", VOICE)],
    "legacy/game/simulation/emit_active_car_sound_and_particle_burst.c": [(r"\bvoice->", VOICE)],
}


def main() -> None:
    for relative, rules in ACCESSES.items():
        path = ROOT / relative
        raw = path.read_bytes()
        text = raw.decode("utf-8")
        count = 0
        for prefix, fields in rules:
            pattern = re.compile("(" + prefix + r")(" + "|".join(fields) + r")\b")
            text, n = pattern.subn(lambda m: m.group(1) + fields[m.group(2)], text)
            count += n
        if count:
            path.write_bytes(text.encode("utf-8"))
        print(f"{count:4d}  {relative}")


if __name__ == "__main__":
    main()
