/* Audit 2026-10-17: reconstructed bodies 0x004578D0-0x00457C37 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/*
 * Runtime sound system entry points and active voice helpers.
 *
 * Probable original compilation unit: 0x004578D0-0x00457C38
 * Compiler profile: MSVC 4.2 /O2
 */
#include <stddef.h>

#include "audio/sound_runtime.h"

extern long ReleaseAllSoundResourceBanks(void);
extern long ReleaseSoundMixerAllocations(void);
extern long ShutdownDirectSound(void);
extern long InitializeDirectSound(void);
extern long ClearDirectSoundOutputBuffer(void);
extern FtAddress32 InitializeSoundResourceBankTable(void);
extern long InitializeSoundMixer(void);
extern long InitializeActiveSoundVoicePool(FtAddress32 state);
extern FtSoundOutputRegions *LockSoundOutputRegions(void);
extern long MixActiveSoundsIntoOutputRegions(
    FtSoundOutputRegions *regions,
    FtSoundMixerStatePartial *mixer);
extern long UnlockSoundOutputBufferAndAdvanceCursor(void);
extern FtAddress32 ResolveSoundResource(
    unsigned long bank_index,
    unsigned long block_index,
    unsigned long resource_index);

// FUNCTION: FUNWIN 0x004578D0
long InitializeSoundSystem(
    const FtSoundInitializationConfigPartial *config)
{
    long index;

    if (g_FtSoundSystemState != -1) {
        return 0;
    }

    g_FtSoundDisabled = 0;
    g_FtSoundResourceBankTableAddress = InitializeSoundResourceBankTable();
    if (g_FtSoundResourceBankTableAddress == 0) {
        return 0;
    }

    g_FtSoundBackendConfigByOffset5C5408 = config->field_00;
    g_FtSoundBackendConfigByOffset5C540C = config->field_04;
    if (InitializeDirectSound() == 0) {
        g_FtSoundDisabled = 1;
        return 1;
    }

    g_FtSoundSystemState = 1;
    g_FtSoundMixerConfigByOffset5C5442 = (short)config->field_04;
    g_FtSoundMixerConfigByOffset5C5440 = (short)config->field_08;
    g_FtSoundMixerConfigByOffset5C5444 = g_FtSoundBackendOutputByOffset5C53F0;
    g_FtSoundMixerConfigByOffset5C5448 = g_FtSoundBackendOutputByOffset5C53F4;
    g_FtSoundMixerConfigByOffset5C544C = g_FtSoundBackendOutputByOffset5C53F8;
    g_FtSoundMixerConfigByOffset5C5450 = g_FtSoundBackendOutputByOffset5C53FC;
    g_FtSoundMixerConfigByOffset5C5454 = g_FtSoundBackendOutputByOffset5C5400;
    if (InitializeSoundMixer() == 0) {
        (void)ReleaseAllSoundResourceBanks();
        (void)ShutdownDirectSound();
        return 0;
    }

    (void)InitializeActiveSoundVoicePool((FtAddress32)&g_FtActiveSoundVoicePool);
    for (index = 0; index < 256; ++index) {
        g_FtSoundVoiceGenerations[index] = 0;
    }
    return 1;
}

// FUNCTION: FUNWIN 0x004579C0
long ProcessSoundQueue(void)
{
    FtSoundOutputRegions *regions;

    if (g_FtSoundSystemState == -1) {
        return 0;
    }

    if (g_FtSoundDisabled == 0) {
        regions = LockSoundOutputRegions();
        while (regions != 0) {
            (void)MixActiveSoundsIntoOutputRegions(
                regions,
                (FtSoundMixerStatePartial *)&g_FtActiveSoundVoicePool);
            (void)UnlockSoundOutputBufferAndAdvanceCursor();
            regions = LockSoundOutputRegions();
        }
    }

    return 1;
}

// FUNCTION: FUNWIN 0x00457A00
long ShutdownSoundSystem(void)
{
    if (g_FtSoundSystemState == -1) {
        return 0;
    }

    if (g_FtSoundDisabled == 0) {
        (void)ShutdownDirectSound();
        (void)ReleaseSoundMixerAllocations();
    }

    (void)ReleaseAllSoundResourceBanks();
    g_FtSoundSystemState = -1;
    return 1;
}

// FUNCTION: FUNWIN 0x00457A40
long ClearDirectSoundOutputBufferForwarder(void)
{
    return ClearDirectSoundOutputBuffer();
}

// FUNCTION: FUNWIN 0x00457A50
long SuspendSoundSystem(void)
{
    if (g_FtSoundDisabled == 0 && g_FtSoundSystemState == 1) {
        (void)ShutdownDirectSound();
        g_FtSoundSystemState = 0;
    }

    return 1;
}

// FUNCTION: FUNWIN 0x00457A80
long ResumeSoundSystem(void)
{
    if (g_FtSoundDisabled == 0 && g_FtSoundSystemState == 0) {
        (void)InitializeDirectSound();
        g_FtSoundSystemState = 1;
    }

    return 1;
}

// FUNCTION: FUNWIN 0x00457AB0
long InitializeDefaultSoundRequest(FtSoundRequestPartial *request)
{
    request->lookup_key_00 = 0;
    request->lookup_key_04 = 0;
    request->lookup_key_08 = 0;
    request->field_0c = 0;
    request->field_14 = 0;
    request->field_18 = 0;
    request->attenuated_field_10 = 65536;
    request->field_1c = 0;
    return 1;
}

// FUNCTION: FUNWIN 0x00457AE0
long StartSoundVoice(const FtSoundRequestPartial *request)
{
    FtAddress32 resource_address;
    unsigned long voice_index;
    FtActiveSoundVoicePartial *voice;

    if (g_FtSoundSystemState == -1) {
        return 0;
    }
    if (g_FtSoundDisabled == 1) {
        return 0;
    }

    resource_address = ResolveSoundResource(
        request->lookup_key_00,
        request->lookup_key_04,
        request->lookup_key_08);
    if (resource_address == 0) {
        return 0;
    }
    if (g_FtActiveSoundVoicePool.free_voice_count == 0) {
        return 0;
    }

    --g_FtActiveSoundVoicePool.free_voice_count;
    voice = (FtActiveSoundVoicePartial *)
        g_FtActiveSoundVoicePool.free_voice_stack[g_FtActiveSoundVoicePool.free_voice_count];
    voice->resource_00 = resource_address;
    voice->field_04 = 0;
    voice->field_08 = 0;
    voice->field_0c = request->attenuated_field_10;
    if (request->field_14 == 0) {
        voice->field_10 = *(unsigned long *)((unsigned char *)resource_address + 84);
    } else {
        voice->field_10 = request->field_14;
    }
    voice->field_14 = request->field_0c;
    voice->field_18 = request->field_18;
    voice->field_1c = request->field_1c;
    if ((long)voice->field_10 > 160000) {
        voice->field_10 = 160000;
    }

    voice->next_20 = g_FtActiveSoundVoicePool.active_voice_head;
    g_FtActiveSoundVoicePool.active_voice_head = (FtAddress32)voice;
    voice_index = ((unsigned long)voice -
        (unsigned long)g_FtActiveSoundVoicePool.voices) /
        sizeof(FtActiveSoundVoicePartial);
    if (++g_FtSoundVoiceGenerations[voice_index] == 0) {
        ++g_FtSoundVoiceGenerations[voice_index];
    }

    return (long)((voice_index << 16) +
        g_FtSoundVoiceGenerations[voice_index]);
}

// FUNCTION: FUNWIN 0x00457BD0
FtActiveSoundVoicePartial *ResolveSoundVoiceHandle(long handle)
{
    long voice_index;

    if (handle == 0 || g_FtSoundDisabled == 1 || g_FtSoundSystemState == -1) {
        return 0;
    }

    voice_index = handle >> 16;
    if (g_FtSoundVoiceGenerations[voice_index] != (short)handle) {
        return 0;
    }

    return &g_FtActiveSoundVoicePool.voices[voice_index];
}

// FUNCTION: FUNWIN 0x00457C10
long SetSoundOutputLevel(long level)
{
    long result;

    if (level < 0 || level > 65536 || g_FtSoundDisabled == 1) {
        result = 0;
    } else {
        result = 1;
        g_FtActiveSoundVoicePool.output_level = level;
    }
    return result;
}

/* Owned storage retained from the integrated routine sources.
 * This functional ownership does not establish the original object boundary. */
/* Version string opening the file's data; no routine reads it. */
// GLOBAL: FUNWIN 0x004BA794
char g_FtString004BA794[] = "1.00.1";
// GLOBAL: FUNWIN 0x004BA79C
long g_FtSoundSystemState = -1;


// GLOBAL: FUNWIN 0x005C5408
unsigned long g_FtSoundBackendConfigByOffset5C5408;

// GLOBAL: FUNWIN 0x0050ED40
long g_FtSoundDisabled;

// GLOBAL: FUNWIN 0x005C5440
short g_FtSoundMixerConfigByOffset5C5440;

// GLOBAL: FUNWIN 0x005C5442
short g_FtSoundMixerConfigByOffset5C5442;

// GLOBAL: FUNWIN 0x005C5444
unsigned long g_FtSoundMixerConfigByOffset5C5444;

// GLOBAL: FUNWIN 0x005C5448
unsigned long g_FtSoundMixerConfigByOffset5C5448;

// GLOBAL: FUNWIN 0x005C544C
unsigned long g_FtSoundMixerConfigByOffset5C544C;

// GLOBAL: FUNWIN 0x005C5450
uint32_t g_FtSoundMixerConfigByOffset5C5450;

// GLOBAL: FUNWIN 0x005C5454
unsigned long g_FtSoundMixerConfigByOffset5C5454;

// GLOBAL: FUNWIN 0x005C540C
unsigned long g_FtSoundBackendConfigByOffset5C540C;

// GLOBAL: FUNWIN 0x0050ED44
FtAddress32 g_FtSoundResourceBankTableAddress;

// GLOBAL: FUNWIN 0x0050ED48
short g_FtSoundVoiceGenerations[256];


/* Active sound voices: list head, the 256 voices, the free voice stack,
 * its count and the output level. */
// GLOBAL: FUNWIN 0x005C5870
FtActiveSoundVoicePoolState g_FtActiveSoundVoicePool;


