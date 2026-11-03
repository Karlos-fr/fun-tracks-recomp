/**
 * @file ft_audio.c
 * @brief Sortie son sur SDL3 : un flux poussé par le jeu pour les effets, un flux tiré pour la
 *        musique, chacun sur son périphérique logique (SDL les mélange sur la sortie réelle).
 *
 * Origine : remplace le tampon DirectSound de FUN_WIN.EXE (InitializeDirectSound 0x00467A50,
 * LockSoundOutputRegions 0x00467640, UnlockSoundOutputBufferAndAdvanceCursor 0x00467920,
 * ClearDirectSoundOutputBuffer 0x00467500, ShutdownDirectSound 0x004679E0).
 */
#include "platform/ft_audio.h"

#include <SDL3/SDL_audio.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_iostream.h>
#include <SDL3/SDL_stdinc.h>


/** Trames de musique produites par appel de la source (tampon sur la pile du fil audio). */
#define FT_AUDIO_MUSIC_CHUNK_FRAMES 1024
/** Canaux au plus d'une source de musique. */
#define FT_AUDIO_MUSIC_CHANNELS_MAX 2

/** Flux des effets ; NULL quand la sortie est fermée (et toujours avec le harnais). */
static SDL_AudioStream *s_output_stream;
/** Octets d'une trame de la sortie des effets ; 0 quand elle est fermée. */
static int s_output_bytes_per_frame;
/** Fréquence de la sortie des effets (Hz), pour la sortie virtuelle du harnais. */
static int s_output_sample_rate;
/** Canaux de la sortie des effets. */
static int s_output_channel_count;
/** Horloge de la sortie virtuelle des effets (harnais), ou NULL : sortie réelle. */
static long (*s_virtual_clock)(void);
/** Harnais : trames écrites dans la sortie virtuelle depuis son ouverture. */
static Uint64 s_virtual_written_frames;
/** Harnais : horloge (ms) à l'ouverture de la sortie virtuelle ; elle se vide à partir de là. */
static long s_virtual_origin_ms;
/** Harnais : fichier des effets (FT_HARNESS_AUDIO), ouvert à la première écriture ; NULL sinon. */
static SDL_IOStream *s_virtual_record;

/** Flux de la musique ; NULL quand elle est arrêtée. */
static SDL_AudioStream *s_music_stream;
/** Source de la musique, lue sous le verrou du flux (le fil audio l'appelle sous ce verrou). */
static FtAudioMusicFillFn s_music_fill;
/** Donnée rendue à la source. */
static void *s_music_user_data;
/** Canaux de la source en cours. */
static int s_music_channel_count;
/** Volume de la musique, 0 à 1. */
static float s_music_gain = 1.0f;

/**
 * @brief Prépare le sous-système audio de SDL.
 * @return false s'il n'y a pas de son.
 */
static bool initialize_audio_subsystem(void)
{
    if (SDL_WasInit(SDL_INIT_AUDIO) != 0) {
        return true;
    }
    return SDL_InitSubSystem(SDL_INIT_AUDIO);
}

/**
 * @brief Format SDL des échantillons du mélangeur du jeu : 16 bits signés ou 8 bits non signés.
 * @param sample_bits Bits par échantillon (8 ou 16).
 * @param format Reçoit le format.
 * @return false pour une autre taille.
 */
static bool select_output_format(int sample_bits, SDL_AudioFormat *format)
{
    if (sample_bits == 16) {
        *format = SDL_AUDIO_S16;
        return true;
    }
    if (sample_bits == 8) {
        *format = SDL_AUDIO_U8;
        return true;
    }
    return false;
}

/**
 * @brief Ouvre la sortie des effets au format que le mélangeur du jeu produit.
 * @param sample_rate Fréquence en Hz (22 050 ou 44 100 dans la table du jeu).
 * @param channel_count 1 (mono) ou 2 (stéréo, gauche puis droite).
 * @param sample_bits 16 (entiers signés) ou 8 (octets non signés, centrés sur 128).
 * @return true si la sortie est prête ; false si le format est refusé ou s'il n'y a pas de
 *         périphérique de son (le jeu se passe alors de son, comme sans carte en 1997).
 * @note Initialise le sous-système audio de SDL au premier appel. Ferme d'abord une sortie déjà
 *       ouverte.
 */
bool ft_audio_open_output(int sample_rate, int channel_count, int sample_bits)
{
    SDL_AudioSpec spec;

    ft_audio_close_output();
    if (sample_rate <= 0 || channel_count < 1 || channel_count > 2 ||
        !select_output_format(sample_bits, &spec.format)) {
        return false;
    }
    spec.channels = channel_count;
    spec.freq = sample_rate;

    if (s_virtual_clock != NULL) {
        /* Sortie virtuelle : rien n'est joué, elle se vide au rythme de son horloge. */
        s_virtual_written_frames = 0;
        s_virtual_origin_ms = s_virtual_clock();
    } else {
        if (!initialize_audio_subsystem()) {
            return false;
        }
        s_output_stream =
            SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, NULL, NULL);
        if (s_output_stream == NULL) {
            return false;
        }
        SDL_ResumeAudioStreamDevice(s_output_stream);
    }
    s_output_bytes_per_frame = channel_count * sample_bits / 8;
    s_output_sample_rate = sample_rate;
    s_output_channel_count = channel_count;
    return true;
}

/** @brief Ferme la sortie des effets ; les échantillons en attente sont perdus. */
void ft_audio_close_output(void)
{
    if (s_output_stream != NULL) {
        SDL_DestroyAudioStream(s_output_stream);
        s_output_stream = NULL;
    }
    s_output_bytes_per_frame = 0;
}

/** @brief Rend la sortie des effets virtuelle et coupe la musique (voir ft_audio.h). */
void ft_audio_set_virtual_output(long (*clock_ms)(void))
{
    s_virtual_clock = clock_ms;
}

/**
 * @brief Trames déjà jouées par la sortie virtuelle, d'après son horloge.
 * @return Le nombre de trames.
 */
static Uint64 virtual_played_frames(void)
{
    long elapsed_ms = s_virtual_clock() - s_virtual_origin_ms;

    if (elapsed_ms <= 0) {
        return 0;
    }
    return (Uint64)elapsed_ms * (Uint64)s_output_sample_rate / 1000u;
}

/**
 * @brief Trames confiées à la sortie des effets et pas encore jouées.
 * @return Nombre de trames en attente (0 si la sortie est fermée). Le jeu mélange un nouveau bloc
 *         tant que ce nombre reste sous son avance de lecture.
 */
int ft_audio_get_queued_output_frames(void)
{
    Uint64 played_frames;
    int queued_bytes;

    if (s_output_bytes_per_frame == 0) {
        return 0;
    }
    if (s_output_stream == NULL) {
        /* Harnais. Une sortie vidée repart de vide, comme un flux réel en manque de données. */
        played_frames = virtual_played_frames();
        if (s_virtual_written_frames < played_frames) {
            s_virtual_written_frames = played_frames;
        }
        return (int)(s_virtual_written_frames - played_frames);
    }
    queued_bytes = SDL_GetAudioStreamQueued(s_output_stream);
    return queued_bytes > 0 ? queued_bytes / s_output_bytes_per_frame : 0;
}

/**
 * @brief Outil de montage (FT_HARNESS_AUDIO=fichier) : écrit les trames de la sortie virtuelle à leur place
 *        sur l'horloge du harnais (PCM brut à partir du tick 0, silence entre deux blocs) ; le format est
 *        noté dans fichier.txt.
 * @param samples Trames.
 * @param frame_count Nombre de trames.
 */
static void record_virtual_output(const void *samples, int frame_count)
{
    const char *path = SDL_getenv("FT_HARNESS_AUDIO");
    Sint64 first_frame;

    if (path == NULL || frame_count <= 0) {
        return;
    }
    if (s_virtual_record == NULL) {
        char format_path[512];
        SDL_IOStream *format_file;

        s_virtual_record = SDL_IOFromFile(path, "wb");
        if (s_virtual_record == NULL) {
            return;
        }
        SDL_snprintf(format_path, sizeof(format_path), "%s.txt", path);
        format_file = SDL_IOFromFile(format_path, "wb");
        if (format_file != NULL) {
            SDL_IOprintf(format_file, "rate %d channels %d bits %d\n", s_output_sample_rate,
                         s_output_channel_count, s_output_bytes_per_frame * 8 / s_output_channel_count);
            SDL_CloseIO(format_file);
        }
    }
    first_frame = (Sint64)s_virtual_origin_ms * s_output_sample_rate / 1000 +
                  (Sint64)s_virtual_written_frames;
    SDL_SeekIO(s_virtual_record, first_frame * s_output_bytes_per_frame, SDL_IO_SEEK_SET);
    SDL_WriteIO(s_virtual_record, samples, (size_t)frame_count * (size_t)s_output_bytes_per_frame);
    /* Le harnais termine le jeu par _Exit : rien ne doit rester dans un tampon. */
    SDL_FlushIO(s_virtual_record);
}

/**
 * @brief Confie des trames mélangées à la sortie des effets.
 * @param samples Trames au format donné à ft_audio_open_output(), canaux entrelacés.
 * @param frame_count Nombre de trames.
 * @return false si la sortie est fermée ou si SDL refuse les données.
 */
bool ft_audio_queue_output(const void *samples, int frame_count)
{
    if (s_output_bytes_per_frame == 0 || frame_count < 0) {
        return false;
    }
    if (s_output_stream == NULL) {
        (void)ft_audio_get_queued_output_frames();
        record_virtual_output(samples, frame_count);
        s_virtual_written_frames += (Uint64)frame_count;
        return true;
    }
    return SDL_PutAudioStreamData(s_output_stream, samples, frame_count * s_output_bytes_per_frame);
}

/** @brief Vide la sortie des effets (trames en attente abandonnées), sans la fermer. */
void ft_audio_clear_output(void)
{
    if (s_output_stream != NULL) {
        SDL_ClearAudioStream(s_output_stream);
    } else if (s_output_bytes_per_frame != 0) {
        s_virtual_written_frames = virtual_played_frames();
    }
}

/**
 * @brief Fil audio de SDL : demande à la source de quoi couvrir ce que le périphérique réclame.
 * @param user_data Ignoré.
 * @param stream Flux de la musique.
 * @param additional_amount Octets demandés en plus.
 * @param total_amount Octets demandés en tout.
 */
static void SDLCALL pull_music(void *user_data, SDL_AudioStream *stream, int additional_amount,
                               int total_amount)
{
    short samples[FT_AUDIO_MUSIC_CHUNK_FRAMES * FT_AUDIO_MUSIC_CHANNELS_MAX];
    int frame_bytes = s_music_channel_count * (int)sizeof(short);
    int frame_count;

    (void)user_data;
    (void)total_amount;
    while (additional_amount > 0 && s_music_fill != NULL) {
        frame_count = s_music_fill(s_music_user_data, samples, FT_AUDIO_MUSIC_CHUNK_FRAMES);
        if (frame_count <= 0) {
            break;
        }
        if (!SDL_PutAudioStreamData(stream, samples, frame_count * frame_bytes)) {
            break;
        }
        additional_amount -= frame_count * frame_bytes;
    }
}

/**
 * @brief Démarre (ou redémarre) le flux de la musique, tiré à la demande depuis une source.
 * @param sample_rate Fréquence de la source en Hz.
 * @param channel_count Canaux de la source (1 ou 2).
 * @param fill Fonction qui produit les trames, appelée depuis le fil audio de SDL.
 * @param user_data Donnée rendue à fill.
 * @return false sans périphérique de son, ou avec le harnais (musique ignorée).
 * @note Les trames de la source précédente encore en attente sont abandonnées.
 */
bool ft_audio_start_music(int sample_rate, int channel_count, FtAudioMusicFillFn fill,
                          void *user_data)
{
    SDL_AudioSpec spec;

    if (s_virtual_clock != NULL || fill == NULL || sample_rate <= 0 || channel_count < 1 ||
        channel_count > FT_AUDIO_MUSIC_CHANNELS_MAX || !initialize_audio_subsystem()) {
        return false;
    }
    spec.format = SDL_AUDIO_S16;
    spec.channels = channel_count;
    spec.freq = sample_rate;

    if (s_music_stream == NULL) {
        s_music_stream =
            SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, pull_music, NULL);
        if (s_music_stream == NULL) {
            return false;
        }
        s_music_fill = fill;
        s_music_user_data = user_data;
        s_music_channel_count = channel_count;
        SDL_SetAudioStreamGain(s_music_stream, s_music_gain);
        SDL_ResumeAudioStreamDevice(s_music_stream);
        return true;
    }

    /* Flux déjà ouvert : nouvelle source sous le verrou, que le fil audio tient pendant pull_music. */
    SDL_LockAudioStream(s_music_stream);
    SDL_ClearAudioStream(s_music_stream);
    SDL_SetAudioStreamFormat(s_music_stream, &spec, NULL);
    s_music_fill = fill;
    s_music_user_data = user_data;
    s_music_channel_count = channel_count;
    SDL_UnlockAudioStream(s_music_stream);
    return true;
}

/**
 * @brief Arrête le flux de la musique.
 * @note Au retour, la source n'est plus jamais appelée : son état peut être libéré.
 */
void ft_audio_stop_music(void)
{
    if (s_music_stream == NULL) {
        return;
    }
    SDL_LockAudioStream(s_music_stream);
    s_music_fill = NULL;
    s_music_user_data = NULL;
    SDL_UnlockAudioStream(s_music_stream);
    SDL_DestroyAudioStream(s_music_stream);
    s_music_stream = NULL;
}

/**
 * @brief Règle le volume de la musique.
 * @param gain 0 (muet) à 1 (volume de la source).
 * @note Retenu pour les flux démarrés ensuite.
 */
void ft_audio_set_music_gain(float gain)
{
    if (gain < 0.0f) {
        gain = 0.0f;
    }
    s_music_gain = gain;
    if (s_music_stream != NULL) {
        SDL_SetAudioStreamGain(s_music_stream, gain);
    }
}
