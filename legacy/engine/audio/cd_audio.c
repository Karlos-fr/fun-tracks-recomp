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
            &((const char *)((unsigned char *)&g_cd_audio_command_storage + 0xa8))[0],
            &((char *)((unsigned char *)&g_cd_audio_state_storage + 0x24))[0],
            FT_MCI_RESPONSE_SIZE,
            0) != 0) {
        return 0;
    }

    return strstr(
               &((char *)((unsigned char *)&g_cd_audio_state_storage + 0x24))[0],
               &((const char *)((unsigned char *)&g_cd_audio_command_storage + 0xa0))[0]) != 0;
}

__declspec(dllimport) unsigned long FT_STDCALL mciSendStringA(
    const char *, char *, unsigned long, FtAddress32);


/* Origine : 0x00457C80 UpdateCdAudioStatus. */
long ft_audio_update_cd_audio_status(void)
{
    long value;
    long packed_position;

    if (mciSendStringA(((const char *)((unsigned char *)&g_cd_audio_command_storage + 0x10c)), (&((char *)((unsigned char *)&g_cd_audio_state_storage + 0x24))[0]), 0x100u, 0) != 0) {
        (*(long *)&g_cd_audio_state_storage) = 0;
        return 0;
    }

    (*(long *)&g_cd_audio_state_storage) = 1;
    if (mciSendStringA(((const char *)((unsigned char *)&g_cd_audio_command_storage + 0xf4)), (&((char *)((unsigned char *)&g_cd_audio_state_storage + 0x24))[0]), 0x100u, 0) != 0) {
        return 0;
    }

    value = atoi((&((char *)((unsigned char *)&g_cd_audio_state_storage + 0x24))[0]));
    if (value != (*(long *)((unsigned char *)&g_cd_audio_command_storage + 0x4))) {
        (*(long *)((unsigned char *)&g_cd_audio_state_storage + 0x4)) = 1;
        (*(long *)((unsigned char *)&g_cd_audio_command_storage + 0x4)) = value;
    } else {
        (*(long *)((unsigned char *)&g_cd_audio_state_storage + 0x4)) = 0;
    }

    if (mciSendStringA(((const char *)((unsigned char *)&g_cd_audio_command_storage + 0xdc)), (&((char *)((unsigned char *)&g_cd_audio_state_storage + 0x24))[0]), 0x100u, 0) != 0) {
        return 0;
    }

    (*(long *)((unsigned char *)&g_cd_audio_state_storage + 0x8)) = ft_audio_parse_cd_audio_frame_position((&((char *)((unsigned char *)&g_cd_audio_state_storage + 0x24))[0]));
    packed_position = ft_audio_parse_cd_audio_msf_position((&((char *)((unsigned char *)&g_cd_audio_state_storage + 0x24))[0]));
    (*(unsigned char *)((unsigned char *)&g_cd_audio_state_storage + 0x1c)) = (unsigned char)(packed_position >> 8);
    (*(unsigned char *)((unsigned char *)&g_cd_audio_state_storage + 0x1b)) = (unsigned char)(packed_position >> 16);
    (*(unsigned char *)((unsigned char *)&g_cd_audio_state_storage + 0x1d)) = (unsigned char)packed_position;

    if (mciSendStringA(((const char *)((unsigned char *)&g_cd_audio_command_storage + 0xbc)), (&((char *)((unsigned char *)&g_cd_audio_state_storage + 0x24))[0]), 0x100u, 0) != 0) {
        return 0;
    }

    (*(long *)((unsigned char *)&g_cd_audio_state_storage + 0x10)) = atoi((&((char *)((unsigned char *)&g_cd_audio_state_storage + 0x24))[0]));
    (*(long *)((unsigned char *)&g_cd_audio_state_storage + 0x14)) = ft_audio_is_cd_audio_playing();
    itoa((*(long *)((unsigned char *)&g_cd_audio_state_storage + 0x10)), (((char *)((unsigned char *)&g_cd_audio_command_storage + 0x8)) + 30), 10);

    if (mciSendStringA(((char *)((unsigned char *)&g_cd_audio_command_storage + 0x8)), (&((char *)((unsigned char *)&g_cd_audio_state_storage + 0x24))[0]), 0x100u, 0) != 0) {
        return 0;
    }

    value = (*(long *)((unsigned char *)&g_cd_audio_state_storage + 0x8)) -
        ft_audio_parse_cd_audio_frame_position((&((char *)((unsigned char *)&g_cd_audio_state_storage + 0x24))[0]));
    (*(long *)((unsigned char *)&g_cd_audio_state_storage + 0xc)) = value;
    packed_position = (*(long *)((unsigned char *)&g_cd_audio_state_storage + 0xc)) / 4500;
    (*(unsigned char *)((unsigned char *)&g_cd_audio_state_storage + 0x18)) = (unsigned char)packed_position;
    (*(unsigned char *)((unsigned char *)&g_cd_audio_state_storage + 0x19)) =
        (unsigned char)(((*(long *)((unsigned char *)&g_cd_audio_state_storage + 0xc)) / 75) % 60);
    (*(unsigned char *)((unsigned char *)&g_cd_audio_state_storage + 0x1a)) =
        (unsigned char)((*(long *)((unsigned char *)&g_cd_audio_state_storage + 0xc)) % 75);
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
            &((const char *)((unsigned char *)&g_cd_audio_command_storage + 0x148))[0],
            &((char *)((unsigned char *)&g_cd_audio_state_storage + 0x24))[0],
            FT_MCI_RESPONSE_SIZE,
            0);
    } else {
        result = mciSendStringA(
            &((const char *)((unsigned char *)&g_cd_audio_command_storage + 0x12c))[0],
            &((char *)((unsigned char *)&g_cd_audio_state_storage + 0x24))[0],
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
    if ((*(long *)((unsigned char *)&g_cd_audio_state_storage + 0x124)) < track_number) {
        goto invalid_track;
    }
    ft_audio_seek_cd_audio_to_frame_position(((long *)((unsigned char *)&g_cd_audio_state_storage + 0x128))[track_number]);
    return 1;

invalid_track:
    return 0;
}

/* Origine : 0x00457E90 SeekCdAudioToFramePosition. */
long ft_audio_seek_cd_audio_to_frame_position(long frame_position)
{
    ft_audio_format_cd_audio_frame_position(
        frame_position,
        ((char *)((unsigned char *)&g_cd_audio_command_storage + 0x30)) + 16);
    return mciSendStringA(
        ((char *)((unsigned char *)&g_cd_audio_command_storage + 0x30)),
        &((char *)((unsigned char *)&g_cd_audio_state_storage + 0x24))[0],
        FT_MCI_RESPONSE_SIZE,
        0) == 0;
}

/* Expanded into the disc-information reader; no extra COFF body is emitted.
 * Keeping the cursor inside the guarded loop gives the original ECX counter
 * and EDX difference. See historical/00457ED0/summary.json. */
static __inline void __cdecl FtCalculateTrackLengths(long length_index, long *length_base)
{
    if ((*(long *)((unsigned char *)&g_cd_audio_state_storage + 0x124)) >= length_index) {
        long *length_cursor = length_base + 1;
        long count;
        do {
            length_cursor[0] =
                *(long *)((unsigned char *)length_cursor - 596) -
                *(long *)((unsigned char *)length_cursor - 600);
            ++length_cursor;
            ++length_index;
            /* One fresh count snapshot retains CMP index,[count] / JLE. */
            count = (*(long *)((unsigned char *)&g_cd_audio_state_storage + 0x124));
        } while (length_index <= count);
    }
}

// FUNCTION: FUNWIN 0x00457ED0
long ReadCdAudioDiscTrackInformation(void)
{
    long track_number;
    long track_length;

    /* A direct DLL import keeps PUSH 0 before the cached IAT load. */
    if (mciSendStringA(
            &((const char *)((unsigned char *)&g_cd_audio_command_storage + 0x164))[0],
            &((char *)((unsigned char *)&g_cd_audio_state_storage + 0x24))[0],
            FT_MCI_RESPONSE_SIZE,
            0) != 0) {
        return 0;
    }

    (*(long *)((unsigned char *)&g_cd_audio_state_storage + 0x124)) = atoi(&((char *)((unsigned char *)&g_cd_audio_state_storage + 0x24))[0]);
    if (mciSendStringA(
            &((const char *)((unsigned char *)&g_cd_audio_command_storage + 0xf4))[0],
            &((char *)((unsigned char *)&g_cd_audio_state_storage + 0x24))[0],
            FT_MCI_RESPONSE_SIZE,
            0) != 0) {
        return 0;
    }

    ((long *)((unsigned char *)&g_cd_audio_state_storage + 0x380))[0] =
        ft_audio_parse_cd_audio_frame_position(&((char *)((unsigned char *)&g_cd_audio_state_storage + 0x24))[0]);
    track_number = 1;
    if ((*(long *)((unsigned char *)&g_cd_audio_state_storage + 0x124)) >= track_number) {
        do {
            itoa(
                track_number,
                ((char *)((unsigned char *)&g_cd_audio_command_storage + 0x50)) + 30,
                10);
            if (mciSendStringA(
                    ((char *)((unsigned char *)&g_cd_audio_command_storage + 0x50)),
                    &((char *)((unsigned char *)&g_cd_audio_state_storage + 0x24))[0],
                    FT_MCI_RESPONSE_SIZE,
                    0) != 0) {
                return 0;
            }
            (&(*(long *)((unsigned char *)&g_cd_audio_state_storage + 0x124)))[track_number++ + 1] =
                ft_audio_parse_cd_audio_frame_position(&((char *)((unsigned char *)&g_cd_audio_state_storage + 0x24))[0]);
        } while ((*(long *)((unsigned char *)&g_cd_audio_state_storage + 0x124)) >= track_number);
    }

    /* Keep this load before the index initialization, as in the original ASM. */
    track_length = ((long *)((unsigned char *)&g_cd_audio_state_storage + 0x128))[0];
    track_length += ((long *)((unsigned char *)&g_cd_audio_state_storage + 0x380))[0];
    ((long *)((unsigned char *)&g_cd_audio_state_storage + 0x128))[track_number] = track_length;

    FtCalculateTrackLengths(1, ((long *)((unsigned char *)&g_cd_audio_state_storage + 0x380)));

    ((long *)((unsigned char *)&g_cd_audio_state_storage + 0x128))[0] =
        ((long *)((unsigned char *)&g_cd_audio_state_storage + 0x128))[1];
    return 1;
}

/* Origine : 0x00457FE0 PlayEntireCdAudioDisc. */
long ft_audio_play_entire_cd_audio_disc(void)
{
    ft_audio_play_cd_audio_range(
        ((long *)((unsigned char *)&g_cd_audio_state_storage + 0x128))[0],
        ((long *)((unsigned char *)&g_cd_audio_state_storage + 0x380))[0]);
    return 1;
}


/* Origine : 0x00458000 PlayCdAudioTrack. */
long ft_audio_play_cd_audio_track(long track_number)
{
    if (track_number > (*(long *)((unsigned char *)&g_cd_audio_state_storage + 0x124)) || track_number < 1) {
        return 0;
    }
    ft_audio_play_cd_audio_range(((long *)((unsigned char *)&g_cd_audio_state_storage + 0x128))[track_number],
        ((long *)((unsigned char *)&g_cd_audio_state_storage + 0x380))[track_number]);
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

    if (first_track <= (*(long *)((unsigned char *)&g_cd_audio_state_storage + 0x124)) &&
        1 <= first_track &&
        first_track <= last_track) {
        start_position = ((long *)((unsigned char *)&g_cd_audio_state_storage + 0x128))[first_track];
        length = ((long *)((unsigned char *)&g_cd_audio_state_storage + 0x128))[last_track] +
            ((long *)((unsigned char *)&g_cd_audio_state_storage + 0x380))[last_track] - start_position;
        ft_audio_play_cd_audio_range(start_position, length);
        return 1;
    }
    return 0;
}

/* Origine : 0x00458090 PlayCdAudioRange. */
long ft_audio_play_cd_audio_range(long start_position, long length)
{
    (*(long *)&g_cd_audio_command_storage) = start_position + length - 1;
    ft_audio_format_cd_audio_frame_position(
        start_position,
        ((char *)((unsigned char *)&g_cd_audio_command_storage + 0x78)) + 18);
    ft_audio_format_cd_audio_frame_position(
        (*(long *)&g_cd_audio_command_storage),
        ((char *)((unsigned char *)&g_cd_audio_command_storage + 0x78)) + 30);
    return mciSendStringA(
               ((char *)((unsigned char *)&g_cd_audio_command_storage + 0x78)),
               &((char *)((unsigned char *)&g_cd_audio_state_storage + 0x24))[0],
               FT_MCI_RESPONSE_SIZE,
               0) == 0;
}

/* Origine : 0x004580F0 StopCdAudioPlayback. */
long ft_audio_stop_cd_audio_playback(void)
{
    return mciSendStringA(
        &((const char *)((unsigned char *)&g_cd_audio_command_storage + 0x184))[0],
        &((char *)((unsigned char *)&g_cd_audio_state_storage + 0x24))[0],
        FT_MCI_RESPONSE_SIZE,
        0) == 0;
}

/* Origine : 0x00458110 PlayCdAudioToStoredEndFrame. */
long ft_audio_play_cd_audio_to_stored_end_frame(void)
{
    char command[25];

    memcpy(command,
           ((const char *)((unsigned char *)&g_cd_audio_command_storage + 0x194)),
           sizeof(command));
    ft_audio_format_cd_audio_frame_position(
        (*(long *)&g_cd_audio_command_storage),
        command + 16);
    return mciSendStringA(
               command,
               &((char *)((unsigned char *)&g_cd_audio_state_storage + 0x24))[0],
               FT_MCI_RESPONSE_SIZE,
               0) == 0;
}

// FUNCTION: FUNWIN 0x00458160
long ReturnSuccessByOffset458160(void)
{
    return 1;
}

#define FT_MCI_OPEN_COMMAND (&((const char *)((unsigned char *)&g_cd_audio_command_storage + 0x1cc))[0])
#define FT_MCI_RESPONSE_BUFFER (&((char *)((unsigned char *)&g_cd_audio_state_storage + 0x24))[0])
#define FT_MCI_AUDIO_ALL_ON_COMMAND (&((const char *)((unsigned char *)&g_cd_audio_command_storage + 0x12c))[0])
#define FT_MCI_TIME_FORMAT_MSF_COMMAND (&((const char *)((unsigned char *)&g_cd_audio_command_storage + 0x1b0))[0])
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
        &((const char *)((unsigned char *)&g_cd_audio_command_storage + 0x1dc))[0],
        &((char *)((unsigned char *)&g_cd_audio_state_storage + 0x24))[0],
        FT_MCI_RESPONSE_SIZE,
        0) == 0;
}

/* Origine : 0x004581F0 OpenCdAudioDoor. */
long ft_audio_open_cd_audio_door(void)
{
    return mciSendStringA(
        &((const char *)((unsigned char *)&g_cd_audio_command_storage + 0x1ec))[0],
        &((char *)((unsigned char *)&g_cd_audio_state_storage + 0x24))[0],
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

/* Original command block, including the measured inter-field padding. */
/* Version string opening the file's data; no routine reads it. */
// GLOBAL: FUNWIN 0x004BA7A0
char g_FtString004BA7A0[] = "1.0.1";
/* Origine : 0x004BA7A8 g_FtCdAudioCommandStorage. */
FtCdAudioCommandStorage g_cd_audio_command_storage = {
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


/* Original zero-filled state block; field offsets are asserted in the header. */
/* Origine : 0x0050EF4C g_FtCdAudioStateStorage. */
FtCdAudioStateStorage g_cd_audio_state_storage;
