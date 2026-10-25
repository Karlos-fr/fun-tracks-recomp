#ifndef FUNTRACKS_SOUND_BACKEND_H
#define FUNTRACKS_SOUND_BACKEND_H

#include "base_types.h"
#include "audio/audio.h"
#include "active_sound_voice_pool.h"

/* Backend layouts remain private to sound_backend.c. */
struct FtDirectSoundBuffer;
struct FtSoundWriteRegions;
struct FtSoundOutputRegions;
struct FtSoundMixerStatePartial;

extern long g_sound_system_state;
extern long g_sound_disabled;
extern short g_sound_voice_generations[256];
extern FtActiveSoundVoicePoolState g_audio_active_sound_voice_pool;
extern short g_FtSoundMixerConfigByOffset5C5440;
extern short g_FtSoundMixerConfigByOffset5C5442;
extern unsigned long g_FtSoundMixerConfigByOffset5C5444;
extern unsigned long g_FtSoundMixerConfigByOffset5C5448;
extern unsigned long g_FtSoundMixerConfigByOffset5C544C;
extern unsigned long g_FtSoundMixerConfigByOffset5C5450;
extern unsigned long g_FtSoundMixerConfigByOffset5C5454;
extern long g_sound_mixer_config_word02;
extern long g_sound_mixer_position_divisor;
extern unsigned char g_sound_mixer_format_flag0c;
extern long g_sound_mixer_scale_row_count;
extern unsigned long g_sound_mixer_config_value14;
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
extern long g_sound_playback_started;
extern long g_sound_output_lead_bytes;
extern unsigned long g_FtSoundBackendValueByOffset5C5404;
extern void *g_direct_sound_interface;
extern unsigned long g_FtSoundBackendConfigByOffset5C5408;
extern FtCodePtr32 g_FtImportDirectSoundCreate;
extern FtAddress32 g_sound_window;
extern long g_sound_output_initialized;
extern long g_sound_output_buffer_selector;
extern long g_sound_output_write_cursor;
extern unsigned long g_sound_output_bytes_per_frame;
extern long g_sound_output_buffer_size;
extern struct FtDirectSoundBuffer *g_FtDirectSoundOutputBufferByOffset5C5410;
extern struct FtDirectSoundBuffer *g_FtDirectSoundOutputBufferByOffset5C5430;
extern unsigned long g_FtSoundBackendOutputByOffset5C53F0;
extern unsigned long g_FtSoundBackendOutputByOffset5C53F4;
extern unsigned long g_FtSoundBackendOutputByOffset5C53F8;
extern unsigned long g_FtSoundBackendOutputByOffset5C53FC;
extern unsigned long g_FtSoundBackendOutputByOffset5C5400;
extern void *g_sound_locked_region1_address;
extern void *g_sound_locked_region2_address;
extern unsigned long g_sound_locked_region1_size;
extern unsigned long g_sound_locked_region2_size;
extern uint8_t g_FtObservedAbsoluteData_0052041C[8];
extern long g_FtObservedAbsoluteData_00520430;
extern long g_FtObservedAbsoluteData_00520438;
extern uint8_t g_FtObservedAbsoluteData_005C5420[16];

extern void ft_audio_build_sound_mixer_sample_scale_table(long step);
extern long ft_audio_collect_finished_sound_voices(FtActiveSoundVoicePoolState *mixer);
extern long ft_audio_sort_active_sound_voices(struct FtSoundMixerStatePartial *mixer);
extern void ft_audio_reset_sound_mixer_scratch_buffers(void);
extern long ft_audio_prepare_active_sound_voices(FtAddress32 active_voices);
extern long ft_audio_mix_active_sound_voices(FtAddress32 output, int sample_count, unsigned long sample_offset);
extern unsigned long ft_audio_unsigned_multiply_high32(unsigned long left, unsigned long right);
extern void ft_audio_mix_sound_voice_samples(FtAddress32 voice, FtAddress32 scratch, int sample_count, FtAddress32 table_address);
extern void ft_audio_advance_sound_voice_position(unsigned long sample_step, unsigned long *position_high, unsigned long *position_low, unsigned long divisor);

long ft_audio_initialize_sound_mixer(void);
long ft_audio_mix_active_sounds_into_output_regions(
    struct FtSoundOutputRegions *regions,
    struct FtSoundMixerStatePartial *mixer);
long ft_audio_release_sound_mixer_allocations(void);
int ft_audio_clear_direct_sound_output_buffer(void);
long ft_audio_shutdown_direct_sound(void);
long ft_audio_initialize_direct_sound(void);
long ft_audio_initialize_active_sound_voice_pool(
    FtActiveSoundVoicePoolState *pool);
struct FtSoundWriteRegions *ft_audio_lock_sound_output_regions(void);
long ft_audio_unlock_sound_output_buffer_and_advance_cursor(void);

#endif /* FUNTRACKS_SOUND_BACKEND_H */
