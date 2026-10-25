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

extern long g_FtSoundSystemState;
extern long g_FtSoundDisabled;
extern short g_FtSoundVoiceGenerations[256];
extern FtActiveSoundVoicePoolState g_FtActiveSoundVoicePool;
extern short g_FtSoundMixerConfigByOffset5C5440;
extern short g_FtSoundMixerConfigByOffset5C5442;
extern unsigned long g_FtSoundMixerConfigByOffset5C5444;
extern unsigned long g_FtSoundMixerConfigByOffset5C5448;
extern unsigned long g_FtSoundMixerConfigByOffset5C544C;
extern unsigned long g_FtSoundMixerConfigByOffset5C5450;
extern unsigned long g_FtSoundMixerConfigByOffset5C5454;
extern long g_FtSoundMixerConfigWord02;
extern long g_FtSoundMixerPositionDivisor;
extern unsigned char g_FtSoundMixerFormatFlag0C;
extern long g_FtSoundMixerScaleRowCount;
extern unsigned long g_FtSoundMixerConfigValue14;
extern unsigned long g_FtSoundMixerSampleBits;
extern long g_FtSoundMixerScratchSampleCount;
extern short *g_FtSoundMixerScratchBufferA;
extern short *g_FtSoundMixerScratchBufferB;
extern short *g_FtSoundMixerScratchBufferC;
extern long g_FtSoundMixerScratchBufferAInitialized;
extern long g_FtSoundMixerScratchBufferBInitialized;
extern long g_FtSoundMixerScratchBufferCInitialized;
extern FtAddress32 g_FtSoundMixerSampleScaleTable[3];
extern FtAddress32 g_FtSoundMixerWorkspaceAllocation;
extern FtAddress32 g_FtSoundMixerAuxiliaryAllocation;
extern long g_FtSoundPlaybackStarted;
extern long g_FtSoundOutputLeadBytes;
extern unsigned long g_FtSoundBackendValueByOffset5C5404;
extern void *g_FtDirectSoundInterface;
extern unsigned long g_FtSoundBackendConfigByOffset5C5408;
extern FtCodePtr32 g_FtImportDirectSoundCreate;
extern FtAddress32 g_FtSoundWindow;
extern long g_FtSoundOutputInitialized;
extern long g_FtSoundOutputBufferSelector;
extern long g_FtSoundOutputWriteCursor;
extern unsigned long g_FtSoundOutputBytesPerFrame;
extern long g_FtSoundOutputBufferSize;
extern struct FtDirectSoundBuffer *g_FtDirectSoundOutputBufferByOffset5C5410;
extern struct FtDirectSoundBuffer *g_FtDirectSoundOutputBufferByOffset5C5430;
extern unsigned long g_FtSoundBackendOutputByOffset5C53F0;
extern unsigned long g_FtSoundBackendOutputByOffset5C53F4;
extern unsigned long g_FtSoundBackendOutputByOffset5C53F8;
extern unsigned long g_FtSoundBackendOutputByOffset5C53FC;
extern unsigned long g_FtSoundBackendOutputByOffset5C5400;
extern void *g_FtSoundLockedRegion1Address;
extern void *g_FtSoundLockedRegion2Address;
extern unsigned long g_FtSoundLockedRegion1Size;
extern unsigned long g_FtSoundLockedRegion2Size;
extern uint8_t g_FtObservedAbsoluteData_0052041C[8];
extern long g_FtObservedAbsoluteData_00520430;
extern long g_FtObservedAbsoluteData_00520438;
extern uint8_t g_FtObservedAbsoluteData_005C5420[16];

extern void BuildSoundMixerSampleScaleTable(long step);
extern long CollectFinishedSoundVoices(FtActiveSoundVoicePoolState *mixer);
extern long SortActiveSoundVoices(struct FtSoundMixerStatePartial *mixer);
extern void ResetSoundMixerScratchBuffers(void);
extern long PrepareActiveSoundVoices(FtAddress32 active_voices);
extern long MixActiveSoundVoices(FtAddress32 output, int sample_count, unsigned long sample_offset);
extern unsigned long UnsignedMultiplyHigh32(unsigned long left, unsigned long right);
extern void MixSoundVoiceSamples(FtAddress32 voice, FtAddress32 scratch, int sample_count, FtAddress32 table_address);
extern void AdvanceSoundVoicePosition(unsigned long sample_step, unsigned long *position_high, unsigned long *position_low, unsigned long divisor);

long InitializeSoundMixer(void);
long MixActiveSoundsIntoOutputRegions(
    struct FtSoundOutputRegions *regions,
    struct FtSoundMixerStatePartial *mixer);
long ReleaseSoundMixerAllocations(void);
int ClearDirectSoundOutputBuffer(void);
long ShutdownDirectSound(void);
long InitializeDirectSound(void);
long InitializeActiveSoundVoicePool(
    FtActiveSoundVoicePoolState *pool);
struct FtSoundWriteRegions *LockSoundOutputRegions(void);
long UnlockSoundOutputBufferAndAdvanceCursor(void);

#endif /* FUNTRACKS_SOUND_BACKEND_H */
