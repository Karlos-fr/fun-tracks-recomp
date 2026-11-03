/**
 * @file ft_music.c
 * @brief Pistes du CD lues dans Music/trackNN.ogg, décodées par stb_vorbis dans le fil audio.
 *
 * Origine : remplace les commandes MCI « cdaudio » de FUN_WIN.EXE (InitializeCdAudioDevice
 * 0x00458170, ReadCdAudioDiscTrackInformation 0x00457ED0, PlayCdAudioRange 0x00458090,
 * StopCdAudioPlayback 0x004580F0, IsCdAudioPlaying 0x00457C40).
 */
#include "platform/ft_music.h"

#include <SDL3/SDL_atomic.h>
#include <SDL3/SDL_stdinc.h>

#define STB_VORBIS_HEADER_ONLY
#define STB_VORBIS_NO_PUSHDATA_API
#include "stb_vorbis.c"

#include "platform/ft_audio.h"
#include "platform/ft_fs.h"

/** Gabarit du chemin d'une piste, relatif au dossier du jeu. */
#define FT_MUSIC_TRACK_PATH_FORMAT "Music/track%02d.ogg"
/** Taille du chemin d'une piste, zéro final compris. */
#define FT_MUSIC_TRACK_PATH_SIZE 32
/** Canaux au plus demandés au décodeur (les sources à plus de canaux sont réduites en stéréo). */
#define FT_MUSIC_CHANNEL_COUNT_MAX 2

/** Le lecteur a été ouvert par ft_music_open(). */
static bool s_is_open;
/** État du lecteur vu par le jeu. */
static FtMusicDriveState s_drive_state = FT_MUSIC_DRIVE_ABSENT;
/** Plus grand numéro de piste qui a son fichier ; 0 sans disque. */
static int s_track_count;
/** Durée de chaque piste en millisecondes, indice = numéro de piste (0 inutilisé). */
static long s_track_lengths_ms[FT_MUSIC_TRACK_NUMBER_MAX + 1];

/** Décodeur de la piste en cours ; NULL sans lecture. Lu par le fil audio pendant la lecture. */
static stb_vorbis *s_decoder;
/** Canaux produits par le décodeur (1 ou 2). */
static int s_decoder_channel_count;
/** Fréquence de la piste en cours (Hz). */
static int s_decoder_sample_rate;
/** La piste en cours reprend au début à sa fin. */
static bool s_is_looping;
/** Piste en cours ou dernière piste jouée. */
static int s_current_track = 1;
/** 1 pendant la lecture ; remis à 0 par le fil audio à la fin d'une piste sans boucle. */
static SDL_AtomicInt s_is_playing;
/** Trames décodées depuis le début de la piste, écrites par le fil audio. */
static SDL_AtomicInt s_decoded_frames;
/** Volume de la musique, 0 à 1. */
static float s_volume = 1.0f;

/**
 * @brief Écrit le chemin du fichier d'une piste.
 * @param track_number Numéro de la piste.
 * @param path Reçoit le chemin.
 */
static void format_track_path(int track_number, char *path)
{
    SDL_snprintf(path, FT_MUSIC_TRACK_PATH_SIZE, FT_MUSIC_TRACK_PATH_FORMAT, track_number);
}

/**
 * @brief Ouvre le décodeur d'une piste.
 * @param track_number Numéro de la piste.
 * @return Le décodeur, ou NULL si elle n'a pas de fichier lisible.
 */
static stb_vorbis *open_track_decoder(int track_number)
{
    char path[FT_MUSIC_TRACK_PATH_SIZE];
    char real_path[512];
    int error = 0;

    format_track_path(track_number, path);
    /* stb_vorbis ouvre lui-même le fichier : chemin réel, à côté des données du jeu. */
    if (!ft_fs_get_real_path(path, real_path, sizeof(real_path))) {
        return NULL;
    }
    return stb_vorbis_open_filename(real_path, &error, NULL);
}

/** Non nul : le lecteur est vide, quelles que soient les pistes présentes (harnais). */
static bool s_is_drive_empty;

/** @brief Lecteur vide (voir ft_music.h). */
void ft_music_set_drive_empty(void)
{
    s_is_drive_empty = true;
}

/**
 * @brief Ouvre le « lecteur » : relève les fichiers Music/track01.ogg à track99.ogg du dossier
 *        des données du jeu (ft_fs) et la durée de chacun.
 * @return true si au moins une piste est trouvée, ou lecteur vide (ft_music_set_drive_empty).
 * @note Déjà ouvert : ne fait rien et rend le même résultat.
 */
bool ft_music_open(void)
{
    stb_vorbis *decoder;
    stb_vorbis_info info;
    int track_number;

    if (s_is_open) {
        return s_drive_state != FT_MUSIC_DRIVE_ABSENT;
    }
    s_is_open = true;
    s_track_count = 0;
    SDL_memset(s_track_lengths_ms, 0, sizeof(s_track_lengths_ms));

    if (s_is_drive_empty) {
        s_drive_state = FT_MUSIC_DRIVE_EMPTY;
        return true;
    }

    for (track_number = 1; track_number <= FT_MUSIC_TRACK_NUMBER_MAX; ++track_number) {
        decoder = open_track_decoder(track_number);
        if (decoder == NULL) {
            continue;
        }
        info = stb_vorbis_get_info(decoder);
        if (info.sample_rate != 0) {
            s_track_lengths_ms[track_number] =
                (long)((Uint64)stb_vorbis_stream_length_in_samples(decoder) * 1000u /
                       info.sample_rate);
        }
        stb_vorbis_close(decoder);
        s_track_count = track_number;
    }
    s_drive_state = s_track_count > 0 ? FT_MUSIC_DISC_PRESENT : FT_MUSIC_DRIVE_ABSENT;
    return s_drive_state != FT_MUSIC_DRIVE_ABSENT;
}

/** @brief Arrête la lecture et ferme le lecteur ; ft_music_open() le rouvre. */
void ft_music_close(void)
{
    ft_music_stop();
    s_is_open = false;
    s_drive_state = FT_MUSIC_DRIVE_ABSENT;
    s_track_count = 0;
}

/**
 * @brief État du lecteur vu par le jeu.
 * @return FT_MUSIC_DRIVE_ABSENT tant que ft_music_open() n'a rien trouvé.
 */
FtMusicDriveState ft_music_get_drive_state(void)
{
    return s_drive_state;
}

/**
 * @brief Nombre de pistes du disque : plus grand numéro de piste qui a son fichier.
 * @return 0 sans disque. Les pistes sans fichier (la 1, celle des données) comptent mais sont
 *         muettes.
 */
int ft_music_get_track_count(void)
{
    return s_track_count;
}

/**
 * @brief Durée d'une piste.
 * @param track_number Numéro de piste, de 1 à ft_music_get_track_count().
 * @return Durée en millisecondes ; 0 pour une piste sans fichier ou hors du disque.
 */
long ft_music_get_track_length_ms(int track_number)
{
    if (track_number < 1 || track_number > s_track_count) {
        return 0;
    }
    return s_track_lengths_ms[track_number];
}

/**
 * @brief Source de ft_audio, dans le fil audio : décode la suite de la piste, reprend au début en boucle.
 * @param user_data Ignoré.
 * @param samples Reçoit les trames.
 * @param frame_capacity Trames au plus.
 * @return Le nombre de trames écrites.
 */
static int decode_track_frames(void *user_data, short *samples, int frame_capacity)
{
    int frame_count;

    (void)user_data;
    if (s_decoder == NULL) {
        return 0;
    }
    frame_count = stb_vorbis_get_samples_short_interleaved(
        s_decoder, s_decoder_channel_count, samples, frame_capacity * s_decoder_channel_count);
    if (frame_count == 0 && s_is_looping && stb_vorbis_seek_start(s_decoder)) {
        SDL_SetAtomicInt(&s_decoded_frames, 0);
        frame_count = stb_vorbis_get_samples_short_interleaved(
            s_decoder, s_decoder_channel_count, samples, frame_capacity * s_decoder_channel_count);
    }
    if (frame_count == 0) {
        SDL_SetAtomicInt(&s_is_playing, 0);
        return 0;
    }
    SDL_AddAtomicInt(&s_decoded_frames, frame_count);
    return frame_count;
}

/**
 * @brief Joue une piste depuis son début, à la place de la piste en cours.
 * @param track_number Numéro de piste, de 1 à ft_music_get_track_count().
 * @param is_looping true pour reprendre au début à la fin ; le jeu de 1997 ne boucle pas lui-même
 *        la musique : il relance la piste quand il la trouve arrêtée.
 * @return false si la piste n'a pas de fichier, est illisible ou s'il n'y a pas de sortie son
 *         (la lecture en cours est alors arrêtée).
 */
bool ft_music_play_track(int track_number, bool is_looping)
{
    stb_vorbis_info info;

    ft_music_stop();
    if (s_drive_state != FT_MUSIC_DISC_PRESENT || track_number < 1 ||
        track_number > s_track_count) {
        return false;
    }
    s_decoder = open_track_decoder(track_number);
    if (s_decoder == NULL) {
        return false;
    }
    info = stb_vorbis_get_info(s_decoder);
    s_decoder_channel_count = SDL_min(info.channels, FT_MUSIC_CHANNEL_COUNT_MAX);
    s_decoder_sample_rate = (int)info.sample_rate;
    s_is_looping = is_looping;
    s_current_track = track_number;
    SDL_SetAtomicInt(&s_decoded_frames, 0);
    SDL_SetAtomicInt(&s_is_playing, 1);

    ft_audio_set_music_gain(s_volume);
    if (!ft_audio_start_music(s_decoder_sample_rate, s_decoder_channel_count, decode_track_frames,
                              NULL)) {
        ft_music_stop();
        return false;
    }
    return true;
}

/** @brief Arrête la lecture. */
void ft_music_stop(void)
{
    /* Le flux d'abord : au retour, le fil audio ne lit plus le décodeur. */
    ft_audio_stop_music();
    SDL_SetAtomicInt(&s_is_playing, 0);
    if (s_decoder != NULL) {
        stb_vorbis_close(s_decoder);
        s_decoder = NULL;
    }
}

/**
 * @brief Dit si une piste est en train de jouer.
 * @return false avant toute lecture, après ft_music_stop() ou à la fin d'une piste sans boucle.
 */
bool ft_music_is_playing(void)
{
    return SDL_GetAtomicInt(&s_is_playing) != 0;
}

/**
 * @brief Piste en cours ou dernière piste jouée.
 * @return Numéro de piste ; 1 avant toute lecture, comme MCI sur un disque arrêté.
 */
int ft_music_get_current_track(void)
{
    return s_current_track;
}

/**
 * @brief Position dans la piste en cours.
 * @return Millisecondes décodées depuis le début de la piste (le flux en tient quelques dizaines
 *         d'avance sur ce qu'on entend) ; 0 sans lecture.
 */
long ft_music_get_position_ms(void)
{
    if (s_decoder == NULL || s_decoder_sample_rate <= 0) {
        return 0;
    }
    return (long)((Uint64)(unsigned int)SDL_GetAtomicInt(&s_decoded_frames) * 1000u /
                  (Uint64)s_decoder_sample_rate);
}

/**
 * @brief Règle le volume de la musique.
 * @param gain 0 (muet) à 1 (volume des fichiers).
 */
void ft_music_set_volume(float gain)
{
    s_volume = gain < 0.0f ? 0.0f : (gain > 1.0f ? 1.0f : gain);
    ft_audio_set_music_gain(s_volume);
}
