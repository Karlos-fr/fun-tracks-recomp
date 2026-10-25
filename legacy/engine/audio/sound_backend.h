#ifndef FUNTRACKS_SOUND_BACKEND_H
#define FUNTRACKS_SOUND_BACKEND_H

#include "base_types.h"
#include "audio/audio.h"
#include "active_sound_voice_pool.h"

/* Backend layouts remain private to sound_backend.c. */
struct FtSoundWriteRegions;
struct FtSoundOutputRegions;
struct FtSoundMixerPoolView;

extern long g_sound_system_state;
extern long g_sound_disabled;
extern short g_sound_voice_generations[256];
extern FtActiveSoundVoicePoolState g_audio_active_sound_voice_pool;
/**
 * Paramètres remis au mélangeur par ft_audio_initialize_sound_system (0x005C5440 à 0x005C5454) :
 * nombre de lignes de la table d'échelle (troisième mot de la configuration, 2 à 256), copie
 * jamais relue du deuxième mot, puis le format de sortie négocié.
 */
extern short g_sound_mixer_request_scale_rows;
extern short g_sound_mixer_request_unread_value;
extern unsigned long g_sound_mixer_request_sample_rate;
extern unsigned long g_sound_mixer_request_sample_bits;
extern unsigned long g_sound_mixer_request_is_stereo;
extern unsigned long g_sound_mixer_request_block_frames;
extern unsigned long g_sound_mixer_request_is_16_bit;
extern long g_sound_mixer_unread_config_value;
extern long g_sound_mixer_position_divisor;
extern unsigned char g_sound_mixer_is_stereo;
extern long g_sound_mixer_scale_row_count;
extern unsigned long g_sound_mixer_is_16_bit;
extern unsigned long g_sound_mixer_sample_bits;
extern long g_sound_mixer_scratch_sample_count;
extern short *g_sound_mixer_scratch_buffer_a;
extern short *g_sound_mixer_scratch_buffer_b;
extern short *g_sound_mixer_scratch_buffer_c;
extern long g_sound_mixer_scratch_buffer_a_initialized;
extern long g_sound_mixer_scratch_buffer_b_initialized;
extern long g_sound_mixer_scratch_buffer_c_initialized;
extern FtAddress32 g_sound_mixer_sample_scale_table[3];
extern FtAddress32 g_sound_mixer_workspace_allocation;
extern FtAddress32 g_sound_mixer_auxiliary_allocation;
extern long g_sound_output_lead_bytes;
/**
 * Avance d'écriture sur la lecture, en blocs de 10 ms (premier mot de la configuration : 5 au
 * menu, 10 en course) ; ft_audio_initialize_sound_output y ajoute deux blocs. Origine : 0x005C5408.
 */
extern unsigned long g_sound_lead_block_count;
extern long g_sound_output_initialized;
extern unsigned long g_sound_output_bytes_per_frame;
extern long g_sound_output_buffer_size;
/** Format de sortie négocié : fréquence (Hz). Origine : 0x005C53F0. */
extern unsigned long g_sound_output_sample_rate;
/** Format de sortie : bits par échantillon (8 ou 16). Origine : 0x005C53F4. */
extern unsigned long g_sound_output_sample_bits;
/** Format de sortie : nombre de canaux moins un (1 en stéréo). Origine : 0x005C53F8. */
extern unsigned long g_sound_output_is_stereo;
/** Trames d'un bloc de mélange de 10 ms (fréquence / 100). Origine : 0x005C53FC. */
extern unsigned long g_sound_output_block_frames;
/** Format de sortie : octets par échantillon moins un (1 en 16 bits). Origine : 0x005C5400. */
extern unsigned long g_sound_output_is_16_bit;
/** Bloc à mélanger rendu par ft_audio_lock_sound_output_regions. Origine : 0x005C5420. */
extern struct FtSoundWriteRegions g_sound_write_regions;

extern void ft_audio_build_sound_mixer_sample_scale_table(long step);
extern long ft_audio_collect_finished_sound_voices(FtActiveSoundVoicePoolState *mixer);
extern long ft_audio_sort_active_sound_voices(struct FtSoundMixerPoolView *mixer);
extern void ft_audio_reset_sound_mixer_scratch_buffers(void);
extern long ft_audio_prepare_active_sound_voices(FtAddress32 active_voices);
extern long ft_audio_mix_active_sound_voices(FtAddress32 output, int sample_count, unsigned long sample_offset);
extern unsigned long ft_audio_unsigned_multiply_high32(unsigned long left, unsigned long right);
extern void ft_audio_mix_sound_voice_samples(FtAddress32 voice, FtAddress32 scratch, int sample_count, FtAddress32 table_address);
extern void ft_audio_advance_sound_voice_position(unsigned long sample_step, unsigned long *position_high, unsigned long *position_low, unsigned long divisor);

long ft_audio_initialize_sound_mixer(void);
long ft_audio_mix_active_sounds_into_output_regions(
    struct FtSoundOutputRegions *regions,
    struct FtSoundMixerPoolView *mixer);
long ft_audio_release_sound_mixer_allocations(void);
int ft_audio_clear_sound_output_buffer(void);
long ft_audio_shutdown_sound_output(void);
long ft_audio_initialize_sound_output(void);
long ft_audio_initialize_active_sound_voice_pool(
    FtActiveSoundVoicePoolState *pool);
struct FtSoundWriteRegions *ft_audio_lock_sound_output_regions(void);
long ft_audio_unlock_sound_output_buffer_and_advance_cursor(void);

#endif /* FUNTRACKS_SOUND_BACKEND_H */
