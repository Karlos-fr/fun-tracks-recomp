/**
 * @file sound_resource_bank.h
 * @brief Banques de sons : chargement des fichiers et préparation des échantillons.
 */
#ifndef FUNTRACKS_SOUND_RESOURCE_BANK_H
#define FUNTRACKS_SOUND_RESOURCE_BANK_H

#include "game/base_types.h"

#define FT_SOUND_BANK_COUNT 8
#define FT_SOUND_RESOURCE_BLOCK_COUNT 128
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

/**
 * @brief Inverse d'un entier en virgule fixe 32.32 (game/math/fixed_point.c).
 * @param divisor Diviseur.
 * @return 2^32 / divisor.
 */


uint32_t ft_audio_compute_unsigned_q32_reciprocal(uint32_t divisor);

/**
 * @brief Vide les huit banques.
 * @return La table des banques.
 */
FtSoundResourceBank **ft_audio_initialize_sound_resource_bank_table(void);

/**
 * @brief Libère toutes les banques de sons.
 * @return 1.
 */
int32_t ft_audio_release_all_sound_resource_banks(void);

/**
 * @brief Charge un échantillon GF1PATCH110 (.PAT) dans la place donnée.
 * @param file_name Chemin du jeu du fichier.
 * @param bank_index Banque (0 à 7).
 * @param block_index Bloc (0 à 127).
 * @param allocation_index Son dans le bloc (0 à 15).
 * @return 1, ou 0 en cas d'échec.
 */
int32_t ft_audio_load_gf1_patch_sound_resource(
    const char *file_name, int32_t bank_index,
    int32_t block_index, int32_t allocation_index);

/**
 * @brief Charge et décode le premier échantillon d'un fichier XI.
 * @param file_name Chemin du jeu du fichier.
 * @param bank_index Banque (0 à 7).
 * @param block_index Bloc (0 à 127).
 * @param allocation_index Son dans le bloc (0 à 15).
 * @return 1, ou 0 en cas d'échec.
 */
int32_t ft_audio_load_xi_sound_resource(
    const char *file_name,
    int32_t bank_index,
    int32_t block_index,
    int32_t allocation_index);

/**
 * @brief Charge un échantillon brut 8 bits à 22 050 Hz.
 * @param file_name Chemin du jeu du fichier.
 * @param bank_index Banque (0 à 7).
 * @param block_index Bloc (0 à 127).
 * @param allocation_index Son dans le bloc (0 à 15).
 * @return 1, ou 0 en cas d'échec.
 */
int32_t ft_audio_load_raw8_sound_resource(
    const char *file_name,
    int32_t bank_index,
    int32_t block_index,
    int32_t allocation_index);

/**
 * @brief Charge un fichier WAV mono.
 * @param file_name Chemin du jeu du fichier.
 * @param bank_index Banque (0 à 7).
 * @param block_index Bloc (0 à 127).
 * @param allocation_index Son dans le bloc (0 à 15).
 * @return 1, ou 0 en cas d'échec.
 */
int32_t ft_audio_load_wave_sound_resource(const char *file_name,
    int32_t bank_index, int32_t block_index, int32_t allocation_index);

/**
 * @brief Libère les blocs d'une banque, puis la banque.
 * @param bank_index Banque (0 à 7).
 * @return 1, ou 0 sans banque.
 */
int32_t ft_audio_release_sound_resource_bank(int32_t bank_index);

/**
 * @brief Libère un bloc et vide sa place.
 * @param bank_index Banque (0 à 7).
 * @param block_index Bloc (0 à 127).
 * @return 1, ou 0 sans bloc.
 */
int32_t ft_audio_release_sound_resource_block_by_index(
    int32_t bank_index,
    int32_t block_index);

/**
 * @brief Libère un son et vide sa place.
 * @param bank_index Banque (0 à 7).
 * @param block_index Bloc (0 à 127).
 * @param allocation_index Son (0 à 15).
 * @return 1, ou 0 sans son.
 */
int32_t ft_audio_release_sound_resource_allocation_by_index(
    int32_t bank_index,
    int32_t block_index,
    int32_t allocation_index);

/**
 * @brief Charge les fichiers numérotés d'un dossier dans une place de banque.
 * @param directory_path Chemin du jeu du dossier.
 * @param bank_index Banque (0 à 7).
 * @param resource_index Bloc (0 à 127).
 * @return 1, ou 0 sur un indice invalide ou un échec de chargement.
 */
int32_t ft_audio_load_sound_resource_directory_slot(
    const char *directory_path,
    int32_t bank_index,
    int32_t resource_index);

/**
 * @brief Charge les sous-dossiers de sons d'une banque.
 * @param base_path Chemin du jeu du dossier de la banque.
 * @param bank_index Banque (0 à 7).
 * @return 1, ou 0 pour une banque invalide.
 */
int32_t ft_audio_load_sound_resource_bank_directory(
    const char *base_path,
    int32_t bank_index);

/**
 * @brief Son d'une banque, d'un bloc et d'un rang (indices non vérifiés).
 * @param bank_index Banque.
 * @param block_index Bloc.
 * @param resource_index Son.
 * @return Le son, ou 0.
 */
FtSoundSampleBuffer *ft_audio_resolve_sound_resource(
    uint32_t bank_index,
    uint32_t block_index,
    uint32_t resource_index);

/**
 * @brief Alloue un descripteur d'échantillon de 96 octets suivi des données.
 * @param data_size Taille des données, en octets.
 * @return Le descripteur, ou NULL si la mémoire manque.
 */
FtSoundSampleBuffer *ft_audio_allocate_sound_sample_buffer(uint32_t data_size);

/**
 * @brief Range un son à sa place (la banque et le bloc sont créés au besoin), en libérant le précédent.
 * @param bank_index Banque.
 * @param block_index Bloc.
 * @param allocation_index Son dans le bloc.
 * @param allocation Son rangé.
 * @return 1, ou 0 si une table n'a pu être allouée.
 */
int32_t ft_audio_store_sound_resource_allocation(
    int32_t bank_index,
    int32_t block_index,
    int32_t allocation_index,
    FtSoundSampleBuffer *allocation);

/**
 * @brief Crée une banque vide, ou vide la banque existante.
 * @param bank_index Banque.
 * @return 1, ou 0 si l'allocation échoue.
 */
int32_t ft_audio_reset_sound_resource_bank(int32_t bank_index);

/**
 * @brief Crée un bloc vide (et sa banque au besoin), ou vide le bloc existant. Bizarrerie d'origine : vider
 *        un bloc existant y lisait 128 sons au lieu de 16 (au-delà de son allocation) ; la recomp en lit 16.
 * @param first_index Banque.
 * @param second_index Bloc.
 * @return 1, ou 0 si l'allocation échoue.
 */
int32_t ft_audio_reset_sound_resource_block(int32_t first_index, int32_t second_index);

/**
 * @brief Libère les seize sons d'un bloc, puis le bloc.
 * @param block Bloc libéré.
 * @return 1.
 */
int32_t ft_audio_release_sound_resource_block(FtSoundResourceBlock *block);

/**
 * @brief Libère une allocation.
 * @param allocation Allocation libérée.
 * @return 1.
 */
int32_t ft_audio_free_memory_and_return_success(void *allocation);

/**
 * @brief Inverse le bit de signe des échantillons 8 ou 16 bits.
 * @param buffer Échantillon modifié sur place.
 * @return 1, ou 0 pour une autre taille d'échantillon.
 */
int32_t ft_audio_toggle_pcm_sample_sign_bits(FtSoundSampleBuffer *buffer);

/**
 * @brief Construit 64 amplitudes normalisées à partir des écarts entre échantillons voisins.
 * @param sample Échantillon, qui reçoit la table.
 * @return 1.
 */
int32_t ft_audio_build_pcm_delta_magnitude_table(FtSoundSampleBuffer *sample);

/* Storage stays with the existing contiguous global_data_links owner. */
/** Les huit banques de sons. */
extern FtSoundResourceBank *g_sound_resource_bank_table_anchor[FT_SOUND_BANK_COUNT];


#endif
