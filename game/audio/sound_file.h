/**
 * @file sound_file.h
 * @brief En-têtes des fichiers de sons du jeu : instruments Gravis (.PAT), FastTracker 2 (.XI)
 * et WAV.
 *
 * Seuls les champs que le jeu utilise sont lus, octet par octet (petit-boutistes). Les
 * échantillons qui suivent sont gardés tels quels : en 16 bits, ce sont des entiers petit-boutistes,
 * lus directement par le mixeur sur une machine petit-boutiste.
 */
#ifndef FT_SOUND_FILE_H
#define FT_SOUND_FILE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Taille du début d'un fichier .PAT lu par le jeu : en-tête de fichier (129 octets), d'instrument
 * (63), de couche (47), puis de son premier échantillon (96).
 */
#define FT_SOUND_FILE_GF1_HEADER_SIZE 335
/** Position de l'en-tête du premier échantillon d'un fichier .XI. */
#define FT_SOUND_FILE_XI_HEADER_OFFSET 298
/** Taille de l'en-tête d'un échantillon .XI. */
#define FT_SOUND_FILE_XI_HEADER_SIZE 40
/** Taille de la partie lue d'un bloc « fmt » de WAV. */
#define FT_SOUND_FILE_WAVE_FORMAT_SIZE 16
/** Taille au plus lue d'un bloc « smpl » de WAV. */
#define FT_SOUND_FILE_WAVE_SAMPLER_SIZE 84

/** Identifiants des blocs RIFF (quatre lettres lues en entier petit-boutiste). */
#define FT_SOUND_FILE_RIFF_ID 0x46464952u /**< « RIFF » */
#define FT_SOUND_FILE_WAVE_ID 0x45564157u /**< « WAVE » */
#define FT_SOUND_FILE_FMT_ID 0x20746D66u  /**< « fmt  » */
#define FT_SOUND_FILE_DATA_ID 0x61746164u /**< « data » */
#define FT_SOUND_FILE_SMPL_ID 0x6C706D73u /**< « smpl » */
#define FT_SOUND_FILE_FACT_ID 0x74636166u /**< « fact » */

/** Premier échantillon d'un instrument Gravis. */
typedef struct FtSoundFileGf1 {
    char signature[12];       /**< « GF1PATCH110 » et un zéro. */
    int32_t data_byte_count;  /**< Taille des échantillons en octets (+0xF7). */
    int32_t loop_start_bytes; /**< Début de boucle (+0xFB). */
    int32_t loop_end_bytes;   /**< Fin de boucle (+0xFF). */
    uint16_t sample_rate;     /**< Fréquence (+0x103). */
    uint8_t modes;            /**< Bit 0 : 16 bits ; bit 1 : non signé (+0x126). */
} FtSoundFileGf1;

/** Premier échantillon d'un instrument FastTracker 2. */
typedef struct FtSoundFileXi {
    int32_t data_byte_count;   /**< Taille des échantillons en octets. */
    int32_t loop_start_bytes;  /**< Début de boucle. */
    int32_t loop_length_bytes; /**< Longueur de boucle. */
    uint8_t sample_flags;      /**< Bit 4 : 16 bits. */
} FtSoundFileXi;

/** Format d'un WAV (bloc « fmt »). */
typedef struct FtSoundFileWaveFormat {
    uint16_t format_tag;      /**< 1 : PCM. */
    uint16_t channel_count;   /**< Nombre de voies. */
    uint32_t sample_rate;     /**< Fréquence. */
    uint16_t bits_per_sample; /**< Bits par échantillon. */
} FtSoundFileWaveFormat;

/** Boucle d'un WAV (bloc « smpl »). */
typedef struct FtSoundFileWaveLoop {
    uint32_t loop_count; /**< Nombre de boucles décrites. */
    uint32_t loop_start; /**< Début de la première, en échantillons. */
    uint32_t loop_end;   /**< Fin de la première. */
} FtSoundFileWaveLoop;

/**
 * @brief Lit les champs utiles des FT_SOUND_FILE_GF1_HEADER_SIZE premiers octets d'un .PAT.
 * @param bytes En-tête du fichier.
 * @param header Reçoit les champs.
 */
void ft_sound_file_read_gf1(const uint8_t *bytes, FtSoundFileGf1 *header);

/**
 * @brief Lit les champs utiles des FT_SOUND_FILE_XI_HEADER_SIZE octets de l'en-tête d'un .XI.
 * @param bytes En-tête de l'échantillon.
 * @param header Reçoit les champs.
 */
void ft_sound_file_read_xi(const uint8_t *bytes, FtSoundFileXi *header);

/**
 * @brief Lit les FT_SOUND_FILE_WAVE_FORMAT_SIZE premiers octets d'un bloc « fmt ».
 * @param bytes Début du bloc (sans son en-tête de 8 octets).
 * @param format Reçoit le format.
 */
void ft_sound_file_read_wave_format(const uint8_t *bytes, FtSoundFileWaveFormat *format);

/**
 * @brief Lit la boucle d'un bloc « smpl ».
 * @param bytes Début du bloc (sans son en-tête de 8 octets).
 * @param size Octets lus (au plus FT_SOUND_FILE_WAVE_SAMPLER_SIZE) ; un champ hors de cette taille vaut 0.
 * @param loop Reçoit la boucle.
 */
void ft_sound_file_read_wave_loop(const uint8_t *bytes, size_t size, FtSoundFileWaveLoop *loop);

#ifdef __cplusplus
}
#endif

#endif /* FT_SOUND_FILE_H */
