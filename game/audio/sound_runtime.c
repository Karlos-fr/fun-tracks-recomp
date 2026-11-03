/**
 * @file sound_runtime.c
 * @brief Système de son : démarrage, file des sons, voix et volume (0x004578D0-0x00457C38).
 */
#include <stddef.h>

#include "game/audio/sound_runtime.h"
#include "game/audio/sound_resource_bank.h"
#include "game/audio/sound_backend.h"


/* Origine : 0x004578D0 InitializeSoundSystem. */
/** @brief Démarre le système de son avec la configuration donnée (voir sound_runtime.h). */
int32_t ft_audio_initialize_sound_system(
    const FtAudioSystemConfig *config)
{
    int32_t index;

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
    if (ft_audio_initialize_sound_output() == 0) {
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
        (void)ft_audio_shutdown_sound_output();
        return 0;
    }

    (void)ft_audio_initialize_active_sound_voice_pool(&g_audio_active_sound_voice_pool);
    for (index = 0; index < 256; ++index) {
        g_sound_voice_generations[index] = 0;
    }
    return 1;
}

/* Origine : 0x004579C0 ProcessSoundQueue. */
/** @brief Mélange et envoie les blocs de son en attente (voir sound_runtime.h). */
int32_t ft_audio_process_sound_queue(void)
{
    struct FtSoundWriteRegions *regions;

    if (g_sound_system_state == -1) {
        return 0;
    }

    if (g_sound_disabled == 0) {
        regions = ft_audio_lock_sound_output_regions();
        while (regions != 0) {
            (void)ft_audio_mix_active_sounds_into_output_regions(
                regions,
                &g_audio_active_sound_voice_pool);
            (void)ft_audio_unlock_sound_output_buffer_and_advance_cursor();
            regions = ft_audio_lock_sound_output_regions();
        }
    }

    return 1;
}

/* Origine : 0x00457A00 ShutdownSoundSystem. */
/** @brief Arrête le système de son et libère les banques (voir sound_runtime.h). */
int32_t ft_audio_shutdown_sound_system(void)
{
    if (g_sound_system_state == -1) {
        return 0;
    }

    if (g_sound_disabled == 0) {
        (void)ft_audio_shutdown_sound_output();
        (void)ft_audio_release_sound_mixer_allocations();
    }

    (void)ft_audio_release_all_sound_resource_banks();
    g_sound_system_state = -1;
    return 1;
}

/* Origine : 0x00457A40 ClearDirectSoundOutputBufferForwarder. */
/** @brief Vide le tampon de sortie du son (voir sound_runtime.h). */
int32_t ft_audio_clear_sound_output_buffer_forwarder(void)
{
    return ft_audio_clear_sound_output_buffer();
}

/* Origine : 0x00457AB0 InitializeDefaultSoundRequest. */
/** @brief Remplit une demande de son avec les valeurs par défaut (voir sound_runtime.h). */
int32_t ft_audio_initialize_default_sound_request(FtAudioSoundRequest *request)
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
/** @brief Lance une voix selon la demande (voir sound_runtime.h). */
int32_t ft_audio_start_sound_voice(const FtAudioSoundRequest *request)
{
    const FtSoundSampleBuffer *resource_address;
    uint32_t voice_index;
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
        voice->playback_rate_hz = resource_address->sample_rate;
    } else {
        voice->playback_rate_hz = request->playback_rate_hz;
    }
    voice->loops_left = request->loop_count;
    voice->priority_bias = request->priority_bias;
    voice->is_kept_when_finished = request->is_kept_when_finished;
    if ((int32_t)voice->playback_rate_hz > 160000) {
        voice->playback_rate_hz = 160000;
    }

    voice->next = g_audio_active_sound_voice_pool.active_voice_head;
    g_audio_active_sound_voice_pool.active_voice_head = voice;
    voice_index = (uint32_t)(voice - g_audio_active_sound_voice_pool.voices);
    if (++g_sound_voice_generations[voice_index] == 0) {
        ++g_sound_voice_generations[voice_index];
    }

    return (int32_t)((voice_index << 16) +
        g_sound_voice_generations[voice_index]);
}

/* Origine : 0x00457BD0 ResolveSoundVoiceHandle. */
/** @brief Voix d'une poignée (voir sound_runtime.h). */
FtAudioVoice *ft_audio_resolve_sound_voice_handle(int32_t handle)
{
    int32_t voice_index;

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
/** @brief Règle le volume de sortie du son (voir sound_runtime.h). */
int32_t ft_audio_set_sound_output_level(int32_t level)
{
    int32_t result;

    if (level < 0 || level > 65536 || g_sound_disabled == 1) {
        result = 0;
    } else {
        result = 1;
        g_audio_active_sound_voice_pool.output_level = level;
    }
    return result;
}

/* Origine : 0x004BA79C g_FtSoundSystemState. */
int32_t g_sound_system_state = -1;


/* Origine : 0x005C5408 g_FtSoundBackendConfigByOffset5C5408. */
uint32_t g_sound_lead_block_count;

/* Origine : 0x0050ED40 g_FtSoundDisabled. */
int32_t g_sound_disabled;

/* Origine : 0x005C5440 g_FtSoundMixerConfigByOffset5C5440. */
short g_sound_mixer_request_scale_rows;

/* Origine : 0x005C5442 g_FtSoundMixerConfigByOffset5C5442. */
short g_sound_mixer_request_unread_value;

/* Origine : 0x005C5444 g_FtSoundMixerConfigByOffset5C5444. */
uint32_t g_sound_mixer_request_sample_rate;

/* Origine : 0x005C5448 g_FtSoundMixerConfigByOffset5C5448. */
uint32_t g_sound_mixer_request_sample_bits;

/* Origine : 0x005C544C g_FtSoundMixerConfigByOffset5C544C. */
uint32_t g_sound_mixer_request_is_stereo;

/* Origine : 0x005C5450 g_FtSoundMixerConfigByOffset5C5450. */
uint32_t g_sound_mixer_request_block_frames;

/* Origine : 0x005C5454 g_FtSoundMixerConfigByOffset5C5454. */
uint32_t g_sound_mixer_request_is_16_bit;

/* Origine : 0x005C540C g_FtSoundBackendConfigByOffset5C540C. */
uint32_t g_sound_config_unread_value;

/* Origine : 0x0050ED44 g_FtSoundResourceBankTableAddress. */
FtSoundResourceBank **g_sound_resource_bank_table_address;

/* Origine : 0x0050ED48 g_FtSoundVoiceGenerations. */
short g_sound_voice_generations[256];


/* Voix actives : tête de liste, les 256 voix, la pile des voix libres, son nombre et le
 * volume de sortie. */
/* Origine : 0x005C5870 g_FtActiveSoundVoicePool. */
FtActiveSoundVoicePoolState g_audio_active_sound_voice_pool;


