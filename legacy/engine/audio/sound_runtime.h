#ifndef FUNTRACKS_SOUND_RUNTIME_H
#define FUNTRACKS_SOUND_RUNTIME_H

#include "audio/audio.h"
#include "active_sound_voice_pool.h"

extern long g_FtSoundSystemState;
extern long g_FtSoundDisabled;
extern FtAddress32 g_FtSoundResourceBankTableAddress;
extern short g_FtSoundVoiceGenerations[256];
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
extern FtActiveSoundVoicePoolState g_FtActiveSoundVoicePool;

typedef struct FtSoundOutputRegions {
    FtAddress32 first_data;
    FtAddress32 second_data;
    unsigned long first_sample_count;
    unsigned long second_sample_count;
} FtSoundOutputRegions;

typedef struct FtSoundMixerStatePartial FtSoundMixerStatePartial;

long InitializeSoundSystem(
    const FtSoundInitializationConfigPartial *config);
long ProcessSoundQueue(void);
long ShutdownSoundSystem(void);
long ClearDirectSoundOutputBufferForwarder(void);
long SuspendSoundSystem(void);
long ResumeSoundSystem(void);
long InitializeDefaultSoundRequest(FtSoundRequestPartial *request);
long StartSoundVoice(const FtSoundRequestPartial *request);
FtActiveSoundVoicePartial *ResolveSoundVoiceHandle(long handle);
long SetSoundOutputLevel(long level);

#endif /* FUNTRACKS_SOUND_RUNTIME_H */
