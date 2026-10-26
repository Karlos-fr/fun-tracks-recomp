/**
 * @file sound_resource_bank.h
 * @brief Banques de sons : chargement des fichiers et préparation des échantillons.
 */
#ifndef FUNTRACKS_SOUND_RESOURCE_BANK_H
#define FUNTRACKS_SOUND_RESOURCE_BANK_H

#include "game/base_types.h"

#define FT_SOUND_BANK_COUNT 8
#define FT_SOUND_RESOURCE_BLOCK_COUNT 128
#define FT_FIND_ATTRIBUTE_DIRECTORY 0x10
/* Sons d'un bloc (allocation de 64 octets en 32 bits). */
#define FT_SOUND_BLOCK_RESOURCE_COUNT 16

typedef struct FtSoundSampleBuffer {
    void *samples;
    int32_t sample_count; /* +0x04 */
    int32_t loop_start; /* +0x08 */
    int32_t loop_length; /* +0x0C */
    unsigned char delta_magnitudes[64]; /* +0x10 */
    int32_t bits_per_sample; /* +0x50 */
    uint32_t sample_rate; /* +0x54 */
    uint32_t block_size_q32_reciprocal; /* +0x58 */
    int32_t delta_magnitude_bits; /* +0x5C */
} FtSoundSampleBuffer;

/* Banques de sons : huit banques de 128 blocs de 16 sons. */
typedef struct FtSoundResourceBlock {
    FtSoundSampleBuffer *resources[FT_SOUND_BLOCK_RESOURCE_COUNT];
} FtSoundResourceBlock;

typedef struct FtSoundResourceBank {
    FtSoundResourceBlock *blocks[FT_SOUND_RESOURCE_BLOCK_COUNT];
} FtSoundResourceBank;

/** En-têtes des fichiers de sons : game/audio/sound_file.h. */


uint32_t ft_audio_compute_unsigned_q32_reciprocal(uint32_t divisor);

/** Vide les huit banques. Rend la table des banques. */
FtSoundResourceBank **ft_audio_initialize_sound_resource_bank_table(void);

/** Libère toutes les banques de sons ; rend 1. */
int32_t ft_audio_release_all_sound_resource_banks(void);

/** Charge un échantillon GF1PATCH110 dans la place donnée ; rend 1, ou 0
 *  en cas d'échec. */
int32_t ft_audio_load_gf1_patch_sound_resource(
    const char *file_name, int32_t bank_index,
    int32_t block_index, int32_t allocation_index);

/** Charge et décode le premier échantillon d'un fichier XI ; rend 1, ou 0. */
int32_t ft_audio_load_xi_sound_resource(
    const char *file_name,
    int32_t bank_index,
    int32_t block_index,
    int32_t allocation_index);

/** Charge un échantillon brut 8 bits à 22 050 Hz ; rend 1, ou 0. */
int32_t ft_audio_load_raw8_sound_resource(
    const char *file_name,
    int32_t bank_index,
    int32_t block_index,
    int32_t allocation_index);

/** Charge un fichier WAV mono ; rend 1, ou 0. */
int32_t ft_audio_load_wave_sound_resource(const char *file_name,
    int32_t bank_index, int32_t block_index, int32_t allocation_index);

/** Libère les blocs d'une banque (0 à 7), puis la banque. Rend 1, ou 0 sans banque. */
int32_t ft_audio_release_sound_resource_bank(int32_t bank_index);

/** Libère un bloc (banque 0 à 7, bloc 0 à 127) et vide sa place. Rend 1, ou 0 sans bloc. */
int32_t ft_audio_release_sound_resource_block_by_index(
    int32_t bank_index,
    int32_t block_index);

/** Libère un son (banque 0 à 7, bloc 0 à 127, son 0 à 15) et vide sa place. Rend 1, ou 0 sans son. */
int32_t ft_audio_release_sound_resource_allocation_by_index(
    int32_t bank_index,
    int32_t block_index,
    int32_t allocation_index);

/** Charge les fichiers numérotés d'un dossier dans une place de banque
 *  (banque 0 à 7, ressource 0 à 127) ; rend 0 sur un indice invalide
 *  ou un échec de chargement. */
int32_t ft_audio_load_sound_resource_directory_slot(
    const char *directory_path,
    int32_t bank_index,
    int32_t resource_index);

/** Charge les sous-dossiers de sons d'une banque (0 à 7) ; rend 0 pour
 *  une banque invalide. */
int32_t ft_audio_load_sound_resource_bank_directory(
    const char *base_path,
    int32_t bank_index);

/** Son d'une banque, d'un bloc et d'un rang (indices non vérifiés), ou 0. */
FtSoundSampleBuffer *ft_audio_resolve_sound_resource(
    uint32_t bank_index,
    uint32_t block_index,
    uint32_t resource_index);

/** Alloue un descripteur d'échantillon de 96 octets suivi de data_size
 *  octets. */
FtSoundSampleBuffer *ft_audio_allocate_sound_sample_buffer(uint32_t data_size);

/** Range un son à sa place (la banque et le bloc sont créés au besoin), en libérant le précédent.
 * Rend 1, ou 0 si une table n'a pu être allouée. */
int32_t ft_audio_store_sound_resource_allocation(
    int32_t bank_index,
    int32_t block_index,
    int32_t allocation_index,
    FtSoundSampleBuffer *allocation);

/** Crée une banque vide, ou vide la banque existante. Rend 1, ou 0 si l'allocation échoue. */
int32_t ft_audio_reset_sound_resource_bank(int32_t bank_index);

/** Crée un bloc vide (et sa banque au besoin), ou vide le bloc existant. Rend 1, ou 0 si l'allocation
 * échoue. Bizarrerie d'origine : vider un bloc existant y lisait 128 sons au lieu de 16 (au-delà de
 * son allocation) ; le recomp en lit 16. */
int32_t ft_audio_reset_sound_resource_block(int32_t first_index, int32_t second_index);

/** Libère les seize sons d'un bloc, puis le bloc. Rend 1. */
int32_t ft_audio_release_sound_resource_block(FtSoundResourceBlock *block);

/** Libère une allocation. Rend 1. */
int32_t ft_audio_free_memory_and_return_success(void *allocation);

/** Inverse le bit de signe des échantillons 8 ou 16 bits ; rend 0 pour une
 *  autre taille. */
int32_t ft_audio_toggle_pcm_sample_sign_bits(FtSoundSampleBuffer *buffer);

/** Construit 64 amplitudes normalisées à partir des écarts entre
 *  échantillons voisins ; rend 1. */
int32_t ft_audio_build_pcm_delta_magnitude_table(FtSoundSampleBuffer *sample);

/* Storage stays with the existing contiguous global_data_links owner. */
/** Les huit banques de sons. */
extern FtSoundResourceBank *g_sound_resource_bank_table_anchor[FT_SOUND_BANK_COUNT];


#endif
