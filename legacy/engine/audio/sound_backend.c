/*
 * Mélangeur des voix du jeu et sa sortie.
 *
 * Unité d'origine probable : 0x00465EC0-0x0046804B (MSVC 4.2 /O2). Le mélangeur est celui de
 * 1997. La sortie DirectSound (tampon circulaire verrouillé, négociation du format) est remplacée
 * par platform/ft_audio (étape 5 du plan) : chaque bloc de 10 ms mélangé est confié au flux SDL.
 */

#include <stddef.h>
#include <string.h>
#include "base_types.h"
#include "audio/audio.h"
#include "reconstruction/absolute_symbols.h"
#include "audio/sound_backend.h"
#include "platform/ft_audio.h"

/** Trames d'un bloc de 10 ms au plus grand format de la table (44 100 Hz). */
#define FT_SOUND_MIX_BLOCK_FRAMES_MAX 441
/** Formats de sortie de la table du jeu. */
#define FT_SOUND_OUTPUT_FORMAT_COUNT 6
/** Blocs ajoutés à l'avance de lecture de la configuration (carte non émulée en 1997). */
#define FT_SOUND_OUTPUT_LEAD_EXTRA_BLOCKS 2

/**
 * Zones où le mélangeur écrit un bloc, rendues par ft_audio_lock_sound_output_regions. Le tampon
 * DirectSound pouvait couper le bloc en deux ; le bloc de ft_audio est toujours d'un seul tenant.
 */
typedef struct FtSoundWriteRegions {
    void *region1;
    void *region2;
    unsigned long frames1;          /**< Taille de region1, en trames. */
    unsigned long frames2;          /**< Taille de region2, en trames (toujours 0). */
} FtSoundWriteRegions;

typedef struct FtSoundOutputRegions {
    FtAddress32 first_data;
    FtAddress32 second_data;
    unsigned long first_sample_count;
    unsigned long second_sample_count;
} FtSoundOutputRegions;

/** Vue de FtActiveSoundVoicePoolState (g_audio_active_sound_voice_pool) lue par le mélangeur. */
typedef struct FtSoundMixerPoolView {
    FtAddress32 active_voices;
    unsigned char voices_and_free_stack[0x2804];  /**< voices, free_voice_stack, free_voice_count. */
    unsigned long output_level;                   /**< +0x2808, volume général (0 à 65536). */
} FtSoundMixerPoolView;

/** Vue de FtSoundSampleBuffer (sound_resource_bank.h) lue par le tri des voix. */
typedef struct FtSoundSampleSortView {
    unsigned long samples_address;
    long sample_count;
    long loop_start;
    long loop_length;
    unsigned char delta_magnitudes[64];
    long bits_per_sample;
    unsigned long sample_rate;
    unsigned long position_scale_58;    /**< block_size_q32_reciprocal de FtSoundSampleBuffer. */
    unsigned char sample_index_shift_5c; /**< Octet bas de delta_magnitude_bits. */
} FtSoundSampleSortView;

typedef struct FtU32Box { unsigned long value; } FtU32Box;

/** Vue de FtSoundSampleBuffer (sound_resource_bank.h) lue pendant la lecture d'une voix. */
typedef struct FtSoundSamplePlaybackView {
    unsigned long samples_address;
    long sample_end_04;
    long loop_start_08;
    long loop_length_0c;
} FtSoundSamplePlaybackView;

#include "audio/active_sound_voice_pool.h"

extern FtAddress32 malloc(unsigned long size);
extern void free(void *allocation);
extern long g_sound_system_state;
extern long g_sound_disabled;
extern short g_sound_voice_generations[256];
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
/* This declaration order keeps EDX for the split count in ft_audio_initialize_sound_mixer. */
extern long g_sound_mixer_scratch_buffer_a_initialized;
extern long g_sound_mixer_scratch_buffer_b_initialized;
extern long g_sound_mixer_scratch_sample_count;
extern short *g_sound_mixer_scratch_buffer_a;
extern short *g_sound_mixer_scratch_buffer_b;
extern short *g_sound_mixer_scratch_buffer_c;
extern long g_sound_mixer_scratch_buffer_c_initialized;
extern FtAddress32 g_sound_mixer_sample_scale_table[3];
extern FtAddress32 g_sound_mixer_workspace_allocation;
extern FtAddress32 g_sound_mixer_auxiliary_allocation;
extern long g_sound_output_initialized;
extern long g_sound_output_lead_bytes;
extern long g_sound_output_buffer_size;
extern unsigned long g_sound_lead_block_count;
extern unsigned long g_sound_output_block_frames;
extern unsigned long g_sound_output_bytes_per_frame;
extern unsigned long g_sound_output_sample_rate;
extern unsigned long g_sound_output_sample_bits;
extern unsigned long g_sound_output_is_stereo;
extern unsigned long g_sound_output_is_16_bit;

#define FT_MIXER_UNREAD_CONFIG_VALUE g_sound_mixer_unread_config_value
#define FT_MIXER_POSITION_DIVISOR g_sound_mixer_position_divisor
#define FT_MIXER_IS_STEREO g_sound_mixer_is_stereo
#define FT_MIXER_SCALE_ROW_COUNT g_sound_mixer_scale_row_count
#define FT_MIXER_OUTPUT_SAMPLE_RATE g_sound_mixer_sample_scale_table[1]
#define FT_MIXER_IS_16_BIT g_sound_mixer_is_16_bit
#define FT_MIXER_SAMPLE_BITS g_sound_mixer_sample_bits
#define FT_MIXER_SCRATCH_SAMPLE_COUNT g_sound_mixer_scratch_sample_count
#define FT_MIXER_SCRATCH_BUFFER_A g_sound_mixer_scratch_buffer_a
#define FT_MIXER_SCRATCH_BUFFER_B g_sound_mixer_scratch_buffer_b
#define FT_MIXER_SCRATCH_BUFFER_C g_sound_mixer_scratch_buffer_c
#define FT_MIXER_SCRATCH_A_INITIALIZED g_sound_mixer_scratch_buffer_a_initialized
#define FT_MIXER_SCRATCH_B_INITIALIZED g_sound_mixer_scratch_buffer_b_initialized
#define FT_MIXER_SCRATCH_C_INITIALIZED g_sound_mixer_scratch_buffer_c_initialized
#define FT_MIXER_WORKSPACE_ALLOCATION g_sound_mixer_workspace_allocation
#define FT_MIXER_SAMPLE_SCALE_TABLE g_sound_mixer_sample_scale_table[0]
#define FT_MIXER_AUXILIARY_ALLOCATION g_sound_mixer_auxiliary_allocation
/* Narrow views preserve the original separate configuration reads
 * and signed divisor reload; they do not change the external storage types. */
#define FT_MIXER_REQUEST_SCALE_ROWS (*(short *)&g_sound_mixer_request_scale_rows)
#define FT_MIXER_REQUEST_UNREAD_VALUE (*(short *)&g_sound_mixer_request_unread_value)
#define FT_MIXER_REQUEST_SAMPLE_RATE (*(unsigned long *)&g_sound_mixer_request_sample_rate)
#define FT_MIXER_REQUEST_SAMPLE_BITS (*(unsigned long *)&g_sound_mixer_request_sample_bits)
#define FT_MIXER_REQUEST_IS_STEREO (*(unsigned long *)&g_sound_mixer_request_is_stereo)
#define FT_MIXER_REQUEST_BLOCK_FRAMES (*(unsigned long *)&g_sound_mixer_request_block_frames)
#define FT_MIXER_REQUEST_IS_16_BIT (*(unsigned long *)&g_sound_mixer_request_is_16_bit)
/* Le bloc du noyau de mélange : [0] table d'échelle, [1] fréquence de sortie, [2] volume général. */
#define FT_SOUND_MIXER_OUTPUT_LEVEL g_sound_mixer_sample_scale_table[2]
#define FT_SOUND_MIXER_SCALE_ROW_COUNT g_sound_mixer_scale_row_count
#define FT_SOUND_MIXER_SAMPLE_SCALE_TABLE g_sound_mixer_sample_scale_table[0]
#define FT_SOUND_MIXER_AUXILIARY_ALLOCATION g_sound_mixer_auxiliary_allocation
#define FT_SOUND_MIXER_WORKSPACE_ALLOCATION g_sound_mixer_workspace_allocation
#define FT_SOUND_SYSTEM_STATE g_sound_system_state
#define FT_SOUND_DISABLED g_sound_disabled
#define FT_SOUND_VOICE_GENERATIONS g_sound_voice_generations
#define FT_SCRATCH_SAMPLE_COUNT g_sound_mixer_scratch_sample_count
#define FT_SCRATCH_BUFFER_A g_sound_mixer_scratch_buffer_a
#define FT_SCRATCH_BUFFER_B g_sound_mixer_scratch_buffer_b
#define FT_SCRATCH_BUFFER_C g_sound_mixer_scratch_buffer_c
#define FT_SCRATCH_BUFFER_A_INITIALIZED g_sound_mixer_scratch_buffer_a_initialized
#define FT_SCRATCH_BUFFER_B_INITIALIZED g_sound_mixer_scratch_buffer_b_initialized
#define FT_SCRATCH_BUFFER_C_INITIALIZED g_sound_mixer_scratch_buffer_c_initialized

extern void ft_audio_build_sound_mixer_sample_scale_table(long step);
extern long ft_audio_collect_finished_sound_voices(FtActiveSoundVoicePoolState *mixer);
extern long ft_audio_sort_active_sound_voices(FtSoundMixerPoolView *mixer);
extern void ft_audio_reset_sound_mixer_scratch_buffers(void);
extern long ft_audio_prepare_active_sound_voices(FtAddress32 active_voices);
extern long ft_audio_mix_active_sound_voices(FtAddress32 output, int sample_count, unsigned long sample_offset);
extern unsigned long ft_audio_unsigned_multiply_high32(unsigned long left, unsigned long right);
extern void ft_audio_mix_sound_voice_samples(FtAddress32 voice, FtAddress32 scratch, int sample_count, FtAddress32 table_address);
extern void ft_audio_advance_sound_voice_position(unsigned long sample_step, unsigned long *position_high, unsigned long *position_low, unsigned long divisor);


/* Origine : 0x00465EC0 AdvanceSoundVoicePosition. */
void ft_audio_advance_sound_voice_position(
    unsigned long sample_step,
    unsigned long *position_high,
    unsigned long *position_low,
    unsigned long divisor)
{
#if defined(_MSC_VER) && defined(_M_IX86)
    /*
     * PROVEN ORIGINAL ASSEMBLY: MSVC 4.2 lowers the equivalent portable
     * 64/32-bit expression below to __aulldiv. The original instead performs
     * the quotient as two consecutive EDX:EAX / ECX divisions.
     */
    __asm {
        mov eax, sample_step
        mov esi, position_high
        mov edi, position_low
        mov ecx, divisor
        xor edx, edx
        shl eax, 8
        div ecx
        mov ebx, eax
        xor eax, eax
        div ecx
        and eax, 0fffffff0h
        add dword ptr [edi], eax
        adc dword ptr [esi], ebx
    }
#else
    union FtSoundFixed64 {
        unsigned __int64 value;
        unsigned long words[2];
    } fractional_step;
    unsigned long scaled_step;
    unsigned long whole_step;
    unsigned long old_low;
    unsigned long new_low;

    scaled_step = sample_step << 8;
    whole_step = scaled_step / divisor;
    fractional_step.words[0] = 0;
    fractional_step.words[1] = scaled_step % divisor;
    fractional_step.value /= divisor;
    fractional_step.words[0] &= 0xfffffff0u;

    old_low = *position_low;
    new_low = old_low + fractional_step.words[0];
    *position_low = new_low;
    *position_high += whole_step + (new_low < old_low);
#endif
}


/* Origine : 0x00465EF0 UnsignedMultiplyHigh32. */
unsigned long ft_audio_unsigned_multiply_high32(unsigned long left, unsigned long right)
{
    __asm {
        mov eax, left
        mov ebx, right
        mul ebx
        mov eax, edx
    }
}


extern void ft_audio_mix_sound_voice_kernel(
    FtAddress32 voice,
    FtAddress32 mix_buffer,
    int sample_count,
    FtAddress32 mixer_workspace);

/*
 * ABI bridge contract:
 *   ESI = voice, EBX = mix_buffer, EAX = sample_count,
 *   EDI = mixer_workspace. The caller cleans the stack; EBX, ESI, and EDI
 *   are preserved. The register kernel has no separate C return value.
 */
/* Origine : 0x00465F00 MixSoundVoiceSamples. */
void ft_audio_mix_sound_voice_samples(
    FtAddress32 voice,
    FtAddress32 mix_buffer,
    int sample_count,
    FtAddress32 mixer_workspace)
{
#if defined(_MSC_VER) && defined(_M_IX86)
    __asm {
        mov esi, voice
        mov ebx, mix_buffer
        mov eax, sample_count
        mov edi, mixer_workspace
        call ft_audio_mix_sound_voice_kernel
    }
#else
    ft_audio_mix_sound_voice_kernel(
        voice,
        mix_buffer,
        sample_count,
        mixer_workspace);
#endif
}

/* Origine : 0x00465F20 InitializeSoundMixer. */
/*
 * Validate mixer configuration, allocate aligned workspace and three scratch buffers.
 * Parameters: none.
 * Returns: 1 on success, 0 for invalid row count or allocation failure.
 */
long ft_audio_initialize_sound_mixer(void)
{
    FtAddress32 workspace;
    FtAddress32 auxiliary;
    long split_count;

    if (FT_MIXER_REQUEST_SCALE_ROWS < 2 || FT_MIXER_REQUEST_SCALE_ROWS > 256)
        return 0;

    FT_MIXER_SCALE_ROW_COUNT = FT_MIXER_REQUEST_SCALE_ROWS;
    FT_MIXER_UNREAD_CONFIG_VALUE = FT_MIXER_REQUEST_UNREAD_VALUE;
    FT_MIXER_SAMPLE_BITS = FT_MIXER_REQUEST_SAMPLE_BITS;
    FT_MIXER_IS_STEREO = (unsigned char)FT_MIXER_REQUEST_IS_STEREO;
    ((FtU32Box *)&FT_MIXER_OUTPUT_SAMPLE_RATE)->value = FT_MIXER_REQUEST_SAMPLE_RATE;
    FT_MIXER_IS_16_BIT = FT_MIXER_REQUEST_IS_16_BIT;

    FT_MIXER_SCRATCH_SAMPLE_COUNT = (long)FT_MIXER_REQUEST_BLOCK_FRAMES;
    FT_MIXER_POSITION_DIVISOR =
        ((long)((FtU32Box *)&FT_MIXER_OUTPUT_SAMPLE_RATE)->value << 8) /
        (long)FT_MIXER_REQUEST_BLOCK_FRAMES;

    workspace = malloc(0x10200u);
    FT_MIXER_WORKSPACE_ALLOCATION = workspace;
    if (workspace == 0u)
        return 0;

    *(FtAddress32 *)&FT_MIXER_WORKSPACE_ALLOCATION = workspace;
    FT_MIXER_SAMPLE_SCALE_TABLE = (workspace + 0x1ffu) & 0xfffffe00u;
    (void)ft_audio_build_sound_mixer_sample_scale_table(
        0x20000 / FT_MIXER_SCALE_ROW_COUNT);

    auxiliary = malloc((unsigned long)(FT_MIXER_SCRATCH_SAMPLE_COUNT * 6));
    FT_MIXER_AUXILIARY_ALLOCATION = auxiliary;
    if (auxiliary == 0u) {
        free((void *)(uintptr_t)FT_MIXER_WORKSPACE_ALLOCATION);
        return 0;
    }

    split_count = FT_MIXER_SCRATCH_SAMPLE_COUNT;
    *(FtAddress32 *)&FT_MIXER_AUXILIARY_ALLOCATION = auxiliary;
    FT_MIXER_SCRATCH_BUFFER_A = (short *)(uintptr_t)auxiliary;
    FT_MIXER_SCRATCH_BUFFER_B =
        (short *)(uintptr_t)(auxiliary + split_count * 2);
    FT_MIXER_SCRATCH_BUFFER_C =
        (short *)(uintptr_t)(auxiliary + split_count * 4);
    FT_MIXER_SCRATCH_A_INITIALIZED = 0;
    FT_MIXER_SCRATCH_B_INITIALIZED = 0;
    FT_MIXER_SCRATCH_C_INITIALIZED = 0;
    return 1;
}


/* Origine : 0x00466050 MixActiveSoundsIntoOutputRegions. */
long ft_audio_mix_active_sounds_into_output_regions(
    FtSoundOutputRegions *regions,
    FtSoundMixerPoolView *mixer)
{
    FT_SOUND_MIXER_OUTPUT_LEVEL = mixer->output_level;
    (void)ft_audio_collect_finished_sound_voices(mixer);
    (void)ft_audio_sort_active_sound_voices(mixer);
    ft_audio_reset_sound_mixer_scratch_buffers();
    (void)ft_audio_prepare_active_sound_voices(mixer->active_voices);

    if (!ft_audio_mix_active_sound_voices(regions->first_data,
                              regions->first_sample_count,
                              0)) {
        return 0;
    }

    if (regions->second_data != 0 &&
        regions->second_sample_count != 0 &&
        !ft_audio_mix_active_sound_voices(regions->second_data,
                              regions->second_sample_count,
                              regions->first_sample_count)) {
        return 0;
    }

    return 1;
}


/* Origine : 0x004660D0 ReleaseSoundMixerAllocations. */
long ft_audio_release_sound_mixer_allocations(void)
{
    free((void *)(uintptr_t)FT_SOUND_MIXER_AUXILIARY_ALLOCATION);
    free((void *)(uintptr_t)FT_SOUND_MIXER_WORKSPACE_ALLOCATION);
    return 1;
}


#include "audio/active_sound_voice_pool.h"

/* Origine : 0x00466100 InitializeActiveSoundVoicePool. */
/*
 * Initialize the free stack and seven working fields of each of 256 voices.
 * Parameters: pool, writable voice pool and free-stack storage.
 * Returns: 1.
 */
long ft_audio_initialize_active_sound_voice_pool(
    FtActiveSoundVoicePoolState *pool)
{
    long cleared = 0;
    int voice_index;
    FtAudioVoice *voice;

    voice = pool->voices;
    voice_index = 0;
    pool->active_voice_head = 0;

    /* Indexed stack plus voice cursor preserves MSVC 4.2 register allocation. */
    do {
        pool->free_voice_stack[voice_index] = (FtAddress32)voice;
        voice->sample_position = cleared;
        voice->sample_position_fraction = cleared;
        voice->volume = cleared;
        voice->playback_rate_hz = cleared;
        voice->loops_left = cleared;
        voice->priority_bias = cleared;
        voice->is_kept_when_finished = cleared;
        ++voice;
    } while (++voice_index != 256);

    pool->free_voice_count = 256;
    pool->output_level = 65536;
    return 1;
}


/* Origine : 0x00466160 BuildSoundMixerSampleScaleTable. */
void ft_audio_build_sound_mixer_sample_scale_table(long step)
{
    long outer_count;
    short *table;
    long phase;
    long inner_count;
    short *output;
    long accumulator;
    long output_index;
    long high_word;

    table = (short *)(uintptr_t)g_sound_mixer_sample_scale_table[0];
    outer_count = 128;
    phase = 0;
    output_index = 0;

    do {
        accumulator = 0;
        output = table + output_index;
        inner_count = 128;
        output_index += inner_count;
        do {
            high_word = accumulator >> 16;
            ++output;
            accumulator += phase;
            output[-1] = (short)high_word;
            --inner_count;
        } while (inner_count != 0);

        accumulator = phase;
        accumulator <<= 7;
        accumulator = -accumulator;
        output = table + output_index;
        inner_count = 128;
        output_index += inner_count;
        do {
            high_word = accumulator >> 16;
            ++output;
            accumulator += phase;
            output[-1] = (short)high_word;
            --inner_count;
        } while (inner_count != 0);

        phase += step;
        --outer_count;
    } while (outer_count != 0);
}


/* Origine : 0x004661D0 ResetSoundMixerScratchBuffers. */
void ft_audio_reset_sound_mixer_scratch_buffers(void)
{
    long index;

    if (FT_SCRATCH_BUFFER_A_INITIALIZED == 0) {
        index = 0;
        if (FT_SCRATCH_SAMPLE_COUNT > 0) {
            do {
                FT_SCRATCH_BUFFER_A[index] = 0;
                ++index;
            } while (index < FT_SCRATCH_SAMPLE_COUNT);
        }
        FT_SCRATCH_BUFFER_A_INITIALIZED = 1;
    }

    if (FT_SCRATCH_BUFFER_B_INITIALIZED == 0) {
        index = 0;
        if (FT_SCRATCH_SAMPLE_COUNT > 0) {
            do {
                FT_SCRATCH_BUFFER_B[index] = 0;
                ++index;
            } while (index < FT_SCRATCH_SAMPLE_COUNT);
        }
        FT_SCRATCH_BUFFER_B_INITIALIZED = 1;
    }

    if (FT_SCRATCH_BUFFER_C_INITIALIZED == 0) {
        index = 0;
        if (FT_SCRATCH_SAMPLE_COUNT > 0) {
            do {
                FT_SCRATCH_BUFFER_C[index] = 0;
                ++index;
            } while (index < FT_SCRATCH_SAMPLE_COUNT);
        }
        FT_SCRATCH_BUFFER_C_INITIALIZED = 1;
    }
}


/* Each format indexes the caller's output directly: a separate output cursor
 * variable gets its own register and copies in the original's place. */
#define FT_MIX_OUTPUT_WORDS ((short *)(uintptr_t)output)
#define FT_MIX_OUTPUT_BYTES ((unsigned char *)(uintptr_t)output)

/* Origine : 0x00466280 MixActiveSoundVoices. */
/*
 * Convert the selected scratch channels to the configured PCM format.
 * Parameters: output is the destination, sample_count the signed-tested frame
 * count, and sample_offset the initial scratch-buffer sample index.
 * Returns zero for an invalid channel mask, otherwise one.
 * The first three formats continue with fresh configuration tests; the last
 * five form an else-if chain sharing the final success return.
 * Each loop is a signed counted for loop over an index: MSVC strength-reduces
 * it to pointer cursors and a DEC/JNE countdown, as in the original.
 * Stereo writes stay between the left and right source reads, including a
 * fresh center read: the destination can overlap a scratch buffer.
 */
long ft_audio_mix_active_sound_voices(
    FtAddress32 output,
    int sample_count,
    unsigned long sample_offset)
{
    /* This local order preserves the closer scratch-base register allocation. */
    short *left_samples;
    short *right_samples;
    short *center_samples;
    int left_sample;
    /* The original keeps the decoded active-buffer mask in a stack slot. */
    unsigned long active_mask;
    unsigned char *output_byte;
    int index;
    int right_sample;
    int mono_sample;
    /* The original scales the sample offset once to a byte offset and adds
     * it to each scratch base (ADD r,r then three ADDs, not three LEAs). */
    sample_offset *= 2;
    center_samples = (short *)((char *)g_sound_mixer_scratch_buffer_a + sample_offset);
    left_samples = (short *)((char *)g_sound_mixer_scratch_buffer_b + sample_offset);
    right_samples = (short *)((char *)g_sound_mixer_scratch_buffer_c + sample_offset);
    active_mask = (((((unsigned long)g_sound_mixer_scratch_buffer_a_initialized << 1) |
                     (unsigned long)g_sound_mixer_scratch_buffer_b_initialized) << 1) |
                   (unsigned long)g_sound_mixer_scratch_buffer_c_initialized) ^ 7;

    if (g_sound_mixer_sample_bits == 16 && g_sound_mixer_is_stereo == 1 && g_sound_mixer_is_16_bit == 0) {
        switch (active_mask) {
        case 0:
            for (index = 0; index < sample_count; ++index) {
                left_sample = 0;
                right_sample = 0;
                FT_MIX_OUTPUT_WORDS[index * 2] = (short)(left_sample ^ 0x8000);
                FT_MIX_OUTPUT_WORDS[index * 2 + 1] = (short)(right_sample ^ 0x8000);
            }
            break;
        case 1:
            for (index = 0; index < sample_count; ++index) {
                left_sample = 0;
                FT_MIX_OUTPUT_WORDS[index * 2] = (short)(left_sample ^ 0x8000);
                right_sample = 0;
                right_sample += right_samples[index];
                FT_MIX_OUTPUT_WORDS[index * 2 + 1] = (short)(right_sample ^ 0x8000);
            }
            break;
        case 2:
            for (index = 0; index < sample_count; ++index) {
                left_sample = 0;
                right_sample = 0;
                left_sample += left_samples[index];
                FT_MIX_OUTPUT_WORDS[index * 2] = (short)(left_sample ^ 0x8000);
                FT_MIX_OUTPUT_WORDS[index * 2 + 1] = (short)(right_sample ^ 0x8000);
            }
            break;
        case 3:
            for (index = 0; index < sample_count; ++index) {
                left_sample = 0;
                left_sample += left_samples[index];
                FT_MIX_OUTPUT_WORDS[index * 2] = (short)(left_sample ^ 0x8000);
                right_sample = 0;
                right_sample += right_samples[index];
                FT_MIX_OUTPUT_WORDS[index * 2 + 1] = (short)(right_sample ^ 0x8000);
            }
            break;
        case 4:
            for (index = 0; index < sample_count; ++index) {
                left_sample = center_samples[index];
                FT_MIX_OUTPUT_WORDS[index * 2] = (short)(left_sample ^ 0x8000);
                right_sample = center_samples[index];
                FT_MIX_OUTPUT_WORDS[index * 2 + 1] = (short)(right_sample ^ 0x8000);
            }
            break;
        case 5:
            for (index = 0; index < sample_count; ++index) {
                left_sample = center_samples[index];
                FT_MIX_OUTPUT_WORDS[index * 2] = (short)(left_sample ^ 0x8000);
                right_sample = right_samples[index];
                right_sample += center_samples[index];
                FT_MIX_OUTPUT_WORDS[index * 2 + 1] = (short)(right_sample ^ 0x8000);
            }
            break;
        case 6:
            for (index = 0; index < sample_count; ++index) {
                left_sample = center_samples[index];
                left_sample += left_samples[index];
                FT_MIX_OUTPUT_WORDS[index * 2] = (short)(left_sample ^ 0x8000);
                right_sample = center_samples[index];
                FT_MIX_OUTPUT_WORDS[index * 2 + 1] = (short)(right_sample ^ 0x8000);
            }
            break;
        case 7:
            for (index = 0; index < sample_count; ++index) {
                left_sample = center_samples[index];
                left_sample += left_samples[index];
                FT_MIX_OUTPUT_WORDS[index * 2] = (short)(left_sample ^ 0x8000);
                right_sample = right_samples[index];
                right_sample += center_samples[index];
                FT_MIX_OUTPUT_WORDS[index * 2 + 1] = (short)(right_sample ^ 0x8000);
            }
            break;
            default:
                return 0;
        }
    }
    if (g_sound_mixer_sample_bits == 16 && g_sound_mixer_is_stereo == 1 && g_sound_mixer_is_16_bit == 1) {
        /* This passthrough format has its own channel pair: sharing the
         * function-wide pair changes the original spills and copies. */
        int stereo_left;
        int stereo_right;

        switch (active_mask) {
        case 0:
            for (index = 0; index < sample_count; ++index) {
                stereo_left = 0;
                stereo_right = 0;
                FT_MIX_OUTPUT_WORDS[index * 2] = (short)stereo_left;
                FT_MIX_OUTPUT_WORDS[index * 2 + 1] = (short)stereo_right;
            }
            break;
        case 1:
            for (index = 0; index < sample_count; ++index) {
                stereo_left = 0;
                FT_MIX_OUTPUT_WORDS[index * 2] = (short)stereo_left;
                stereo_right = 0;
                stereo_right += right_samples[index];
                FT_MIX_OUTPUT_WORDS[index * 2 + 1] = (short)stereo_right;
            }
            break;
        case 2:
            for (index = 0; index < sample_count; ++index) {
                stereo_left = 0;
                stereo_right = 0;
                stereo_left += left_samples[index];
                FT_MIX_OUTPUT_WORDS[index * 2] = (short)stereo_left;
                FT_MIX_OUTPUT_WORDS[index * 2 + 1] = (short)stereo_right;
            }
            break;
        case 3:
            for (index = 0; index < sample_count; ++index) {
                stereo_left = 0;
                stereo_left += left_samples[index];
                FT_MIX_OUTPUT_WORDS[index * 2] = (short)stereo_left;
                stereo_right = 0;
                stereo_right += right_samples[index];
                FT_MIX_OUTPUT_WORDS[index * 2 + 1] = (short)stereo_right;
            }
            break;
        case 4:
            for (index = 0; index < sample_count; ++index) {
                stereo_left = center_samples[index];
                FT_MIX_OUTPUT_WORDS[index * 2] = (short)stereo_left;
                stereo_right = center_samples[index];
                FT_MIX_OUTPUT_WORDS[index * 2 + 1] = (short)stereo_right;
            }
            break;
        case 5:
            for (index = 0; index < sample_count; ++index) {
                stereo_left = center_samples[index];
                FT_MIX_OUTPUT_WORDS[index * 2] = (short)stereo_left;
                stereo_right = right_samples[index];
                stereo_right += center_samples[index];
                FT_MIX_OUTPUT_WORDS[index * 2 + 1] = (short)stereo_right;
            }
            break;
        case 6:
            for (index = 0; index < sample_count; ++index) {
                stereo_left = center_samples[index];
                stereo_left += left_samples[index];
                FT_MIX_OUTPUT_WORDS[index * 2] = (short)stereo_left;
                stereo_right = center_samples[index];
                FT_MIX_OUTPUT_WORDS[index * 2 + 1] = (short)stereo_right;
            }
            break;
        case 7:
            for (index = 0; index < sample_count; ++index) {
                stereo_left = center_samples[index];
                stereo_left += left_samples[index];
                FT_MIX_OUTPUT_WORDS[index * 2] = (short)stereo_left;
                stereo_right = right_samples[index];
                stereo_right += center_samples[index];
                FT_MIX_OUTPUT_WORDS[index * 2 + 1] = (short)stereo_right;
            }
            break;
            default:
                return 0;
        }
    }
    if (g_sound_mixer_sample_bits == 16 && g_sound_mixer_is_stereo == 0 && g_sound_mixer_is_16_bit == 0) {
        switch (active_mask) {
        case 0:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                FT_MIX_OUTPUT_WORDS[index] = (short)(mono_sample ^ 0x8000);
            }
            break;
        case 1:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                mono_sample += right_samples[index];
                FT_MIX_OUTPUT_WORDS[index] = (short)(mono_sample ^ 0x8000);
            }
            break;
        case 2:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                mono_sample += left_samples[index];
                FT_MIX_OUTPUT_WORDS[index] = (short)(mono_sample ^ 0x8000);
            }
            break;
        case 3:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                mono_sample += left_samples[index];
                mono_sample += right_samples[index];
                FT_MIX_OUTPUT_WORDS[index] = (short)(mono_sample ^ 0x8000);
            }
            break;
        case 4:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                mono_sample += center_samples[index];
                FT_MIX_OUTPUT_WORDS[index] = (short)(mono_sample ^ 0x8000);
            }
            break;
        case 5:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                mono_sample += center_samples[index];
                mono_sample += right_samples[index];
                FT_MIX_OUTPUT_WORDS[index] = (short)(mono_sample ^ 0x8000);
            }
            break;
        case 6:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                mono_sample += center_samples[index];
                mono_sample += left_samples[index];
                FT_MIX_OUTPUT_WORDS[index] = (short)(mono_sample ^ 0x8000);
            }
            break;
        case 7:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                mono_sample += center_samples[index];
                mono_sample += left_samples[index];
                mono_sample += right_samples[index];
                FT_MIX_OUTPUT_WORDS[index] = (short)(mono_sample ^ 0x8000);
            }
            break;
            default:
                return 0;
        }
    }
    if (g_sound_mixer_sample_bits == 16 && g_sound_mixer_is_stereo == 0 && g_sound_mixer_is_16_bit == 1) {
        switch (active_mask) {
        case 0:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                FT_MIX_OUTPUT_WORDS[index] = (short)mono_sample;
            }
            break;
        case 1:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                mono_sample += right_samples[index];
                FT_MIX_OUTPUT_WORDS[index] = (short)mono_sample;
            }
            break;
        case 2:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                mono_sample += left_samples[index];
                FT_MIX_OUTPUT_WORDS[index] = (short)mono_sample;
            }
            break;
        case 3:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                mono_sample += left_samples[index];
                mono_sample += right_samples[index];
                FT_MIX_OUTPUT_WORDS[index] = (short)mono_sample;
            }
            break;
        case 4:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                mono_sample += center_samples[index];
                FT_MIX_OUTPUT_WORDS[index] = (short)mono_sample;
            }
            break;
        case 5:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                mono_sample += center_samples[index];
                mono_sample += right_samples[index];
                FT_MIX_OUTPUT_WORDS[index] = (short)mono_sample;
            }
            break;
        case 6:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                mono_sample += center_samples[index];
                mono_sample += left_samples[index];
                FT_MIX_OUTPUT_WORDS[index] = (short)mono_sample;
            }
            break;
        case 7:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                mono_sample += center_samples[index];
                mono_sample += left_samples[index];
                mono_sample += right_samples[index];
                FT_MIX_OUTPUT_WORDS[index] = (short)mono_sample;
            }
            break;
            default:
                return 0;
        }
    } else if (g_sound_mixer_sample_bits == 8 && g_sound_mixer_is_stereo == 1 && g_sound_mixer_is_16_bit == 0) {
        switch (active_mask) {
        case 0:
            for (index = 0; index < sample_count; ++index) {
                left_sample = 0;
                right_sample = 0;
                FT_MIX_OUTPUT_BYTES[index * 2] = (unsigned char)((left_sample >> 8) ^ 128);
                FT_MIX_OUTPUT_BYTES[index * 2 + 1] = (unsigned char)((right_sample >> 8) ^ 128);
            }
            break;
        case 1:
            for (index = 0; index < sample_count; ++index) {
                left_sample = 0;
                FT_MIX_OUTPUT_BYTES[index * 2] = (unsigned char)((left_sample >> 8) ^ 128);
                right_sample = 0;
                right_sample += right_samples[index];
                FT_MIX_OUTPUT_BYTES[index * 2 + 1] = (unsigned char)((right_sample >> 8) ^ 128);
            }
            break;
        case 2:
            for (index = 0; index < sample_count; ++index) {
                left_sample = 0;
                right_sample = 0;
                left_sample += left_samples[index];
                FT_MIX_OUTPUT_BYTES[index * 2] = (unsigned char)((left_sample >> 8) ^ 128);
                FT_MIX_OUTPUT_BYTES[index * 2 + 1] = (unsigned char)((right_sample >> 8) ^ 128);
            }
            break;
        case 3:
            for (index = 0; index < sample_count; ++index) {
                left_sample = 0;
                left_sample += left_samples[index];
                FT_MIX_OUTPUT_BYTES[index * 2] = (unsigned char)((left_sample >> 8) ^ 128);
                right_sample = 0;
                right_sample += right_samples[index];
                FT_MIX_OUTPUT_BYTES[index * 2 + 1] = (unsigned char)((right_sample >> 8) ^ 128);
            }
            break;
        case 4:
            for (index = 0; index < sample_count; ++index) {
                left_sample = center_samples[index];
                FT_MIX_OUTPUT_BYTES[index * 2] = (unsigned char)((left_sample >> 8) ^ 128);
                right_sample = center_samples[index];
                FT_MIX_OUTPUT_BYTES[index * 2 + 1] = (unsigned char)((right_sample >> 8) ^ 128);
            }
            break;
        case 5:
            for (index = 0; index < sample_count; ++index) {
                left_sample = center_samples[index];
                FT_MIX_OUTPUT_BYTES[index * 2] = (unsigned char)((left_sample >> 8) ^ 128);
                right_sample = right_samples[index];
                right_sample += center_samples[index];
                FT_MIX_OUTPUT_BYTES[index * 2 + 1] = (unsigned char)((right_sample >> 8) ^ 128);
            }
            break;
        case 6:
            for (index = 0; index < sample_count; ++index) {
                left_sample = center_samples[index];
                left_sample += left_samples[index];
                FT_MIX_OUTPUT_BYTES[index * 2] = (unsigned char)((left_sample >> 8) ^ 128);
                right_sample = center_samples[index];
                FT_MIX_OUTPUT_BYTES[index * 2 + 1] = (unsigned char)((right_sample >> 8) ^ 128);
            }
            break;
        case 7:
            for (index = 0; index < sample_count; ++index) {
                left_sample = center_samples[index];
                left_sample += left_samples[index];
                FT_MIX_OUTPUT_BYTES[index * 2] = (unsigned char)((left_sample >> 8) ^ 128);
                right_sample = right_samples[index];
                right_sample += center_samples[index];
                FT_MIX_OUTPUT_BYTES[index * 2 + 1] = (unsigned char)((right_sample >> 8) ^ 128);
            }
            break;
            default:
                return 0;
        }
    } else if (g_sound_mixer_sample_bits == 8 && g_sound_mixer_is_stereo == 1 && g_sound_mixer_is_16_bit == 1) {
        switch (active_mask) {
        case 0:
            for (index = 0; index < sample_count; ++index) {
                left_sample = 0;
                right_sample = 0;
                FT_MIX_OUTPUT_BYTES[index * 2] = (unsigned char)(left_sample >> 8);
                FT_MIX_OUTPUT_BYTES[index * 2 + 1] = (unsigned char)(right_sample >> 8);
            }
            break;
        case 1:
            for (index = 0; index < sample_count; ++index) {
                left_sample = 0;
                FT_MIX_OUTPUT_BYTES[index * 2] = (unsigned char)(left_sample >> 8);
                right_sample = 0;
                right_sample += right_samples[index];
                FT_MIX_OUTPUT_BYTES[index * 2 + 1] = (unsigned char)(right_sample >> 8);
            }
            break;
        case 2:
            /* An explicit consuming cursor here keeps the closer allocation of
             * the shared scratch bases than the indexed form (measured). */
            if (sample_count > 0) {
                output_byte = FT_MIX_OUTPUT_BYTES;
                do {
                    left_sample = left_samples[0];
                    output_byte += 2;
                    ++left_samples;
                    --sample_count;
                    output_byte[-2] = (unsigned char)(left_sample >> 8);
                    output_byte[-1] = 0;
                } while (sample_count != 0);
            }
            break;
        case 3:
            for (index = 0; index < sample_count; ++index) {
                left_sample = 0;
                left_sample += left_samples[index];
                FT_MIX_OUTPUT_BYTES[index * 2] = (unsigned char)(left_sample >> 8);
                right_sample = 0;
                right_sample += right_samples[index];
                FT_MIX_OUTPUT_BYTES[index * 2 + 1] = (unsigned char)(right_sample >> 8);
            }
            break;
        case 4:
            for (index = 0; index < sample_count; ++index) {
                left_sample = center_samples[index];
                FT_MIX_OUTPUT_BYTES[index * 2] = (unsigned char)(left_sample >> 8);
                right_sample = center_samples[index];
                FT_MIX_OUTPUT_BYTES[index * 2 + 1] = (unsigned char)(right_sample >> 8);
            }
            break;
        case 5:
            for (index = 0; index < sample_count; ++index) {
                left_sample = center_samples[index];
                FT_MIX_OUTPUT_BYTES[index * 2] = (unsigned char)(left_sample >> 8);
                right_sample = right_samples[index];
                right_sample += center_samples[index];
                FT_MIX_OUTPUT_BYTES[index * 2 + 1] = (unsigned char)(right_sample >> 8);
            }
            break;
        case 6:
            for (index = 0; index < sample_count; ++index) {
                left_sample = center_samples[index];
                left_sample += left_samples[index];
                FT_MIX_OUTPUT_BYTES[index * 2] = (unsigned char)(left_sample >> 8);
                right_sample = center_samples[index];
                FT_MIX_OUTPUT_BYTES[index * 2 + 1] = (unsigned char)(right_sample >> 8);
            }
            break;
        case 7:
            for (index = 0; index < sample_count; ++index) {
                left_sample = center_samples[index];
                left_sample += left_samples[index];
                FT_MIX_OUTPUT_BYTES[index * 2] = (unsigned char)(left_sample >> 8);
                right_sample = right_samples[index];
                right_sample += center_samples[index];
                FT_MIX_OUTPUT_BYTES[index * 2 + 1] = (unsigned char)(right_sample >> 8);
            }
            break;
            default:
                return 0;
        }
    } else if (g_sound_mixer_sample_bits == 8 && g_sound_mixer_is_stereo == 0 && g_sound_mixer_is_16_bit == 0) {
        switch (active_mask) {
        case 0:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                FT_MIX_OUTPUT_BYTES[index] = (unsigned char)((mono_sample >> 8) ^ 128);
            }
            break;
        case 1:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                mono_sample += right_samples[index];
                FT_MIX_OUTPUT_BYTES[index] = (unsigned char)((mono_sample >> 8) ^ 128);
            }
            break;
        case 2:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                mono_sample += left_samples[index];
                FT_MIX_OUTPUT_BYTES[index] = (unsigned char)((mono_sample >> 8) ^ 128);
            }
            break;
        case 3:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                mono_sample += left_samples[index];
                mono_sample += right_samples[index];
                FT_MIX_OUTPUT_BYTES[index] = (unsigned char)((mono_sample >> 8) ^ 128);
            }
            break;
        case 4:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                mono_sample += center_samples[index];
                FT_MIX_OUTPUT_BYTES[index] = (unsigned char)((mono_sample >> 8) ^ 128);
            }
            break;
        case 5:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                mono_sample += center_samples[index];
                mono_sample += right_samples[index];
                FT_MIX_OUTPUT_BYTES[index] = (unsigned char)((mono_sample >> 8) ^ 128);
            }
            break;
        case 6:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                mono_sample += center_samples[index];
                mono_sample += left_samples[index];
                FT_MIX_OUTPUT_BYTES[index] = (unsigned char)((mono_sample >> 8) ^ 128);
            }
            break;
        case 7:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                mono_sample += center_samples[index];
                mono_sample += left_samples[index];
                mono_sample += right_samples[index];
                FT_MIX_OUTPUT_BYTES[index] = (unsigned char)((mono_sample >> 8) ^ 128);
            }
            break;
            default:
                return 0;
        }
    } else if (g_sound_mixer_sample_bits == 8 && g_sound_mixer_is_stereo == 0 && g_sound_mixer_is_16_bit == 1) {
        switch (active_mask) {
        case 0:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                FT_MIX_OUTPUT_BYTES[index] = (unsigned char)(mono_sample >> 8);
            }
            break;
        case 1:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                mono_sample += right_samples[index];
                FT_MIX_OUTPUT_BYTES[index] = (unsigned char)(mono_sample >> 8);
            }
            break;
        case 2:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                mono_sample += left_samples[index];
                FT_MIX_OUTPUT_BYTES[index] = (unsigned char)(mono_sample >> 8);
            }
            break;
        case 3:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                mono_sample += left_samples[index];
                mono_sample += right_samples[index];
                FT_MIX_OUTPUT_BYTES[index] = (unsigned char)(mono_sample >> 8);
            }
            break;
        case 4:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                mono_sample += center_samples[index];
                FT_MIX_OUTPUT_BYTES[index] = (unsigned char)(mono_sample >> 8);
            }
            break;
        case 5:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                mono_sample += center_samples[index];
                mono_sample += right_samples[index];
                FT_MIX_OUTPUT_BYTES[index] = (unsigned char)(mono_sample >> 8);
            }
            break;
        case 6:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                mono_sample += center_samples[index];
                mono_sample += left_samples[index];
                FT_MIX_OUTPUT_BYTES[index] = (unsigned char)(mono_sample >> 8);
            }
            break;
        case 7:
            for (index = 0; index < sample_count; ++index) {
                mono_sample = 0;
                mono_sample += center_samples[index];
                mono_sample += left_samples[index];
                mono_sample += right_samples[index];
                FT_MIX_OUTPUT_BYTES[index] = (unsigned char)(mono_sample >> 8);
            }
            break;
            default:
                return 0;
        }
    }
    return 1;
}
#undef FT_MIX_OUTPUT_WORDS
#undef FT_MIX_OUTPUT_BYTES

/* Origine : 0x00467250 CollectFinishedSoundVoices. */
long ft_audio_collect_finished_sound_voices(
    FtActiveSoundVoicePoolState *mixer)
{
    FtAudioVoice *voice;
    FtAudioVoice *previous;
    FtAudioVoice *next;

    previous = 0;
    voice = (FtAudioVoice *)(uintptr_t)mixer->active_voice_head;
    if (voice != 0) {
        do {
            if (voice->playback_rate_hz == 0 && voice->is_kept_when_finished != 1) {
                next = (FtAudioVoice *)(uintptr_t)voice->next;
                if (previous == 0) {
                    mixer->active_voice_head = (FtAddress32)(uintptr_t)next;
                } else {
                    previous->next = (FtAddress32)(uintptr_t)next;
                }
                mixer->free_voice_stack[mixer->free_voice_count] =
                    (FtAddress32)(uintptr_t)voice;
                ++mixer->free_voice_count;
            } else {
                previous = voice;
            }
            voice = (FtAudioVoice *)(uintptr_t)voice->next;
        } while (voice != 0);
    }

    return 1;
}


#define FT_CURRENT_VOICE ((FtAudioVoice *)(uintptr_t)active_voices)

/* Origine : 0x004672B0 PrepareActiveSoundVoices. */
long ft_audio_prepare_active_sound_voices(FtAddress32 active_voices)
{
    FtSoundSamplePlaybackView *resource;
    long prepared_count;

    prepared_count = 0;

    while (prepared_count < FT_SOUND_MIXER_SCALE_ROW_COUNT) {
        if (FT_CURRENT_VOICE == 0) {
            return 1;
        }

        if (FT_CURRENT_VOICE->playback_rate_hz != 0) {
            resource = (FtSoundSamplePlaybackView *)(uintptr_t)
                FT_CURRENT_VOICE->resource;
            if (resource->sample_end_04 > (long)FT_CURRENT_VOICE->sample_position) {
                ft_audio_mix_sound_voice_samples(
                    (FtAddress32)(uintptr_t)FT_CURRENT_VOICE,
                    (FtAddress32)(uintptr_t)g_sound_mixer_scratch_buffer_a,
                    (unsigned long)g_sound_mixer_scratch_sample_count,
                    (FtAddress32)(uintptr_t)g_sound_mixer_sample_scale_table);
                g_sound_mixer_scratch_buffer_a_initialized = 0;
            }
        }

        active_voices = FT_CURRENT_VOICE->next;
        ++prepared_count;
    }

    while (FT_CURRENT_VOICE != 0) {
        unsigned long *position_high;

        position_high = &FT_CURRENT_VOICE->sample_position;
        ft_audio_advance_sound_voice_position(
            FT_CURRENT_VOICE->playback_rate_hz,
            position_high,
            &FT_CURRENT_VOICE->sample_position_fraction,
            (unsigned long)g_sound_mixer_position_divisor);

        resource = (FtSoundSamplePlaybackView *)(uintptr_t)
            FT_CURRENT_VOICE->resource;
        while (FT_CURRENT_VOICE->loops_left != 0 &&
               resource->loop_start_08 + resource->loop_length_0c <=
                   (long)*position_high) {
            *position_high -= (unsigned long)resource->loop_length_0c;
            --FT_CURRENT_VOICE->loops_left;
        }

        if (resource->sample_end_04 <= (long)*position_high) {
            FT_CURRENT_VOICE->playback_rate_hz = 0;
        }
        active_voices = FT_CURRENT_VOICE->next;
    }

    return 1;
}

#undef FT_CURRENT_VOICE


/* Origine : 0x00467370 SortActiveSoundVoices. */
long ft_audio_sort_active_sound_voices(FtSoundMixerPoolView *mixer)
{
    FtAudioVoice *temporary_voice;
    long voice_count;
    FtAudioVoice *voice;
    unsigned char *sample_address;
    FtSoundSampleSortView *resource;
    long score;
    long quietest_score;
    long quietest_index;
    long loudest_index;
    long index;
    long loudest_score;
    FtAudioVoice *voices[256];
    long scores[256];

    voice_count = 0;
    voice = (FtAudioVoice *)(uintptr_t)mixer->active_voices;
    if (voice == 0) {
        return 1;
    }

    do {
        resource = (FtSoundSampleSortView *)(uintptr_t)voice->resource;
        sample_address = (unsigned char *)(uintptr_t)ft_audio_unsigned_multiply_high32(
            voice->sample_position, resource->position_scale_58);
        voices[voice_count] = voice;
        ++voice_count;

        /* Recomp (étape 3) : octet de l'échantillon, rangé à +0x10 dans la ressource ; l'original
         * ajoutait l'adresse de la ressource à un pointeur. */
        score = (long)((const unsigned char *)resource)[0x10u + (uintptr_t)sample_address];
        score *= (long)voice->playback_rate_hz;
        score >>= resource->sample_index_shift_5c;
        score *= ((long)voice->volume >> 10);
        score >>= 8;
        score *= (long)voice->priority_bias + 0x80;
        voice = (FtAudioVoice *)(uintptr_t)voice->next;
        scores[voice_count - 1] = score;
    } while (voice != 0);

    voices[voice_count] = 0;
    if (FT_SOUND_MIXER_SCALE_ROW_COUNT >= voice_count) {
        return 1;
    }
    {
        long *initial_score;

        initial_score = scores;
        quietest_index = *initial_score;
        loudest_index = *initial_score;
    }

find_exchange:
        quietest_score = 0x7fffffff;
        index = 0;
        while (FT_SOUND_MIXER_SCALE_ROW_COUNT > index) {
            if (scores[index] < quietest_score) {
                quietest_index = index;
                quietest_score = scores[index];
            }
            ++index;
        }

        loudest_score = 0;
        if (index < voice_count) {
            do {
                if (scores[index] > loudest_score) {
                    loudest_score = scores[index];
                    loudest_index = index;
                }
                ++index;
            } while (index < voice_count);
        }

        if (loudest_score > quietest_score) {
            if (quietest_index == 0) {
                mixer->active_voices =
                    (FtAddress32)(uintptr_t)voices[loudest_index];
            } else {
                voices[quietest_index - 1]->next =
                    (FtAddress32)(uintptr_t)voices[loudest_index];
            }

            if (loudest_index - quietest_index == 1) {
                voices[loudest_index]->next =
                    (FtAddress32)(uintptr_t)voices[quietest_index];
            } else {
                voices[loudest_index - 1]->next =
                    (FtAddress32)(uintptr_t)voices[quietest_index];
                voices[loudest_index]->next =
                    (FtAddress32)(uintptr_t)voices[quietest_index + 1];
            }
            voices[quietest_index]->next =
                (FtAddress32)(uintptr_t)voices[loudest_index + 1];

            scores[loudest_index] = quietest_score;
            scores[quietest_index] = loudest_score;
            temporary_voice = voices[quietest_index];
            voices[quietest_index] = voices[loudest_index];
            voices[loudest_index] = temporary_voice;
            goto find_exchange;
        }
        return 1;
}


/** Bloc où le mélangeur écrit avant de le confier à ft_audio : 10 ms au plus grand format (44 100 Hz, stéréo, 16 bits). */
static short s_sound_mix_block[FT_SOUND_MIX_BLOCK_FRAMES_MAX * 2];

/** Un format de sortie de la table du jeu. */
typedef struct FtSoundOutputFormat {
    int channel_count;
    int sample_rate;
    int sample_bits;
} FtSoundOutputFormat;

/** Formats essayés dans l'ordre (table de 1997) ; SDL accepte le premier : mono, 22 050 Hz, 16 bits. */
static const FtSoundOutputFormat s_sound_output_formats[FT_SOUND_OUTPUT_FORMAT_COUNT] = {
    {1, 22050, 16}, {2, 22050, 16}, {1, 44100, 16}, {1, 22050, 8}, {2, 22050, 8}, {2, 44100, 8}};

/* Origine : 0x00467500 ClearDirectSoundOutputBuffer. */
/* Vide la sortie (les blocs en attente sont abandonnés) ; renvoie 0. En 1997 : arrêt du tampon
 * DirectSound et mise à zéro de tout son contenu. */
int ft_audio_clear_sound_output_buffer(void)
{
    if (g_sound_output_initialized != 1) {
        return 0;
    }
    ft_audio_clear_output();
    return 0;
}

/* Origine : 0x00467640 LockSoundOutputRegions. */
/* Rend le bloc à mélanger si la sortie a moins que l'avance de lecture en attente, sinon NULL.
 * En 1997 : verrou du tampon circulaire hors de l'intervalle protégé autour de la lecture. */
FtSoundWriteRegions *ft_audio_lock_sound_output_regions(void)
{
    long queued_bytes;

    if (g_sound_output_initialized != 1) {
        return 0;
    }
    queued_bytes = (long)ft_audio_get_queued_output_frames() * (long)g_sound_output_bytes_per_frame;
    if (queued_bytes >= g_sound_output_lead_bytes) {
        return 0;
    }
    g_sound_write_regions.region1 = s_sound_mix_block;
    g_sound_write_regions.region2 = 0;
    g_sound_write_regions.frames1 = g_sound_output_block_frames;
    g_sound_write_regions.frames2 = 0;
    return &g_sound_write_regions;
}

/* Origine : 0x00467920 UnlockSoundOutputBufferAndAdvanceCursor. */
/* Confie le bloc mélangé à la sortie ; renvoie 0. */
long ft_audio_unlock_sound_output_buffer_and_advance_cursor(void)
{
    if (g_sound_output_initialized != 1) {
        return 0;
    }
    (void)ft_audio_queue_output(s_sound_mix_block, (int)g_sound_output_block_frames);
    return 0;
}

/* Origine : 0x004679E0 ShutdownDirectSound. */
/* Ferme la sortie ; renvoie 0. */
long ft_audio_shutdown_sound_output(void)
{
    if (g_sound_output_initialized != 1)
        return 0;

    g_sound_output_initialized = 0;
    ft_audio_close_output();
    return 0;
}

/* Origine : 0x00467A50 InitializeDirectSound. */
/* Ouvre la sortie au premier format accepté de la table et fixe le bloc de 10 ms, la taille du
 * tampon (une seconde, comme le tampon secondaire de 1997) et l'avance de lecture.
 * Renvoie 1, ou 0 si la sortie est déjà ouverte ou si aucun format n'est accepté. */
long ft_audio_initialize_sound_output(void)
{
    const FtSoundOutputFormat *format = 0;
    long block_bytes;
    long maximum_lead;
    int index;

    if (g_sound_output_initialized == 1) {
        return 0;
    }
    for (index = 0; index < FT_SOUND_OUTPUT_FORMAT_COUNT; ++index) {
        if (ft_audio_open_output(s_sound_output_formats[index].sample_rate,
                                 s_sound_output_formats[index].channel_count,
                                 s_sound_output_formats[index].sample_bits)) {
            format = &s_sound_output_formats[index];
            break;
        }
    }
    if (format == 0) {
        return 0;
    }

    g_sound_output_sample_rate = (unsigned long)format->sample_rate;
    g_sound_output_sample_bits = (unsigned long)format->sample_bits;
    g_sound_output_is_stereo = (unsigned long)(format->channel_count - 1);
    g_sound_output_is_16_bit = (unsigned long)(format->sample_bits / 8 - 1);
    g_sound_output_bytes_per_frame = (unsigned long)(format->channel_count * format->sample_bits / 8);
    g_sound_output_block_frames = g_sound_output_sample_rate / 100;
    g_sound_output_buffer_size = (long)(g_sound_output_sample_rate * g_sound_output_bytes_per_frame);

    /* Avance de lecture : la configuration du jeu plus deux blocs, le calcul de 1997 pour une
     * carte non émulée (25 blocs de plus sinon), bornée à la taille du tampon moins un bloc. */
    block_bytes = (long)(g_sound_output_block_frames * g_sound_output_bytes_per_frame);
    g_sound_output_lead_bytes =
        (long)(g_sound_lead_block_count + FT_SOUND_OUTPUT_LEAD_EXTRA_BLOCKS) * block_bytes;
    maximum_lead = g_sound_output_buffer_size - block_bytes;
    if (maximum_lead < g_sound_output_lead_bytes) {
        g_sound_output_lead_bytes = maximum_lead;
    }
    g_sound_output_initialized = 1;
    return 1;
}


/* Owned storage retained from the integrated routine sources.
 * This functional ownership does not establish the original object boundary. */
/* Origine : 0x00520418 g_FtSoundOutputLeadBytes. */
long g_sound_output_lead_bytes;

/* Origine : 0x004BAD44 g_FtSoundOutputInitialized. */
long g_sound_output_initialized = 0;

/* Origine : 0x00520444 g_FtSoundOutputBytesPerFrame. */
unsigned long g_sound_output_bytes_per_frame;

/* Origine : 0x00520448 g_FtSoundOutputBufferSize. */
long g_sound_output_buffer_size;

/* Origine : 0x005C5420 g_FtObservedAbsoluteData_005C5420. */
FtSoundWriteRegions g_sound_write_regions;

/* Origine : 0x005C53F0 g_FtSoundBackendOutputByOffset5C53F0. */
unsigned long g_sound_output_sample_rate;

/* Origine : 0x005C53F4 g_FtSoundBackendOutputByOffset5C53F4. */
unsigned long g_sound_output_sample_bits;

/* Origine : 0x005C53F8 g_FtSoundBackendOutputByOffset5C53F8. */
unsigned long g_sound_output_is_stereo;

/* Origine : 0x005C53FC g_FtSoundBackendOutputByOffset5C53FC. */
unsigned long g_sound_output_block_frames;

/* Origine : 0x005C5400 g_FtSoundBackendOutputByOffset5C5400. */
unsigned long g_sound_output_is_16_bit;

/* Origine : 0x005203D0 g_FtSoundMixerScratchBufferBInitialized. */
long g_sound_mixer_scratch_buffer_b_initialized;

/* Origine : 0x005203D4 g_FtSoundMixerScratchSampleCount. */
long g_sound_mixer_scratch_sample_count;

/* Origine : 0x005203D8 g_FtSoundMixerConfigWord02. */
int32_t g_sound_mixer_unread_config_value;

/* Origine : 0x005203DC g_FtSoundMixerScratchBufferA. */
short *g_sound_mixer_scratch_buffer_a;

/* Origine : 0x005203E0 g_FtSoundMixerScratchBufferC. */
short *g_sound_mixer_scratch_buffer_c;

/* Origine : 0x005203E4 g_FtSoundMixerWorkspaceAllocation. */
FtAddress32 g_sound_mixer_workspace_allocation;

/* Origine : 0x005203E8 g_FtSoundMixerPositionDivisor. */
int32_t g_sound_mixer_position_divisor;

/* Origine : 0x005203EC g_FtSoundMixerScratchBufferCInitialized. */
long g_sound_mixer_scratch_buffer_c_initialized;

/* Origine : 0x00520404 g_FtSoundMixerConfigValue14. */
uint32_t g_sound_mixer_is_16_bit;

/* Origine : 0x00520408 g_FtSoundMixerSampleBits. */
uint32_t g_sound_mixer_sample_bits;

/* Origine : 0x0052040C g_FtSoundMixerAuxiliaryAllocation. */
FtAddress32 g_sound_mixer_auxiliary_allocation;

/* Origine : 0x00520410 g_FtSoundMixerScratchBufferAInitialized. */
long g_sound_mixer_scratch_buffer_a_initialized;

/* Origine : 0x00520414 g_FtSoundMixerScratchBufferB. */
short *g_sound_mixer_scratch_buffer_b;

/* Origine : 0x005203F0 g_FtSoundMixerFormatFlag0C. */
uint8_t g_sound_mixer_is_stereo;

/* Origine : 0x005203F4 g_FtSoundMixerScaleRowCount. */
int32_t g_sound_mixer_scale_row_count;

/* Mixer block read by the voice kernel through one pointer: sample scale
 * table, output rate (the kernel divides by it), mixer state. The block
 * keeps the name of its first word. */
/* Origine : 0x005203F8 g_FtSoundMixerSampleScaleTable. */
FtAddress32 g_sound_mixer_sample_scale_table[3];

/** Octets nuls jamais lus qui ferment les données du module d'origine. */
/* Origine : 0x004BAD48 g_FtObservedAbsoluteData_004BAD48. */
unsigned char g_sound_backend_trailing_zeros[16] = { 0 };
