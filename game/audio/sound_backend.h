#ifndef FUNTRACKS_SOUND_BACKEND_H
#define FUNTRACKS_SOUND_BACKEND_H

#include "game/base_types.h"
#include "game/audio/audio.h"
#include "game/audio/active_sound_voice_pool.h"
#include "game/audio/sound_voice_mixer.h"

/* Backend layouts remain private to sound_backend.c. */
struct FtSoundWriteRegions;

/**
 * Paramètres remis au mélangeur par ft_audio_initialize_sound_system (0x005C5440 à 0x005C5454) :
 * nombre de lignes de la table d'échelle (troisième mot de la configuration, 2 à 256), copie
 * jamais relue du deuxième mot, puis le format de sortie négocié.
 */
extern int32_t g_sound_mixer_unread_config_value;
extern int32_t g_sound_mixer_position_divisor;
extern unsigned char g_sound_mixer_is_stereo;
extern int32_t g_sound_mixer_scale_row_count;
extern uint32_t g_sound_mixer_is_16_bit;
extern uint32_t g_sound_mixer_sample_bits;
extern int32_t g_sound_mixer_scratch_sample_count;
extern short *g_sound_mixer_scratch_buffer_a;
extern short *g_sound_mixer_scratch_buffer_b;
extern short *g_sound_mixer_scratch_buffer_c;
extern int32_t g_sound_mixer_scratch_buffer_a_initialized;
extern int32_t g_sound_mixer_scratch_buffer_b_initialized;
extern int32_t g_sound_mixer_scratch_buffer_c_initialized;
extern FtAudioMixerTable g_sound_mixer_sample_scale_table;
extern uint8_t *g_sound_mixer_workspace_allocation;
extern uint8_t *g_sound_mixer_auxiliary_allocation;
extern int32_t g_sound_output_lead_bytes;
/**
 * Avance d'écriture sur la lecture, en blocs de 10 ms (premier mot de la configuration : 5 au
 * menu, 10 en course) ; ft_audio_initialize_sound_output y ajoute deux blocs. Origine : 0x005C5408.
 */
extern int32_t g_sound_output_initialized;
extern uint32_t g_sound_output_bytes_per_frame;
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

extern void ft_audio_build_sound_mixer_sample_scale_table(int32_t step);
extern int32_t ft_audio_collect_finished_sound_voices(FtActiveSoundVoicePoolState *mixer);
extern int32_t ft_audio_sort_active_sound_voices(FtActiveSoundVoicePoolState *mixer);
extern void ft_audio_reset_sound_mixer_scratch_buffers(void);
extern int32_t ft_audio_prepare_active_sound_voices(FtAudioVoice *active_voices);
extern int32_t ft_audio_mix_active_sound_voices(void *output, int sample_count, uint32_t sample_offset);
extern uint32_t ft_audio_unsigned_multiply_high32(uint32_t left, uint32_t right);
/** Recomp (étape 8.1) : le noyau assembleur 0x00469018 est remplacé par ft_audio_mix_voice
 * (game/audio/sound_voice_mixer.c), vérifié contre lui par tests/units. */
extern void ft_audio_mix_sound_voice_samples(FtAudioVoice *voice, int16_t *scratch, int sample_count,
                                             const FtAudioMixerTable *mixer);
extern void ft_audio_advance_sound_voice_position(uint32_t sample_step, uint32_t *position_high, uint32_t *position_low, uint32_t divisor);

int32_t ft_audio_initialize_sound_mixer(void);
int32_t ft_audio_mix_active_sounds_into_output_regions(
    struct FtSoundWriteRegions *regions,
    FtActiveSoundVoicePoolState *mixer);
int32_t ft_audio_release_sound_mixer_allocations(void);
/** Vide la sortie (les blocs en attente sont abandonnés) ; renvoie 0. En 1997 : arrêt du tampon
 * DirectSound et mise à zéro de tout son contenu. */
int ft_audio_clear_sound_output_buffer(void);
/** Ferme la sortie ; renvoie 0. */
int32_t ft_audio_shutdown_sound_output(void);
/** Ouvre la sortie au premier format accepté de la table et fixe le bloc de 10 ms, la taille du
 * tampon (une seconde, comme le tampon secondaire de 1997) et l'avance de lecture.
 * Renvoie 1, ou 0 si la sortie est déjà ouverte ou si aucun format n'est accepté. */
int32_t ft_audio_initialize_sound_output(void);
int32_t ft_audio_initialize_active_sound_voice_pool(
    FtActiveSoundVoicePoolState *pool);
/** Rend le bloc à mélanger si la sortie a moins que l'avance de lecture en attente, sinon NULL.
 * En 1997 : verrou du tampon circulaire hors de l'intervalle protégé autour de la lecture. */
struct FtSoundWriteRegions *ft_audio_lock_sound_output_regions(void);
/** Confie le bloc mélangé à la sortie ; renvoie 0. */
int32_t ft_audio_unlock_sound_output_buffer_and_advance_cursor(void);

#endif /* FUNTRACKS_SOUND_BACKEND_H */
