/**
 * @file ft_music.c
 * @brief Pistes du CD : Music/trackNN.ogg (décodé par stb_vorbis), Music/trackNN.wav (PCM 16 bits), ou
 * pistes audio de la feuille .cue de l'image du CD (son brut dans le .bin, ou fichier qu'elle désigne),
 * lues dans le fil audio (docs/EDITIONS_PLAN.md, étape 3).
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
#include "platform/ft_cd_image.h"
#include "platform/ft_fs.h"

#include <SDL3/SDL_endian.h>
#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_iostream.h>
#include <SDL3/SDL_log.h>

/** Gabarit du chemin d'une piste, relatif au dossier du jeu, sans son extension. */
#define FT_MUSIC_TRACK_PATH_FORMAT "Music/track%02d.%s"
/** Taille du chemin d'une piste, zéro final compris. */
#define FT_MUSIC_TRACK_PATH_SIZE 32
/** Taille d'un chemin réel. */
#define FT_MUSIC_REAL_PATH_SIZE 1024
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

/** Sorte de source d'une piste. */
typedef enum TrackKind {
    TRACK_NONE,   /**< Pas de son. */
    TRACK_VORBIS, /**< Fichier Ogg Vorbis. */
    TRACK_PCM     /**< PCM 16 bits petit-boutiste : fichier .wav, ou son brut du CD dans un .bin. */
} TrackKind;

/** Source d'une piste. */
typedef struct TrackSource {
    TrackKind kind;                      /**< Sorte. */
    char path[FT_MUSIC_REAL_PATH_SIZE];  /**< Fichier réel. */
    uint64_t offset;                     /**< PCM : premier octet du son. */
    uint64_t bytes;                      /**< PCM : taille du son. */
    int channels;                        /**< PCM : canaux (1 ou 2). */
    int sample_rate;                     /**< PCM : fréquence (Hz). */
} TrackSource;

/** Source de chaque piste, indice = numéro de piste (0 inutilisé). */
static TrackSource s_sources[FT_MUSIC_TRACK_NUMBER_MAX + 1];

/** Décodeur de la piste en cours (Ogg Vorbis) ; NULL sinon. Lu par le fil audio pendant la lecture. */
static stb_vorbis *s_decoder;
/** Fichier de la piste en cours (PCM) ; NULL sinon. Lu par le fil audio pendant la lecture. */
static SDL_IOStream *s_pcm_stream;
/** Piste en cours (PCM) : source, et octets du son déjà lus. */
static const TrackSource *s_pcm_source;
static uint64_t s_pcm_read_bytes;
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
 * @brief Lit l'en-tête d'un fichier .wav : PCM 16 bits, mono ou stéréo ; note où est le son.
 * @param real_path Fichier réel.
 * @param source Reçoit la source (sorte PCM).
 * @return true pour un .wav lisible.
 */
static bool read_wav_source(const char *real_path, TrackSource *source)
{
    SDL_IOStream *stream = SDL_IOFromFile(real_path, "rb");
    uint8_t header[12];
    bool has_format = false;
    bool is_found = false;

    if (stream == NULL) {
        return false;
    }
    if (SDL_ReadIO(stream, header, sizeof(header)) == sizeof(header) && SDL_memcmp(header, "RIFF", 4) == 0 &&
        SDL_memcmp(header + 8, "WAVE", 4) == 0) {
        uint8_t chunk[8];

        while (!is_found && SDL_ReadIO(stream, chunk, sizeof(chunk)) == sizeof(chunk)) {
            uint32_t chunk_bytes = (uint32_t)chunk[4] | ((uint32_t)chunk[5] << 8) | ((uint32_t)chunk[6] << 16) |
                                   ((uint32_t)chunk[7] << 24);
            Sint64 next = SDL_TellIO(stream) + chunk_bytes + (chunk_bytes & 1u);

            if (SDL_memcmp(chunk, "fmt ", 4) == 0 && chunk_bytes >= 16) {
                uint8_t format[16];

                if (SDL_ReadIO(stream, format, sizeof(format)) != sizeof(format)) {
                    break;
                }
                source->channels = format[2];
                source->sample_rate = (int)((uint32_t)format[4] | ((uint32_t)format[5] << 8) |
                                            ((uint32_t)format[6] << 16) | ((uint32_t)format[7] << 24));
                /* PCM entier (1) ou extensible (0xFFFE), 16 bits. */
                has_format = (format[0] == 1 || format[0] == 0xFE) && format[14] == 16 &&
                             (source->channels == 1 || source->channels == 2) && source->sample_rate > 0;
            } else if (SDL_memcmp(chunk, "data", 4) == 0 && has_format) {
                source->offset = (uint64_t)SDL_TellIO(stream);
                source->bytes = chunk_bytes;
                is_found = true;
            }
            if (!is_found && SDL_SeekIO(stream, next, SDL_IO_SEEK_SET) != next) {
                break;
            }
        }
    }
    SDL_CloseIO(stream);
    if (is_found) {
        source->kind = TRACK_PCM;
        SDL_strlcpy(source->path, real_path, sizeof(source->path));
    }
    return is_found;
}

/**
 * @brief Source d'un fichier son désigné par son chemin réel, selon son extension (.ogg ou .wav).
 * @param real_path Fichier réel.
 * @param source Reçoit la source.
 * @return true si le fichier est lisible.
 */
static bool file_source(const char *real_path, TrackSource *source)
{
    size_t length = SDL_strlen(real_path);

    if (length > 4 && SDL_strcasecmp(real_path + length - 4, ".wav") == 0) {
        return read_wav_source(real_path, source);
    }
    if (length > 4 && SDL_strcasecmp(real_path + length - 4, ".ogg") == 0 && SDL_GetPathInfo(real_path, NULL)) {
        source->kind = TRACK_VORBIS;
        SDL_strlcpy(source->path, real_path, sizeof(source->path));
        return true;
    }
    return false;
}

/**
 * @brief Trouve la source d'une piste : Music/trackNN.ogg, puis Music/trackNN.wav (dossier du jeu, casse
 *        indifférente), puis la piste audio de la feuille .cue de l'image du CD.
 * @param track_number Numéro de la piste.
 * @param source Reçoit la source (TRACK_NONE si aucune).
 */
static void find_track_source(int track_number, TrackSource *source)
{
    static const char *const k_extensions[] = { "ogg", "wav" };
    char path[FT_MUSIC_TRACK_PATH_SIZE];
    char real_path[FT_MUSIC_REAL_PATH_SIZE];
    FtCdAudioTrack track;
    size_t index;

    SDL_zerop(source);
    for (index = 0; index < SDL_arraysize(k_extensions); ++index) {
        SDL_snprintf(path, sizeof(path), FT_MUSIC_TRACK_PATH_FORMAT, track_number, k_extensions[index]);
        if (ft_fs_get_real_path(path, real_path, sizeof(real_path)) && file_source(real_path, source)) {
            return;
        }
    }
    if (ft_fs_open_cd_image() && ft_cd_image_audio_track(track_number, &track)) {
        if (track.is_raw) {
            SDL_PathInfo info;

            /* Son brut du CD : PCM 16 bits stéréo à 44,1 kHz, jusqu'à la piste suivante ou la fin. */
            if (SDL_GetPathInfo(track.path, &info) && (uint64_t)info.size > track.offset) {
                source->kind = TRACK_PCM;
                SDL_strlcpy(source->path, track.path, sizeof(source->path));
                source->offset = track.offset;
                source->bytes = track.bytes != 0 ? track.bytes : (uint64_t)info.size - track.offset;
                source->channels = 2;
                source->sample_rate = 44100;
            }
        } else {
            file_source(track.path, source);
        }
    }
}

/**
 * @brief Ouvre le décodeur d'une piste Ogg Vorbis.
 * @param source Source de la piste.
 * @return Le décodeur, ou NULL si le fichier n'est pas lisible.
 */
static stb_vorbis *open_vorbis(const TrackSource *source)
{
    int error = 0;

    return source->kind == TRACK_VORBIS ? stb_vorbis_open_filename(source->path, &error, NULL) : NULL;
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
        TrackSource *source = &s_sources[track_number];

        find_track_source(track_number, source);
        if (source->kind == TRACK_PCM) {
            s_track_lengths_ms[track_number] =
                (long)(source->bytes / (uint64_t)(source->channels * 2) * 1000u / (uint64_t)source->sample_rate);
            s_track_count = track_number;
            continue;
        }
        decoder = open_vorbis(source);
        if (decoder == NULL) {
            source->kind = TRACK_NONE;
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
    if (s_track_count > 0) {
        int pcm_count = 0;
        int vorbis_count = 0;

        for (track_number = 1; track_number <= s_track_count; ++track_number) {
            pcm_count += s_sources[track_number].kind == TRACK_PCM;
            vorbis_count += s_sources[track_number].kind == TRACK_VORBIS;
        }
        SDL_Log("musique : %d pistes (%d Ogg Vorbis, %d PCM), piste %d de %ld ms", vorbis_count + pcm_count,
                vorbis_count, pcm_count, s_track_count, s_track_lengths_ms[s_track_count]);
    }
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
    if (s_pcm_stream != NULL) {
        int frame_bytes = s_pcm_source->channels * 2;
        uint64_t remaining = s_pcm_source->bytes - s_pcm_read_bytes;
        size_t wanted;
        size_t read_bytes;
        int index;

        if (remaining < (uint64_t)frame_bytes && s_is_looping &&
            SDL_SeekIO(s_pcm_stream, (Sint64)s_pcm_source->offset, SDL_IO_SEEK_SET) >= 0) {
            s_pcm_read_bytes = 0;
            remaining = s_pcm_source->bytes;
            SDL_SetAtomicInt(&s_decoded_frames, 0);
        }
        wanted = (size_t)SDL_min((uint64_t)frame_capacity * (uint64_t)frame_bytes, remaining / (uint64_t)frame_bytes *
                                                                                      (uint64_t)frame_bytes);
        read_bytes = wanted > 0 ? SDL_ReadIO(s_pcm_stream, samples, wanted) : 0;
        frame_count = (int)(read_bytes / (size_t)frame_bytes);
        s_pcm_read_bytes += read_bytes;
        /* Échantillons petit-boutistes, rendus dans l'ordre de la machine (sans effet en petit-boutiste). */
        for (index = 0; index < frame_count * s_pcm_source->channels; ++index) {
            samples[index] = (short)SDL_Swap16LE((Uint16)samples[index]);
        }
        if (frame_count == 0) {
            SDL_SetAtomicInt(&s_is_playing, 0);
            return 0;
        }
        SDL_AddAtomicInt(&s_decoded_frames, frame_count);
        return frame_count;
    }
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
    const TrackSource *source;

    ft_music_stop();
    if (s_drive_state != FT_MUSIC_DISC_PRESENT || track_number < 1 ||
        track_number > s_track_count) {
        return false;
    }
    source = &s_sources[track_number];
    if (source->kind == TRACK_PCM) {
        s_pcm_stream = SDL_IOFromFile(source->path, "rb");
        if (s_pcm_stream == NULL || SDL_SeekIO(s_pcm_stream, (Sint64)source->offset, SDL_IO_SEEK_SET) < 0) {
            ft_music_stop();
            return false;
        }
        s_pcm_source = source;
        s_pcm_read_bytes = 0;
        s_decoder_channel_count = source->channels;
        s_decoder_sample_rate = source->sample_rate;
    } else {
        s_decoder = open_vorbis(source);
        if (s_decoder == NULL) {
            return false;
        }
        info = stb_vorbis_get_info(s_decoder);
        s_decoder_channel_count = SDL_min(info.channels, FT_MUSIC_CHANNEL_COUNT_MAX);
        s_decoder_sample_rate = (int)info.sample_rate;
    }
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
    if (s_pcm_stream != NULL) {
        SDL_CloseIO(s_pcm_stream);
        s_pcm_stream = NULL;
    }
    s_pcm_source = NULL;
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
    if ((s_decoder == NULL && s_pcm_stream == NULL) || s_decoder_sample_rate <= 0) {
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
