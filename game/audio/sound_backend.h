/**
 * @file sound_backend.h
 * @brief Mélangeur des voix du jeu et sa sortie.
 */
#ifndef FUNTRACKS_SOUND_BACKEND_H
#define FUNTRACKS_SOUND_BACKEND_H

#include "game/base_types.h"
#include "game/audio/audio.h"
#include "game/audio/active_sound_voice_pool.h"
#include "game/audio/sound_voice_mixer.h"

/* Dispositions internes à sound_backend.c. */
struct FtSoundWriteRegions;

/** Valeur de configuration du mélangeur, lue par aucun code. */
extern int32_t g_sound_mixer_unread_config_value;
/** Diviseur des positions des voix (fréquence de sortie). */
extern int32_t g_sound_mixer_position_divisor;
/** 1 pour une sortie stéréo. */
extern unsigned char g_sound_mixer_is_stereo;
/** Nombre de lignes de la table d'échelle des échantillons. */
extern int32_t g_sound_mixer_scale_row_count;
/** 1 pour une sortie en 16 bits. */
extern uint32_t g_sound_mixer_is_16_bit;
/** Bits par échantillon de la sortie. */
extern uint32_t g_sound_mixer_sample_bits;
/** Échantillons des zones de mélange. */
extern int32_t g_sound_mixer_scratch_sample_count;
/** Zone de mélange A. */
extern short *g_sound_mixer_scratch_buffer_a;
/** Zone de mélange B. */
extern short *g_sound_mixer_scratch_buffer_b;
/** Zone de mélange C. */
extern short *g_sound_mixer_scratch_buffer_c;
/** 1 quand la zone de mélange A contient des données. */
extern int32_t g_sound_mixer_scratch_buffer_a_initialized;
/** 1 quand la zone de mélange B contient des données. */
extern int32_t g_sound_mixer_scratch_buffer_b_initialized;
/** 1 quand la zone de mélange C contient des données. */
extern int32_t g_sound_mixer_scratch_buffer_c_initialized;
/** Bloc du mélangeur : table d'échelle, fréquence de sortie et état. */
extern FtAudioMixerTable g_sound_mixer_sample_scale_table;
/** Allocation alignée des zones de mélange. */
extern uint8_t *g_sound_mixer_workspace_allocation;
/** Allocation auxiliaire du mélangeur. */
extern uint8_t *g_sound_mixer_auxiliary_allocation;
/** Octets d'avance à garder dans la file de sortie. */
extern int32_t g_sound_output_lead_bytes;
/** 1 quand la sortie du son est ouverte. */
extern int32_t g_sound_output_initialized;
/** Octets par trame de sortie. */
extern uint32_t g_sound_output_bytes_per_frame;
/** Taille du tampon de sortie (une seconde). */
extern int32_t g_sound_output_buffer_size;
/** Format de sortie négocié : fréquence (Hz). Origine : 0x005C53F0. */
extern uint32_t g_sound_output_sample_rate;
/** Format de sortie : bits par échantillon (8 ou 16). Origine : 0x005C53F4. */
extern uint32_t g_sound_output_sample_bits;
/** Format de sortie : nombre de canaux moins un (1 en stéréo). Origine : 0x005C53F8. */
extern uint32_t g_sound_output_is_stereo;
/** Trames d'un bloc de mélange de 10 ms (fréquence / 100). Origine : 0x005C53FC. */
extern uint32_t g_sound_output_block_frames;
/** Format de sortie : octets par échantillon moins un (1 en 16 bits). Origine : 0x005C5400. */
extern uint32_t g_sound_output_is_16_bit;
/** Bloc à mélanger rendu par ft_audio_lock_sound_output_regions. Origine : 0x005C5420. */
extern struct FtSoundWriteRegions g_sound_write_regions;

/**
 * @brief Construit la table d'échelle des échantillons.
 * @param step Pas de la table.
 */
extern void ft_audio_build_sound_mixer_sample_scale_table(int32_t step);
/**
 * @brief Rend à la réserve les voix terminées.
 * @param mixer Réserve des voix.
 * @return 1.
 */
extern int32_t ft_audio_collect_finished_sound_voices(FtActiveSoundVoicePoolState *mixer);
/**
 * @brief Trie les voix actives par priorité.
 * @param mixer Réserve des voix.
 * @return 1.
 */
extern int32_t ft_audio_sort_active_sound_voices(FtActiveSoundVoicePoolState *mixer);
/** Remet à zéro les zones de mélange. */
extern void ft_audio_reset_sound_mixer_scratch_buffers(void);
/**
 * @brief Prépare les voix actives pour le bloc à mélanger.
 * @param active_voices Première voix active.
 * @return 1.
 */
extern int32_t ft_audio_prepare_active_sound_voices(FtAudioVoice *active_voices);
/**
 * @brief Convertit les zones de mélange choisies au format de sortie.
 * @param output Région de sortie.
 * @param sample_count Nombre d'images.
 * @param sample_offset Position dans les zones de mélange.
 * @return 0 pour un masque de voies invalide, sinon 1.
 */
extern int32_t ft_audio_mix_active_sound_voices(void *output, int sample_count, uint32_t sample_offset);
/**
 * @brief Mot haut du produit de deux entiers non signés de 32 bits.
 * @param left Premier facteur.
 * @param right Second facteur.
 * @return Les 32 bits hauts du produit.
 */
extern uint32_t ft_audio_unsigned_multiply_high32(uint32_t left, uint32_t right);
/**
 * @brief Mélange une voix dans le tampon de mélange. Recomp (étape 8.1) : le noyau assembleur 0x00469018 est
 *        remplacé par ft_audio_mix_voice (game/audio/sound_voice_mixer.c), vérifié contre lui par
 *        tests/units.
 * @param voice Voix mélangée.
 * @param scratch Tampon de mélange.
 * @param sample_count Nombre d'images.
 * @param mixer Table du mélangeur et volume de sortie.
 */
extern void ft_audio_mix_sound_voice_samples(FtAudioVoice *voice, int16_t *scratch, int sample_count,
                                             const FtAudioMixerTable *mixer);
/**
 * @brief Avance la position d'une voix (virgule fixe sur 64 bits).
 * @param sample_step Pas de lecture.
 * @param position_high Mot haut de la position, avancé.
 * @param position_low Mot bas de la position, avancé.
 * @param divisor Diviseur du pas.
 */
extern void ft_audio_advance_sound_voice_position(uint32_t sample_step, uint32_t *position_high, uint32_t *position_low, uint32_t divisor);

/**
 * @brief Vérifie la configuration, alloue la zone alignée et les trois zones de mélange.
 * @return 1, ou 0 en cas d'échec.
 */
int32_t ft_audio_initialize_sound_mixer(void);
/**
 * @brief Mélange les voix actives dans les régions de sortie.
 * @param regions Régions de sortie à remplir.
 * @param mixer Réserve des voix et volume de sortie.
 * @return 1, ou 0 si une conversion échoue.
 */
int32_t ft_audio_mix_active_sounds_into_output_regions(
    struct FtSoundWriteRegions *regions,
    FtActiveSoundVoicePoolState *mixer);
/**
 * @brief Libère les allocations du mélangeur.
 * @return 1.
 */
int32_t ft_audio_release_sound_mixer_allocations(void);
/**
 * @brief Vide la sortie (les blocs en attente sont abandonnés). En 1997 : arrêt du tampon DirectSound et mise
 *        à zéro de tout son contenu.
 * @return 0.
 */
int ft_audio_clear_sound_output_buffer(void);
/**
 * @brief Ferme la sortie.
 * @return 0.
 */
int32_t ft_audio_shutdown_sound_output(void);
/**
 * @brief Ouvre la sortie au premier format accepté de la table et fixe le bloc de 10 ms, la taille du tampon
 *        (une seconde, comme le tampon secondaire de 1997) et l'avance de lecture.
 * @return 1, ou 0 si la sortie est déjà ouverte ou si aucun format n'est accepté.
 */
int32_t ft_audio_initialize_sound_output(void);
/**
 * @brief Prépare la pile libre et les champs des 256 voix.
 * @param pool Réserve des voix.
 * @return 1.
 */
int32_t ft_audio_initialize_active_sound_voice_pool(
    FtActiveSoundVoicePoolState *pool);
/**
 * @brief Bloc à mélanger, si la sortie a moins que l'avance de lecture en attente. En 1997 : verrou du tampon
 *        circulaire hors de l'intervalle protégé autour de la lecture.
 * @return Le bloc, ou NULL.
 */
struct FtSoundWriteRegions *ft_audio_lock_sound_output_regions(void);
/**
 * @brief Confie le bloc mélangé à la sortie.
 * @return 0.
 */
int32_t ft_audio_unlock_sound_output_buffer_and_advance_cursor(void);

#endif /* FUNTRACKS_SOUND_BACKEND_H */
