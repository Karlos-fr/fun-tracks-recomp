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
    FtSoundMixerPoolView *mixer);
extern long ft_audio_unlock_sound_output_buffer_and_advance_cursor(void);
extern FtAddress32 ft_audio_resolve_sound_resource(
    unsigned long bank_index,
    unsigned long block_index,
    unsigned long resource_index);

/* Origine : 0x004578D0 InitializeSoundSystem. */
long ft_audio_initialize_sound_system(
    const FtAudioSystemConfig *config)
{
    long index;

    if (g_sound_system_state != -1) {
        return 0;
    }

    g_sound_disabled = 0;
    g_sound_resource_bank_table_address = ft_audio_initialize_sound_resource_bank_table();
    if (g_sound_resource_bank_table_address == 0) {
        return 0;
    }

    g_sound_lead_block_count = config->output_lead_frame_count;
    g_sound_config_unread_value = config->unread_setting;
    if (ft_audio_initialize_direct_sound() == 0) {
        g_sound_disabled = 1;
        return 1;
    }

    g_sound_system_state = 1;
    g_sound_mixer_request_unread_value = (short)config->unread_setting;
    g_sound_mixer_request_scale_rows = (short)config->mixed_voice_count;
    g_sound_mixer_request_sample_rate = g_sound_output_sample_rate;
    g_sound_mixer_request_sample_bits = g_sound_output_sample_bits;
    g_sound_mixer_request_is_stereo = g_sound_output_is_stereo;
    g_sound_mixer_request_block_frames = g_sound_output_block_frames;
    g_sound_mixer_request_is_16_bit = g_sound_output_is_16_bit;
    if (ft_audio_initialize_sound_mixer() == 0) {
        (void)ft_audio_release_all_sound_resource_banks();
        (void)ft_audio_shutdown_direct_sound();
        return 0;
    }

    (void)ft_audio_initialize_active_sound_voice_pool((FtAddress32)&g_audio_active_sound_voice_pool);
    for (index = 0; index < 256; ++index) {
        g_sound_voice_generations[index] = 0;
    }
    return 1;
}

/* Origine : 0x004579C0 ProcessSoundQueue. */
long ft_audio_process_sound_queue(void)
{
    FtSoundOutputRegions *regions;

    if (g_sound_system_state == -1) {
        return 0;
    }

    if (g_sound_disabled == 0) {
        regions = ft_audio_lock_sound_output_regions();
        while (regions != 0) {
            (void)ft_audio_mix_active_sounds_into_output_regions(
                regions,
                (FtSoundMixerPoolView *)&g_audio_active_sound_voice_pool);
            (void)ft_audio_unlock_sound_output_buffer_and_advance_cursor();
            regions = ft_audio_lock_sound_output_regions();
        }
    }

    return 1;
}

/* Origine : 0x00457A00 ShutdownSoundSystem. */
long ft_audio_shutdown_sound_system(void)
{
    if (g_sound_system_state == -1) {
        return 0;
    }

    if (g_sound_disabled == 0) {
        (void)ft_audio_shutdown_direct_sound();
        (void)ft_audio_release_sound_mixer_allocations();
    }

    (void)ft_audio_release_all_sound_resource_banks();
    g_sound_system_state = -1;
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
    if (g_sound_disabled == 0 && g_sound_system_state == 1) {
        (void)ft_audio_shutdown_direct_sound();
        g_sound_system_state = 0;
    }

    return 1;
}

/* Origine : 0x00457A80 ResumeSoundSystem. */
long ft_audio_resume_sound_system(void)
{
    if (g_sound_disabled == 0 && g_sound_system_state == 0) {
        (void)ft_audio_initialize_direct_sound();
        g_sound_system_state = 1;
    }

    return 1;
}

/* Origine : 0x00457AB0 InitializeDefaultSoundRequest. */
long ft_audio_initialize_default_sound_request(FtAudioSoundRequest *request)
{
    request->bank_index = 0;
    request->block_index = 0;
    request->resource_index = 0;
    request->loop_count = 0;
    request->playback_rate_hz = 0;
    request->priority_bias = 0;
    request->volume = 65536;
    request->is_kept_when_finished = 0;
    return 1;
}

/* Origine : 0x00457AE0 StartSoundVoice. */
long ft_audio_start_sound_voice(const FtAudioSoundRequest *request)
{
    FtAddress32 resource_address;
    unsigned long voice_index;
    FtAudioVoice *voice;

    if (g_sound_system_state == -1) {
        return 0;
    }
    if (g_sound_disabled == 1) {
        return 0;
    }

    resource_address = ft_audio_resolve_sound_resource(
        request->bank_index,
        request->block_index,
        request->resource_index);
    if (resource_address == 0) {
        return 0;
    }
    if (g_audio_active_sound_voice_pool.free_voice_count == 0) {
        return 0;
    }

    --g_audio_active_sound_voice_pool.free_voice_count;
    voice = (FtAudioVoice *)
        g_audio_active_sound_voice_pool.free_voice_stack[g_audio_active_sound_voice_pool.free_voice_count];
    voice->resource = resource_address;
    voice->sample_position = 0;
    voice->sample_position_fraction = 0;
    voice->volume = request->volume;
    if (request->playback_rate_hz == 0) {
        voice->playback_rate_hz = *(unsigned long *)((unsigned char *)resource_address + 84);
    } else {
        voice->playback_rate_hz = request->playback_rate_hz;
    }
    voice->loops_left = request->loop_count;
    voice->priority_bias = request->priority_bias;
    voice->is_kept_when_finished = request->is_kept_when_finished;
    if ((long)voice->playback_rate_hz > 160000) {
        voice->playback_rate_hz = 160000;
    }

    voice->next = g_audio_active_sound_voice_pool.active_voice_head;
    g_audio_active_sound_voice_pool.active_voice_head = (FtAddress32)voice;
    voice_index = ((unsigned long)voice -
        (unsigned long)g_audio_active_sound_voice_pool.voices) /
        sizeof(FtAudioVoice);
    if (++g_sound_voice_generations[voice_index] == 0) {
        ++g_sound_voice_generations[voice_index];
    }

    return (long)((voice_index << 16) +
        g_sound_voice_generations[voice_index]);
}

/* Origine : 0x00457BD0 ResolveSoundVoiceHandle. */
FtAudioVoice *ft_audio_resolve_sound_voice_handle(long handle)
{
    long voice_index;

    if (handle == 0 || g_sound_disabled == 1 || g_sound_system_state == -1) {
        return 0;
    }

    voice_index = handle >> 16;
    if (g_sound_voice_generations[voice_index] != (short)handle) {
        return 0;
    }

    return &g_audio_active_sound_voice_pool.voices[voice_index];
}

/* Origine : 0x00457C10 SetSoundOutputLevel. */
long ft_audio_set_sound_output_level(long level)
{
    long result;

    if (level < 0 || level > 65536 || g_sound_disabled == 1) {
        result = 0;
    } else {
        result = 1;
        g_audio_active_sound_voice_pool.output_level = level;
    }
    return result;
}

/* Owned storage retained from the integrated routine sources.
 * This functional ownership does not establish the original object boundary. */
/** Chaîne de version en tête des données du module d'origine ; aucune routine ne la lit. */
/* Origine : 0x004BA794 g_FtString004BA794. */
char g_audio_sound_version_string[] = "1.00.1";
/* Origine : 0x004BA79C g_FtSoundSystemState. */
long g_sound_system_state = -1;


/* Origine : 0x005C5408 g_FtSoundBackendConfigByOffset5C5408. */
unsigned long g_sound_lead_block_count;

/* Origine : 0x0050ED40 g_FtSoundDisabled. */
long g_sound_disabled;

/* Origine : 0x005C5440 g_FtSoundMixerConfigByOffset5C5440. */
short g_sound_mixer_request_scale_rows;

/* Origine : 0x005C5442 g_FtSoundMixerConfigByOffset5C5442. */
short g_sound_mixer_request_unread_value;

/* Origine : 0x005C5444 g_FtSoundMixerConfigByOffset5C5444. */
unsigned long g_sound_mixer_request_sample_rate;

/* Origine : 0x005C5448 g_FtSoundMixerConfigByOffset5C5448. */
unsigned long g_sound_mixer_request_sample_bits;

/* Origine : 0x005C544C g_FtSoundMixerConfigByOffset5C544C. */
unsigned long g_sound_mixer_request_is_stereo;

/* Origine : 0x005C5450 g_FtSoundMixerConfigByOffset5C5450. */
uint32_t g_sound_mixer_request_block_frames;

/* Origine : 0x005C5454 g_FtSoundMixerConfigByOffset5C5454. */
unsigned long g_sound_mixer_request_is_16_bit;

/* Origine : 0x005C540C g_FtSoundBackendConfigByOffset5C540C. */
unsigned long g_sound_config_unread_value;

/* Origine : 0x0050ED44 g_FtSoundResourceBankTableAddress. */
FtAddress32 g_sound_resource_bank_table_address;

/* Origine : 0x0050ED48 g_FtSoundVoiceGenerations. */
short g_sound_voice_generations[256];


/* Active sound voices: list head, the 256 voices, the free voice stack,
 * its count and the output level. */
/* Origine : 0x005C5870 g_FtActiveSoundVoicePool. */
FtActiveSoundVoicePoolState g_audio_active_sound_voice_pool;


