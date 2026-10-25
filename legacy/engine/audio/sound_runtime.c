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

extern long ft_audio_release_all_sound_resource_banks(void);
extern long ft_audio_release_sound_mixer_allocations(void);
extern long ft_audio_shutdown_direct_sound(void);
extern long ft_audio_initialize_direct_sound(void);
extern long ft_audio_clear_direct_sound_output_buffer(void);
extern FtAddress32 ft_audio_initialize_sound_resource_bank_table(void);
extern long ft_audio_initialize_sound_mixer(void);
extern long ft_audio_initialize_active_sound_voice_pool(FtAddress32 state);
extern FtSoundOutputRegions *ft_audio_lock_sound_output_regions(void);
extern long ft_audio_mix_active_sounds_into_output_regions(
    FtSoundOutputRegions *regions,
    FtSoundMixerStatePartial *mixer);
extern long ft_audio_unlock_sound_output_buffer_and_advance_cursor(void);
extern FtAddress32 ft_audio_resolve_sound_resource(
    unsigned long bank_index,
    unsigned long block_index,
    unsigned long resource_index);

/* Origine : 0x004578D0 InitializeSoundSystem. */
long ft_audio_initialize_sound_system(
    const FtSoundInitializationConfigPartial *config)
{
    long index;

    if (g_FtSoundSystemState != -1) {
        return 0;
    }

    g_FtSoundDisabled = 0;
    g_FtSoundResourceBankTableAddress = ft_audio_initialize_sound_resource_bank_table();
    if (g_FtSoundResourceBankTableAddress == 0) {
        return 0;
    }

    g_FtSoundBackendConfigByOffset5C5408 = config->field_00;
    g_FtSoundBackendConfigByOffset5C540C = config->field_04;
    if (ft_audio_initialize_direct_sound() == 0) {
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
    if (ft_audio_initialize_sound_mixer() == 0) {
        (void)ft_audio_release_all_sound_resource_banks();
        (void)ft_audio_shutdown_direct_sound();
        return 0;
    }

    (void)ft_audio_initialize_active_sound_voice_pool((FtAddress32)&g_FtActiveSoundVoicePool);
    for (index = 0; index < 256; ++index) {
        g_FtSoundVoiceGenerations[index] = 0;
    }
    return 1;
}

/* Origine : 0x004579C0 ProcessSoundQueue. */
long ft_audio_process_sound_queue(void)
{
    FtSoundOutputRegions *regions;

    if (g_FtSoundSystemState == -1) {
        return 0;
    }

    if (g_FtSoundDisabled == 0) {
        regions = ft_audio_lock_sound_output_regions();
        while (regions != 0) {
            (void)ft_audio_mix_active_sounds_into_output_regions(
                regions,
                (FtSoundMixerStatePartial *)&g_FtActiveSoundVoicePool);
            (void)ft_audio_unlock_sound_output_buffer_and_advance_cursor();
            regions = ft_audio_lock_sound_output_regions();
        }
    }

    return 1;
}

/* Origine : 0x00457A00 ShutdownSoundSystem. */
long ft_audio_shutdown_sound_system(void)
{
    if (g_FtSoundSystemState == -1) {
        return 0;
    }

    if (g_FtSoundDisabled == 0) {
        (void)ft_audio_shutdown_direct_sound();
        (void)ft_audio_release_sound_mixer_allocations();
    }

    (void)ft_audio_release_all_sound_resource_banks();
    g_FtSoundSystemState = -1;
    return 1;
}

/* Origine : 0x00457A40 ClearDirectSoundOutputBufferForwarder. */
long ft_audio_clear_direct_sound_output_buffer_forwarder(void)
{
    return ft_audio_clear_direct_sound_output_buffer();
}

/* Origine : 0x00457A50 SuspendSoundSystem. */
long ft_audio_suspend_sound_system(void)
{
    if (g_FtSoundDisabled == 0 && g_FtSoundSystemState == 1) {
        (void)ft_audio_shutdown_direct_sound();
        g_FtSoundSystemState = 0;
    }

    return 1;
}

/* Origine : 0x00457A80 ResumeSoundSystem. */
long ft_audio_resume_sound_system(void)
{
    if (g_FtSoundDisabled == 0 && g_FtSoundSystemState == 0) {
        (void)ft_audio_initialize_direct_sound();
        g_FtSoundSystemState = 1;
    }

    return 1;
}

/* Origine : 0x00457AB0 InitializeDefaultSoundRequest. */
long ft_audio_initialize_default_sound_request(FtSoundRequestPartial *request)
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

/* Origine : 0x00457AE0 StartSoundVoice. */
long ft_audio_start_sound_voice(const FtSoundRequestPartial *request)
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

    resource_address = ft_audio_resolve_sound_resource(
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

/* Origine : 0x00457BD0 ResolveSoundVoiceHandle. */
FtActiveSoundVoicePartial *ft_audio_resolve_sound_voice_handle(long handle)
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

/* Origine : 0x00457C10 SetSoundOutputLevel. */
long ft_audio_set_sound_output_level(long level)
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


