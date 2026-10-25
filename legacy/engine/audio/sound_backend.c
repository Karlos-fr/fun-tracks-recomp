/* Audit 2026-10-17: reconstructed bodies 0x00465EC0-0x0046804A inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/*
 * DirectSound backend and mixer routines.
 *
 * Probable original compilation unit: 0x00465EC0-0x0046804B
 * Compiler profile: MSVC 4.2 /O2
 */

#include <stddef.h>
#include <string.h>
#include "base_types.h"
#include "audio/audio.h"
#include "reconstruction/absolute_symbols.h"
#include "audio/sound_backend.h"

#if defined(_MSC_VER)
#define FT_STDCALL __stdcall
#else
#define FT_STDCALL
#endif

typedef int (FT_STDCALL *FtDirectSoundBufferLockProc)(
    void *buffer,
    unsigned int offset,
    unsigned int bytes,
    void **region_1,
    unsigned int *region_1_size,
    void **region_2,
    unsigned int *region_2_size,
    unsigned int flags);
typedef int (FT_STDCALL *FtDirectSoundBufferStopProc)(void *buffer);
typedef int (FT_STDCALL *FtDirectSoundBufferUnlockProc)(
    void *buffer,
    void *region_1,
    unsigned int region_1_size,
    void *region_2,
    unsigned int region_2_size);
typedef int (FT_STDCALL *FtDirectSoundBufferPlayProc)(void *buffer, unsigned int, unsigned int, unsigned int);
typedef int (FT_STDCALL *FtDirectSoundBufferRestoreProc)(void *buffer);
typedef int (FT_STDCALL *FtDirectSoundBufferPositionProc)(void *buffer, int *, int *);

typedef struct FtDirectSoundBufferVtable {
    void *methods_00_through_0c[4];
    FtDirectSoundBufferPositionProc get_position_10;
    void *methods_14_through_28[6];
    FtDirectSoundBufferLockProc lock_2c;
    FtDirectSoundBufferPlayProc play_30;
    void *methods_34_through_44[5];
    FtDirectSoundBufferStopProc stop_48;
    FtDirectSoundBufferUnlockProc unlock_4c;
    FtDirectSoundBufferRestoreProc restore_50;
} FtDirectSoundBufferVtable;

typedef struct FtDirectSoundBuffer {
    FtDirectSoundBufferVtable *vtable;
} FtDirectSoundBuffer;

/** Les deux zones verrouillées du tampon de sortie, rendues au mélangeur (Lock peut couper en deux). */
typedef struct FtSoundWriteRegions {
    void *region1;
    void *region2;
    unsigned long frames1;          /**< Taille de region1, en trames. */
    unsigned long frames2;          /**< Taille de region2, en trames. */
} FtSoundWriteRegions;

/**
 * Intervalle du tampon de sortie protégé autour de la lecture, en octets : de la position de
 * lecture plus l'avance (start_bytes) à un bloc plus loin (end_bytes), modulo la taille du tampon.
 * L'écriture n'a lieu que si le curseur d'écriture est hors de cet intervalle.
 */
typedef struct FtSoundLockGuard {
    long end_bytes;
    long start_bytes;               /**< Reçoit d'abord le curseur d'écriture de GetCurrentPosition. */
} FtSoundLockGuard;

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

typedef unsigned long (FT_STDCALL *FtComReleaseFunction)(void *self);
typedef struct FtComVtablePartial {
    FtCodePtr32 query_interface;
    FtCodePtr32 add_ref;
    FtComReleaseFunction release;
} FtComVtablePartial;
typedef struct FtComInterfacePartial {
    FtComVtablePartial *vtable;
} FtComInterfacePartial;

struct FtDsPcmFormat {
    unsigned short tag, channels;
    unsigned long sample_rate, average_bytes;
    unsigned short block_align, bits;
};
struct FtDsBufferDesc {
    unsigned long size, flags, bytes, reserved;
    struct FtDsPcmFormat *format;
};
struct FtDsBufferCaps { unsigned long size, flags, bytes, unlock_rate, cpu_overhead; };
struct FtDsCaps { unsigned long words[24]; };

typedef long (FT_STDCALL *FtDsCreateProc)(void *, void **, void *);
typedef long (FT_STDCALL *FtDsCooperateProc)(void *, FtAddress32, unsigned long);
typedef long (FT_STDCALL *FtDsCreateBufferProc)(void *, const struct FtDsBufferDesc *, void **, void *);
typedef long (FT_STDCALL *FtDsFormatProc)(void *, const struct FtDsPcmFormat *pcfxFormat);
typedef long (FT_STDCALL *FtDsBufferCapsProc)(void *, struct FtDsBufferCaps *);
typedef long (FT_STDCALL *FtDsCapsProc)(void *, struct FtDsCaps *);
typedef long (FT_STDCALL *FtDsPlayProc)(void *, unsigned long, unsigned long, unsigned long);
/* Méthode slot de la vtable d'une interface DirectSound (dsound.h). */
#define FT_DS_METHOD(object, slot, type) ((type)(*(FtCodePtr32 **)(object))[slot])

/** Cases des vtables IDirectSound et IDirectSoundBuffer appelées ici (ordre de dsound.h). */
enum FtDirectSoundMethodSlot {
    FT_DS_SLOT_CREATE_SOUND_BUFFER = 3,
    FT_DS_SLOT_GET_CAPS = 4,
    FT_DS_SLOT_SET_COOPERATIVE_LEVEL = 6,
    FT_DSB_SLOT_GET_CAPS = 3,
    FT_DSB_SLOT_PLAY = 12,
    FT_DSB_SLOT_SET_FORMAT = 14
};

/** Valeurs de dsound.h et mmreg.h employées par ft_audio_initialize_direct_sound. */
enum FtDirectSoundConstant {
    FT_DSSCL_EXCLUSIVE = 3,
    FT_DSSCL_WRITEPRIMARY = 4,
    FT_DSBCAPS_PRIMARYBUFFER = 0x01,
    /** DSBCAPS_LOCSOFTWARE | DSBCAPS_CTRLFREQUENCY | DSBCAPS_CTRLPAN | DSBCAPS_CTRLVOLUME. */
    FT_DSBCAPS_SECONDARY_BUFFER = 0xE8,
    FT_DSBPLAY_LOOPING = 1,
    FT_DSCAPS_EMULDRIVER = 0x20,
    FT_WAVE_FORMAT_PCM = 1,
    /** Taille de DSBUFFERDESC dans DirectX 3 (sans guid3DAlgorithm). */
    FT_DSBUFFERDESC_DX3_SIZE = 20,
    /** Taille de DSBCAPS. */
    FT_DSBCAPS_SIZE = 20,
    /** Taille de DSCAPS. */
    FT_DSCAPS_SIZE = 96
};

extern FtAddress32 malloc(unsigned long size);
extern void free(void *allocation);
extern long FT_STDCALL DirectSoundCreate(void *lpGuid, void **ppDS, void *pUnkOuter);
#define FT_DS_CREATE DirectSoundCreate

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
/* Keep the lock globals in this declaration order: MSVC 4.2 /O2 uses
 * it for the guard loads, multiplication and cursor comparisons. */
extern long g_sound_playback_started;
extern long g_sound_output_initialized;
extern long g_sound_output_lead_bytes;
extern long g_sound_output_write_cursor;
extern void *g_sound_locked_region1_address;
extern void *g_sound_locked_region2_address;
extern long g_sound_output_buffer_selector;
extern long g_sound_output_buffer_size;
extern unsigned long g_sound_locked_region1_size;
extern unsigned long g_sound_locked_region2_size;
extern unsigned long g_sound_lead_block_count;
extern unsigned long g_sound_output_block_frames;
extern FtDirectSoundBuffer *g_sound_secondary_buffer;
extern FtDirectSoundBuffer *g_sound_primary_buffer;

extern unsigned long g_sound_unused_backend_value;
extern void *g_direct_sound_interface;
extern unsigned long g_sound_output_bytes_per_frame;
extern FtCodePtr32 g_FtImportDirectSoundCreate;
extern FtAddress32 g_sound_window;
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
#define FT_BUFFER_LOST ((long)0x88780096UL)
#define FT_SOUND_OUTPUT_INITIALIZED g_sound_output_initialized
#define FT_SOUND_LOCKED_REGION_1 g_sound_locked_region1_address
#define FT_SOUND_LOCKED_REGION_1_SIZE g_sound_locked_region1_size
#define FT_SOUND_OUTPUT_BUFFER_SELECTOR g_sound_output_buffer_selector
#define FT_SOUND_OUTPUT_WRITE_CURSOR g_sound_output_write_cursor
#define FT_SOUND_LOCKED_REGION_2 g_sound_locked_region2_address
#define FT_SOUND_LOCKED_REGION_2_SIZE g_sound_locked_region2_size
#define FT_SOUND_OUTPUT_BYTES_PER_FRAME g_sound_output_bytes_per_frame
#define FT_SOUND_OUTPUT_BUFFER_SIZE g_sound_output_buffer_size
#define FT_DIRECT_SOUND_OUTPUT_BUFFER_0 g_sound_secondary_buffer
#define FT_DIRECT_SOUND_OUTPUT_BUFFER_1 g_sound_primary_buffer
#define FT_SOUND_OUTPUT_FRAME_COUNT g_sound_output_block_frames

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


extern void MixSoundVoiceRegisterKernel(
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
// ABI BRIDGE: FUNWIN 0x00465F00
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
        call MixSoundVoiceRegisterKernel
    }
#else
    MixSoundVoiceRegisterKernel(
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
    FtActiveSoundVoicePartial *voice;

    voice = pool->voices;
    voice_index = 0;
    pool->active_voice_head = 0;

    /* Indexed stack plus voice cursor preserves MSVC 4.2 register allocation. */
    do {
        pool->free_voice_stack[voice_index] = (FtAddress32)voice;
        voice->field_04 = cleared;
        voice->field_08 = cleared;
        voice->field_0c = cleared;
        voice->field_10 = cleared;
        voice->field_14 = cleared;
        voice->field_18 = cleared;
        voice->field_1c = cleared;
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
    FtActiveSoundVoicePartial *voice;
    FtActiveSoundVoicePartial *previous;
    FtActiveSoundVoicePartial *next;

    previous = 0;
    voice = (FtActiveSoundVoicePartial *)(uintptr_t)mixer->active_voice_head;
    if (voice != 0) {
        do {
            if (voice->field_10 == 0 && voice->field_1c != 1) {
                next = (FtActiveSoundVoicePartial *)(uintptr_t)voice->next_20;
                if (previous == 0) {
                    mixer->active_voice_head = (FtAddress32)(uintptr_t)next;
                } else {
                    previous->next_20 = (FtAddress32)(uintptr_t)next;
                }
                mixer->free_voice_stack[mixer->free_voice_count] =
                    (FtAddress32)(uintptr_t)voice;
                ++mixer->free_voice_count;
            } else {
                previous = voice;
            }
            voice = (FtActiveSoundVoicePartial *)(uintptr_t)voice->next_20;
        } while (voice != 0);
    }

    return 1;
}


#define FT_CURRENT_VOICE ((FtActiveSoundVoicePartial *)(uintptr_t)active_voices)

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

        if (FT_CURRENT_VOICE->field_10 != 0) {
            resource = (FtSoundSamplePlaybackView *)(uintptr_t)
                FT_CURRENT_VOICE->resource_00;
            if (resource->sample_end_04 > (long)FT_CURRENT_VOICE->field_04) {
                ft_audio_mix_sound_voice_samples(
                    (FtAddress32)(uintptr_t)FT_CURRENT_VOICE,
                    (FtAddress32)(uintptr_t)g_sound_mixer_scratch_buffer_a,
                    (unsigned long)g_sound_mixer_scratch_sample_count,
                    (FtAddress32)(uintptr_t)g_sound_mixer_sample_scale_table);
                g_sound_mixer_scratch_buffer_a_initialized = 0;
            }
        }

        active_voices = FT_CURRENT_VOICE->next_20;
        ++prepared_count;
    }

    while (FT_CURRENT_VOICE != 0) {
        unsigned long *position_high;

        position_high = &FT_CURRENT_VOICE->field_04;
        ft_audio_advance_sound_voice_position(
            FT_CURRENT_VOICE->field_10,
            position_high,
            &FT_CURRENT_VOICE->field_08,
            (unsigned long)g_sound_mixer_position_divisor);

        resource = (FtSoundSamplePlaybackView *)(uintptr_t)
            FT_CURRENT_VOICE->resource_00;
        while (FT_CURRENT_VOICE->field_14 != 0 &&
               resource->loop_start_08 + resource->loop_length_0c <=
                   (long)*position_high) {
            *position_high -= (unsigned long)resource->loop_length_0c;
            --FT_CURRENT_VOICE->field_14;
        }

        if (resource->sample_end_04 <= (long)*position_high) {
            FT_CURRENT_VOICE->field_10 = 0;
        }
        active_voices = FT_CURRENT_VOICE->next_20;
    }

    return 1;
}

#undef FT_CURRENT_VOICE


/* Origine : 0x00467370 SortActiveSoundVoices. */
long ft_audio_sort_active_sound_voices(FtSoundMixerPoolView *mixer)
{
    FtActiveSoundVoicePartial *temporary_voice;
    long voice_count;
    FtActiveSoundVoicePartial *voice;
    unsigned char *sample_address;
    FtSoundSampleSortView *resource;
    long score;
    long quietest_score;
    long quietest_index;
    long loudest_index;
    long index;
    long loudest_score;
    FtActiveSoundVoicePartial *voices[256];
    long scores[256];

    voice_count = 0;
    voice = (FtActiveSoundVoicePartial *)(uintptr_t)mixer->active_voices;
    if (voice == 0) {
        return 1;
    }

    do {
        resource = (FtSoundSampleSortView *)(uintptr_t)voice->resource_00;
        sample_address = (unsigned char *)(uintptr_t)ft_audio_unsigned_multiply_high32(
            voice->field_04, resource->position_scale_58);
        voices[voice_count] = voice;
        ++voice_count;

        /* Recomp (étape 3) : octet de l'échantillon, rangé à +0x10 dans la ressource ; l'original
         * ajoutait l'adresse de la ressource à un pointeur. */
        score = (long)((const unsigned char *)resource)[0x10u + (uintptr_t)sample_address];
        score *= (long)voice->field_10;
        score >>= resource->sample_index_shift_5c;
        score *= ((long)voice->field_0c >> 10);
        score >>= 8;
        score *= (long)voice->field_18 + 0x80;
        voice = (FtActiveSoundVoicePartial *)(uintptr_t)voice->next_20;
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
                voices[quietest_index - 1]->next_20 =
                    (FtAddress32)(uintptr_t)voices[loudest_index];
            }

            if (loudest_index - quietest_index == 1) {
                voices[loudest_index]->next_20 =
                    (FtAddress32)(uintptr_t)voices[quietest_index];
            } else {
                voices[loudest_index - 1]->next_20 =
                    (FtAddress32)(uintptr_t)voices[quietest_index];
                voices[loudest_index]->next_20 =
                    (FtAddress32)(uintptr_t)voices[quietest_index + 1];
            }
            voices[quietest_index]->next_20 =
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


/* Origine : 0x00467500 ClearDirectSoundOutputBuffer. */
/*
 * Stops the selected DirectSound output buffer, locks its full storage,
 * clears the returned byte range and unlocks it.
 *
 * Parameters: none.
 * Returns: zero.
 */
int ft_audio_clear_direct_sound_output_buffer(void)
{
    int index;

    if (g_sound_output_initialized != 1) {
        return 0;
    }

    if (g_sound_output_buffer_selector == 1) {
        g_sound_primary_buffer->vtable->stop_48(
            g_sound_primary_buffer);
        g_sound_playback_started = 0;
        if (g_sound_primary_buffer->vtable->lock_2c(
                g_sound_primary_buffer,
                0,
                (unsigned int)g_sound_output_buffer_size,
                &g_sound_locked_region1_address,
                &g_sound_locked_region1_size,
                &g_sound_locked_region2_address,
                &g_sound_locked_region2_size,
                0) != 0) {
            return 0;
        }

        index = 0;
        while (index < g_sound_output_buffer_size) {
            ((unsigned char *)g_sound_locked_region1_address)[index] = 0;
            ++index;
        }

        g_sound_primary_buffer->vtable->unlock_4c(
            g_sound_primary_buffer,
            g_sound_locked_region1_address,
            g_sound_locked_region1_size,
            g_sound_locked_region2_address,
            g_sound_locked_region2_size);
        return 0;
    }

    g_sound_secondary_buffer->vtable->stop_48(
        g_sound_secondary_buffer);
    g_sound_playback_started = 0;
    if (g_sound_secondary_buffer->vtable->lock_2c(
            g_sound_secondary_buffer,
            0,
            (unsigned int)g_sound_output_buffer_size,
            &g_sound_locked_region1_address,
            &g_sound_locked_region1_size,
            &g_sound_locked_region2_address,
            &g_sound_locked_region2_size,
            0) != 0) {
        return 0;
    }

    index = 0;
    while (index < g_sound_output_buffer_size) {
        ((unsigned char *)g_sound_locked_region1_address)[index] = 0;
        ++index;
    }

    g_sound_secondary_buffer->vtable->unlock_4c(
        g_sound_secondary_buffer,
        g_sound_locked_region1_address,
        g_sound_locked_region1_size,
        g_sound_locked_region2_address,
        g_sound_locked_region2_size);
    return 0;
}


/* Signed word view preserves the original denominator reload after the
 * pointer stores. The unsigned byte counts still select unsigned DIV.
 * A cached value or local pointer changes MSVC 4.2 scheduling; storage stays
 * in its existing owner with its existing unsigned declaration. */
#define FT_SOUND_LOCK_BYTES_PER_FRAME (*(long *)&g_sound_output_bytes_per_frame)

/* Origine : 0x00467640 LockSoundOutputRegions. */
/*
 * Lock writable output regions outside the guarded playback interval.
 * Parameters: none.
 * Returns: shared region addresses/frame counts, or NULL on failure,
 * overlap with playback, or a restored buffer awaiting the next attempt.
 */
FtSoundWriteRegions *ft_audio_lock_sound_output_regions(void)
{
    unsigned long byte_count;
    if (g_sound_output_initialized != 1) {
        return 0;
    }
    if (g_sound_output_buffer_selector == 1) {
        if (g_sound_playback_started == 0) {
            (void)g_sound_primary_buffer->vtable->play_30(g_sound_primary_buffer, 0, 0, FT_DSBPLAY_LOOPING);
            g_sound_playback_started = 1;
        }
        (void)g_sound_primary_buffer->vtable->get_position_10(
            g_sound_primary_buffer, &g_sound_play_cursor, &g_sound_lock_guard.start_bytes);
        g_sound_lock_guard.start_bytes = (long)((unsigned long)(g_sound_play_cursor) + (unsigned long)g_sound_output_lead_bytes);
        if (g_sound_lock_guard.start_bytes >= g_sound_output_buffer_size) {
            g_sound_lock_guard.start_bytes -= g_sound_output_buffer_size;
        }
        byte_count = g_sound_output_block_frames * FT_SOUND_LOCK_BYTES_PER_FRAME;
        g_sound_lock_guard.end_bytes = (long)((unsigned long)g_sound_lock_guard.start_bytes + byte_count);
        if (g_sound_lock_guard.end_bytes >= g_sound_output_buffer_size) {
            g_sound_lock_guard.end_bytes -= g_sound_output_buffer_size;
            if (g_sound_output_write_cursor < g_sound_lock_guard.end_bytes ||
                g_sound_output_write_cursor >= g_sound_lock_guard.start_bytes) {
                return 0;
            }
        } else {
            if (g_sound_output_write_cursor < g_sound_lock_guard.end_bytes &&
                g_sound_output_write_cursor >= g_sound_lock_guard.start_bytes) {
                return 0;
            }
        }
        g_sound_lock_result = g_sound_primary_buffer->vtable->lock_2c(
            g_sound_primary_buffer, (unsigned long)g_sound_output_write_cursor, byte_count,
            &g_sound_locked_region1_address, &g_sound_locked_region1_size, &g_sound_locked_region2_address, &g_sound_locked_region2_size, 0);
        if (g_sound_lock_result == FT_BUFFER_LOST) {
            (void)g_sound_primary_buffer->vtable->restore_50(g_sound_primary_buffer);
            (void)g_sound_primary_buffer->vtable->play_30(g_sound_primary_buffer, 0, 0, FT_DSBPLAY_LOOPING);
            return 0;
        }
        if (g_sound_lock_result != 0) {
            return 0;
        }
        g_sound_write_regions.region1 = g_sound_locked_region1_address;
        g_sound_write_regions.region2 = g_sound_locked_region2_address;
        g_sound_write_regions.frames1 = g_sound_locked_region1_size / FT_SOUND_LOCK_BYTES_PER_FRAME;
        g_sound_write_regions.frames2 = g_sound_locked_region2_size / FT_SOUND_LOCK_BYTES_PER_FRAME;
        return &g_sound_write_regions;
    }

    if (g_sound_playback_started == 0) {
        (void)g_sound_secondary_buffer->vtable->play_30(g_sound_secondary_buffer, 0, 0, FT_DSBPLAY_LOOPING);
        g_sound_playback_started = 1;
    }
    (void)g_sound_secondary_buffer->vtable->get_position_10(
        g_sound_secondary_buffer, &g_sound_play_cursor, &g_sound_lock_guard.start_bytes);
    g_sound_lock_guard.start_bytes = (long)((unsigned long)(g_sound_play_cursor) + (unsigned long)g_sound_output_lead_bytes);
    if (g_sound_lock_guard.start_bytes >= g_sound_output_buffer_size) {
        g_sound_lock_guard.start_bytes -= g_sound_output_buffer_size;
    }
    byte_count = g_sound_output_block_frames * FT_SOUND_LOCK_BYTES_PER_FRAME;
    g_sound_lock_guard.end_bytes = (long)((unsigned long)g_sound_lock_guard.start_bytes + byte_count);
    if (g_sound_lock_guard.end_bytes >= g_sound_output_buffer_size) {
        g_sound_lock_guard.end_bytes -= g_sound_output_buffer_size;
        if (g_sound_output_write_cursor < g_sound_lock_guard.end_bytes ||
            g_sound_output_write_cursor >= g_sound_lock_guard.start_bytes) {
            return 0;
        }
    } else {
        if (g_sound_output_write_cursor < g_sound_lock_guard.end_bytes &&
            g_sound_output_write_cursor >= g_sound_lock_guard.start_bytes) {
            return 0;
        }
    }
    g_sound_lock_result = g_sound_secondary_buffer->vtable->lock_2c(
        g_sound_secondary_buffer, (unsigned long)g_sound_output_write_cursor, byte_count,
        &g_sound_locked_region1_address, &g_sound_locked_region1_size, &g_sound_locked_region2_address, &g_sound_locked_region2_size, 0);
    if (g_sound_lock_result == FT_BUFFER_LOST) {
        (void)g_sound_secondary_buffer->vtable->restore_50(g_sound_secondary_buffer);
        (void)g_sound_secondary_buffer->vtable->play_30(g_sound_secondary_buffer, 0, 0, FT_DSBPLAY_LOOPING);
        return 0;
    }
    if (g_sound_lock_result != 0) {
        return 0;
    }
    g_sound_write_regions.region1 = g_sound_locked_region1_address;
    g_sound_write_regions.region2 = g_sound_locked_region2_address;
    g_sound_write_regions.frames1 = g_sound_locked_region1_size / FT_SOUND_LOCK_BYTES_PER_FRAME;
    g_sound_write_regions.frames2 = g_sound_locked_region2_size / FT_SOUND_LOCK_BYTES_PER_FRAME;
    return &g_sound_write_regions;
}

#undef FT_SOUND_LOCK_BYTES_PER_FRAME

/* Origine : 0x00467920 UnlockSoundOutputBufferAndAdvanceCursor. */
long ft_audio_unlock_sound_output_buffer_and_advance_cursor(void)
{
    if (FT_SOUND_OUTPUT_INITIALIZED != 1) {
        return 0;
    }

    if (FT_SOUND_OUTPUT_BUFFER_SELECTOR == 1) {
        (void)FT_DIRECT_SOUND_OUTPUT_BUFFER_1->vtable->unlock_4c(
            FT_DIRECT_SOUND_OUTPUT_BUFFER_1,
            FT_SOUND_LOCKED_REGION_1,
            FT_SOUND_LOCKED_REGION_1_SIZE,
            FT_SOUND_LOCKED_REGION_2,
            FT_SOUND_LOCKED_REGION_2_SIZE);

        FT_SOUND_OUTPUT_WRITE_CURSOR +=
            FT_SOUND_OUTPUT_FRAME_COUNT * FT_SOUND_OUTPUT_BYTES_PER_FRAME;
        while (!(FT_SOUND_OUTPUT_BUFFER_SIZE > FT_SOUND_OUTPUT_WRITE_CURSOR)) {
            FT_SOUND_OUTPUT_WRITE_CURSOR -= FT_SOUND_OUTPUT_BUFFER_SIZE;
        }
        return 0;
    }

    (void)FT_DIRECT_SOUND_OUTPUT_BUFFER_0->vtable->unlock_4c(
        FT_DIRECT_SOUND_OUTPUT_BUFFER_0,
        FT_SOUND_LOCKED_REGION_1,
        FT_SOUND_LOCKED_REGION_1_SIZE,
        FT_SOUND_LOCKED_REGION_2,
        FT_SOUND_LOCKED_REGION_2_SIZE);

    FT_SOUND_OUTPUT_WRITE_CURSOR +=
        FT_SOUND_OUTPUT_FRAME_COUNT * FT_SOUND_OUTPUT_BYTES_PER_FRAME;
    while (!(FT_SOUND_OUTPUT_BUFFER_SIZE > FT_SOUND_OUTPUT_WRITE_CURSOR)) {
        FT_SOUND_OUTPUT_WRITE_CURSOR -= FT_SOUND_OUTPUT_BUFFER_SIZE;
    }
    return 0;
}

static __inline void FtReleaseComInterface(void *object)
{
    FtComInterfacePartial *interface_object;

    interface_object = (FtComInterfacePartial *)object;
    interface_object->vtable->release(object);
}


/* Origine : 0x004679E0 ShutdownDirectSound. */
long ft_audio_shutdown_direct_sound(void)
{
    if (g_sound_output_initialized != 1)
        return 0;

    g_sound_output_initialized = 0;
    if (g_direct_sound_interface != 0) {
        if (g_sound_secondary_buffer != 0) {
            FtReleaseComInterface(
                g_sound_secondary_buffer);
            g_sound_secondary_buffer = 0;
        }
        if (g_sound_primary_buffer != 0) {
            FtReleaseComInterface(
                g_sound_primary_buffer);
            g_sound_primary_buffer = 0;
        }
        FtReleaseComInterface(g_direct_sound_interface);
        g_direct_sound_interface = 0;
    }
    return 0;
}


/* Origine : 0x00467A50 InitializeDirectSound. */
/* Negotiate PCM output and start playback.
 * Parameters: none. Returns 1 on success, otherwise 0. */
long ft_audio_initialize_direct_sound(void)
{
    struct FtDsPcmFormat format;
    /* Keep the two cadence homes adjacent, with the PCM format independent. */
    struct FtSoundCadence { unsigned long frames; unsigned short alignment; } cadence;
    struct FtDsBufferDesc desc;
    /* Keep the three format tables contiguous in the original stack order. */
    struct FtSoundFormatOptions { long channels[6],rates[6],bits[6]; } options={{1,2,1,1,2,2},{22050,22050,44100,22050,22050,44100},{16,16,16,8,8,8}};
    struct FtDsBufferCaps buffer_caps;
    struct FtDsCaps caps;
    long i, result, maximum_lead;
    unsigned long average;

    /* Device creation and cooperative level negotiation. */
    if (g_sound_output_initialized==1) goto failure;
    g_sound_unused_backend_value=4;
    g_sound_primary_buffer=0;
    g_sound_secondary_buffer=0;
    g_sound_output_buffer_selector=0;
    g_sound_output_initialized=0;
    if (FT_DS_CREATE(0,&g_direct_sound_interface,0)!=0) goto failure;
    if (FT_DS_METHOD(g_direct_sound_interface,FT_DS_SLOT_SET_COOPERATIVE_LEVEL,FtDsCooperateProc)(g_direct_sound_interface,g_sound_window,FT_DSSCL_WRITEPRIMARY)!=0) {
        if (FT_DS_METHOD(g_direct_sound_interface,FT_DS_SLOT_SET_COOPERATIVE_LEVEL,FtDsCooperateProc)(g_direct_sound_interface,g_sound_window,FT_DSSCL_EXCLUSIVE)!=0) goto failure;
        memset(&desc,0,sizeof(desc));
        desc.size=FT_DSBUFFERDESC_DX3_SIZE; desc.flags=FT_DSBCAPS_PRIMARYBUFFER; desc.bytes=0; desc.format=0;
        if (FT_DS_METHOD(g_direct_sound_interface,FT_DS_SLOT_CREATE_SOUND_BUFFER,FtDsCreateBufferProc)(g_direct_sound_interface,&desc,&g_sound_primary_buffer,0)!=0) goto failure;

        // W12 PHASE: secondary_format_negotiation BEGIN
        for (i=0;i<6;++i) {
            long sample_rate;
            long sample_bits;

            memset(&format,0,sizeof(format));
            format.tag=FT_WAVE_FORMAT_PCM; format.channels=(unsigned short)options.channels[i];
            format.bits=(unsigned short)(sample_bits=options.bits[i]); format.sample_rate=(sample_rate=options.rates[i]);
            cadence.alignment=(unsigned short)(options.bits[i]*options.channels[i]/8);
            format.block_align=cadence.alignment;
            g_sound_output_bytes_per_frame=cadence.alignment;
            cadence.frames=(unsigned long)sample_rate/100;
            average=cadence.alignment*sample_rate; format.average_bytes=average;
            result=FT_DS_METHOD(g_sound_primary_buffer,FT_DSB_SLOT_SET_FORMAT,FtDsFormatProc)(g_sound_primary_buffer,&format);
            g_sound_output_sample_rate=sample_rate;
            g_sound_output_sample_bits=sample_bits;
            g_sound_output_is_stereo=options.channels[i]-1;
            g_sound_output_is_16_bit=sample_bits/8-1;
            if (result==0) {
                memset(&format,0,sizeof(format));
                format.channels=(unsigned short)options.channels[i]; format.block_align=cadence.alignment;
                format.bits=(unsigned short)options.bits[i]; format.sample_rate=sample_rate; format.average_bytes=average;
                memset(&desc,0,sizeof(desc));
                g_sound_output_buffer_size=average;
                desc.size=FT_DSBUFFERDESC_DX3_SIZE; desc.flags=FT_DSBCAPS_SECONDARY_BUFFER; desc.bytes=average; desc.format=&format; format.tag=FT_WAVE_FORMAT_PCM;
                result=FT_DS_METHOD(g_direct_sound_interface,FT_DS_SLOT_CREATE_SOUND_BUFFER,FtDsCreateBufferProc)(g_direct_sound_interface,&desc,&g_sound_secondary_buffer,0);
                if (result!=0) goto failure;
                i=6;
            }
        }
        if (result!=0) goto failure;

        // W12 PHASE: secondary_format_negotiation END

        /* Secondary capacity, lead distance, and playback. */
        g_sound_output_block_frames=cadence.frames;
        buffer_caps.size=FT_DSBCAPS_SIZE;
        if (FT_DS_METHOD(g_sound_secondary_buffer,FT_DSB_SLOT_GET_CAPS,FtDsBufferCapsProc)(g_sound_secondary_buffer,&buffer_caps)!=0) goto failure;
        g_sound_output_buffer_size=buffer_caps.bytes;
        g_sound_output_lead_bytes=(g_sound_lead_block_count+27)*cadence.frames*g_sound_output_bytes_per_frame;
        memset(&caps,0,sizeof(caps)); caps.words[0]=FT_DSCAPS_SIZE;
        if (FT_DS_METHOD(g_direct_sound_interface,FT_DS_SLOT_GET_CAPS,FtDsCapsProc)(g_direct_sound_interface,&caps)==0 && !(caps.words[1]&FT_DSCAPS_EMULDRIVER))
            g_sound_output_lead_bytes=(g_sound_lead_block_count+2)*cadence.frames*g_sound_output_bytes_per_frame;
        maximum_lead=g_sound_output_buffer_size-cadence.frames*g_sound_output_bytes_per_frame;
        if (maximum_lead<g_sound_output_lead_bytes) g_sound_output_lead_bytes=maximum_lead;
        g_sound_output_write_cursor=0;
        FT_DS_METHOD(g_sound_primary_buffer,FT_DSB_SLOT_PLAY,FtDsPlayProc)(g_sound_primary_buffer,0,0,FT_DSBPLAY_LOOPING);
        FT_DS_METHOD(g_sound_secondary_buffer,FT_DSB_SLOT_PLAY,FtDsPlayProc)(g_sound_secondary_buffer,0,0,FT_DSBPLAY_LOOPING);
        g_sound_playback_started=1; g_sound_output_initialized=1;
        return 1;
    }

    // W12 PHASE: primary_format_negotiation BEGIN
    g_sound_output_buffer_selector=1;
    memset(&desc,0,sizeof(desc)); desc.size=FT_DSBUFFERDESC_DX3_SIZE; desc.flags=FT_DSBCAPS_PRIMARYBUFFER; desc.bytes=0; desc.format=0;
    if (FT_DS_METHOD(g_direct_sound_interface,FT_DS_SLOT_CREATE_SOUND_BUFFER,FtDsCreateBufferProc)(g_direct_sound_interface,&desc,&g_sound_primary_buffer,0)!=0) goto failure;
    for(i=0;i<6;++i) {
        long channel_count;
        long sample_bits;
        /* This unsigned view preserves the original field rereads and the
         * table reload after SetFormat; an ordinary value cast is folded. */
        unsigned long sample_rate=*(unsigned long *)&options.rates[i];
        memset(&format,0,sizeof(format));
        format.tag=FT_WAVE_FORMAT_PCM;
        format.channels=(unsigned short)(channel_count=options.channels[i]);
        format.sample_rate=sample_rate;
        format.bits=(unsigned short)(sample_bits=options.bits[i]);
        format.block_align=(unsigned short)(sample_bits*channel_count/8);
        g_sound_output_bytes_per_frame=format.block_align;
        cadence.frames=format.sample_rate/100;
        format.average_bytes=format.sample_rate*format.block_align;
        result=FT_DS_METHOD(g_sound_primary_buffer,FT_DSB_SLOT_SET_FORMAT,FtDsFormatProc)(g_sound_primary_buffer,&format);
        g_sound_output_sample_rate=options.rates[i];
        g_sound_output_is_stereo=channel_count-1;
        g_sound_output_sample_bits=sample_bits;
        g_sound_output_is_16_bit=sample_bits/8-1;
        if(result==0) i=6;
    }
    if(result!=0) goto failure;

    // W12 PHASE: primary_format_negotiation END

    /* Primary capacity, lead distance, and playback. */
    buffer_caps.size=FT_DSBCAPS_SIZE;
    if(FT_DS_METHOD(g_sound_primary_buffer,FT_DSB_SLOT_GET_CAPS,FtDsBufferCapsProc)(g_sound_primary_buffer,&buffer_caps)!=0) goto failure;
    g_sound_output_block_frames=cadence.frames;
    g_sound_output_buffer_size=buffer_caps.bytes;
    g_sound_output_lead_bytes=g_sound_lead_block_count*cadence.frames*g_sound_output_bytes_per_frame;
    /* Preserve the distinct signed read used by the capacity calculation;
     * a value cast lets MSVC merge the two original frame-size products. */
    cadence.frames*=*(long *)&g_sound_output_bytes_per_frame;
    maximum_lead=g_sound_output_buffer_size-cadence.frames;
    if(maximum_lead<g_sound_output_lead_bytes) g_sound_output_lead_bytes=maximum_lead;
    g_sound_output_write_cursor=0;
    FT_DS_METHOD(g_sound_primary_buffer,FT_DSB_SLOT_PLAY,FtDsPlayProc)(g_sound_primary_buffer,0,0,FT_DSBPLAY_LOOPING);
    g_sound_playback_started=1; g_sound_output_initialized=1;
    return 1;
failure:
    return 0;
}


/* Owned storage retained from the integrated routine sources.
 * This functional ownership does not establish the original object boundary. */
/* Origine : 0x004BAD40 g_FtSoundPlaybackStarted. */
long g_sound_playback_started = 0;

/* Origine : 0x00520418 g_FtSoundOutputLeadBytes. */
long g_sound_output_lead_bytes;

/* Origine : 0x005C5404 g_FtSoundBackendValueByOffset5C5404. */
unsigned long g_sound_unused_backend_value;

/* Origine : 0x004BAD44 g_FtSoundOutputInitialized. */
long g_sound_output_initialized = 0;

/* Origine : 0x0052041C g_FtObservedAbsoluteData_0052041C. */
FtSoundLockGuard g_sound_lock_guard;

/* Origine : 0x00520424 g_FtSoundLockedRegion1Address. */
void *g_sound_locked_region1_address;

/* Origine : 0x00520428 g_FtSoundLockedRegion2Address. */
void *g_sound_locked_region2_address;

/* Origine : 0x0052042C g_FtSoundOutputBufferSelector. */
long g_sound_output_buffer_selector;

/* Origine : 0x00520430 g_FtObservedAbsoluteData_00520430. */
long g_sound_lock_result;

/* Origine : 0x00520434 g_FtSoundOutputWriteCursor. */
long g_sound_output_write_cursor;

/* Origine : 0x00520438 g_FtObservedAbsoluteData_00520438. */
long g_sound_play_cursor;

/* Origine : 0x0052043C g_FtSoundLockedRegion1Size. */
uint32_t g_sound_locked_region1_size;

/* Origine : 0x00520440 g_FtSoundLockedRegion2Size. */
uint32_t g_sound_locked_region2_size;

/* Origine : 0x00520444 g_FtSoundOutputBytesPerFrame. */
unsigned long g_sound_output_bytes_per_frame;

/* Origine : 0x00520448 g_FtSoundOutputBufferSize. */
long g_sound_output_buffer_size;

/* Origine : 0x005C5410 g_FtDirectSoundOutputBufferByOffset5C5410. */
FtDirectSoundBuffer *g_sound_secondary_buffer;

/* Origine : 0x005C5420 g_FtObservedAbsoluteData_005C5420. */
FtSoundWriteRegions g_sound_write_regions;

/* Origine : 0x005C5430 g_FtDirectSoundOutputBufferByOffset5C5430. */
FtDirectSoundBuffer *g_sound_primary_buffer;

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

/* Origine : 0x005C53E4 g_FtDirectSoundInterface. */
void *g_direct_sound_interface;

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
