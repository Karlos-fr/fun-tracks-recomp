#ifndef FUNTRACKS_SOUND_RUNTIME_H
#define FUNTRACKS_SOUND_RUNTIME_H

#include "audio/audio.h"
#include "active_sound_voice_pool.h"

extern long g_sound_system_state;
extern long g_sound_disabled;
extern FtAddress32 g_sound_resource_bank_table_address;
extern short g_sound_voice_generations[256];
extern unsigned long g_sound_lead_block_count;
/** Deuxième mot de la configuration du son (100 au menu et en course) ; jamais relu. Origine : 0x005C540C. */
extern unsigned long g_sound_config_unread_value;
extern unsigned long g_sound_output_sample_rate;
extern unsigned long g_sound_output_sample_bits;
extern unsigned long g_sound_output_is_stereo;
extern unsigned long g_sound_output_block_frames;
extern unsigned long g_sound_output_is_16_bit;
extern short g_sound_mixer_request_scale_rows;
extern short g_sound_mixer_request_unread_value;
extern unsigned long g_sound_mixer_request_sample_rate;
extern unsigned long g_sound_mixer_request_sample_bits;
extern unsigned long g_sound_mixer_request_is_stereo;
extern unsigned long g_sound_mixer_request_block_frames;
extern unsigned long g_sound_mixer_request_is_16_bit;
extern FtActiveSoundVoicePoolState g_audio_active_sound_voice_pool;

typedef struct FtSoundOutputRegions {
    FtAddress32 first_data;
    FtAddress32 second_data;
    unsigned long first_sample_count;
    unsigned long second_sample_count;
} FtSoundOutputRegions;

typedef struct FtSoundMixerPoolView FtSoundMixerPoolView;

long ft_audio_initialize_sound_system(
    const FtSoundInitializationConfigPartial *config);
long ft_audio_process_sound_queue(void);
long ft_audio_shutdown_sound_system(void);
long ft_audio_clear_direct_sound_output_buffer_forwarder(void);
long ft_audio_suspend_sound_system(void);
long ft_audio_resume_sound_system(void);
long ft_audio_initialize_default_sound_request(FtSoundRequestPartial *request);
long ft_audio_start_sound_voice(const FtSoundRequestPartial *request);
FtActiveSoundVoicePartial *ft_audio_resolve_sound_voice_handle(long handle);
long ft_audio_set_sound_output_level(long level);

#endif /* FUNTRACKS_SOUND_RUNTIME_H */
