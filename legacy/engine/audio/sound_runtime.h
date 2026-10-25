#ifndef FUNTRACKS_SOUND_RUNTIME_H
#define FUNTRACKS_SOUND_RUNTIME_H

#include "audio/audio.h"
#include "active_sound_voice_pool.h"

extern long g_sound_system_state;
extern long g_sound_disabled;
extern FtAddress32 g_sound_resource_bank_table_address;
extern short g_sound_voice_generations[256];
extern unsigned long g_FtSoundBackendConfigByOffset5C5408;
extern unsigned long g_FtSoundBackendConfigByOffset5C540C;
extern unsigned long g_FtSoundBackendOutputByOffset5C53F0;
extern unsigned long g_FtSoundBackendOutputByOffset5C53F4;
extern unsigned long g_FtSoundBackendOutputByOffset5C53F8;
extern unsigned long g_FtSoundBackendOutputByOffset5C53FC;
extern unsigned long g_FtSoundBackendOutputByOffset5C5400;
extern short g_FtSoundMixerConfigByOffset5C5440;
extern short g_FtSoundMixerConfigByOffset5C5442;
extern unsigned long g_FtSoundMixerConfigByOffset5C5444;
extern unsigned long g_FtSoundMixerConfigByOffset5C5448;
extern unsigned long g_FtSoundMixerConfigByOffset5C544C;
extern unsigned long g_FtSoundMixerConfigByOffset5C5450;
extern unsigned long g_FtSoundMixerConfigByOffset5C5454;
extern FtActiveSoundVoicePoolState g_audio_active_sound_voice_pool;

typedef struct FtSoundOutputRegions {
    FtAddress32 first_data;
    FtAddress32 second_data;
    unsigned long first_sample_count;
    unsigned long second_sample_count;
} FtSoundOutputRegions;

typedef struct FtSoundMixerStatePartial FtSoundMixerStatePartial;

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
