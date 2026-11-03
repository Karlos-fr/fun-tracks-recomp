/**
 * @file cd_audio.c
 * @brief Musique du CD : état du lecteur, table des pistes, lecture et arrêt (0x00457C40-0x00458366).
 *
 * En 1997, chaque routine envoyait des commandes MCI à winmm ; depuis l'étape 5, les pistes sont les
 * fichiers Music/trackNN.ogg lus par platform/ft_music.
 */
#include "game/audio/cd_audio.h"

#include "platform/ft_music.h"

/** Trames d'audio CD par seconde. */
#define FT_CD_AUDIO_FRAMES_PER_SECOND 75
/** Trames d'une minute. */
#define FT_CD_AUDIO_FRAMES_PER_MINUTE (60 * FT_CD_AUDIO_FRAMES_PER_SECOND)
/** Début de la piste 1 sur un CD : deux secondes d'amorce. */
#define FT_CD_AUDIO_LEAD_IN_FRAMES (2 * FT_CD_AUDIO_FRAMES_PER_SECOND)
/** Niveau de sortie le plus fort accepté par ft_audio_set_cd_audio_output_for_level. */
#define FT_CD_AUDIO_OUTPUT_LEVEL_MAX 255

/** Longueur du disque en minutes au dernier état : détecte un changement de disque. */
static int32_t s_last_disc_length_minutes;

/**
 * @brief Ouvre le lecteur au besoin (MCI ouvrait « cdaudio » à la première commande), puis lit son état.
 * @return L'état du lecteur.
 */
static FtMusicDriveState read_drive_state(void)
{
    (void)ft_music_open();
    return ft_music_get_drive_state();
}

/**
 * @brief Convertit des millisecondes en trames de 1/75 s.
 * @param milliseconds Durée en millisecondes.
 * @return La durée en trames.
 */
static int32_t frames_from_milliseconds(int32_t milliseconds)
{
    return (int32_t)((long long)milliseconds * FT_CD_AUDIO_FRAMES_PER_SECOND / 1000);
}

/**
 * @brief Longueur du disque : de l'amorce à la fin de la dernière piste.
 * @return La longueur en trames.
 */
static int32_t read_disc_length_frames(void)
{
    int32_t length = FT_CD_AUDIO_LEAD_IN_FRAMES;
    int track;

    for (track = 1; track <= ft_music_get_track_count(); ++track) {
        length += frames_from_milliseconds(ft_music_get_track_length_ms(track));
    }
    return length;
}

/**
 * @brief Début d'une piste sur le disque : l'amorce puis les pistes qui la précèdent.
 * @param track_number Numéro de la piste (1 pour la première).
 * @return Le début en trames.
 */
static int32_t read_track_start_frames(int track_number)
{
    int32_t start = FT_CD_AUDIO_LEAD_IN_FRAMES;
    int track;

    for (track = 1; track < track_number; ++track) {
        start += frames_from_milliseconds(ft_music_get_track_length_ms(track));
    }
    return start;
}

/* Origine : 0x00457C40 IsCdAudioPlaying. */
/** @brief Dit si une piste du CD joue (voir cd_audio.h). */
int32_t ft_audio_is_cd_audio_playing(void)
{
    if (read_drive_state() != FT_MUSIC_DISC_PRESENT) {
        return 0;
    }
    return ft_music_is_playing() ? 1 : 0;
}

/* Origine : 0x00457C80 UpdateCdAudioStatus. */
/* Relit l'état du lecteur dans g_audio_cd_state ; renvoie 1 si tout a pu être lu. */
/** @brief Relit l'état du lecteur dans g_audio_cd_state (voir cd_audio.h). */
int32_t ft_audio_update_cd_audio_status(void)
{
    FtMusicDriveState drive_state = read_drive_state();
    int32_t disc_length_minutes;
    int32_t position;

    if (drive_state == FT_MUSIC_DRIVE_ABSENT) {
        g_audio_cd_state.is_media_present = 0;
        return 0;
    }
    /* Lecteur vide : voir FT_MUSIC_DRIVE_EMPTY, le jeu croit le disque présent. */
    g_audio_cd_state.is_media_present = 1;
    if (drive_state != FT_MUSIC_DISC_PRESENT) {
        return 0;
    }

    disc_length_minutes = read_disc_length_frames() / FT_CD_AUDIO_FRAMES_PER_MINUTE;
    if (disc_length_minutes != s_last_disc_length_minutes) {
        g_audio_cd_state.is_disc_changed = 1;
        s_last_disc_length_minutes = disc_length_minutes;
    } else {
        g_audio_cd_state.is_disc_changed = 0;
    }

    g_audio_cd_state.current_track = ft_music_get_current_track();
    g_audio_cd_state.track_position_frames = frames_from_milliseconds(ft_music_get_position_ms());
    g_audio_cd_state.position_frames = read_track_start_frames(g_audio_cd_state.current_track) +
                                       g_audio_cd_state.track_position_frames;
    position = g_audio_cd_state.position_frames;
    g_audio_cd_state.position_minute = (unsigned char)(position / FT_CD_AUDIO_FRAMES_PER_MINUTE);
    g_audio_cd_state.position_second =
        (unsigned char)((position / FT_CD_AUDIO_FRAMES_PER_SECOND) % 60);
    g_audio_cd_state.position_frame = (unsigned char)(position % FT_CD_AUDIO_FRAMES_PER_SECOND);
    g_audio_cd_state.is_playing = ft_audio_is_cd_audio_playing();

    position = g_audio_cd_state.track_position_frames;
    g_audio_cd_state.track_minute = (unsigned char)(position / FT_CD_AUDIO_FRAMES_PER_MINUTE);
    g_audio_cd_state.track_second = (unsigned char)((position / FT_CD_AUDIO_FRAMES_PER_SECOND) % 60);
    g_audio_cd_state.track_frame = (unsigned char)(position % FT_CD_AUDIO_FRAMES_PER_SECOND);
    return 1;
}

/* Origine : 0x00457E20 SetCdAudioOutputForLevel. */
/* Coupe (level 0) ou rétablit la musique, level de 0 à 255. Renvoie 1 si le lecteur répond.
 * Bizarrerie d'origine : le niveau n'est pas un volume. L'original n'envoie que « set cdaudio
 * audio all on » si level n'est pas nul, « ... off » sinon : la musique est à plein volume ou
 * muette. Le jeu appelle la routine avec 255 au démarrage et avec 25 (réglage « musique » à 1,
 * fois 25,5) dans les menus. */
/**
 * @brief Coupe ou rétablit la musique à plein volume, comme « audio all off » et « audio all on » de MCI
 *        en 1997 (voir cd_audio.h).
 */
int32_t ft_audio_set_cd_audio_output_for_level(int32_t level)
{
    if (level < 0 || level > FT_CD_AUDIO_OUTPUT_LEVEL_MAX) {
        return 0;
    }
    if (read_drive_state() == FT_MUSIC_DRIVE_ABSENT) {
        return 0;
    }
    ft_music_set_volume(level != 0 ? 1.0f : 0.0f);
    return 1;
}

/* Origine : 0x00457ED0 ReadCdAudioDiscTrackInformation. */
/* Relit le nombre de pistes, leurs débuts et leurs longueurs ; renvoie 1 si le disque est lu. */
/** @brief Relit le nombre de pistes, leurs débuts et leurs longueurs (voir cd_audio.h). */
int32_t ft_audio_read_cd_audio_disc_track_information(void)
{
    int32_t track_count;
    int32_t track;

    if (read_drive_state() != FT_MUSIC_DISC_PRESENT) {
        return 0;
    }

    track_count = ft_music_get_track_count();
    g_audio_cd_state.track_count = track_count;
    g_audio_cd_state.track_lengths_frames[0] = read_disc_length_frames();
    for (track = 1; track <= track_count; ++track) {
        g_audio_cd_state.track_start_frames[track] = read_track_start_frames((int)track);
        g_audio_cd_state.track_lengths_frames[track] =
            frames_from_milliseconds(ft_music_get_track_length_ms((int)track));
    }
    /* Fin du disque, rangée après la dernière piste ; l'indice 0 reçoit le début de la piste 1. */
    g_audio_cd_state.track_start_frames[track_count + 1] =
        read_track_start_frames((int)track_count + 1);
    g_audio_cd_state.track_start_frames[0] = g_audio_cd_state.track_start_frames[1];
    return 1;
}

/* Origine : 0x00458000 PlayCdAudioTrack. */
/* Joue une piste une fois, du début à la fin (le jeu la relance quand il la trouve arrêtée).
 * Renvoie 0 pour une piste hors du disque, 1 sinon, même si la piste est muette (piste 1). */
/**
 * @brief Joue une piste une fois, du début à la fin (le jeu la relance quand il la trouve arrêtée)
 *        (voir cd_audio.h).
 */
int32_t ft_audio_play_cd_audio_track(int32_t track_number)
{
    if (track_number > g_audio_cd_state.track_count || track_number < 1) {
        return 0;
    }
    (void)ft_music_play_track((int)track_number, false);
    return 1;
}

/* Origine : 0x004580F0 StopCdAudioPlayback. */
/** @brief Arrête la musique du CD (voir cd_audio.h). */
int32_t ft_audio_stop_cd_audio_playback(void)
{
    if (read_drive_state() != FT_MUSIC_DISC_PRESENT) {
        return 0;
    }
    ft_music_stop();
    return 1;
}

/* Origine : 0x00458170 InitializeCdAudioDevice. */
/** @brief Ouvre le lecteur de CD audio (voir cd_audio.h). */
int32_t ft_audio_initialize_cd_audio_device(void)
{
    return read_drive_state() != FT_MUSIC_DRIVE_ABSENT;
}

/* Origine : 0x004581D0 CloseCdAudioDevice. */
/** @brief Ferme le lecteur de CD audio (voir cd_audio.h). */
int32_t ft_audio_close_cd_audio_device(void)
{
    int32_t was_open = ft_music_get_drive_state() != FT_MUSIC_DRIVE_ABSENT;

    ft_music_close();
    return was_open;
}

/* Origine : 0x0050EF4C g_FtCdAudioStateStorage. */
FtAudioCdState g_audio_cd_state;
