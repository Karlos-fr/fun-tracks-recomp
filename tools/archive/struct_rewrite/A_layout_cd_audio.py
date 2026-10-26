"""Disposition des deux blocs de l'audio CD (legacy/engine/audio/cd_audio.h), pour A_offsets.py."""

COMMAND_FIELDS = [
    ("range_end_frame", 0x000, 4, 0), ("last_disc_length_minutes", 0x004, 4, 0),
    ("current_track_position_command", 0x008, 1, 38), ("current_track_position_padding", 0x02E, 1, 2),
    ("seek_command", 0x030, 1, 26), ("seek_padding", 0x04A, 1, 6),
    ("track_position_query_command", 0x050, 1, 38), ("track_position_query_padding", 0x076, 1, 2),
    ("play_range_command", 0x078, 1, 39), ("play_range_padding", 0x09F, 1, 1),
    ("playing_mode_text", 0x0A0, 1, 8), ("mode_status_command", 0x0A8, 1, 20),
    ("current_track_command", 0x0BC, 1, 32), ("position_command", 0x0DC, 1, 24),
    ("length_command", 0x0F4, 1, 24), ("media_present_command", 0x10C, 1, 32),
    ("audio_all_on_command", 0x12C, 1, 25), ("audio_all_on_padding", 0x145, 1, 3),
    ("audio_all_off_command", 0x148, 1, 26), ("audio_all_off_padding", 0x162, 1, 2),
    ("track_count_command", 0x164, 1, 32), ("stop_command", 0x184, 1, 13),
    ("stop_padding", 0x191, 1, 3), ("play_to_end_command_template", 0x194, 1, 25),
    ("play_to_end_padding", 0x1AD, 1, 3), ("time_format_msf_command", 0x1B0, 1, 28),
    ("open_command", 0x1CC, 1, 13), ("open_padding", 0x1D9, 1, 3),
    ("close_command", 0x1DC, 1, 14), ("close_padding", 0x1EA, 1, 2),
    ("open_door_command", 0x1EC, 1, 22), ("open_door_padding", 0x202, 1, 2),
]

STATE_FIELDS = [
    ("is_media_present", 0x000, 4, 0), ("is_disc_changed", 0x004, 4, 0),
    ("position_frames", 0x008, 4, 0), ("track_position_frames", 0x00C, 4, 0),
    ("current_track", 0x010, 4, 0), ("is_playing", 0x014, 4, 0),
    ("track_minute", 0x018, 1, 0), ("track_second", 0x019, 1, 0), ("track_frame", 0x01A, 1, 0),
    ("position_minute", 0x01B, 1, 0), ("position_second", 0x01C, 1, 0),
    ("position_frame", 0x01D, 1, 0), ("padding", 0x01E, 1, 6),
    ("mci_response", 0x024, 1, 256), ("track_count", 0x124, 4, 0),
    ("track_start_frames", 0x128, 4, 150), ("track_lengths_frames", 0x380, 4, 151),
]

LAYOUTS = {"g_audio_cd_commands": COMMAND_FIELDS, "g_audio_cd_state": STATE_FIELDS}
