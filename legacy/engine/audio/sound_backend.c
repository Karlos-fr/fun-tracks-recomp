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

typedef struct FtSoundWriteRegions {
    void *region1;
    void *region2;
    unsigned long frames1;
    unsigned long frames2;
} FtSoundWriteRegions;

typedef struct FtSoundOutputRegions {
    FtAddress32 first_data;
    FtAddress32 second_data;
    unsigned long first_sample_count;
    unsigned long second_sample_count;
} FtSoundOutputRegions;

typedef struct FtSoundMixerStatePartial {
    FtAddress32 active_voices;
    unsigned char unknown_0004[0x2804];
    unsigned long state_2808;
} FtSoundMixerStatePartial;

typedef struct FtSoundResourceSortFields {
    unsigned char unknown_00[0x58];
    unsigned long position_scale_58;
    unsigned char sample_index_shift_5c;
} FtSoundResourceSortFields;

typedef struct FtU32Box { unsigned long value; } FtU32Box;

typedef struct FtSoundVoicePlaybackResourcePartial {
    unsigned long unknown_00;
    long sample_end_04;
    long loop_start_08;
    long loop_length_0c;
} FtSoundVoicePlaybackResourcePartial;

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
#define FT_DS_METHOD(object, slot, type) ((type)(*(FtCodePtr32 **)(object))[slot])

extern FtAddress32 malloc(unsigned long size);
extern void free(void *allocation);
extern long FT_STDCALL DirectSoundCreate(void *lpGuid, void **ppDS, void *pUnkOuter);
#define FT_DS_CREATE DirectSoundCreate

extern long g_FtSoundSystemState;
extern long g_FtSoundDisabled;
extern short g_FtSoundVoiceGenerations[256];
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
/* This declaration order keeps EDX for the split count in ft_audio_initialize_sound_mixer. */
extern long g_FtSoundMixerScratchBufferAInitialized;
extern long g_FtSoundMixerScratchBufferBInitialized;
extern long g_FtSoundMixerScratchSampleCount;
extern short *g_FtSoundMixerScratchBufferA;
extern short *g_FtSoundMixerScratchBufferB;
extern short *g_FtSoundMixerScratchBufferC;
extern long g_FtSoundMixerScratchBufferCInitialized;
extern FtAddress32 g_FtSoundMixerSampleScaleTable[3];
extern FtAddress32 g_FtSoundMixerWorkspaceAllocation;
extern FtAddress32 g_FtSoundMixerAuxiliaryAllocation;
/* Keep the lock globals in this declaration order: MSVC 4.2 /O2 uses
 * it for the guard loads, multiplication and cursor comparisons. */
extern long g_FtSoundPlaybackStarted;
extern long g_FtSoundOutputInitialized;
extern long g_FtSoundOutputLeadBytes;
extern long g_FtSoundOutputWriteCursor;
extern void *g_FtSoundLockedRegion1Address;
extern void *g_FtSoundLockedRegion2Address;
extern long g_FtSoundOutputBufferSelector;
extern long g_FtSoundOutputBufferSize;
extern unsigned long g_FtSoundLockedRegion1Size;
extern unsigned long g_FtSoundLockedRegion2Size;
extern unsigned long g_FtSoundBackendConfigByOffset5C5408;
extern unsigned long g_FtSoundBackendOutputByOffset5C53FC;
extern FtDirectSoundBuffer *g_FtDirectSoundOutputBufferByOffset5C5410;
extern FtDirectSoundBuffer *g_FtDirectSoundOutputBufferByOffset5C5430;

extern unsigned long g_FtSoundBackendValueByOffset5C5404;
extern void *g_FtDirectSoundInterface;
extern unsigned long g_FtSoundOutputBytesPerFrame;
extern FtCodePtr32 g_FtImportDirectSoundCreate;
extern FtAddress32 g_FtSoundWindow;
extern unsigned long g_FtSoundBackendOutputByOffset5C53F0;
extern unsigned long g_FtSoundBackendOutputByOffset5C53F4;
extern unsigned long g_FtSoundBackendOutputByOffset5C53F8;
extern unsigned long g_FtSoundBackendOutputByOffset5C5400;

#define FT_MIXER_CONFIG_WORD_02 g_FtSoundMixerConfigWord02
#define FT_MIXER_POSITION_DIVISOR g_FtSoundMixerPositionDivisor
#define FT_MIXER_FORMAT_FLAG_0C g_FtSoundMixerFormatFlag0C
#define FT_MIXER_SCALE_ROW_COUNT g_FtSoundMixerScaleRowCount
#define FT_MIXER_CONFIG_VALUE_04 g_FtSoundMixerSampleScaleTable[1]
#define FT_MIXER_CONFIG_VALUE_14 g_FtSoundMixerConfigValue14
#define FT_MIXER_SAMPLE_BITS g_FtSoundMixerSampleBits
#define FT_MIXER_SCRATCH_SAMPLE_COUNT g_FtSoundMixerScratchSampleCount
#define FT_MIXER_SCRATCH_BUFFER_A g_FtSoundMixerScratchBufferA
#define FT_MIXER_SCRATCH_BUFFER_B g_FtSoundMixerScratchBufferB
#define FT_MIXER_SCRATCH_BUFFER_C g_FtSoundMixerScratchBufferC
#define FT_MIXER_SCRATCH_A_INITIALIZED g_FtSoundMixerScratchBufferAInitialized
#define FT_MIXER_SCRATCH_B_INITIALIZED g_FtSoundMixerScratchBufferBInitialized
#define FT_MIXER_SCRATCH_C_INITIALIZED g_FtSoundMixerScratchBufferCInitialized
#define FT_MIXER_WORKSPACE_ALLOCATION g_FtSoundMixerWorkspaceAllocation
#define FT_MIXER_SAMPLE_SCALE_TABLE g_FtSoundMixerSampleScaleTable[0]
#define FT_MIXER_AUXILIARY_ALLOCATION g_FtSoundMixerAuxiliaryAllocation
/* Narrow views preserve the original separate configuration reads
 * and signed divisor reload; they do not change the external storage types. */
#define FT_MIXER_CONFIG_00 (*(short *)&g_FtSoundMixerConfigByOffset5C5440)
#define FT_MIXER_CONFIG_02 (*(short *)&g_FtSoundMixerConfigByOffset5C5442)
#define FT_MIXER_CONFIG_04 (*(unsigned long *)&g_FtSoundMixerConfigByOffset5C5444)
#define FT_MIXER_CONFIG_08 (*(unsigned long *)&g_FtSoundMixerConfigByOffset5C5448)
#define FT_MIXER_CONFIG_0C (*(unsigned long *)&g_FtSoundMixerConfigByOffset5C544C)
#define FT_MIXER_CONFIG_10 (*(unsigned long *)&g_FtSoundMixerConfigByOffset5C5450)
#define FT_MIXER_CONFIG_14 (*(unsigned long *)&g_FtSoundMixerConfigByOffset5C5454)
#define FT_SOUND_MIXER_STATE_520400 g_FtSoundMixerSampleScaleTable[2]
#define FT_SOUND_MIXER_SCALE_ROW_COUNT g_FtSoundMixerScaleRowCount
#define FT_SOUND_MIXER_SAMPLE_SCALE_TABLE g_FtSoundMixerSampleScaleTable[0]
#define FT_SOUND_MIXER_AUXILIARY_ALLOCATION g_FtSoundMixerAuxiliaryAllocation
#define FT_SOUND_MIXER_WORKSPACE_ALLOCATION g_FtSoundMixerWorkspaceAllocation
#define FT_SOUND_SYSTEM_STATE g_FtSoundSystemState
#define FT_SOUND_DISABLED g_FtSoundDisabled
#define FT_SOUND_VOICE_GENERATIONS g_FtSoundVoiceGenerations
#define FT_SCRATCH_SAMPLE_COUNT g_FtSoundMixerScratchSampleCount
#define FT_SCRATCH_BUFFER_A g_FtSoundMixerScratchBufferA
#define FT_SCRATCH_BUFFER_B g_FtSoundMixerScratchBufferB
#define FT_SCRATCH_BUFFER_C g_FtSoundMixerScratchBufferC
#define FT_SCRATCH_BUFFER_A_INITIALIZED g_FtSoundMixerScratchBufferAInitialized
#define FT_SCRATCH_BUFFER_B_INITIALIZED g_FtSoundMixerScratchBufferBInitialized
#define FT_SCRATCH_BUFFER_C_INITIALIZED g_FtSoundMixerScratchBufferCInitialized
#define FT_BUFFER_LOST ((long)0x88780096UL)
#define FT_SOUND_OUTPUT_INITIALIZED g_FtSoundOutputInitialized
#define FT_SOUND_LOCKED_REGION_1 g_FtSoundLockedRegion1Address
#define FT_SOUND_LOCKED_REGION_1_SIZE g_FtSoundLockedRegion1Size
#define FT_SOUND_OUTPUT_BUFFER_SELECTOR g_FtSoundOutputBufferSelector
#define FT_SOUND_OUTPUT_WRITE_CURSOR g_FtSoundOutputWriteCursor
#define FT_SOUND_LOCKED_REGION_2 g_FtSoundLockedRegion2Address
#define FT_SOUND_LOCKED_REGION_2_SIZE g_FtSoundLockedRegion2Size
#define FT_SOUND_OUTPUT_BYTES_PER_FRAME g_FtSoundOutputBytesPerFrame
#define FT_SOUND_OUTPUT_BUFFER_SIZE g_FtSoundOutputBufferSize
#define FT_DIRECT_SOUND_OUTPUT_BUFFER_0 g_FtDirectSoundOutputBufferByOffset5C5410
#define FT_DIRECT_SOUND_OUTPUT_BUFFER_1 g_FtDirectSoundOutputBufferByOffset5C5430
#define FT_SOUND_OUTPUT_FRAME_COUNT g_FtSoundBackendOutputByOffset5C53FC

extern void ft_audio_build_sound_mixer_sample_scale_table(long step);
extern long ft_audio_collect_finished_sound_voices(FtActiveSoundVoicePoolState *mixer);
extern long ft_audio_sort_active_sound_voices(FtSoundMixerStatePartial *mixer);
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

    if (FT_MIXER_CONFIG_00 < 2 || FT_MIXER_CONFIG_00 > 256)
        return 0;

    FT_MIXER_SCALE_ROW_COUNT = FT_MIXER_CONFIG_00;
    FT_MIXER_CONFIG_WORD_02 = FT_MIXER_CONFIG_02;
    FT_MIXER_SAMPLE_BITS = FT_MIXER_CONFIG_08;
    FT_MIXER_FORMAT_FLAG_0C = (unsigned char)FT_MIXER_CONFIG_0C;
    ((FtU32Box *)&FT_MIXER_CONFIG_VALUE_04)->value = FT_MIXER_CONFIG_04;
    FT_MIXER_CONFIG_VALUE_14 = FT_MIXER_CONFIG_14;

    FT_MIXER_SCRATCH_SAMPLE_COUNT = (long)FT_MIXER_CONFIG_10;
    FT_MIXER_POSITION_DIVISOR =
        ((long)((FtU32Box *)&FT_MIXER_CONFIG_VALUE_04)->value << 8) /
        (long)FT_MIXER_CONFIG_10;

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
    FtSoundMixerStatePartial *mixer)
{
    FT_SOUND_MIXER_STATE_520400 = mixer->state_2808;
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

    table = (short *)(uintptr_t)g_FtSoundMixerSampleScaleTable[0];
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
    center_samples = (short *)((char *)g_FtSoundMixerScratchBufferA + sample_offset);
    left_samples = (short *)((char *)g_FtSoundMixerScratchBufferB + sample_offset);
    right_samples = (short *)((char *)g_FtSoundMixerScratchBufferC + sample_offset);
    active_mask = (((((unsigned long)g_FtSoundMixerScratchBufferAInitialized << 1) |
                     (unsigned long)g_FtSoundMixerScratchBufferBInitialized) << 1) |
                   (unsigned long)g_FtSoundMixerScratchBufferCInitialized) ^ 7;

    if (g_FtSoundMixerSampleBits == 16 && g_FtSoundMixerFormatFlag0C == 1 && g_FtSoundMixerConfigValue14 == 0) {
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
    if (g_FtSoundMixerSampleBits == 16 && g_FtSoundMixerFormatFlag0C == 1 && g_FtSoundMixerConfigValue14 == 1) {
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
    if (g_FtSoundMixerSampleBits == 16 && g_FtSoundMixerFormatFlag0C == 0 && g_FtSoundMixerConfigValue14 == 0) {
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
    if (g_FtSoundMixerSampleBits == 16 && g_FtSoundMixerFormatFlag0C == 0 && g_FtSoundMixerConfigValue14 == 1) {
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
    } else if (g_FtSoundMixerSampleBits == 8 && g_FtSoundMixerFormatFlag0C == 1 && g_FtSoundMixerConfigValue14 == 0) {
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
    } else if (g_FtSoundMixerSampleBits == 8 && g_FtSoundMixerFormatFlag0C == 1 && g_FtSoundMixerConfigValue14 == 1) {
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
    } else if (g_FtSoundMixerSampleBits == 8 && g_FtSoundMixerFormatFlag0C == 0 && g_FtSoundMixerConfigValue14 == 0) {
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
    } else if (g_FtSoundMixerSampleBits == 8 && g_FtSoundMixerFormatFlag0C == 0 && g_FtSoundMixerConfigValue14 == 1) {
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
    FtSoundVoicePlaybackResourcePartial *resource;
    long prepared_count;

    prepared_count = 0;

    while (prepared_count < FT_SOUND_MIXER_SCALE_ROW_COUNT) {
        if (FT_CURRENT_VOICE == 0) {
            return 1;
        }

        if (FT_CURRENT_VOICE->field_10 != 0) {
            resource = (FtSoundVoicePlaybackResourcePartial *)(uintptr_t)
                FT_CURRENT_VOICE->resource_00;
            if (resource->sample_end_04 > (long)FT_CURRENT_VOICE->field_04) {
                ft_audio_mix_sound_voice_samples(
                    (FtAddress32)(uintptr_t)FT_CURRENT_VOICE,
                    (FtAddress32)(uintptr_t)g_FtSoundMixerScratchBufferA,
                    (unsigned long)g_FtSoundMixerScratchSampleCount,
                    (FtAddress32)(uintptr_t)g_FtSoundMixerSampleScaleTable);
                g_FtSoundMixerScratchBufferAInitialized = 0;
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
            (unsigned long)g_FtSoundMixerPositionDivisor);

        resource = (FtSoundVoicePlaybackResourcePartial *)(uintptr_t)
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
long ft_audio_sort_active_sound_voices(FtSoundMixerStatePartial *mixer)
{
    FtActiveSoundVoicePartial *temporary_voice;
    long voice_count;
    FtActiveSoundVoicePartial *voice;
    unsigned char *sample_address;
    FtSoundResourceSortFields *resource;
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
        resource = (FtSoundResourceSortFields *)(uintptr_t)voice->resource_00;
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

    if (g_FtSoundOutputInitialized != 1) {
        return 0;
    }

    if (g_FtSoundOutputBufferSelector == 1) {
        g_FtDirectSoundOutputBufferByOffset5C5430->vtable->stop_48(
            g_FtDirectSoundOutputBufferByOffset5C5430);
        g_FtSoundPlaybackStarted = 0;
        if (g_FtDirectSoundOutputBufferByOffset5C5430->vtable->lock_2c(
                g_FtDirectSoundOutputBufferByOffset5C5430,
                0,
                (unsigned int)g_FtSoundOutputBufferSize,
                &g_FtSoundLockedRegion1Address,
                &g_FtSoundLockedRegion1Size,
                &g_FtSoundLockedRegion2Address,
                &g_FtSoundLockedRegion2Size,
                0) != 0) {
            return 0;
        }

        index = 0;
        while (index < g_FtSoundOutputBufferSize) {
            ((unsigned char *)g_FtSoundLockedRegion1Address)[index] = 0;
            ++index;
        }

        g_FtDirectSoundOutputBufferByOffset5C5430->vtable->unlock_4c(
            g_FtDirectSoundOutputBufferByOffset5C5430,
            g_FtSoundLockedRegion1Address,
            g_FtSoundLockedRegion1Size,
            g_FtSoundLockedRegion2Address,
            g_FtSoundLockedRegion2Size);
        return 0;
    }

    g_FtDirectSoundOutputBufferByOffset5C5410->vtable->stop_48(
        g_FtDirectSoundOutputBufferByOffset5C5410);
    g_FtSoundPlaybackStarted = 0;
    if (g_FtDirectSoundOutputBufferByOffset5C5410->vtable->lock_2c(
            g_FtDirectSoundOutputBufferByOffset5C5410,
            0,
            (unsigned int)g_FtSoundOutputBufferSize,
            &g_FtSoundLockedRegion1Address,
            &g_FtSoundLockedRegion1Size,
            &g_FtSoundLockedRegion2Address,
            &g_FtSoundLockedRegion2Size,
            0) != 0) {
        return 0;
    }

    index = 0;
    while (index < g_FtSoundOutputBufferSize) {
        ((unsigned char *)g_FtSoundLockedRegion1Address)[index] = 0;
        ++index;
    }

    g_FtDirectSoundOutputBufferByOffset5C5410->vtable->unlock_4c(
        g_FtDirectSoundOutputBufferByOffset5C5410,
        g_FtSoundLockedRegion1Address,
        g_FtSoundLockedRegion1Size,
        g_FtSoundLockedRegion2Address,
        g_FtSoundLockedRegion2Size);
    return 0;
}


/* Signed word view preserves the original denominator reload after the
 * pointer stores. The unsigned byte counts still select unsigned DIV.
 * A cached value or local pointer changes MSVC 4.2 scheduling; storage stays
 * in its existing owner with its existing unsigned declaration. */
#define FT_SOUND_LOCK_BYTES_PER_FRAME (*(long *)&g_FtSoundOutputBytesPerFrame)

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
    if (g_FtSoundOutputInitialized != 1) {
        return 0;
    }
    if (g_FtSoundOutputBufferSelector == 1) {
        if (g_FtSoundPlaybackStarted == 0) {
            (void)g_FtDirectSoundOutputBufferByOffset5C5430->vtable->play_30(g_FtDirectSoundOutputBufferByOffset5C5430, 0, 0, 1);
            g_FtSoundPlaybackStarted = 1;
        }
        (void)g_FtDirectSoundOutputBufferByOffset5C5430->vtable->get_position_10(
            g_FtDirectSoundOutputBufferByOffset5C5430, &(g_FtObservedAbsoluteData_00520438), &(*(long *)(g_FtObservedAbsoluteData_0052041C + 0x4)));
        (*(long *)(g_FtObservedAbsoluteData_0052041C + 0x4)) = (long)((unsigned long)(g_FtObservedAbsoluteData_00520438) + (unsigned long)g_FtSoundOutputLeadBytes);
        if ((*(long *)(g_FtObservedAbsoluteData_0052041C + 0x4)) >= g_FtSoundOutputBufferSize) {
            (*(long *)(g_FtObservedAbsoluteData_0052041C + 0x4)) -= g_FtSoundOutputBufferSize;
        }
        byte_count = g_FtSoundBackendOutputByOffset5C53FC * FT_SOUND_LOCK_BYTES_PER_FRAME;
        (*(long *)g_FtObservedAbsoluteData_0052041C) = (long)((unsigned long)(*(long *)(g_FtObservedAbsoluteData_0052041C + 0x4)) + byte_count);
        if ((*(long *)g_FtObservedAbsoluteData_0052041C) >= g_FtSoundOutputBufferSize) {
            (*(long *)g_FtObservedAbsoluteData_0052041C) -= g_FtSoundOutputBufferSize;
            if (g_FtSoundOutputWriteCursor < (*(long *)g_FtObservedAbsoluteData_0052041C) ||
                g_FtSoundOutputWriteCursor >= (*(long *)(g_FtObservedAbsoluteData_0052041C + 0x4))) {
                return 0;
            }
        } else {
            if (g_FtSoundOutputWriteCursor < (*(long *)g_FtObservedAbsoluteData_0052041C) &&
                g_FtSoundOutputWriteCursor >= (*(long *)(g_FtObservedAbsoluteData_0052041C + 0x4))) {
                return 0;
            }
        }
        (g_FtObservedAbsoluteData_00520430) = g_FtDirectSoundOutputBufferByOffset5C5430->vtable->lock_2c(
            g_FtDirectSoundOutputBufferByOffset5C5430, (unsigned long)g_FtSoundOutputWriteCursor, byte_count,
            &g_FtSoundLockedRegion1Address, &g_FtSoundLockedRegion1Size, &g_FtSoundLockedRegion2Address, &g_FtSoundLockedRegion2Size, 0);
        if ((g_FtObservedAbsoluteData_00520430) == FT_BUFFER_LOST) {
            (void)g_FtDirectSoundOutputBufferByOffset5C5430->vtable->restore_50(g_FtDirectSoundOutputBufferByOffset5C5430);
            (void)g_FtDirectSoundOutputBufferByOffset5C5430->vtable->play_30(g_FtDirectSoundOutputBufferByOffset5C5430, 0, 0, 1);
            return 0;
        }
        if ((g_FtObservedAbsoluteData_00520430) != 0) {
            return 0;
        }
        (*(FtSoundWriteRegions *)g_FtObservedAbsoluteData_005C5420).region1 = g_FtSoundLockedRegion1Address;
        (*(FtSoundWriteRegions *)g_FtObservedAbsoluteData_005C5420).region2 = g_FtSoundLockedRegion2Address;
        (*(FtSoundWriteRegions *)g_FtObservedAbsoluteData_005C5420).frames1 = g_FtSoundLockedRegion1Size / FT_SOUND_LOCK_BYTES_PER_FRAME;
        (*(FtSoundWriteRegions *)g_FtObservedAbsoluteData_005C5420).frames2 = g_FtSoundLockedRegion2Size / FT_SOUND_LOCK_BYTES_PER_FRAME;
        return &(*(FtSoundWriteRegions *)g_FtObservedAbsoluteData_005C5420);
    }

    if (g_FtSoundPlaybackStarted == 0) {
        (void)g_FtDirectSoundOutputBufferByOffset5C5410->vtable->play_30(g_FtDirectSoundOutputBufferByOffset5C5410, 0, 0, 1);
        g_FtSoundPlaybackStarted = 1;
    }
    (void)g_FtDirectSoundOutputBufferByOffset5C5410->vtable->get_position_10(
        g_FtDirectSoundOutputBufferByOffset5C5410, &(g_FtObservedAbsoluteData_00520438), &(*(long *)(g_FtObservedAbsoluteData_0052041C + 0x4)));
    (*(long *)(g_FtObservedAbsoluteData_0052041C + 0x4)) = (long)((unsigned long)(g_FtObservedAbsoluteData_00520438) + (unsigned long)g_FtSoundOutputLeadBytes);
    if ((*(long *)(g_FtObservedAbsoluteData_0052041C + 0x4)) >= g_FtSoundOutputBufferSize) {
        (*(long *)(g_FtObservedAbsoluteData_0052041C + 0x4)) -= g_FtSoundOutputBufferSize;
    }
    byte_count = g_FtSoundBackendOutputByOffset5C53FC * FT_SOUND_LOCK_BYTES_PER_FRAME;
    (*(long *)g_FtObservedAbsoluteData_0052041C) = (long)((unsigned long)(*(long *)(g_FtObservedAbsoluteData_0052041C + 0x4)) + byte_count);
    if ((*(long *)g_FtObservedAbsoluteData_0052041C) >= g_FtSoundOutputBufferSize) {
        (*(long *)g_FtObservedAbsoluteData_0052041C) -= g_FtSoundOutputBufferSize;
        if (g_FtSoundOutputWriteCursor < (*(long *)g_FtObservedAbsoluteData_0052041C) ||
            g_FtSoundOutputWriteCursor >= (*(long *)(g_FtObservedAbsoluteData_0052041C + 0x4))) {
            return 0;
        }
    } else {
        if (g_FtSoundOutputWriteCursor < (*(long *)g_FtObservedAbsoluteData_0052041C) &&
            g_FtSoundOutputWriteCursor >= (*(long *)(g_FtObservedAbsoluteData_0052041C + 0x4))) {
            return 0;
        }
    }
    (g_FtObservedAbsoluteData_00520430) = g_FtDirectSoundOutputBufferByOffset5C5410->vtable->lock_2c(
        g_FtDirectSoundOutputBufferByOffset5C5410, (unsigned long)g_FtSoundOutputWriteCursor, byte_count,
        &g_FtSoundLockedRegion1Address, &g_FtSoundLockedRegion1Size, &g_FtSoundLockedRegion2Address, &g_FtSoundLockedRegion2Size, 0);
    if ((g_FtObservedAbsoluteData_00520430) == FT_BUFFER_LOST) {
        (void)g_FtDirectSoundOutputBufferByOffset5C5410->vtable->restore_50(g_FtDirectSoundOutputBufferByOffset5C5410);
        (void)g_FtDirectSoundOutputBufferByOffset5C5410->vtable->play_30(g_FtDirectSoundOutputBufferByOffset5C5410, 0, 0, 1);
        return 0;
    }
    if ((g_FtObservedAbsoluteData_00520430) != 0) {
        return 0;
    }
    (*(FtSoundWriteRegions *)g_FtObservedAbsoluteData_005C5420).region1 = g_FtSoundLockedRegion1Address;
    (*(FtSoundWriteRegions *)g_FtObservedAbsoluteData_005C5420).region2 = g_FtSoundLockedRegion2Address;
    (*(FtSoundWriteRegions *)g_FtObservedAbsoluteData_005C5420).frames1 = g_FtSoundLockedRegion1Size / FT_SOUND_LOCK_BYTES_PER_FRAME;
    (*(FtSoundWriteRegions *)g_FtObservedAbsoluteData_005C5420).frames2 = g_FtSoundLockedRegion2Size / FT_SOUND_LOCK_BYTES_PER_FRAME;
    return &(*(FtSoundWriteRegions *)g_FtObservedAbsoluteData_005C5420);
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
    if (g_FtSoundOutputInitialized != 1)
        return 0;

    g_FtSoundOutputInitialized = 0;
    if (g_FtDirectSoundInterface != 0) {
        if (g_FtDirectSoundOutputBufferByOffset5C5410 != 0) {
            FtReleaseComInterface(
                g_FtDirectSoundOutputBufferByOffset5C5410);
            g_FtDirectSoundOutputBufferByOffset5C5410 = 0;
        }
        if (g_FtDirectSoundOutputBufferByOffset5C5430 != 0) {
            FtReleaseComInterface(
                g_FtDirectSoundOutputBufferByOffset5C5430);
            g_FtDirectSoundOutputBufferByOffset5C5430 = 0;
        }
        FtReleaseComInterface(g_FtDirectSoundInterface);
        g_FtDirectSoundInterface = 0;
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
    struct { unsigned long frames; unsigned short alignment; } cadence;
    struct FtDsBufferDesc desc;
    /* Keep the three format tables contiguous in the original stack order. */
    struct { long channels[6],rates[6],bits[6]; } options={{1,2,1,1,2,2},{22050,22050,44100,22050,22050,44100},{16,16,16,8,8,8}};
    struct FtDsBufferCaps buffer_caps;
    struct FtDsCaps caps;
    long i, result, maximum_lead;
    unsigned long average;

    /* Device creation and cooperative level negotiation. */
    if (g_FtSoundOutputInitialized==1) goto failure;
    g_FtSoundBackendValueByOffset5C5404=4;
    g_FtDirectSoundOutputBufferByOffset5C5430=0;
    g_FtDirectSoundOutputBufferByOffset5C5410=0;
    g_FtSoundOutputBufferSelector=0;
    g_FtSoundOutputInitialized=0;
    if (FT_DS_CREATE(0,&g_FtDirectSoundInterface,0)!=0) goto failure;
    if (FT_DS_METHOD(g_FtDirectSoundInterface,6,FtDsCooperateProc)(g_FtDirectSoundInterface,g_FtSoundWindow,4)!=0) {
        if (FT_DS_METHOD(g_FtDirectSoundInterface,6,FtDsCooperateProc)(g_FtDirectSoundInterface,g_FtSoundWindow,3)!=0) goto failure;
        memset(&desc,0,sizeof(desc));
        desc.size=20; desc.flags=1; desc.bytes=0; desc.format=0;
        if (FT_DS_METHOD(g_FtDirectSoundInterface,3,FtDsCreateBufferProc)(g_FtDirectSoundInterface,&desc,&g_FtDirectSoundOutputBufferByOffset5C5430,0)!=0) goto failure;

        // W12 PHASE: secondary_format_negotiation BEGIN
        for (i=0;i<6;++i) {
            long sample_rate;
            long sample_bits;

            memset(&format,0,sizeof(format));
            format.tag=1; format.channels=(unsigned short)options.channels[i];
            format.bits=(unsigned short)(sample_bits=options.bits[i]); format.sample_rate=(sample_rate=options.rates[i]);
            cadence.alignment=(unsigned short)(options.bits[i]*options.channels[i]/8);
            format.block_align=cadence.alignment;
            g_FtSoundOutputBytesPerFrame=cadence.alignment;
            cadence.frames=(unsigned long)sample_rate/100;
            average=cadence.alignment*sample_rate; format.average_bytes=average;
            result=FT_DS_METHOD(g_FtDirectSoundOutputBufferByOffset5C5430,14,FtDsFormatProc)(g_FtDirectSoundOutputBufferByOffset5C5430,&format);
            g_FtSoundBackendOutputByOffset5C53F0=sample_rate;
            g_FtSoundBackendOutputByOffset5C53F4=sample_bits;
            g_FtSoundBackendOutputByOffset5C53F8=options.channels[i]-1;
            g_FtSoundBackendOutputByOffset5C5400=sample_bits/8-1;
            if (result==0) {
                memset(&format,0,sizeof(format));
                format.channels=(unsigned short)options.channels[i]; format.block_align=cadence.alignment;
                format.bits=(unsigned short)options.bits[i]; format.sample_rate=sample_rate; format.average_bytes=average;
                memset(&desc,0,sizeof(desc));
                g_FtSoundOutputBufferSize=average;
                desc.size=20; desc.flags=0xe8; desc.bytes=average; desc.format=&format; format.tag=1;
                result=FT_DS_METHOD(g_FtDirectSoundInterface,3,FtDsCreateBufferProc)(g_FtDirectSoundInterface,&desc,&g_FtDirectSoundOutputBufferByOffset5C5410,0);
                if (result!=0) goto failure;
                i=6;
            }
        }
        if (result!=0) goto failure;

        // W12 PHASE: secondary_format_negotiation END

        /* Secondary capacity, lead distance, and playback. */
        g_FtSoundBackendOutputByOffset5C53FC=cadence.frames;
        buffer_caps.size=20;
        if (FT_DS_METHOD(g_FtDirectSoundOutputBufferByOffset5C5410,3,FtDsBufferCapsProc)(g_FtDirectSoundOutputBufferByOffset5C5410,&buffer_caps)!=0) goto failure;
        g_FtSoundOutputBufferSize=buffer_caps.bytes;
        g_FtSoundOutputLeadBytes=(g_FtSoundBackendConfigByOffset5C5408+27)*cadence.frames*g_FtSoundOutputBytesPerFrame;
        memset(&caps,0,sizeof(caps)); caps.words[0]=96;
        if (FT_DS_METHOD(g_FtDirectSoundInterface,4,FtDsCapsProc)(g_FtDirectSoundInterface,&caps)==0 && !(caps.words[1]&0x20))
            g_FtSoundOutputLeadBytes=(g_FtSoundBackendConfigByOffset5C5408+2)*cadence.frames*g_FtSoundOutputBytesPerFrame;
        maximum_lead=g_FtSoundOutputBufferSize-cadence.frames*g_FtSoundOutputBytesPerFrame;
        if (maximum_lead<g_FtSoundOutputLeadBytes) g_FtSoundOutputLeadBytes=maximum_lead;
        g_FtSoundOutputWriteCursor=0;
        FT_DS_METHOD(g_FtDirectSoundOutputBufferByOffset5C5430,12,FtDsPlayProc)(g_FtDirectSoundOutputBufferByOffset5C5430,0,0,1);
        FT_DS_METHOD(g_FtDirectSoundOutputBufferByOffset5C5410,12,FtDsPlayProc)(g_FtDirectSoundOutputBufferByOffset5C5410,0,0,1);
        g_FtSoundPlaybackStarted=1; g_FtSoundOutputInitialized=1;
        return 1;
    }

    // W12 PHASE: primary_format_negotiation BEGIN
    g_FtSoundOutputBufferSelector=1;
    memset(&desc,0,sizeof(desc)); desc.size=20; desc.flags=1; desc.bytes=0; desc.format=0;
    if (FT_DS_METHOD(g_FtDirectSoundInterface,3,FtDsCreateBufferProc)(g_FtDirectSoundInterface,&desc,&g_FtDirectSoundOutputBufferByOffset5C5430,0)!=0) goto failure;
    for(i=0;i<6;++i) {
        long channel_count;
        long sample_bits;
        /* This unsigned view preserves the original field rereads and the
         * table reload after SetFormat; an ordinary value cast is folded. */
        unsigned long sample_rate=*(unsigned long *)&options.rates[i];
        memset(&format,0,sizeof(format));
        format.tag=1;
        format.channels=(unsigned short)(channel_count=options.channels[i]);
        format.sample_rate=sample_rate;
        format.bits=(unsigned short)(sample_bits=options.bits[i]);
        format.block_align=(unsigned short)(sample_bits*channel_count/8);
        g_FtSoundOutputBytesPerFrame=format.block_align;
        cadence.frames=format.sample_rate/100;
        format.average_bytes=format.sample_rate*format.block_align;
        result=FT_DS_METHOD(g_FtDirectSoundOutputBufferByOffset5C5430,14,FtDsFormatProc)(g_FtDirectSoundOutputBufferByOffset5C5430,&format);
        g_FtSoundBackendOutputByOffset5C53F0=options.rates[i];
        g_FtSoundBackendOutputByOffset5C53F8=channel_count-1;
        g_FtSoundBackendOutputByOffset5C53F4=sample_bits;
        g_FtSoundBackendOutputByOffset5C5400=sample_bits/8-1;
        if(result==0) i=6;
    }
    if(result!=0) goto failure;

    // W12 PHASE: primary_format_negotiation END

    /* Primary capacity, lead distance, and playback. */
    buffer_caps.size=20;
    if(FT_DS_METHOD(g_FtDirectSoundOutputBufferByOffset5C5430,3,FtDsBufferCapsProc)(g_FtDirectSoundOutputBufferByOffset5C5430,&buffer_caps)!=0) goto failure;
    g_FtSoundBackendOutputByOffset5C53FC=cadence.frames;
    g_FtSoundOutputBufferSize=buffer_caps.bytes;
    g_FtSoundOutputLeadBytes=g_FtSoundBackendConfigByOffset5C5408*cadence.frames*g_FtSoundOutputBytesPerFrame;
    /* Preserve the distinct signed read used by the capacity calculation;
     * a value cast lets MSVC merge the two original frame-size products. */
    cadence.frames*=*(long *)&g_FtSoundOutputBytesPerFrame;
    maximum_lead=g_FtSoundOutputBufferSize-cadence.frames;
    if(maximum_lead<g_FtSoundOutputLeadBytes) g_FtSoundOutputLeadBytes=maximum_lead;
    g_FtSoundOutputWriteCursor=0;
    FT_DS_METHOD(g_FtDirectSoundOutputBufferByOffset5C5430,12,FtDsPlayProc)(g_FtDirectSoundOutputBufferByOffset5C5430,0,0,1);
    g_FtSoundPlaybackStarted=1; g_FtSoundOutputInitialized=1;
    return 1;
failure:
    return 0;
}


/* Owned storage retained from the integrated routine sources.
 * This functional ownership does not establish the original object boundary. */
// GLOBAL: FUNWIN 0x004BAD40
long g_FtSoundPlaybackStarted = 0;

// GLOBAL: FUNWIN 0x00520418
long g_FtSoundOutputLeadBytes;

// GLOBAL: FUNWIN 0x005C5404
unsigned long g_FtSoundBackendValueByOffset5C5404;

// GLOBAL: FUNWIN 0x004BAD44
long g_FtSoundOutputInitialized = 0;

// GLOBAL: FUNWIN 0x0052041C
uint8_t g_FtObservedAbsoluteData_0052041C[8];

// GLOBAL: FUNWIN 0x00520424
void *g_FtSoundLockedRegion1Address;

// GLOBAL: FUNWIN 0x00520428
void *g_FtSoundLockedRegion2Address;

// GLOBAL: FUNWIN 0x0052042C
long g_FtSoundOutputBufferSelector;

// GLOBAL: FUNWIN 0x00520430
long g_FtObservedAbsoluteData_00520430;

// GLOBAL: FUNWIN 0x00520434
long g_FtSoundOutputWriteCursor;

// GLOBAL: FUNWIN 0x00520438
long g_FtObservedAbsoluteData_00520438;

// GLOBAL: FUNWIN 0x0052043C
uint32_t g_FtSoundLockedRegion1Size;

// GLOBAL: FUNWIN 0x00520440
uint32_t g_FtSoundLockedRegion2Size;

// GLOBAL: FUNWIN 0x00520444
unsigned long g_FtSoundOutputBytesPerFrame;

// GLOBAL: FUNWIN 0x00520448
long g_FtSoundOutputBufferSize;

// GLOBAL: FUNWIN 0x005C5410
FtDirectSoundBuffer *g_FtDirectSoundOutputBufferByOffset5C5410;

// GLOBAL: FUNWIN 0x005C5420
uint8_t g_FtObservedAbsoluteData_005C5420[16];

// GLOBAL: FUNWIN 0x005C5430
FtDirectSoundBuffer *g_FtDirectSoundOutputBufferByOffset5C5430;

// GLOBAL: FUNWIN 0x005C53F0
unsigned long g_FtSoundBackendOutputByOffset5C53F0;

// GLOBAL: FUNWIN 0x005C53F4
unsigned long g_FtSoundBackendOutputByOffset5C53F4;

// GLOBAL: FUNWIN 0x005C53F8
unsigned long g_FtSoundBackendOutputByOffset5C53F8;

// GLOBAL: FUNWIN 0x005C53FC
unsigned long g_FtSoundBackendOutputByOffset5C53FC;

// GLOBAL: FUNWIN 0x005C5400
unsigned long g_FtSoundBackendOutputByOffset5C5400;

// GLOBAL: FUNWIN 0x005C53E4
void *g_FtDirectSoundInterface;

// GLOBAL: FUNWIN 0x005203D0
long g_FtSoundMixerScratchBufferBInitialized;

// GLOBAL: FUNWIN 0x005203D4
long g_FtSoundMixerScratchSampleCount;

// GLOBAL: FUNWIN 0x005203D8
int32_t g_FtSoundMixerConfigWord02;

// GLOBAL: FUNWIN 0x005203DC
short *g_FtSoundMixerScratchBufferA;

// GLOBAL: FUNWIN 0x005203E0
short *g_FtSoundMixerScratchBufferC;

// GLOBAL: FUNWIN 0x005203E4
FtAddress32 g_FtSoundMixerWorkspaceAllocation;

// GLOBAL: FUNWIN 0x005203E8
int32_t g_FtSoundMixerPositionDivisor;

// GLOBAL: FUNWIN 0x005203EC
long g_FtSoundMixerScratchBufferCInitialized;

// GLOBAL: FUNWIN 0x00520404
uint32_t g_FtSoundMixerConfigValue14;

// GLOBAL: FUNWIN 0x00520408
uint32_t g_FtSoundMixerSampleBits;

// GLOBAL: FUNWIN 0x0052040C
FtAddress32 g_FtSoundMixerAuxiliaryAllocation;

// GLOBAL: FUNWIN 0x00520410
long g_FtSoundMixerScratchBufferAInitialized;

// GLOBAL: FUNWIN 0x00520414
short *g_FtSoundMixerScratchBufferB;

// GLOBAL: FUNWIN 0x005203F0
uint8_t g_FtSoundMixerFormatFlag0C;

// GLOBAL: FUNWIN 0x005203F4
int32_t g_FtSoundMixerScaleRowCount;

/* Mixer block read by the voice kernel through one pointer: sample scale
 * table, output rate (the kernel divides by it), mixer state. The block
 * keeps the name of its first word. */
// GLOBAL: FUNWIN 0x005203F8
FtAddress32 g_FtSoundMixerSampleScaleTable[3];

/* Unread zero bytes closing the file's data. */
// GLOBAL: FUNWIN 0x004BAD48
unsigned char g_FtObservedAbsoluteData_004BAD48[16] = { 0 };
