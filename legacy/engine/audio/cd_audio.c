/* Audit 2026-10-17: reconstructed bodies 0x00457C40-0x00458365 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/*
 * CD audio status, playback and position helpers.
 *
 * Probable original compilation unit: 0x00457C40-0x00458366
 * Compiler profile: MSVC 4.2 /O2
 */
#include <stdlib.h>
#include <string.h>

#include "audio/cd_audio.h"

#define FT_MCI_RESPONSE_SIZE 256


/* Origine : 0x00457C40 IsCdAudioPlaying. */
long ft_audio_is_cd_audio_playing(void)
{
    if (mciSendStringA(
            g_audio_cd_commands.mode_status_command,
            g_audio_cd_state.mci_response,
            FT_MCI_RESPONSE_SIZE,
            0) != 0) {
        return 0;
    }

    return strstr(
               g_audio_cd_state.mci_response,
               g_audio_cd_commands.playing_mode_text) != 0;
}

__declspec(dllimport) unsigned long FT_STDCALL mciSendStringA(
    const char *, char *, unsigned long, FtAddress32);


/* Origine : 0x00457C80 UpdateCdAudioStatus. */
long ft_audio_update_cd_audio_status(void)
{
    long value;
    long packed_position;

    if (mciSendStringA(g_audio_cd_commands.media_present_command, g_audio_cd_state.mci_response, 0x100u, 0) != 0) {
        g_audio_cd_state.is_media_present = 0;
        return 0;
    }

    g_audio_cd_state.is_media_present = 1;
    if (mciSendStringA(g_audio_cd_commands.length_command, g_audio_cd_state.mci_response, 0x100u, 0) != 0) {
        return 0;
    }

    value = atoi(g_audio_cd_state.mci_response);
    if (value != g_audio_cd_commands.last_disc_length_minutes) {
        g_audio_cd_state.is_disc_changed = 1;
        g_audio_cd_commands.last_disc_length_minutes = value;
    } else {
        g_audio_cd_state.is_disc_changed = 0;
    }

    if (mciSendStringA(g_audio_cd_commands.position_command, g_audio_cd_state.mci_response, 0x100u, 0) != 0) {
        return 0;
    }

    g_audio_cd_state.position_frames = ft_audio_parse_cd_audio_frame_position(g_audio_cd_state.mci_response);
    packed_position = ft_audio_parse_cd_audio_msf_position(g_audio_cd_state.mci_response);
    g_audio_cd_state.position_second = (unsigned char)(packed_position >> 8);
    g_audio_cd_state.position_minute = (unsigned char)(packed_position >> 16);
    g_audio_cd_state.position_frame = (unsigned char)packed_position;

    if (mciSendStringA(g_audio_cd_commands.current_track_command, g_audio_cd_state.mci_response, 0x100u, 0) != 0) {
        return 0;
    }

    g_audio_cd_state.current_track = atoi(g_audio_cd_state.mci_response);
    g_audio_cd_state.is_playing = ft_audio_is_cd_audio_playing();
    itoa(g_audio_cd_state.current_track, (g_audio_cd_commands.current_track_position_command + 30), 10);

    if (mciSendStringA(g_audio_cd_commands.current_track_position_command, g_audio_cd_state.mci_response, 0x100u, 0) != 0) {
        return 0;
    }

    value = g_audio_cd_state.position_frames -
        ft_audio_parse_cd_audio_frame_position(g_audio_cd_state.mci_response);
    g_audio_cd_state.track_position_frames = value;
    packed_position = g_audio_cd_state.track_position_frames / 4500;
    g_audio_cd_state.track_minute = (unsigned char)packed_position;
    g_audio_cd_state.track_second =
        (unsigned char)((g_audio_cd_state.track_position_frames / 75) % 60);
    g_audio_cd_state.track_frame =
        (unsigned char)(g_audio_cd_state.track_position_frames % 75);
    return 1;
}

/* Origine : 0x00457E20 SetCdAudioOutputForLevel. */
long ft_audio_set_cd_audio_output_for_level(long level)
{
    unsigned long result;

    if (level < 0 || level > 255) {
        return 0;
    }

    if (level == 0) {
        result = mciSendStringA(
            g_audio_cd_commands.audio_all_off_command,
            g_audio_cd_state.mci_response,
            FT_MCI_RESPONSE_SIZE,
            0);
    } else {
        result = mciSendStringA(
            g_audio_cd_commands.audio_all_on_command,
            g_audio_cd_state.mci_response,
            FT_MCI_RESPONSE_SIZE,
            0);
    }

    return result == 0;
}

/* Origine : 0x00457E60 SeekCdAudioToTrack. */
long ft_audio_seek_cd_audio_to_track(long track_number)
{
    if (track_number < 1) {
        goto invalid_track;
    }
    if (g_audio_cd_state.track_count < track_number) {
        goto invalid_track;
    }
    ft_audio_seek_cd_audio_to_frame_position(g_audio_cd_state.track_start_frames[track_number]);
    return 1;

invalid_track:
    return 0;
}

/* Origine : 0x00457E90 SeekCdAudioToFramePosition. */
long ft_audio_seek_cd_audio_to_frame_position(long frame_position)
{
    ft_audio_format_cd_audio_frame_position(
        frame_position,
        g_audio_cd_commands.seek_command + 16);
    return mciSendStringA(
        g_audio_cd_commands.seek_command,
        g_audio_cd_state.mci_response,
        FT_MCI_RESPONSE_SIZE,
        0) == 0;
}

/* Longueur de chaque piste à partir de first_track : écart entre son début et celui de la suivante.
 * Développée dans ft_audio_read_cd_audio_disc_track_information (aucun corps séparé à l'origine). */
static __inline void __cdecl calculate_track_lengths(long first_track)
{
    long track;
    long count;

    if (g_audio_cd_state.track_count >= first_track) {
        track = first_track;
        do {
            g_audio_cd_state.track_lengths_frames[track] =
                g_audio_cd_state.track_start_frames[track + 1] -
                g_audio_cd_state.track_start_frames[track];
            ++track;
            count = g_audio_cd_state.track_count;
        } while (track <= count);
    }
}

/* Origine : 0x00457ED0 ReadCdAudioDiscTrackInformation. */
long ft_audio_read_cd_audio_disc_track_information(void)
{
    long track_number;
    long track_length;

    /* A direct DLL import keeps PUSH 0 before the cached IAT load. */
    if (mciSendStringA(
            g_audio_cd_commands.track_count_command,
            g_audio_cd_state.mci_response,
            FT_MCI_RESPONSE_SIZE,
            0) != 0) {
        return 0;
    }

    g_audio_cd_state.track_count = atoi(g_audio_cd_state.mci_response);
    if (mciSendStringA(
            g_audio_cd_commands.length_command,
            g_audio_cd_state.mci_response,
            FT_MCI_RESPONSE_SIZE,
            0) != 0) {
        return 0;
    }

    g_audio_cd_state.track_lengths_frames[0] =
        ft_audio_parse_cd_audio_frame_position(g_audio_cd_state.mci_response);
    track_number = 1;
    if (g_audio_cd_state.track_count >= track_number) {
        do {
            itoa(
                track_number,
                g_audio_cd_commands.track_position_query_command + 30,
                10);
            if (mciSendStringA(
                    g_audio_cd_commands.track_position_query_command,
                    g_audio_cd_state.mci_response,
                    FT_MCI_RESPONSE_SIZE,
                    0) != 0) {
                return 0;
            }
            g_audio_cd_state.track_start_frames[track_number++] =
                ft_audio_parse_cd_audio_frame_position(g_audio_cd_state.mci_response);
        } while (g_audio_cd_state.track_count >= track_number);
    }

    /* Fin du disque, rangée après la dernière piste.
     * Bizarrerie d'origine : elle part de track_start_frames[0], qui vaut 0 à la première lecture
     * puis le début de la piste 1 laissé par la lecture précédente ; la dernière piste paraît donc
     * plus courte (de ce début, environ 2 s) à la première lecture de la table. */
    track_length = g_audio_cd_state.track_start_frames[0];
    track_length += g_audio_cd_state.track_lengths_frames[0];
    g_audio_cd_state.track_start_frames[track_number] = track_length;

    calculate_track_lengths(1);

    g_audio_cd_state.track_start_frames[0] =
        g_audio_cd_state.track_start_frames[1];
    return 1;
}

/* Origine : 0x00457FE0 PlayEntireCdAudioDisc. */
long ft_audio_play_entire_cd_audio_disc(void)
{
    ft_audio_play_cd_audio_range(
        g_audio_cd_state.track_start_frames[0],
        g_audio_cd_state.track_lengths_frames[0]);
    return 1;
}


/* Origine : 0x00458000 PlayCdAudioTrack. */
long ft_audio_play_cd_audio_track(long track_number)
{
    if (track_number > g_audio_cd_state.track_count || track_number < 1) {
        return 0;
    }
    ft_audio_play_cd_audio_range(g_audio_cd_state.track_start_frames[track_number],
        g_audio_cd_state.track_lengths_frames[track_number]);
    return 1;
}

/* Origine : 0x00458040 PlayCdAudioTrackRange. */
/*
 * Play the inclusive track range using its first position and final length.
 * Parameters: first_track and last_track are one-based track indices.
 * Returns: 0 for a rejected range, 1 after issuing the playback request.
 */
long ft_audio_play_cd_audio_track_range(long first_track, long last_track)
{
    long start_position;
    long length;

    if (first_track <= g_audio_cd_state.track_count &&
        1 <= first_track &&
        first_track <= last_track) {
        start_position = g_audio_cd_state.track_start_frames[first_track];
        length = g_audio_cd_state.track_start_frames[last_track] +
            g_audio_cd_state.track_lengths_frames[last_track] - start_position;
        ft_audio_play_cd_audio_range(start_position, length);
        return 1;
    }
    return 0;
}

/* Origine : 0x00458090 PlayCdAudioRange. */
long ft_audio_play_cd_audio_range(long start_position, long length)
{
    g_audio_cd_commands.range_end_frame = start_position + length - 1;
    ft_audio_format_cd_audio_frame_position(
        start_position,
        g_audio_cd_commands.play_range_command + 18);
    ft_audio_format_cd_audio_frame_position(
        g_audio_cd_commands.range_end_frame,
        g_audio_cd_commands.play_range_command + 30);
    return mciSendStringA(
               g_audio_cd_commands.play_range_command,
               g_audio_cd_state.mci_response,
               FT_MCI_RESPONSE_SIZE,
               0) == 0;
}

/* Origine : 0x004580F0 StopCdAudioPlayback. */
long ft_audio_stop_cd_audio_playback(void)
{
    return mciSendStringA(
        g_audio_cd_commands.stop_command,
        g_audio_cd_state.mci_response,
        FT_MCI_RESPONSE_SIZE,
        0) == 0;
}

/* Origine : 0x00458110 PlayCdAudioToStoredEndFrame. */
long ft_audio_play_cd_audio_to_stored_end_frame(void)
{
    char command[25];

    memcpy(command,
           g_audio_cd_commands.play_to_end_command_template,
           sizeof(command));
    ft_audio_format_cd_audio_frame_position(
        g_audio_cd_commands.range_end_frame,
        command + 16);
    return mciSendStringA(
               command,
               g_audio_cd_state.mci_response,
               FT_MCI_RESPONSE_SIZE,
               0) == 0;
}

/* Origine : 0x00458160 ReturnSuccessByOffset458160. */
/** Renvoie 1 ; aucun appelant connu. */
long ft_audio_return_success(void)
{
    return 1;
}

#define FT_MCI_OPEN_COMMAND g_audio_cd_commands.open_command
#define FT_MCI_RESPONSE_BUFFER g_audio_cd_state.mci_response
#define FT_MCI_AUDIO_ALL_ON_COMMAND g_audio_cd_commands.audio_all_on_command
#define FT_MCI_TIME_FORMAT_MSF_COMMAND g_audio_cd_commands.time_format_msf_command
/* Use the DLL import directly so MSVC caches it after the first two PUSHes. */
/* Origine : 0x00458170 InitializeCdAudioDevice. */
long ft_audio_initialize_cd_audio_device(void)
{
    if (mciSendStringA(
            FT_MCI_OPEN_COMMAND,
            FT_MCI_RESPONSE_BUFFER,
            FT_MCI_RESPONSE_SIZE,
            0) != 0) {
        return 0;
    }
    if (mciSendStringA(
            FT_MCI_AUDIO_ALL_ON_COMMAND,
            FT_MCI_RESPONSE_BUFFER,
            FT_MCI_RESPONSE_SIZE,
            0) != 0) {
        return 0;
    }
    return mciSendStringA(
               FT_MCI_TIME_FORMAT_MSF_COMMAND,
               FT_MCI_RESPONSE_BUFFER,
               FT_MCI_RESPONSE_SIZE,
               0) == 0;
}

/* Origine : 0x004581D0 CloseCdAudioDevice. */
long ft_audio_close_cd_audio_device(void)
{
    return mciSendStringA(
        g_audio_cd_commands.close_command,
        g_audio_cd_state.mci_response,
        FT_MCI_RESPONSE_SIZE,
        0) == 0;
}

/* Origine : 0x004581F0 OpenCdAudioDoor. */
long ft_audio_open_cd_audio_door(void)
{
    return mciSendStringA(
        g_audio_cd_commands.open_door_command,
        g_audio_cd_state.mci_response,
        FT_MCI_RESPONSE_SIZE,
        0) == 0;
}

/* Origine : 0x00458210 ParseCdAudioFramePosition. */
long ft_audio_parse_cd_audio_frame_position(const char *text)
{
    const char *cursor;
    long packed_position;
    long minutes;
    long seconds;
    long frames;

    cursor = text;
    while (*cursor < '0' && *cursor > '9') {
        ++cursor;
    }

    packed_position = atoi(cursor) << 16;
    while (*cursor++ != ':') {
    }
    packed_position += atoi(cursor) << 8;
    while (*cursor++ != ':') {
    }
    packed_position += atoi(cursor);

    minutes = (packed_position & 0x00ff0000) >> 16;
    seconds = (packed_position >> 8) & 0xff;
    frames = packed_position & 0xff;
    return (minutes * 60 + seconds) * 75 + frames;
}

/* Origine : 0x00458290 ParseCdAudioMsfPosition. */
long ft_audio_parse_cd_audio_msf_position(const char *text)
{
    const char *cursor;
    long packed_position;

    cursor = text;
    while (*cursor < '0' && *cursor > '9') {
        ++cursor;
    }

    packed_position = atoi(cursor) << 16;
    while (*cursor++ != ':') {
    }
    packed_position += atoi(cursor) << 8;
    while (*cursor++ != ':') {
    }
    packed_position += atoi(cursor);
    return packed_position;
}

/* Origine : 0x004582E0 FormatCdAudioFramePosition. */
long ft_audio_format_cd_audio_frame_position(long frame_position, char *text)
{
    long minutes;
    long seconds;
    long frames;

    minutes = frame_position / 4500;
    text[0] = (char)(minutes / 10 + '0');
    text[1] = (char)(minutes % 10 + '0');

    seconds = (frame_position / 75) % 60;
    text[3] = (char)(seconds / 10 + '0');
    text[4] = (char)(seconds % 10 + '0');

    frames = frame_position % 75;
    text[6] = (char)(frames / 10 + '0');
    text[7] = (char)(frames % 10 + '0');

    return 1;
}

/** Chaîne de version en tête des données du module d'origine ; aucune routine ne la lit. */
/* Origine : 0x004BA7A0 g_FtString004BA7A0. */
char g_audio_cd_version_string[] = "1.0.1";
/* Origine : 0x004BA7A8 g_FtCdAudioCommandStorage. */
FtAudioCdCommands g_audio_cd_commands = {
    0,
    0,
    "status cdaudio position track XXX",
    {0},
    "seek cdaudio to 00:00:00",
    {0},
    "status cdaudio position track XXX",
    {0},
    "play cdaudio from XX:XX:XX to XX:XX:XX",
    {0},
    "playing",
    "status cdaudio mode",
    "status cdaudio current track",
    "status cdaudio position",
    "status cdaudio length",
    "status cdaudio media present",
    "set cdaudio audio all on",
    {0},
    "set cdaudio audio all off",
    {0},
    "status cdaudio number of tracks",
    "stop cdaudio",
    {0},
    "play cdaudio to XX:XX:XX",
    {0},
    "set cdaudio time format msf",
    "open cdaudio",
    {0},
    "close cdaudio",
    {0},
    "set cdaudio door open",
    {0},
};


/* Origine : 0x0050EF4C g_FtCdAudioStateStorage. */
FtAudioCdState g_audio_cd_state;
