/* Audit 2026-10-17: reconstructed bodies 0x0040FF20-0x00411CF2 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/* Functional grouping; original object boundary remains unproven. */
/* Compiled as C++ for operator new and delete (0x004695E0, 0x004695F0,
 * called by the original routines); every name keeps C linkage. */
extern "C" {

#include "application/script_player_runtime.h"

/* Field access in the renderer menu objects, whose layouts are only
 * partially known: byte offsets from a base address. */
#define FT_DWORD_AT(base, offset) (*(long *)(void *)((unsigned char *)(base) + (offset)))
#define FT_WORD_AT(base, offset) (*(short *)(void *)((unsigned char *)(base) + (offset)))
#define FT_BYTE_AT(base, offset) (*(unsigned char *)((unsigned char *)(base) + (offset)))
#define FT_ADDRESS_AT(base, offset) (*(FtAddress32 *)(void *)((unsigned char *)(base) + (offset)))
#define FT_U32(a) (*(uint32_t *)(uint32_t)(a))
#define FT_I32(a) (*(int32_t *)(uint32_t)(a))
#define FT_I16(a) (*(int16_t *)(uint32_t)(a))
/* Entry (28 bytes) at a byte offset in the current object, and its detail. */
#define FT_SCRIPT_PLAYER_ENTRY(offset) \
    ((unsigned char *)FT_ADDRESS_AT((void *)g_FtRendererCurrentObject4C5298, 16) + (offset))
#define FT_SCRIPT_PLAYER_DETAIL(offset) \
    ((unsigned char *)FT_ADDRESS_AT(FT_SCRIPT_PLAYER_ENTRY(offset), 22))

/* Defined by update_script_player_object_transforms.c (0x00492AE0). */
extern char g_FtScriptPlayerArenaName[14];

/* Origine : 0x0040FF20 InitializeScriptPlayerFromLiChunks. */
int32_t ft_app_initialize_script_player_from_li_chunks(
    FtLiChunkHeader *first_chunk,
    const uint32_t *primary_lookup_table,
    const uint32_t *secondary_lookup_values)
{
    FtLiChunkHeader *chunk;
    uint32_t *destination;
    const uint32_t *source;
    int32_t li00_count;

    li00_count = 0;
    g_FtScriptPlayerMemoryArenaIndex =
        ft_platform_create_named_memory_arena(g_FtScriptPlayerArenaName);
    if (g_FtScriptPlayerMemoryArenaIndex == -1) {
        return -1;
    }

    source = secondary_lookup_values;
    if (*source != 0u) {
        destination = g_FtLi03SecondaryLookupTable;
        do {
            if (destination >= g_FtLi03SecondaryLookupTable + 16) {
                break;
            }
            *destination++ = *source++;
        } while (*source != 0u);
    }

    chunk = first_chunk;
    if (chunk->tag != FT_LI_CHUNK_END) {
        do {
            /* Tags are compared as signed longs. */
            switch ((long)chunk->tag) {
            case FT_LI00_CHUNK:
                ++li00_count;
                ft_app_update_maximum_sixfold_li00_chunk_size(
                    (FtAddress32)(uintptr_t)chunk);
                break;
            case FT_LI01_CHUNK:
                ft_app_update_maximum_doubled_chunk_size((FtAddress32)(uintptr_t)chunk);
                break;
            case FT_LI02_CHUNK:
                ft_app_load_li02_record_table(chunk, primary_lookup_table);
                break;
            case FT_LI03_CHUNK:
                ft_app_load_li03_record_table(
                    chunk,
                    primary_lookup_table,
                    g_FtLi03SecondaryLookupTable);
                break;
            default:
                return -1;
            }
            chunk = (FtLiChunkHeader *)(
                (uint8_t *)chunk + chunk->payload_size + 8);
        } while (chunk->tag != FT_LI_CHUNK_END);
    }

    g_FtLi00QuarterScratchBuffer = ft_platform_allocate_named_memory_arena_block(
        g_FtScriptPlayerMemoryArenaIndex,
        (uint32_t)(g_FtMaxSixfoldLi00ChunkSize / 4));
    if (g_FtLi00QuarterScratchBuffer == 0u) {
        return -1;
    }
    g_FtLi00ScratchBuffer = ft_platform_allocate_named_memory_arena_block(
        g_FtScriptPlayerMemoryArenaIndex,
        (uint32_t)g_FtMaxSixfoldLi00ChunkSize);
    if (g_FtLi00ScratchBuffer == 0u) {
        return -1;
    }
    g_FtLi01ScratchBuffer = ft_platform_allocate_named_memory_arena_block(
        g_FtScriptPlayerMemoryArenaIndex,
        (uint32_t)g_FtMaxDoubledChunkSizeByOffset4C4C54);
    if (g_FtLi01ScratchBuffer == 0u) {
        return -1;
    }
    g_FtLi00RecordTable = ft_platform_allocate_named_memory_arena_block(
        g_FtScriptPlayerMemoryArenaIndex,
        (uint32_t)li00_count * 12u);
    if (g_FtLi00RecordTable == 0u) {
        return -1;
    }

    BuildLi00RecordTable(first_chunk);
    return li00_count;
}


void BuildLi00RecordTable(FtLiChunkHeader *chunk)
{
    FtLiChunkHeader *current;
    int32_t li01_word_count;
    uint8_t *li01_payload;
    int32_t record_count;

    current = chunk;
    if (current->tag == FT_LI_CHUNK_END) {
        return;
    }

    /* Each li00 chunk takes the li01 chunk that precedes it. The table
     * address is read again for each field, as in the original. */
    record_count = 0;
    do {
        switch (current->tag) {
        case FT_LI00_CHUNK:
            ((FtLi00Record *)g_FtLi00RecordTable)[record_count].li00_payload = (FtAddress32)current->payload;
            ((FtLi00Record *)g_FtLi00RecordTable)[record_count].li01_payload = (FtAddress32)li01_payload;
            ((FtLi00Record *)g_FtLi00RecordTable)[record_count].li01_word_count = li01_word_count;
            ++record_count;
            break;
        case FT_LI01_CHUNK:
            li01_word_count = current->payload_size / 4;
            li01_payload = current->payload;
            break;
        }
        current = (FtLiChunkHeader *)(
            (uint8_t *)current + current->payload_size + 8);
    } while (current->tag != FT_LI_CHUNK_END);
}



/* Origine : 0x00410130 UpdateMaximumSixfoldLi00ChunkSize. */
void ft_app_update_maximum_sixfold_li00_chunk_size(FtAddress32 chunk_address)
{
    const FtLi00ChunkHeader *chunk;
    int32_t maximum;
    int32_t required;

    chunk = (const FtLi00ChunkHeader *)(uintptr_t)chunk_address;
    maximum = g_FtMaxSixfoldLi00ChunkSize;
    required = chunk->size * 6;
    if (maximum < required) {
        g_FtMaxSixfoldLi00ChunkSize = required;
    }
}



/* Origine : 0x00410150 UpdateMaximumDoubledChunkSize. */
void ft_app_update_maximum_doubled_chunk_size(FtAddress32 chunk_address)
{
    const FtChunkHeader *chunk;
    int32_t maximum;
    int32_t required;

    chunk = (const FtChunkHeader *)(uintptr_t)chunk_address;
    maximum = g_FtMaxDoubledChunkSizeByOffset4C4C54;
    required = chunk->size * 2;
    if (maximum < required) {
        g_FtMaxDoubledChunkSizeByOffset4C4C54 = required;
    }
}



/* Origine : 0x00410170 LoadLi02RecordTable. */
int32_t ft_app_load_li02_record_table(
    const FtLiChunkHeader *chunk,
    const uint32_t *lookup_table)
{
    const uint16_t *source;
    int32_t count;
    int32_t output_offset;
    int32_t lookup_index;

    source = (const uint16_t *)chunk->payload;
    count = chunk->payload_size / (int32_t)sizeof(FtLi02SourceRecord);
    g_FtLi02RecordTable = ft_platform_allocate_named_memory_arena_block(
        g_FtScriptPlayerMemoryArenaIndex,
        (uint32_t)count * sizeof(FtLi02Record));
    if (g_FtLi02RecordTable == 0u) {
        return -1;
    }

    if (count > 0) {
        output_offset = 0;
        do {
            *(uint32_t *)(uintptr_t)(g_FtLi02RecordTable + output_offset) =
                *source++;
            *(uint32_t *)(uintptr_t)(g_FtLi02RecordTable + output_offset + 4) =
                *source++;
            *(uint32_t *)(uintptr_t)(g_FtLi02RecordTable + output_offset + 8) =
                *source++;
            *(uint32_t *)(uintptr_t)(g_FtLi02RecordTable + output_offset + 12) =
                *source++;
            *(uint32_t *)(uintptr_t)(g_FtLi02RecordTable + output_offset + 16) =
                *source++;
            *(uint32_t *)(uintptr_t)(g_FtLi02RecordTable + output_offset + 20) =
                *source++;

            lookup_index = *(const int32_t *)source;
            source += 2;
            if (lookup_index > 30) {
                lookup_index = 0;
            } else if (lookup_index < 0) {
                lookup_index = 0;
            }
            *(uint32_t *)(uintptr_t)(g_FtLi02RecordTable + output_offset + 24) =
                lookup_table[lookup_index];

            output_offset += (int32_t)sizeof(FtLi02Record);
            --count;
        } while (count != 0);
    }
    return 0;
}



/* Origine : 0x00410270 LoadLi03RecordTable. */
int32_t ft_app_load_li03_record_table(
    const FtLiChunkHeader *chunk,
    const uint32_t *primary_lookup_table,
    const uint32_t *secondary_lookup_table)
{
    const uint16_t *source;
    int32_t count;
    int32_t output_offset;

    source = (const uint16_t *)chunk->payload;
    count = chunk->payload_size / (int32_t)sizeof(FtLi03SourceRecord);
    g_FtLi03RecordTable = ft_platform_allocate_named_memory_arena_block(
        g_FtScriptPlayerMemoryArenaIndex,
        (uint32_t)count * sizeof(FtLi03Record));
    if (g_FtLi03RecordTable == 0u) {
        return -1;
    }

    if (count > 0) {
        output_offset = 0;
        do {
            *(int32_t *)(uintptr_t)(g_FtLi03RecordTable + output_offset) =
                (int32_t)(int16_t)*source++ << 8;
            *(int32_t *)(uintptr_t)(g_FtLi03RecordTable + output_offset + 4) =
                (int32_t)(int16_t)*source++ << 8;
            *(uint32_t *)(uintptr_t)(g_FtLi03RecordTable + output_offset + 8) =
                (uint32_t)*source++ << 8;
            *(uint32_t *)(uintptr_t)(g_FtLi03RecordTable + output_offset + 12) =
                (uint32_t)*source++ << 8;
            *(uint32_t *)(uintptr_t)(g_FtLi03RecordTable + output_offset + 16) =
                (uint32_t)*source++ << 8;
            *(uint32_t *)(uintptr_t)(g_FtLi03RecordTable + output_offset + 20) =
                (uint32_t)*source++ << 8;
            *(uint32_t *)(uintptr_t)(g_FtLi03RecordTable + output_offset + 24) =
                primary_lookup_table[*source++];
            *(uint32_t *)(uintptr_t)(g_FtLi03RecordTable + output_offset + 28) =
                secondary_lookup_table[*source++];

            output_offset += (int32_t)sizeof(FtLi03Record);
            --count;
        } while (count != 0);
    }
    return 0;
}


/* Origine : 0x00410380 BuildSoftwareRenderCommandStreamByIndex. */
/* Decode LI00 command bytes into an address list and expanded records.
 * The reserved output words are intentionally untouched. Source indices are
 * signed shorts; repeat counts, opcodes and selectors are unsigned bytes. */
unsigned long ft_app_build_software_render_command_stream_by_index(long command_index)
{
    FtRenderCommandSourceRecord *record;
    unsigned long *output;
    short *pair_words;
    long *pair_output;
    unsigned long *addresses;
    unsigned char *input;
    long pair_count;
    long count;
    long opcode;
    long index;
    unsigned long value;

    record = ((FtRenderCommandSourceRecord *)g_FtLi00RecordTable) + command_index;
    input = record->command_bytes;
    pair_count = record->pair_count;
    pair_words = record->pair_words;
    /* Coordinate pairs, scaled by 16. */
    pair_output = (long *)g_FtLi01ScratchBuffer;
    for (count = pair_count * 2; count > 0; --count) {
        *pair_output++ = (long)*pair_words++ * 16;
    }
    addresses = (unsigned long *)g_FtLi00QuarterScratchBuffer;
    output = (unsigned long *)g_FtLi00ScratchBuffer;
    while (*input != 255) {
        opcode = *input++;
        count = *input++;
        switch (opcode) {
        case 7:
            if (count > 0) {
                do {
                    *addresses++ = (unsigned long)output;
                    output[0] = opcode;
                    output[1] = g_FtLi03RecordTable + *(short *)input * 32;
                    input += 2;
                    output[2] = (unsigned long)(output + 5);
                    value = (unsigned long)*(unsigned short *)input * 256;
                    output[5] = value;
                    input += 2;
                    output[6] = 0;
                    output[7] = 0;
                    output[8] = (unsigned long)*(unsigned short *)input * 256;
                    input += 2;
                    index = *(short *)input;
                    input += 2;
                    output[3] = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2];
                    output[4] = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2 + 1];
                    output += 9;
                } while (--count != 0);
            }
            break;
        case 11:
            if (count > 0) {
                do {
                    *addresses++ = (unsigned long)output;
                    *output++ = opcode;
                    index = *(short *)input;
                    input += 2;
                    *output++ = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2];
                    *output++ = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2 + 1];
                    ++output;
                    index = *(short *)input;
                    input += 2;
                    *output++ = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2];
                    *output++ = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2 + 1];
                    ++output;
                    *output++ = *input++;
                    *output++ = 0;
                } while (--count != 0);
            }
            break;
        case 13:
            if (count > 0) input += count * 7;
            break;
        case 15:
            if (count > 0) {
                do {
                    *addresses++ = (unsigned long)output;
                    *output++ = opcode;
                    index = *(short *)input;
                    input += 2;
                    *output++ = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2];
                    *output++ = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2 + 1];
                    ++output;
                    index = *(short *)input;
                    input += 2;
                    *output++ = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2];
                    *output++ = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2 + 1];
                    ++output;
                    index = *(short *)input;
                    input += 2;
                    *output++ = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2];
                    *output++ = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2 + 1];
                    ++output;
                    *output++ = *input++;
                    *output++ = 0;
                } while (--count != 0);
            }
            break;
        case 17:
            if (count > 0) {
                do {
                    *addresses++ = (unsigned long)output;
                    *output++ = opcode;
                    index = *(short *)input;
                    input += 2;
                    *output++ = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2];
                    *output++ = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2 + 1];
                    index = *(short *)input;
                    input += 2;
                    *output++ = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2];
                    *output++ = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2 + 1];
                    index = *(short *)input;
                    input += 2;
                    *output++ = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2];
                    *output++ = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2 + 1];
                    index = *(short *)input;
                    input += 2;
                    *output++ = (unsigned long)(((FtLi02Record *)g_FtLi02RecordTable) + index);
                    *output++ = ((FtLi02Record *)g_FtLi02RecordTable)[index].lookup_value_18;
                } while (--count != 0);
            }
            break;
        case 18:
            if (count > 0) {
                do {
                    *addresses++ = (unsigned long)output;
                    *output++ = opcode;
                    index = *(short *)input;
                    input += 2;
                    *output++ = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2];
                    *output++ = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2 + 1];
                    index = *(short *)input;
                    input += 2;
                    *output++ = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2];
                    *output++ = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2 + 1];
                    index = *(short *)input;
                    input += 2;
                    *output++ = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2];
                    *output++ = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2 + 1];
                    index = *(short *)input;
                    input += 2;
                    *output++ = (unsigned long)(((FtLi02Record *)g_FtLi02RecordTable) + index);
                    *output++ = ((FtLi02Record *)g_FtLi02RecordTable)[index].lookup_value_18;
                    *output++ = g_FtLi03SecondaryLookupTable[*input++];
                } while (--count != 0);
            }
            break;
        case 19:
            if (count > 0) {
                do {
                    *addresses++ = (unsigned long)output;
                    *output++ = opcode;
                    index = *(short *)input;
                    input += 2;
                    *output++ = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2];
                    *output++ = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2 + 1];
                    index = *(short *)input;
                    input += 2;
                    *output++ = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2];
                    *output++ = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2 + 1];
                    index = *(short *)input;
                    input += 2;
                    *output++ = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2];
                    *output++ = ((unsigned long *)g_FtLi01ScratchBuffer)[index * 2 + 1];
                    *output++ = *input++;
                    *output++ = g_FtLi03SecondaryLookupTable[*input++];
                } while (--count != 0);
            }
            break;
        default:
            return 0;
        }
    }
    *addresses = 0;
    return g_FtLi00QuarterScratchBuffer;
}



/* Origine : 0x00410860 ReleaseScriptPlayerMemoryArena. */
int32_t ft_app_release_script_player_memory_arena(void)
{
    return ft_platform_release_named_memory_arena(g_FtScriptPlayerMemoryArenaIndex);
}



/* Origine : 0x00410870 InitializeRendererInteractionState. */
int32_t ft_app_initialize_renderer_interaction_state(void)
{
    FtRendererResourcePair *resource_pair;
    FtAddress32 default_entry;

    g_FtRendererResourcePairAllocation4C5108[0] = (FtAddress32)operator new(0x300u);
    g_FtRendererMode4C4E58 = 0;
    default_entry = g_FtRendererDefaultEntryByOffset4C50D8;
    g_FtRendererAbortRequestedByOffset4C5134 = 0;
    g_FtRendererEntryBySlot4C5140[0] = default_entry;
    g_FtRendererStringLengthByOffset4C513C = 0;
    g_FtRendererCurrentSlot4C529C = 0;
    g_FtRendererSelectionBySlot4C4E88[0] = 0;
    g_FtRendererCurrentObject4C5298 = default_entry;
    g_FtRendererResourcePairsEnd4C4E40[0].first = default_entry;
    g_FtRendererCurrentEntryIndex4C50CC =
        *(int32_t *)(uintptr_t)(default_entry + 0x14u);

    resource_pair = g_FtRendererResourcePairs4C4CB0;
    do {
        resource_pair->first = 0;
        resource_pair->second = 0;
        ++resource_pair;
    } while (resource_pair < g_FtRendererResourcePairs4C4CB0 + 50);

    g_FtInputCounterByOffset4C4E5C = 0;
    (void)ft_app_read_renderer_frame_delta();
    (void)ft_app_move_renderer_selection(0);
    ft_app_snapshot_renderer_state();
    g_FtRendererUpdateActiveByOffset4C4E80 = 1;
    return 1;
}



/* Origine : 0x00410910 AdvanceScriptPlayerFrame. */
/*
 * Advances the active script player by the integer part of the renderer frame
 * delta, updates the fractional remainder and input countdown, then snapshots
 * or invokes the current script callback.
 *
 * Parameters: none.
 * Returns: 1 when the frame completed, or -1 when the abort flag was consumed.
 */
int ft_app_advance_script_player_frame(void)
{
    long frame_integer;
    void (*script_callback)(void);

    g_FtRendererCurrentEntryIndex4C50CC =
        *(long *)(uintptr_t)(g_FtRendererCurrentObject4C5298 + 20);
    (*(double *)(void *)g_FtObservedAbsoluteData_004C5180) = ft_app_read_renderer_frame_delta();
    if (g_FtRendererUpdateActiveByOffset4C4E80 == 0) {
        (*(long *)(void *)g_FtObservedAbsoluteData_004C5336) = 0;
    }

    (*(long *)(void *)g_FtObservedAbsoluteData_004C5138) = 0;
    frame_integer = (long)(*(double *)(void *)g_FtObservedAbsoluteData_004C5180);
    if (frame_integer >= 0) {
        do {
            frame_integer = (long)(*(double *)(void *)g_FtObservedAbsoluteData_004C5180);
            if (frame_integer == (*(long *)(void *)g_FtObservedAbsoluteData_004C5138)) {
                (*(double *)(void *)g_FtObservedAbsoluteData_004C4E48) =
                    (*(double *)(void *)g_FtObservedAbsoluteData_004C5180) -
                    (double)(*(long *)(void *)g_FtObservedAbsoluteData_004C5138);
            } else {
                (*(double *)(void *)g_FtObservedAbsoluteData_004C4E48) = 1.0;
            }

            if (g_FtInputCounterByOffset4C4E5C > 0) {
                g_FtInputCounterByOffset4C4E5C += -27;
            } else {
                ft_app_update_and_render_script_player();
            }

            if (g_FtInputCounterByOffset4C4E5C < 0) {
                g_FtInputCounterByOffset4C4E5C = 0;
            }

            ++(*(long *)(void *)g_FtObservedAbsoluteData_004C5138);
            frame_integer = (long)(*(double *)(void *)g_FtObservedAbsoluteData_004C5180);
        } while (frame_integer >= (*(long *)(void *)g_FtObservedAbsoluteData_004C5138));
    }

    if (g_FtRendererAbortRequestedByOffset4C5134 != 0) {
        g_FtRendererAbortRequestedByOffset4C5134 = 0;
        return -1;
    }

    ft_app_process_sound_queue_if_enabled();
    script_callback =
        *(void (**)(void))(uintptr_t)g_FtRendererCurrentObject4C5298;
    if (script_callback != 0) {
        ft_app_snapshot_renderer_state();
        script_callback();
    }
    ft_app_snapshot_renderer_state();
    g_FtRendererUpdateActiveByOffset4C4E80 = 0;
    return 1;
}



/* Origine : 0x00410A30 SubmitScriptPlayerRenderPlacements. */
/*
 * Walks the current renderer object's script-player entries and submits their
 * placement records, including the selected-entry label and blinking input
 * prompt cases observed in the original assembly.
 *
 * Parameters: none.
 * Returns: 1 after the placement pass completes.
 */
long ft_app_submit_script_player_render_placements(void)
{
    FtRenderPlacementRecord placement_packet;
    long placement_index;
    long entry_offset;
    FtRendererResourcePairForScriptPlayer *resource_pair;
    long entry_index;
    long is_selected;
    FtAddress32 context;
    unsigned char *placement_address;
    long text_length;
    long resource_offset;
    short label_period;
    long blink_period;
    long blink_remainder;

    entry_index = 0;
    if (FT_DWORD_AT((void *)(uintptr_t)g_FtRendererCurrentObject4C5298, 12) > entry_index) {
        resource_pair = (FtRendererResourcePairForScriptPlayer *)(void *)g_FtRendererResourcePairs4C4CB0;
        entry_offset = 0;
        do {
            is_selected = (g_FtRendererCurrentEntryIndex4C50CC == entry_index);
            placement_index = is_selected ^ 1;
            if (FT_WORD_AT(FT_SCRIPT_PLAYER_ENTRY(entry_offset), 26) == 0) {
                placement_index += 2;
                if (FT_ADDRESS_AT(FT_SCRIPT_PLAYER_ENTRY(entry_offset), 0) != 0) {
                    placement_index += (FT_DWORD_AT(FT_SCRIPT_PLAYER_ENTRY(entry_offset), 8) - FT_DWORD_AT(FT_SCRIPT_PLAYER_ENTRY(entry_offset), 4)) * 2 + 2;
                }
            }

            if (FT_ADDRESS_AT(FT_SCRIPT_PLAYER_ENTRY(entry_offset), 12) != 0) {
                ft_app_submit_render_placement_record(
                    (FtRenderPlacementRecord *)(void *)
                        (FT_ADDRESS_AT(FT_SCRIPT_PLAYER_ENTRY(entry_offset), 12) + placement_index * 24),
                    resource_pair->primary_00);
            }

            if (FT_ADDRESS_AT(FT_SCRIPT_PLAYER_ENTRY(entry_offset), 0) != 0) {
                resource_offset = FT_DWORD_AT((void *)(uintptr_t)FT_ADDRESS_AT(FT_SCRIPT_PLAYER_ENTRY(entry_offset), 0), 0) -
                    FT_DWORD_AT(FT_SCRIPT_PLAYER_ENTRY(entry_offset), 4);
                if (FT_ADDRESS_AT(FT_SCRIPT_PLAYER_ENTRY(entry_offset), 12) != 0) {
                    placement_index += resource_offset * 2;
                    context = resource_pair->primary_00;
                    placement_address = (unsigned char *)
                        (FT_ADDRESS_AT(FT_SCRIPT_PLAYER_ENTRY(entry_offset), 12) + placement_index * 24) + 48;
                    ft_app_submit_render_placement_record(
                        (FtRenderPlacementRecord *)(void *)placement_address,
                        context);
                }
            }

            if (FT_SCRIPT_PLAYER_DETAIL(entry_offset) != 0) {
                placement_packet.primary_00 = 0;

                if (FT_WORD_AT(FT_SCRIPT_PLAYER_DETAIL(entry_offset), 20) == 3) {
                    if (g_FtRendererMode4C4E58 != 0 &&
                            g_FtRendererCurrentEntryIndex4C50CC == entry_index) {
                        placement_packet.secondary_0e = FT_ADDRESS_AT(FT_SCRIPT_PLAYER_DETAIL(entry_offset), 4);
                    } else {
                        placement_packet.secondary_0e =
                            (FtAddress32)g_FtKeyboardScanCodeNames[
                                FT_BYTE_AT(FT_ADDRESS_AT(FT_SCRIPT_PLAYER_DETAIL(entry_offset), 4), 0)];
                    }
                } else {
                    placement_packet.secondary_0e = FT_ADDRESS_AT(FT_SCRIPT_PLAYER_DETAIL(entry_offset), 4);
                }

                if (g_FtRendererCurrentEntryIndex4C50CC == entry_index) {
                    if (g_FtRendererMode4C4E58 != 0) {
                        ft_app_submit_render_placement_record(
                            (FtRenderPlacementRecord *)(void *)
                                FT_ADDRESS_AT(FT_SCRIPT_PLAYER_DETAIL(entry_offset), 0),
                            resource_pair->secondary_04);
                        placement_packet.secondary_0e = (FtAddress32)((char *)(g_FtObservedAbsoluteData_004C4FC7 + 0x1));
                    }

                    if ((label_period = FT_WORD_AT(FT_SCRIPT_PLAYER_DETAIL(entry_offset), 18)) == 0) {
                        text_length = g_FtRendererStringLengthByOffset4C513C;
                        ((char *)(g_FtObservedAbsoluteData_004C4FC7 + 0x1))[text_length] = FT_BYTE_AT(FT_SCRIPT_PLAYER_DETAIL(entry_offset), 17);
                        ((char *)(g_FtObservedAbsoluteData_004C4FC7 + 0x1))[text_length + 1] = 0;
                    } else {
                        blink_period = (long)label_period;
                        blink_remainder = g_FtApplicationClockMilliseconds % blink_period;
                        if (blink_remainder < (short)((long)label_period / 2)) {
                            text_length = g_FtRendererStringLengthByOffset4C513C;
                            ((char *)(g_FtObservedAbsoluteData_004C4FC7 + 0x1))[text_length] = FT_BYTE_AT(FT_SCRIPT_PLAYER_DETAIL(entry_offset), 17);
                            ((char *)(g_FtObservedAbsoluteData_004C4FC7 + 0x1))[text_length + 1] = 0;
                        } else {
                            ((char *)(g_FtObservedAbsoluteData_004C4FC7 + 0x1))[g_FtRendererStringLengthByOffset4C513C] = 0;
                        }
                    }
                }

                placement_packet.x1_12 = FT_WORD_AT(FT_SCRIPT_PLAYER_DETAIL(entry_offset), 8);
                placement_packet.y1_14 = FT_WORD_AT(FT_SCRIPT_PLAYER_DETAIL(entry_offset), 10);
                if (is_selected) {
                    placement_packet.table_index_16 = FT_WORD_AT(FT_SCRIPT_PLAYER_DETAIL(entry_offset), 12);
                } else {
                    placement_packet.table_index_16 = FT_WORD_AT(FT_SCRIPT_PLAYER_DETAIL(entry_offset), 14);
                }

                ft_app_submit_render_placement_record(&placement_packet, 0);
            }

            ++resource_pair;
            entry_offset += 28;
        } while (FT_DWORD_AT((void *)(uintptr_t)g_FtRendererCurrentObject4C5298, 12) > ++entry_index);
    }

    return 1;
}



/* Origine : 0x00410C60 ReleaseRendererResourcePairTable. */
int32_t ft_app_release_renderer_resource_pair_table(void)
{
    FtRendererResourcePair *pair;

    operator delete(((void *)(uintptr_t)g_FtRendererResourcePairAllocation4C5108[0]));
    pair = g_FtRendererResourcePairs4C4CB0;
    do {
        if (pair->first != 0) {
            (void)ft_render_software_renderer_dispatch20(0, pair->first);
        }
        if (pair->second != 0) {
            (void)ft_render_software_renderer_dispatch20(0, pair->second);
        }
        ++pair;
    } while (pair < g_FtRendererResourcePairs4C4CB0 + 50);

    return 1;
}



// FUNCTION: FUNWIN 0x00410CB0
int32_t SetInputCounterByOffset4C4E5C(int32_t value)
{
    g_FtInputCounterByOffset4C4E5C = value;
    return 1;
}



/* Origine : 0x00410CC0 UpdateAndRenderScriptPlayer. */
/*
 * Scans the 256 input-state slots used by the script-player menu, dispatches
 * navigation commands and edit-field commits, and refreshes renderer entry
 * state when the selected entry changes.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_update_and_render_script_player(void)
{
    /* The original initializes a 256-byte local even though it is not read. */
    unsigned char cleared_bytes[256] = {0};
    unsigned char *entry;
    unsigned char *detail;
    unsigned char translated;
    long selected_offset;
    unsigned char *input_table;
    FtMenuObjectCallback object_callback;
    FtMenuEntryCallback entry_callback;
    long input_index;
    long input_value;
    long command;
    long limit;
    long previous_value;
    long *value_pointer;
    long skipped;
    long original_index;
    long entry_offset;
    FtAddress32 *entries_field;
    long *count_pointer;

    input_index = 0;
    do {
        if (ft_app_clear_input_state_byte_if_set((unsigned char)input_index) == 0) {
            goto next_input_slot;
        }

        object_callback = *(FtMenuObjectCallback *)(void *)((unsigned char *)(uintptr_t)(*(unsigned char **)(void *)&g_FtRendererCurrentObject4C5298) + 4);
        if (object_callback != 0) {
            ft_app_snapshot_renderer_state();
            if (object_callback(input_index, ((unsigned char *)(uintptr_t)(*(FtAddress32 *)(void *)g_FtObservedAbsoluteData_004C4E54))[input_index]) == 1089) {
                goto next_input_slot;
            }
        }

        entries_field = (FtAddress32 *)(void *)((unsigned char *)(uintptr_t)(*(unsigned char **)(void *)&g_FtRendererCurrentObject4C5298) + 16);
        entry_offset = (g_FtRendererCurrentEntryIndex4C50CC * 8 - g_FtRendererCurrentEntryIndex4C50CC) * 4;
        entry = (unsigned char *)(uintptr_t)*entries_field + entry_offset;
        detail = (unsigned char *)(uintptr_t)FT_ADDRESS_AT(entry, 22);
        if (detail != 0 &&
            (g_FtRendererMode4C4E58 == 1 || g_FtRendererMode4C4E58 == 2) &&
            input_index < 84) {
            translated = g_FtKeyboardScanCodeToCharacter[input_index];
            if (translated != 255) {
                if ((long)FT_BYTE_AT(detail, 16) - 1 <= g_FtRendererStringLengthByOffset4C513C) {
                    g_FtRendererStringLengthByOffset4C513C =
                        (long)FT_BYTE_AT(detail, 16) - 2;
                }
                {
                    long output_length = g_FtRendererStringLengthByOffset4C513C + 1;
                    g_FtRendererStringLengthByOffset4C513C = output_length;
                    ((char *)(g_FtObservedAbsoluteData_004C4FC7 + 0x1))[output_length - 1] = translated;
                }
                ((char *)(g_FtObservedAbsoluteData_004C4FC7 + 0x1))[g_FtRendererStringLengthByOffset4C513C] = 0;
                goto dispatch_input;
            }
            if (input_index == 14 && g_FtRendererStringLengthByOffset4C513C > 0) {
                ((char *)(g_FtObservedAbsoluteData_004C4FC7 + 0x1))[g_FtRendererStringLengthByOffset4C513C - 1] = 0;
                --g_FtRendererStringLengthByOffset4C513C;
                goto dispatch_input;
            }
        } else if (detail != 0 && g_FtRendererMode4C4E58 == 3) {
            FtAddress32 filter;
            filter = (FtAddress32)(*(unsigned char **)(void *)g_FtObservedDataBlock_00404A40_004C50E4);
            if (filter == 0 || ((unsigned char *)(uintptr_t)filter)[input_index] != 0) {
                detail = FT_SCRIPT_PLAYER_DETAIL((g_FtRendererCurrentEntryIndex4C50CC * 8 - g_FtRendererCurrentEntryIndex4C50CC) * 4);
                *(unsigned char *)(uintptr_t)FT_ADDRESS_AT(detail, 4) = (unsigned char)input_index;
                g_FtRendererMode4C4E58 = 0;
                return;
            }
            return;
        }

dispatch_input:
        input_table = (unsigned char *)(uintptr_t)(*(FtAddress32 *)(void *)g_FtObservedAbsoluteData_004C4E54);
        if (input_table[input_index] == 0) {
            goto next_input_slot;
        }

        (*(long *)((unsigned char *)g_FtRendererResourcePairsEnd4C4E40 + 0x4)) = g_FtRendererCurrentEntryIndex4C50CC;
        entry = (unsigned char *)(uintptr_t)*entries_field + entry_offset;
        value_pointer = (long *)(uintptr_t)FT_ADDRESS_AT(entry, 0);
        if (value_pointer != 0) {
            previous_value = *value_pointer;
        }

        if (FT_WORD_AT(entry, 16) > 0) {
            entry_callback = ((FtMenuEntryCallback *)(uintptr_t)(*(FtAddress32 *)(void *)&g_FtObservedDataBlock_00404A40_004C50DC))[FT_WORD_AT(entry, 16) - 1];
            if (entry_callback != 0) {
                ft_app_snapshot_renderer_state();
                entry_callback(FT_ADDRESS_AT(FT_SCRIPT_PLAYER_ENTRY((g_FtRendererCurrentEntryIndex4C50CC * 8 - g_FtRendererCurrentEntryIndex4C50CC) * 4), 18), (signed char)((unsigned char *)(uintptr_t)(*(FtAddress32 *)(void *)g_FtObservedAbsoluteData_004C4E54))[input_index]);
            }
        }

        entries_field = (FtAddress32 *)(void *)((unsigned char *)(uintptr_t)(*(unsigned char **)(void *)&g_FtRendererCurrentObject4C5298) + 16);
        selected_offset = (g_FtRendererCurrentEntryIndex4C50CC * 8 - g_FtRendererCurrentEntryIndex4C50CC) * 4;
        entry = (unsigned char *)(uintptr_t)*entries_field + selected_offset;
        value_pointer = (long *)(uintptr_t)FT_ADDRESS_AT(entry, 0);
        if (value_pointer == 0) {
            input_value = abs((signed char)((unsigned char *)(uintptr_t)(*(FtAddress32 *)(void *)g_FtObservedAbsoluteData_004C4E54))[input_index]);
            if (input_value >= 3 && input_value <= 5) {
                goto after_command;
            }
        }
        if (g_FtRendererMode4C4E58 != 0 &&
            abs((signed char)((unsigned char *)(uintptr_t)(*(FtAddress32 *)(void *)g_FtObservedAbsoluteData_004C4E54))[input_index]) != 6) {
            goto after_command;
        }
        command = (signed char)((unsigned char *)(uintptr_t)(*(FtAddress32 *)(void *)g_FtObservedAbsoluteData_004C4E54))[input_index];
        switch (command) {
        case -6:
            if (g_FtRendererMode4C4E58 == 0) {
                ft_app_move_renderer_selection(-1);
            } else if (g_FtRendererMode4C4E58 == 1) {
                g_FtRendererMode4C4E58 = 0;
            } else if (g_FtRendererMode4C4E58 == 2) {
                g_FtRendererMode4C4E58 = 0;
                ft_app_move_renderer_selection(-1);
            }
            break;
        case -5:
            *value_pointer = FT_DWORD_AT(entry, 4);
            break;
        case -4:
            if (FT_WORD_AT(entry, 26) != 0) {
                --*value_pointer;
                entry = FT_SCRIPT_PLAYER_ENTRY((g_FtRendererCurrentEntryIndex4C50CC * 8 - g_FtRendererCurrentEntryIndex4C50CC) * 4);
                limit = FT_DWORD_AT(entry, 4);
                value_pointer = (long *)(uintptr_t)FT_ADDRESS_AT(entry, 0);
                if (*value_pointer < limit) {
                    *value_pointer = limit;
                }
            }
            break;
        case -3:
            if (FT_WORD_AT(entry, 26) != 0) {
                --*value_pointer;
                entry = FT_SCRIPT_PLAYER_ENTRY((g_FtRendererCurrentEntryIndex4C50CC * 8 - g_FtRendererCurrentEntryIndex4C50CC) * 4);
                value_pointer = (long *)(uintptr_t)FT_ADDRESS_AT(entry, 0);
                if (FT_DWORD_AT(entry, 4) > *value_pointer) {
                    *value_pointer = FT_DWORD_AT(entry, 8);
                }
            }
            break;
        case -2:
            original_index = g_FtRendererCurrentEntryIndex4C50CC;
            skipped = 0;
            count_pointer = (long *)(void *)((unsigned char *)(uintptr_t)(*(unsigned char **)(void *)&g_FtRendererCurrentObject4C5298) + 12);
            if (*count_pointer > 0) {
                do {
                    --g_FtRendererCurrentEntryIndex4C50CC;
                    if (g_FtRendererCurrentEntryIndex4C50CC < 0) {
                        g_FtRendererCurrentEntryIndex4C50CC = 0;
                    }
                    if (FT_WORD_AT((unsigned char *)(uintptr_t)*entries_field + (g_FtRendererCurrentEntryIndex4C50CC * 8 - g_FtRendererCurrentEntryIndex4C50CC) * 4, 26) != 0) {
                        break;
                    }
                    ++skipped;
                } while (*count_pointer > skipped);
            }
            if (*count_pointer == skipped) {
                g_FtRendererCurrentEntryIndex4C50CC = original_index;
            }
            break;
        case -1:
            skipped = 0;
            count_pointer = (long *)(void *)((unsigned char *)(uintptr_t)(*(unsigned char **)(void *)&g_FtRendererCurrentObject4C5298) + 12);
            if (*count_pointer > 0) {
                do {
                    --g_FtRendererCurrentEntryIndex4C50CC;
                    if (g_FtRendererCurrentEntryIndex4C50CC < 0) {
                        g_FtRendererCurrentEntryIndex4C50CC = *count_pointer - 1;
                    }
                    if (FT_WORD_AT((unsigned char *)(uintptr_t)*entries_field + (g_FtRendererCurrentEntryIndex4C50CC * 8 - g_FtRendererCurrentEntryIndex4C50CC) * 4, 26) != 0) {
                        break;
                    }
                    ++skipped;
                } while (*count_pointer > skipped);
            }
            break;
        case 1:
            skipped = 0;
            count_pointer = (long *)(void *)((unsigned char *)(uintptr_t)(*(unsigned char **)(void *)&g_FtRendererCurrentObject4C5298) + 12);
            if (*count_pointer > 0) {
                do {
                    ++g_FtRendererCurrentEntryIndex4C50CC;
                    if (*count_pointer - 1 < g_FtRendererCurrentEntryIndex4C50CC) {
                        g_FtRendererCurrentEntryIndex4C50CC = 0;
                    }
                    if (FT_WORD_AT((unsigned char *)(uintptr_t)*entries_field + (g_FtRendererCurrentEntryIndex4C50CC * 8 - g_FtRendererCurrentEntryIndex4C50CC) * 4, 26) != 0) {
                        break;
                    }
                    ++skipped;
                } while (*count_pointer > skipped);
            }
            break;
        case 2:
            original_index = g_FtRendererCurrentEntryIndex4C50CC;
            skipped = 0;
            count_pointer = (long *)(void *)((unsigned char *)(uintptr_t)(*(unsigned char **)(void *)&g_FtRendererCurrentObject4C5298) + 12);
            if (*count_pointer > 0) {
                do {
                    ++g_FtRendererCurrentEntryIndex4C50CC;
                    if (*count_pointer - 1 < g_FtRendererCurrentEntryIndex4C50CC) {
                        g_FtRendererCurrentEntryIndex4C50CC = *count_pointer - 1;
                    }
                    if (FT_WORD_AT((unsigned char *)(uintptr_t)*entries_field + (g_FtRendererCurrentEntryIndex4C50CC * 8 - g_FtRendererCurrentEntryIndex4C50CC) * 4, 26) != 0) {
                        break;
                    }
                    ++skipped;
                } while (*count_pointer > skipped);
            }
            if (*count_pointer == skipped) {
                g_FtRendererCurrentEntryIndex4C50CC = original_index;
            }
            break;
        case 3:
            if (FT_WORD_AT(entry, 26) != 0) {
                ++*value_pointer;
                entry = FT_SCRIPT_PLAYER_ENTRY((g_FtRendererCurrentEntryIndex4C50CC * 8 - g_FtRendererCurrentEntryIndex4C50CC) * 4);
                value_pointer = (long *)(uintptr_t)FT_ADDRESS_AT(entry, 0);
                if (*value_pointer > FT_DWORD_AT(entry, 8)) {
                    *value_pointer = FT_DWORD_AT(entry, 4);
                }
            }
            break;
        case 4:
            if (FT_WORD_AT(entry, 26) != 0) {
                ++*value_pointer;
                entry = FT_SCRIPT_PLAYER_ENTRY((g_FtRendererCurrentEntryIndex4C50CC * 8 - g_FtRendererCurrentEntryIndex4C50CC) * 4);
                limit = FT_DWORD_AT(entry, 8);
                value_pointer = (long *)(uintptr_t)FT_ADDRESS_AT(entry, 0);
                if (*value_pointer > limit) {
                    *value_pointer = limit;
                }
            }
            break;
        case 5:
            *value_pointer = FT_DWORD_AT(entry, 8);
            break;
        case 6:
            detail = (unsigned char *)(uintptr_t)FT_ADDRESS_AT(entry, 22);
            if (detail != 0) {
                if (g_FtRendererMode4C4E58 == 0) {
                    if (FT_WORD_AT(entry, 26) != 0) {
                        if (FT_WORD_AT(detail, 20) == 1) {
                            g_FtRendererMode4C4E58 = 1;
                            strcpy((char *)((char *)(g_FtObservedAbsoluteData_004C4FC7 + 0x1)),
                                (char *)(uintptr_t)FT_ADDRESS_AT((void *)(uintptr_t)FT_ADDRESS_AT((unsigned char *)(uintptr_t)*entries_field + selected_offset, 22), 4));
                            g_FtRendererStringLengthByOffset4C513C =
                                strlen((char *)((char *)(g_FtObservedAbsoluteData_004C4FC7 + 0x1)));
                        } else if (FT_WORD_AT(detail, 20) == 3) {
                            ((char *)(g_FtObservedAbsoluteData_004C4FC7 + 0x1))[0] = 0;
                            g_FtRendererStringLengthByOffset4C513C = 0;
                            g_FtRendererMode4C4E58 = 3;
                        }
                    }
                } else if (g_FtRendererMode4C4E58 == 1) {
                    g_FtRendererMode4C4E58 = 0;
                    ((char *)(g_FtObservedAbsoluteData_004C4FC7 + 0x1))[g_FtRendererStringLengthByOffset4C513C] = 0;
                    strcpy((char *)(uintptr_t)FT_ADDRESS_AT((void *)(uintptr_t)FT_ADDRESS_AT((unsigned char *)(uintptr_t)*entries_field + selected_offset, 22), 4), (char *)((char *)(g_FtObservedAbsoluteData_004C4FC7 + 0x1)));
                } else if (g_FtRendererMode4C4E58 == 2) {
                    g_FtRendererMode4C4E58 = 0;
                    ((char *)(g_FtObservedAbsoluteData_004C4FC7 + 0x1))[g_FtRendererStringLengthByOffset4C513C] = 0;
                    strcpy((char *)(uintptr_t)FT_ADDRESS_AT((void *)(uintptr_t)FT_ADDRESS_AT((unsigned char *)(uintptr_t)*entries_field + selected_offset, 22), 4), (char *)((char *)(g_FtObservedAbsoluteData_004C4FC7 + 0x1)));
                    entry = FT_SCRIPT_PLAYER_ENTRY((g_FtRendererCurrentEntryIndex4C50CC * 8 - g_FtRendererCurrentEntryIndex4C50CC) * 4);
                    if (FT_WORD_AT(entry, 16) == -1) {
                        ft_app_move_renderer_selection(-1);
                    } else {
                        ft_app_move_renderer_selection(1);
                    }
                }
            } else {
                if (FT_WORD_AT(entry, 16) == -1) {
                    ft_app_move_renderer_selection(-1);
                } else {
                    ft_app_move_renderer_selection(1);
                }
            }
            break;
        default:
            break;
        }

after_command:
        if ((*(long *)((unsigned char *)g_FtRendererResourcePairsEnd4C4E40 + 0x4)) != g_FtRendererCurrentEntryIndex4C50CC) {
            FT_DWORD_AT((void *)(uintptr_t)(*(unsigned char **)(void *)&g_FtRendererCurrentObject4C5298), 20) =
                g_FtRendererCurrentEntryIndex4C50CC;
            ft_app_build_renderer_entry_resource((*(long *)((unsigned char *)g_FtRendererResourcePairsEnd4C4E40 + 0x4)), 0, 0);
            ft_app_build_renderer_entry_resource((*(long *)((unsigned char *)g_FtRendererResourcePairsEnd4C4E40 + 0x4)), 1, 0);
            ft_app_build_renderer_entry_resource(g_FtRendererCurrentEntryIndex4C50CC, 0, 1);
            ft_app_build_renderer_entry_resource(g_FtRendererCurrentEntryIndex4C50CC, 1, 1);
        }

        entry = FT_SCRIPT_PLAYER_ENTRY((g_FtRendererCurrentEntryIndex4C50CC * 8 - g_FtRendererCurrentEntryIndex4C50CC) * 4);
        value_pointer = (long *)(uintptr_t)FT_ADDRESS_AT(entry, 0);
        if (value_pointer != 0 && *value_pointer != previous_value) {
            ft_app_build_renderer_entry_resource(g_FtRendererCurrentEntryIndex4C50CC, 1, 1);
        }

next_input_slot:
        ++input_index;
    } while (input_index < 256);

    (void)cleared_bytes;
}



/* Origine : 0x00411460 SnapshotRendererState. */
void ft_app_snapshot_renderer_state(void)
{
    int32_t slot;
    FtAddress32 *saved_entry = g_FtRendererSavedEntryBySlot4C52A0;
    int32_t *saved_selection = g_FtRendererSavedSelectionBySlot4C52E0;

    for (slot = 0; slot < 16; ++slot) {
        saved_entry[slot] = g_FtRendererEntryBySlot4C5140[slot];
        saved_selection[slot] = g_FtRendererSelectionBySlot4C4E88[slot];
    }

    g_FtRendererSavedCurrentObject4C5320 = g_FtRendererCurrentObject4C5298;
    g_FtRendererSavedResourceValue4C5324 = (*(FtAddress32 *)g_FtRendererResourcePairsEnd4C4E40);
    g_FtRendererSavedCurrentSlot4C5328 = g_FtRendererCurrentSlot4C529C;
    g_FtRendererSavedCurrentEntryIndex4C532C = g_FtRendererCurrentEntryIndex4C50CC;
    g_FtRendererSavedSelectionIndex4C5330 = (*(int32_t *)((unsigned char *)g_FtRendererResourcePairsEnd4C4E40 + 0x4));
    g_FtRendererSavedMode4C5334 = g_FtRendererMode4C4E58;
}



/* Origine : 0x004114D0 ClearInputStateByteIfSet. */
uint8_t ft_app_clear_input_state_byte_if_set(int16_t state_index)
{
    uint8_t *state;

    state = (uint8_t *)(uintptr_t)(
        g_FtInputStateByteTableBase + state_index);
    if (*state != 0) {
        *state = 0;
        return 1;
    }
    return 0;
}



/* Origine : 0x004114F0 ReadRendererFrameDelta. */
double ft_app_read_renderer_frame_delta(void)
{
    double scaled_clock;
    double delta;

    /* Same body as ft_gfx_update_and_read_clamped_application_time_delta (0x00403DC0). */
    scaled_clock = (double)g_FtApplicationClockMilliseconds * 0.036;
    delta = scaled_clock - g_FtPreviousScaledRendererClock;
    g_FtPreviousScaledRendererClock = scaled_clock;

    if (delta == 0.0) {
        delta = 0.01;
    } else if (delta > 10.799999999999999) {
        delta = 10.799999999999999;
    }
    return delta;
}



/* Origine : 0x00411570 ProcessSoundQueueIfEnabled. */
int32_t ft_app_process_sound_queue_if_enabled(void)
{
    int32_t enabled;

    enabled = g_FtSoundQueueEnabledByOffset4C50F4;
    if (enabled != 0) {
        return ft_audio_process_sound_queue();
    }
    return enabled;
}



/* Origine : 0x00411580 MoveRendererSelection. */
int32_t ft_app_move_renderer_selection(int16_t direction)
{
    uint8_t *transition_record;
    int32_t compare_slot;
    int16_t *current_slot_target;
    int32_t target;
    int32_t entry_index;
    int32_t slot_limit;
    int32_t slot_byte_offset;
    int32_t transition_index;
    FtAddress32 *entries_field;
    uint8_t *entry;
    FtAddress32 current_title;
    FtRendererEntryDetail *detail;
    FtRendererTransitionCallback callback;
    FtRendererObject *object;

    if (direction < 0) {
        if (g_FtRendererCurrentSlot4C529C == 0) {
            g_FtRendererAbortRequestedByOffset4C5134 = 1;
            return 0;
        }
    }
    if (direction > 0) {
        object = (FtRendererObject *)(uintptr_t)g_FtRendererCurrentObject4C5298;
        target = g_FtRendererCurrentEntryIndex4C50CC;
        if (*(int16_t *)(uintptr_t)(object->entries_10 + target * 28 + 0x1A) == 0) {
            return 0;
        }
    }

    object = (FtRendererObject *)(uintptr_t)g_FtRendererCurrentObject4C5298;
    object->selected_entry_14 = g_FtRendererCurrentEntryIndex4C50CC;

    slot_byte_offset = g_FtRendererCurrentSlot4C529C * 4;
    transition_index = 0;
    g_FtRendererSelectionBySlot4C4E88[g_FtRendererCurrentSlot4C529C] =
        g_FtRendererCurrentEntryIndex4C50CC;

    if ((*(int32_t *)(g_FtObservedDataBlock_00404A40_004C50E4 + 0xc)) > 0) {
        transition_record = (uint8_t *)(uintptr_t)(*(FtAddress32 *)(g_FtObservedDataBlock_00404A40_004C50E4 + 0x8));
        current_slot_target = (int16_t *)(void *)(transition_record + 2);
        current_slot_target = (int16_t *)(void *)((FtAddress32)(uintptr_t)current_slot_target + (FtAddress32)slot_byte_offset);
        slot_limit = g_FtRendererCurrentSlot4C529C + 1;

search_next_transition:
        compare_slot = 0;
        if (slot_limit > 0) {
            uint8_t *cell;
            int32_t *selection;
            selection = g_FtRendererSelectionBySlot4C4E88;
            cell = transition_record;
            do {
                int16_t required = *(int16_t *)(void *)cell;
                if (required != 0) {
                    if ((int32_t)required - *selection != 1) {
                        goto transition_mismatch;
                    }
                }
                ++selection;
                cell += 4;
                ++compare_slot;
            } while (compare_slot < slot_limit);
        }

        (g_FtObservedAbsoluteData_004C510C) = transition_index;
        if (*current_slot_target < 0) {
            target = (*(FtRendererTransitionRecord **)(void *)&(*(FtAddress32 *)(g_FtObservedDataBlock_00404A40_004C50E4 + 0x8)))
                [(g_FtObservedAbsoluteData_004C510C)]
                .slot[g_FtRendererCurrentSlot4C529C].target_02;
            callback = (*(FtRendererTransitionCallback **)(void *)&(*(FtAddress32 *)&g_FtObservedDataBlock_00404A40_004C50DC))
                [-target - 1];
            if (callback != 0) {
                ft_app_snapshot_renderer_state();
                if (direction < 0) {
                    callback(0, -6);
                } else {
                    callback(0, 6);
                }
            }
            goto transition_search_finished;
        }
        if (direction > 0) {
            goto apply_forward_transition;
        }

transition_mismatch:
        current_slot_target = (int16_t *)(void *)((uint8_t *)current_slot_target + 0x40);
        transition_record += 0x40;
        ++transition_index;
        if (transition_index < (*(int32_t *)(g_FtObservedDataBlock_00404A40_004C50E4 + 0xc))) {
            goto search_next_transition;
        }
    }

transition_search_finished:
    if (direction > 0) {
        return 0;
    }
    if (direction < 0) {
        (*(FtAddress32 *)g_FtRendererResourcePairsEnd4C4E40) = g_FtRendererCurrentObject4C5298;
        object = (FtRendererObject *)(uintptr_t)
            g_FtRendererEntryBySlot4C5140[g_FtRendererCurrentSlot4C529C - 1];
        g_FtRendererCurrentObject4C5298 = (FtAddress32)(uintptr_t)object;
        if ((*(int32_t *)(g_FtObservedDataBlock_00404A40_004C50F8 + 0xc)) != 0) {
            object->selected_entry_14 =
                g_FtRendererSelectionBySlot4C4E88[g_FtRendererCurrentSlot4C529C - 1];
        } else {
            ((FtRendererObject *)(uintptr_t)g_FtRendererCurrentObject4C5298)->selected_entry_14 = 0;
        }
        goto update_current_selection;
    }
    goto renderer_state_changed;

apply_forward_transition:
    object = (FtRendererObject *)(uintptr_t)g_FtRendererCurrentObject4C5298;
    (*(FtAddress32 *)g_FtRendererResourcePairsEnd4C4E40) = g_FtRendererCurrentObject4C5298;
    target = *(int16_t *)(void *)((uint8_t *)(uintptr_t)(*(FtAddress32 *)(g_FtObservedDataBlock_00404A40_004C50E4 + 0x8)) +
        ((g_FtObservedAbsoluteData_004C510C) * 16 + g_FtRendererCurrentSlot4C529C) * 4 + 2);
    object = (FtRendererObject *)(uintptr_t)((FtAddress32 *)(uintptr_t)(*(FtAddress32 *)(g_FtObservedDataBlock_00404A40_004C50E4 + 0x4)))[target];
    g_FtRendererCurrentObject4C5298 = (FtAddress32)(uintptr_t)object;
    g_FtRendererEntryBySlot4C5140[g_FtRendererCurrentSlot4C529C + 1] =
        (FtAddress32)(uintptr_t)object;
    if ((*(int32_t *)(g_FtObservedDataBlock_00404A40_004C50F8 + 0xc)) == 0) {
        object->selected_entry_14 = 0;
    }

update_current_selection:
    object = (FtRendererObject *)(uintptr_t)g_FtRendererCurrentObject4C5298;
    g_FtRendererCurrentEntryIndex4C50CC = object->selected_entry_14;
    (*(int32_t *)((unsigned char *)g_FtRendererResourcePairsEnd4C4E40 + 0x4)) = g_FtRendererCurrentEntryIndex4C50CC;

renderer_state_changed:
    (*(int32_t *)g_FtObservedAbsoluteData_004C5336) = 1;
    g_FtRendererCurrentSlot4C529C += direction;

    current_title = ((FtRendererObject *)(uintptr_t)
        g_FtRendererCurrentObject4C5298)->title_08;
    /* Default title: the empty string stored at 0x004931A8, inside the
       keyboard name storage block (offset 1720). */
    (*(FtAddress32 *)g_FtObservedAbsoluteData_004C4E54) =
        (FtAddress32)(uintptr_t)(g_FtKeyboardKeyNameStorage + 1720);
    if (current_title != 0) {
        (*(FtAddress32 *)g_FtObservedAbsoluteData_004C4E54) = current_title;
    }

    {
        entries_field = &((FtRendererObject *)(uintptr_t)
            g_FtRendererCurrentObject4C5298)->entries_10;
        entry = (uint8_t *)(uintptr_t)(*entries_field) +
            g_FtRendererCurrentEntryIndex4C50CC * 28;
        detail = (FtRendererEntryDetail *)(uintptr_t)*(FtAddress32 *)(void *)(entry + 0x16);
        if (detail != 0 && detail->type_14 == 2) {
            g_FtRendererMode4C4E58 = 2;
            entry = (uint8_t *)(uintptr_t)(*entries_field) +
                g_FtRendererCurrentEntryIndex4C50CC * 28;
            detail = (FtRendererEntryDetail *)(uintptr_t)*(FtAddress32 *)(void *)(entry + 0x16);
            strcpy(((char *)(g_FtObservedAbsoluteData_004C4FC7 + 0x1)),
                (const char *)(uintptr_t)detail->label_04);
            g_FtRendererStringLengthByOffset4C513C =
                (int32_t)strlen(((char *)(g_FtObservedAbsoluteData_004C4FC7 + 0x1)));
        }
    }

    entry_index = 0;
    object = (FtRendererObject *)(uintptr_t)g_FtRendererCurrentObject4C5298;
    if (object->entry_count_0C > 0) {
        do {
            if (entry_index == g_FtRendererCurrentEntryIndex4C50CC) {
                ft_app_build_renderer_entry_resource(entry_index, 0, 1);
                ft_app_build_renderer_entry_resource(entry_index, 1, 1);
            } else {
                ft_app_build_renderer_entry_resource(entry_index, 0, 0);
                ft_app_build_renderer_entry_resource(entry_index, 1, 0);
            }
            ++entry_index;
            object = (FtRendererObject *)(uintptr_t)g_FtRendererCurrentObject4C5298;
        } while (entry_index < object->entry_count_0C);
    }

    return 1;
}


/* Origine : 0x004118A0 SubmitRenderPlacementRecord. */
void ft_app_submit_render_placement_record(FtRenderPlacementRecord *record, FtAddress32 context)
{
    FtAddress32 saved_context;

    if (record == 0) {
        return;
    }

    if (record->primary_00 != 0) {
        if ((*(int32_t *)(g_FtObservedDataBlock_00404A40_004C50F8 + 0x8)) != 0) {
            DrawSoftwareResourceAtPixelPositionByOffset411A50(
                context,
                ((int32_t)record->x0_04 * (*(int32_t *)g_FtObservedDataBlock_00404A40_004C50D0)) / 3200 + ((*(int32_t *)(g_FtObservedDataBlock_00404A40_004C50F8 + 0x4)) * (*(int32_t *)g_FtObservedDataBlock_00404A40_004C50D0)) / 2,
                ((int32_t)record->y0_06 * (*(int32_t *)(g_FtObservedDataBlock_00404A40_004C50D0 + 0x4))) / 2400 + ((*(int32_t *)(g_FtObservedDataBlock_00404A40_004C50D0 + 0x4)) * (*(int32_t *)(g_FtObservedDataBlock_00404A40_004C50F8 + 0x4))) / 2);
        } else {
            DrawSoftwareResourceAtPixelPositionByOffset411A50(
                context,
                (int32_t)record->x0_04 + ((*(int32_t *)(g_FtObservedDataBlock_00404A40_004C50F8 + 0x4)) * (*(int32_t *)g_FtObservedDataBlock_00404A40_004C50D0)) / 2,
                (int32_t)record->y0_06 + ((*(int32_t *)(g_FtObservedDataBlock_00404A40_004C50D0 + 0x4)) * (*(int32_t *)(g_FtObservedDataBlock_00404A40_004C50F8 + 0x4))) / 2);
        }
    }

    if (record->secondary_0e == 0) {
        return;
    }

    saved_context = g_FtActiveColorLookupTableByOffset5C80A8;
    g_FtActiveColorLookupTableByOffset5C80A8 = g_FtColorLookupTableByOffset525E64;

    if ((*(int32_t *)(g_FtObservedDataBlock_00404A40_004C50F8 + 0x8)) != 0) {
        ft_render_lft_text(
            record->secondary_0e,
            ((FtAddress32 *)(uint32_t)(*(FtAddress32 *)g_FtObservedDataBlock_00404A40_004C50F8))[record->table_index_16],
            ((int32_t)record->x1_12 * (*(int32_t *)g_FtObservedDataBlock_00404A40_004C50D0)) / 3200 + ((*(int32_t *)(g_FtObservedDataBlock_00404A40_004C50F8 + 0x4)) * (*(int32_t *)g_FtObservedDataBlock_00404A40_004C50D0)) / 2,
            ((int32_t)record->y1_14 * (*(int32_t *)(g_FtObservedDataBlock_00404A40_004C50D0 + 0x4))) / 2400 + ((*(int32_t *)(g_FtObservedDataBlock_00404A40_004C50D0 + 0x4)) * (*(int32_t *)(g_FtObservedDataBlock_00404A40_004C50F8 + 0x4))) / 2);
    } else {
        ft_render_lft_text(
            record->secondary_0e,
            ((FtAddress32 *)(uint32_t)(*(FtAddress32 *)g_FtObservedDataBlock_00404A40_004C50F8))[record->table_index_16],
            (int32_t)record->x1_12 + ((*(int32_t *)(g_FtObservedDataBlock_00404A40_004C50F8 + 0x4)) * (*(int32_t *)g_FtObservedDataBlock_00404A40_004C50D0)) / 2,
            (int32_t)record->y1_14 + ((*(int32_t *)(g_FtObservedDataBlock_00404A40_004C50D0 + 0x4)) * (*(int32_t *)(g_FtObservedDataBlock_00404A40_004C50F8 + 0x4))) / 2);
    }

    g_FtActiveColorLookupTableByOffset5C80A8 = saved_context;
}



// FUNCTION: FUNWIN 0x00411A50
int32_t DrawSoftwareResourceAtPixelPositionByOffset411A50(
    uint32_t resource,
    int32_t x,
    int32_t y)
{
    FtFixedScreenPositionPartial position;

    position.x_00 = x << 8;
    position.y_04 = y << 8;
    return ft_render_software_renderer_dispatch1c(resource, &position, NULL);
}



/* Origine : 0x00411A80 BuildRendererEntryResource. */
int32_t ft_app_build_renderer_entry_resource(
    int32_t entry_index,
    int32_t use_secondary_resource,
    int32_t is_current_entry)
{
    uint32_t entry_table_slot_address;
    uint32_t entry_address;
    int32_t record_byte_offset;
    int32_t entry_byte_offset;
    int32_t variant_index;
    uint32_t variants_address;
    int32_t span;
    uint32_t fallback_chain_address;
    uint32_t fallback_record_address;
    uint32_t payload;

    entry_table_slot_address = g_FtRendererCurrentObject4C5298 + 0x10;
    entry_byte_offset = entry_index * 0x1c;
    entry_address = FT_U32(entry_table_slot_address) + entry_byte_offset;
    variants_address = FT_U32(entry_address + 0x0c);
    if (variants_address == 0) {
        return 0;
    }
    if (entry_index < 0 ||
            entry_index >= FT_I32(g_FtRendererCurrentObject4C5298 + 0x0c)) {
        goto invalid_entry;
    }

    variant_index = is_current_entry ^ 1;
    if (FT_I16(entry_address + 0x1a) == 0) {
        variant_index += 2;
        if (FT_U32(entry_address) != 0) {
            span = FT_I32(entry_address + 8) - FT_I32(entry_address + 4);
            variant_index += span * 2 + 2;
        }
    }

    if (use_secondary_resource == 0) {
        record_byte_offset = variant_index * 24;
        payload = FT_U32(variants_address + record_byte_offset);
        if (payload == 0) {
            goto success;
        }
        (*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).metric_x_04 = FT_I16(variants_address + record_byte_offset + 8);
        if ((*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).metric_x_04 < 0) {
            (*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).metric_x_04 = (*(int32_t *)g_FtObservedDataBlock_00404A40_004C50D0);
        }
        variants_address = FT_U32(FT_U32(entry_table_slot_address) + entry_byte_offset + 0x0c);
        (*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).metric_y_08 = FT_I16(variants_address + record_byte_offset + 0x0a);
        if ((*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).metric_y_08 < 0) {
            (*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).metric_y_08 = (*(int32_t *)(g_FtObservedDataBlock_00404A40_004C50D0 + 0x4));
        }
        variants_address = FT_U32(FT_U32(entry_table_slot_address) + entry_byte_offset + 0x0c);
        (*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).metric_z_14 = FT_I16(variants_address + record_byte_offset + 0x0c);
        (*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).reserved_18 = 0;
        (*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).reserved_1c = 0;
        variants_address = FT_U32(FT_U32(entry_table_slot_address) + entry_byte_offset + 0x0c);
        (*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).payload_10 = FT_U32(variants_address + record_byte_offset);
        g_FtRendererResourcePairs4C4CB0[entry_index].first =
            (FtAddress32)ft_render_software_renderer_dispatch20(
                (uint32_t)&(*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110),
                g_FtRendererResourcePairs4C4CB0[entry_index].first);
        return 1;
    }

    if (FT_U32(entry_address) != 0) {
        span = FT_I32(FT_U32(entry_address)) - FT_I32(entry_address + 4);
        variant_index += span * 2;
        record_byte_offset = variant_index * 24;
        payload = FT_U32(variants_address + record_byte_offset + 0x30);
        if (payload == 0) {
            goto success;
        }
        (*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).metric_x_04 = FT_I16(variants_address + record_byte_offset + 0x38);
        if ((*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).metric_x_04 <= 0) {
            (*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).metric_x_04 = (*(int32_t *)g_FtObservedDataBlock_00404A40_004C50D0);
        }
        variants_address = FT_U32(FT_U32(entry_table_slot_address) + entry_byte_offset + 0x0c);
        (*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).metric_y_08 = FT_I16(variants_address + record_byte_offset + 0x3a);
        if ((*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).metric_y_08 <= 0) {
            (*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).metric_y_08 = (*(int32_t *)(g_FtObservedDataBlock_00404A40_004C50D0 + 0x4));
        }
        variants_address = FT_U32(FT_U32(entry_table_slot_address) + entry_byte_offset + 0x0c);
        (*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).metric_z_14 = FT_I16(variants_address + record_byte_offset + 0x3c);
        (*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).reserved_18 = 0;
        (*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).reserved_1c = 0;
        variants_address = FT_U32(FT_U32(entry_table_slot_address) + entry_byte_offset + 0x0c);
        (*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).payload_10 = FT_U32(variants_address + record_byte_offset + 0x30);
        g_FtRendererResourcePairs4C4CB0[entry_index].second =
            (FtAddress32)ft_render_software_renderer_dispatch20(
                (uint32_t)&(*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110),
                g_FtRendererResourcePairs4C4CB0[entry_index].second);
        return 1;
    }

    fallback_chain_address = FT_U32(entry_address + 0x16);
    if (fallback_chain_address == 0) {
        goto success;
    }
    fallback_record_address = FT_U32(fallback_chain_address);
    if (fallback_record_address == 0) {
        goto success;
    }
    payload = FT_U32(fallback_record_address);
    if (payload == 0) {
        goto success;
    }
    (*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).metric_x_04 = FT_I16(fallback_record_address + 8);
    if ((*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).metric_x_04 <= 0) {
        (*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).metric_x_04 = (*(int32_t *)g_FtObservedDataBlock_00404A40_004C50D0);
    }
    fallback_chain_address = FT_U32(FT_U32(entry_table_slot_address) + entry_byte_offset + 0x16);
    fallback_record_address = FT_U32(fallback_chain_address);
    (*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).metric_y_08 = FT_I16(fallback_record_address + 0x0a);
    if ((*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).metric_y_08 <= 0) {
        (*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).metric_y_08 = (*(int32_t *)(g_FtObservedDataBlock_00404A40_004C50D0 + 0x4));
    }
    fallback_chain_address = FT_U32(FT_U32(entry_table_slot_address) + entry_byte_offset + 0x16);
    fallback_record_address = FT_U32(fallback_chain_address);
    (*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).metric_z_14 = FT_I16(fallback_record_address + 0x0c);
    (*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).reserved_18 = 0;
    (*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).reserved_1c = 0;
    {
        uint32_t final_entry_base;
        uint32_t final_chain;
        uint32_t final_record;
        final_entry_base = FT_U32(entry_table_slot_address);
        final_chain = FT_U32(final_entry_base + entry_byte_offset + 0x16);
        final_record = FT_U32(final_chain);
        (*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110).payload_10 = FT_U32(final_record);
        g_FtRendererResourcePairs4C4CB0[entry_index].second =
            (FtAddress32)ft_render_software_renderer_dispatch20(
                (uint32_t)&(*(FtSoftwareResourceDescriptor *)g_FtObservedDescriptorBlock_004C5110),
                g_FtRendererResourcePairs4C4CB0[entry_index].second);
    }

success:
    return 1;
invalid_entry:
    return 0;
}

/* Data of this object in original address order, moved from the
 * reconstruction scaffolding (original .data layout). */

/* Menu labels of the main menu object, named by the key name table. */

// GLOBAL: FUNWIN 0x00492AF0
uint8_t g_FtKeyboardKeyNameStorage[1976] = {
    68, 73, 75, 32, 70, 70, 0, 0, 68, 73, 75, 32, 70, 69, 0, 0,
    68, 73, 75, 32, 70, 68, 0, 0, 68, 73, 75, 32, 70, 67, 0, 0,
    68, 73, 75, 32, 70, 66, 0, 0, 68, 73, 75, 32, 70, 65, 0, 0,
    68, 73, 75, 32, 70, 57, 0, 0, 68, 73, 75, 32, 70, 56, 0, 0,
    68, 73, 75, 32, 70, 55, 0, 0, 68, 73, 75, 32, 70, 54, 0, 0,
    68, 73, 75, 32, 70, 53, 0, 0, 68, 73, 75, 32, 70, 52, 0, 0,
    68, 73, 75, 32, 70, 51, 0, 0, 68, 73, 75, 32, 70, 50, 0, 0,
    68, 73, 75, 32, 70, 49, 0, 0, 68, 73, 75, 32, 70, 48, 0, 0,
    68, 73, 75, 32, 69, 70, 0, 0, 68, 73, 75, 32, 69, 69, 0, 0,
    68, 73, 75, 32, 69, 68, 0, 0, 68, 73, 75, 32, 69, 67, 0, 0,
    68, 73, 75, 32, 69, 66, 0, 0, 68, 73, 75, 32, 69, 65, 0, 0,
    68, 73, 75, 32, 69, 57, 0, 0, 68, 73, 75, 32, 69, 56, 0, 0,
    68, 73, 75, 32, 69, 55, 0, 0, 68, 73, 75, 32, 69, 54, 0, 0,
    68, 73, 75, 32, 69, 53, 0, 0, 68, 73, 75, 32, 69, 52, 0, 0,
    68, 73, 75, 32, 69, 51, 0, 0, 68, 73, 75, 32, 69, 50, 0, 0,
    68, 73, 75, 32, 69, 49, 0, 0, 68, 73, 75, 32, 69, 48, 0, 0,
    68, 73, 75, 32, 68, 70, 0, 0, 68, 73, 75, 32, 68, 69, 0, 0,
    65, 80, 80, 77, 69, 78, 85, 0, 87, 73, 78, 32, 68, 0, 0, 0,
    87, 73, 78, 32, 71, 0, 0, 0, 68, 73, 75, 32, 68, 65, 0, 0,
    68, 73, 75, 32, 68, 57, 0, 0, 68, 73, 75, 32, 68, 56, 0, 0,
    68, 73, 75, 32, 68, 55, 0, 0, 68, 73, 75, 32, 68, 54, 0, 0,
    68, 73, 75, 32, 68, 53, 0, 0, 68, 73, 75, 32, 68, 52, 0, 0,
    83, 85, 80, 80, 82, 0, 0, 0, 73, 78, 83, 69, 82, 0, 0, 0,
    80, 71, 32, 66, 65, 83, 0, 0, 66, 65, 83, 0, 70, 73, 78, 0,
    68, 73, 75, 32, 67, 69, 0, 0, 68, 73, 75, 32, 67, 67, 0, 0,
    68, 73, 75, 32, 67, 65, 0, 0, 80, 71, 32, 72, 65, 85, 84, 0,
    72, 65, 85, 84, 0, 0, 0, 0, 68, 69, 66, 85, 84, 0, 0, 0,
    68, 73, 75, 32, 67, 54, 0, 0, 68, 73, 75, 32, 67, 53, 0, 0,
    68, 73, 75, 32, 67, 52, 0, 0, 68, 73, 75, 32, 67, 51, 0, 0,
    68, 73, 75, 32, 67, 50, 0, 0, 68, 73, 75, 32, 67, 49, 0, 0,
    68, 73, 75, 32, 67, 48, 0, 0, 68, 73, 75, 32, 66, 70, 0, 0,
    68, 73, 75, 32, 66, 69, 0, 0, 68, 73, 75, 32, 66, 68, 0, 0,
    68, 73, 75, 32, 66, 67, 0, 0, 68, 73, 75, 32, 66, 66, 0, 0,
    68, 73, 75, 32, 66, 65, 0, 0, 68, 73, 75, 32, 66, 57, 0, 0,
    65, 76, 84, 32, 71, 82, 0, 0, 73, 77, 80, 82, 32, 69, 67, 82,
    0, 0, 0, 0, 68, 73, 75, 32, 66, 54, 0, 0, 78, 85, 77, 32,
    47, 0, 0, 0, 68, 73, 75, 32, 66, 52, 0, 0, 78, 85, 77, 32,
    44, 0, 0, 0, 68, 73, 75, 32, 66, 50, 0, 0, 68, 73, 75, 32,
    66, 49, 0, 0, 68, 73, 75, 32, 66, 48, 0, 0, 68, 73, 75, 32,
    65, 70, 0, 0, 68, 73, 75, 32, 65, 69, 0, 0, 68, 73, 75, 32,
    65, 68, 0, 0, 68, 73, 75, 32, 65, 67, 0, 0, 68, 73, 75, 32,
    65, 66, 0, 0, 68, 73, 75, 32, 65, 65, 0, 0, 68, 73, 75, 32,
    65, 57, 0, 0, 68, 73, 75, 32, 65, 56, 0, 0, 68, 73, 75, 32,
    65, 55, 0, 0, 68, 73, 75, 32, 65, 54, 0, 0, 68, 73, 75, 32,
    65, 53, 0, 0, 68, 73, 75, 32, 65, 52, 0, 0, 68, 73, 75, 32,
    65, 51, 0, 0, 68, 73, 75, 32, 65, 50, 0, 0, 68, 73, 75, 32,
    65, 49, 0, 0, 68, 73, 75, 32, 65, 48, 0, 0, 68, 73, 75, 32,
    57, 70, 0, 0, 68, 73, 75, 32, 57, 69, 0, 0, 67, 84, 82, 76,
    32, 68, 0, 0, 78, 85, 77, 32, 69, 78, 84, 0, 68, 73, 75, 32,
    57, 66, 0, 0, 68, 73, 75, 32, 57, 65, 0, 0, 68, 73, 75, 32,
    57, 57, 0, 0, 68, 73, 75, 32, 57, 56, 0, 0, 68, 73, 75, 32,
    57, 55, 0, 0, 68, 73, 75, 32, 57, 54, 0, 0, 46, 0, 0, 0,
    68, 73, 75, 32, 57, 52, 0, 0, 95, 0, 0, 0, 64, 0, 0, 0,
    68, 73, 75, 32, 56, 70, 0, 0, 68, 73, 75, 32, 56, 69, 0, 0,
    78, 85, 77, 32, 61, 0, 0, 0, 68, 73, 75, 32, 56, 67, 0, 0,
    68, 73, 75, 32, 56, 66, 0, 0, 68, 73, 75, 32, 56, 65, 0, 0,
    68, 73, 75, 32, 56, 57, 0, 0, 68, 73, 75, 32, 56, 56, 0, 0,
    68, 73, 75, 32, 56, 55, 0, 0, 68, 73, 75, 32, 56, 54, 0, 0,
    68, 73, 75, 32, 56, 53, 0, 0, 68, 73, 75, 32, 56, 52, 0, 0,
    68, 73, 75, 32, 56, 51, 0, 0, 68, 73, 75, 32, 56, 50, 0, 0,
    68, 73, 75, 32, 56, 49, 0, 0, 68, 73, 75, 32, 56, 48, 0, 0,
    68, 73, 75, 32, 55, 70, 0, 0, 68, 73, 75, 32, 55, 69, 0, 0,
    68, 73, 75, 32, 55, 68, 0, 0, 68, 73, 75, 32, 55, 67, 0, 0,
    68, 73, 75, 32, 55, 66, 0, 0, 68, 73, 75, 32, 55, 65, 0, 0,
    68, 73, 75, 32, 55, 57, 0, 0, 68, 73, 75, 32, 55, 56, 0, 0,
    68, 73, 75, 32, 55, 55, 0, 0, 68, 73, 75, 32, 55, 54, 0, 0,
    68, 73, 75, 32, 55, 53, 0, 0, 68, 73, 75, 32, 55, 52, 0, 0,
    68, 73, 75, 32, 55, 51, 0, 0, 68, 73, 75, 32, 55, 50, 0, 0,
    68, 73, 75, 32, 55, 49, 0, 0, 68, 73, 75, 32, 55, 48, 0, 0,
    68, 73, 75, 32, 54, 70, 0, 0, 68, 73, 75, 32, 54, 69, 0, 0,
    68, 73, 75, 32, 54, 68, 0, 0, 68, 73, 75, 32, 54, 67, 0, 0,
    68, 73, 75, 32, 54, 66, 0, 0, 68, 73, 75, 32, 54, 65, 0, 0,
    68, 73, 75, 32, 54, 57, 0, 0, 68, 73, 75, 32, 54, 56, 0, 0,
    68, 73, 75, 32, 54, 55, 0, 0, 70, 49, 53, 0, 70, 49, 52, 0,
    70, 49, 51, 0, 68, 73, 75, 32, 54, 51, 0, 0, 68, 73, 75, 32,
    54, 50, 0, 0, 68, 73, 75, 32, 54, 49, 0, 0, 68, 73, 75, 32,
    54, 48, 0, 0, 68, 73, 75, 32, 53, 70, 0, 0, 68, 73, 75, 32,
    53, 69, 0, 0, 68, 73, 75, 32, 53, 68, 0, 0, 68, 73, 75, 32,
    53, 67, 0, 0, 68, 73, 75, 32, 53, 66, 0, 0, 68, 73, 75, 32,
    53, 65, 0, 0, 68, 73, 75, 32, 53, 57, 0, 0, 70, 49, 50, 0,
    70, 49, 49, 0, 73, 78, 70, 0, 68, 73, 75, 32, 53, 53, 0, 0,
    68, 73, 75, 32, 53, 52, 0, 0, 78, 85, 77, 32, 46, 0, 0, 0,
    78, 85, 77, 32, 48, 0, 0, 0, 78, 85, 77, 32, 51, 0, 0, 0,
    78, 85, 77, 32, 50, 0, 0, 0, 78, 85, 77, 32, 49, 0, 0, 0,
    78, 85, 77, 32, 43, 0, 0, 0, 78, 85, 77, 32, 54, 0, 0, 0,
    78, 85, 77, 32, 53, 0, 0, 0, 78, 85, 77, 32, 52, 0, 0, 0,
    78, 85, 77, 32, 45, 0, 0, 0, 78, 85, 77, 32, 57, 0, 0, 0,
    78, 85, 77, 32, 56, 0, 0, 0, 78, 85, 77, 32, 55, 0, 0, 0,
    65, 82, 82, 32, 68, 69, 70, 0, 86, 69, 82, 82, 32, 78, 85, 77,
    0, 0, 0, 0, 70, 49, 48, 0, 70, 57, 0, 0, 70, 56, 0, 0,
    70, 55, 0, 0, 70, 54, 0, 0, 70, 53, 0, 0, 70, 52, 0, 0,
    70, 51, 0, 0, 70, 50, 0, 0, 70, 49, 0, 0, 86, 69, 82, 82,
    32, 77, 65, 74, 0, 0, 0, 0, 69, 83, 80, 65, 67, 69, 0, 0,
    65, 76, 84, 0, 78, 85, 77, 32, 42, 0, 0, 0, 83, 72, 73, 70,
    84, 32, 68, 0, 33, 0, 0, 0, 58, 0, 0, 0, 59, 0, 0, 0,
    44, 0, 0, 0, 78, 0, 0, 0, 66, 0, 0, 0, 86, 0, 0, 0,
    67, 0, 0, 0, 88, 0, 0, 0, 87, 0, 0, 0, 42, 0, 0, 0,
    83, 72, 73, 70, 84, 32, 71, 0, 67, 65, 82, 82, 69, 0, 0, 0,
    85, 32, 71, 82, 65, 86, 69, 0, 77, 0, 0, 0, 76, 0, 0, 0,
    75, 0, 0, 0, 74, 0, 0, 0, 72, 0, 0, 0, 71, 0, 0, 0,
    70, 0, 0, 0, 68, 0, 0, 0, 83, 0, 0, 0, 81, 0, 0, 0,
    67, 84, 82, 76, 32, 71, 0, 0, 69, 78, 84, 82, 69, 69, 0, 0,
    68, 79, 76, 76, 65, 82, 0, 0, 94, 0, 0, 0, 80, 0, 0, 0,
    79, 0, 0, 0, 73, 0, 0, 0, 85, 0, 0, 0, 89, 0, 0, 0,
    84, 0, 0, 0, 82, 0, 0, 0, 69, 0, 0, 0, 90, 0, 0, 0,
    65, 0, 0, 0, 84, 65, 66, 0, 69, 70, 70, 65, 67, 69, 0, 0,
    61, 0, 0, 0, 45, 0, 0, 0, 69, 83, 67, 65, 80, 69, 0, 0,
    68, 73, 75, 32, 48, 48, 0, 0, 0, 250, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    254, 0, 0, 252, 0, 4, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0
};

// GLOBAL: FUNWIN 0x004932A8
uint8_t g_FtKeyboardScanCodeToCharacter[84] = {
    255, 255, 49, 50, 51, 52, 53, 54, 55, 56, 57, 48,
    45, 61, 255, 255, 65, 90, 69, 82, 84, 89, 85, 73,
    79, 80, 94, 255, 255, 255, 81, 83, 68, 70, 71, 72,
    74, 75, 76, 77, 85, 255, 255, 42, 87, 88, 67, 86,
    66, 78, 44, 59, 58, 33, 255, 42, 255, 32, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 55,
    56, 57, 45, 52, 53, 54, 43, 49, 50, 51, 48, 46
};

// GLOBAL: FUNWIN 0x00493300
uint8_t * g_FtKeyboardScanCodeNames[256] = {
    g_FtKeyboardKeyNameStorage + 1712,
    g_FtKeyboardKeyNameStorage + 1704,
    (uint8_t *)"1",
    (uint8_t *)"2",
    (uint8_t *)"3",
    (uint8_t *)"4",
    (uint8_t *)"5",
    (uint8_t *)"6",
    (uint8_t *)"7",
    (uint8_t *)"8",
    (uint8_t *)"9",
    (uint8_t *)"0",
    g_FtKeyboardKeyNameStorage + 1700,
    g_FtKeyboardKeyNameStorage + 1696,
    g_FtKeyboardKeyNameStorage + 1688,
    g_FtKeyboardKeyNameStorage + 1684,
    g_FtKeyboardKeyNameStorage + 1680,
    g_FtKeyboardKeyNameStorage + 1676,
    g_FtKeyboardKeyNameStorage + 1672,
    g_FtKeyboardKeyNameStorage + 1668,
    g_FtKeyboardKeyNameStorage + 1664,
    g_FtKeyboardKeyNameStorage + 1660,
    g_FtKeyboardKeyNameStorage + 1656,
    g_FtKeyboardKeyNameStorage + 1652,
    g_FtKeyboardKeyNameStorage + 1648,
    g_FtKeyboardKeyNameStorage + 1644,
    g_FtKeyboardKeyNameStorage + 1640,
    g_FtKeyboardKeyNameStorage + 1632,
    g_FtKeyboardKeyNameStorage + 1624,
    g_FtKeyboardKeyNameStorage + 1616,
    g_FtKeyboardKeyNameStorage + 1612,
    g_FtKeyboardKeyNameStorage + 1608,
    g_FtKeyboardKeyNameStorage + 1604,
    g_FtKeyboardKeyNameStorage + 1600,
    g_FtKeyboardKeyNameStorage + 1596,
    g_FtKeyboardKeyNameStorage + 1592,
    g_FtKeyboardKeyNameStorage + 1588,
    g_FtKeyboardKeyNameStorage + 1584,
    g_FtKeyboardKeyNameStorage + 1580,
    g_FtKeyboardKeyNameStorage + 1576,
    g_FtKeyboardKeyNameStorage + 1568,
    g_FtKeyboardKeyNameStorage + 1560,
    g_FtKeyboardKeyNameStorage + 1552,
    g_FtKeyboardKeyNameStorage + 1548,
    g_FtKeyboardKeyNameStorage + 1544,
    g_FtKeyboardKeyNameStorage + 1540,
    g_FtKeyboardKeyNameStorage + 1536,
    g_FtKeyboardKeyNameStorage + 1532,
    g_FtKeyboardKeyNameStorage + 1528,
    g_FtKeyboardKeyNameStorage + 1524,
    g_FtKeyboardKeyNameStorage + 1520,
    g_FtKeyboardKeyNameStorage + 1516,
    g_FtKeyboardKeyNameStorage + 1512,
    g_FtKeyboardKeyNameStorage + 1508,
    g_FtKeyboardKeyNameStorage + 1500,
    g_FtKeyboardKeyNameStorage + 1492,
    g_FtKeyboardKeyNameStorage + 1488,
    g_FtKeyboardKeyNameStorage + 1480,
    g_FtKeyboardKeyNameStorage + 1468,
    g_FtKeyboardKeyNameStorage + 1464,
    g_FtKeyboardKeyNameStorage + 1460,
    g_FtKeyboardKeyNameStorage + 1456,
    g_FtKeyboardKeyNameStorage + 1452,
    g_FtKeyboardKeyNameStorage + 1448,
    g_FtKeyboardKeyNameStorage + 1444,
    g_FtKeyboardKeyNameStorage + 1440,
    g_FtKeyboardKeyNameStorage + 1436,
    g_FtKeyboardKeyNameStorage + 1432,
    g_FtKeyboardKeyNameStorage + 1428,
    g_FtKeyboardKeyNameStorage + 1416,
    g_FtKeyboardKeyNameStorage + 1408,
    g_FtKeyboardKeyNameStorage + 1400,
    g_FtKeyboardKeyNameStorage + 1392,
    g_FtKeyboardKeyNameStorage + 1384,
    g_FtKeyboardKeyNameStorage + 1376,
    g_FtKeyboardKeyNameStorage + 1368,
    g_FtKeyboardKeyNameStorage + 1360,
    g_FtKeyboardKeyNameStorage + 1352,
    g_FtKeyboardKeyNameStorage + 1344,
    g_FtKeyboardKeyNameStorage + 1336,
    g_FtKeyboardKeyNameStorage + 1328,
    g_FtKeyboardKeyNameStorage + 1320,
    g_FtKeyboardKeyNameStorage + 1312,
    g_FtKeyboardKeyNameStorage + 1304,
    g_FtKeyboardKeyNameStorage + 1296,
    g_FtKeyboardKeyNameStorage + 1288,
    g_FtKeyboardKeyNameStorage + 1284,
    g_FtKeyboardKeyNameStorage + 1280,
    g_FtKeyboardKeyNameStorage + 1276,
    g_FtKeyboardKeyNameStorage + 1268,
    g_FtKeyboardKeyNameStorage + 1260,
    g_FtKeyboardKeyNameStorage + 1252,
    g_FtKeyboardKeyNameStorage + 1244,
    g_FtKeyboardKeyNameStorage + 1236,
    g_FtKeyboardKeyNameStorage + 1228,
    g_FtKeyboardKeyNameStorage + 1220,
    g_FtKeyboardKeyNameStorage + 1212,
    g_FtKeyboardKeyNameStorage + 1204,
    g_FtKeyboardKeyNameStorage + 1196,
    g_FtKeyboardKeyNameStorage + 1188,
    g_FtKeyboardKeyNameStorage + 1184,
    g_FtKeyboardKeyNameStorage + 1180,
    g_FtKeyboardKeyNameStorage + 1176,
    g_FtKeyboardKeyNameStorage + 1168,
    g_FtKeyboardKeyNameStorage + 1160,
    g_FtKeyboardKeyNameStorage + 1152,
    g_FtKeyboardKeyNameStorage + 1144,
    g_FtKeyboardKeyNameStorage + 1136,
    g_FtKeyboardKeyNameStorage + 1128,
    g_FtKeyboardKeyNameStorage + 1120,
    g_FtKeyboardKeyNameStorage + 1112,
    g_FtKeyboardKeyNameStorage + 1104,
    g_FtKeyboardKeyNameStorage + 1096,
    g_FtKeyboardKeyNameStorage + 1088,
    g_FtKeyboardKeyNameStorage + 1080,
    g_FtKeyboardKeyNameStorage + 1072,
    g_FtKeyboardKeyNameStorage + 1064,
    g_FtKeyboardKeyNameStorage + 1056,
    g_FtKeyboardKeyNameStorage + 1048,
    g_FtKeyboardKeyNameStorage + 1040,
    g_FtKeyboardKeyNameStorage + 1032,
    g_FtKeyboardKeyNameStorage + 1024,
    g_FtKeyboardKeyNameStorage + 1016,
    g_FtKeyboardKeyNameStorage + 1008,
    g_FtKeyboardKeyNameStorage + 1000,
    g_FtKeyboardKeyNameStorage + 992,
    g_FtKeyboardKeyNameStorage + 984,
    g_FtKeyboardKeyNameStorage + 976,
    g_FtKeyboardKeyNameStorage + 968,
    g_FtKeyboardKeyNameStorage + 960,
    g_FtKeyboardKeyNameStorage + 952,
    g_FtKeyboardKeyNameStorage + 944,
    g_FtKeyboardKeyNameStorage + 936,
    g_FtKeyboardKeyNameStorage + 928,
    g_FtKeyboardKeyNameStorage + 920,
    g_FtKeyboardKeyNameStorage + 912,
    g_FtKeyboardKeyNameStorage + 904,
    g_FtKeyboardKeyNameStorage + 896,
    g_FtKeyboardKeyNameStorage + 888,
    g_FtKeyboardKeyNameStorage + 880,
    g_FtKeyboardKeyNameStorage + 872,
    g_FtKeyboardKeyNameStorage + 864,
    g_FtKeyboardKeyNameStorage + 856,
    g_FtKeyboardKeyNameStorage + 848,
    g_FtKeyboardKeyNameStorage + 1640,
    g_FtKeyboardKeyNameStorage + 844,
    g_FtKeyboardKeyNameStorage + 1512,
    g_FtKeyboardKeyNameStorage + 840,
    g_FtKeyboardKeyNameStorage + 832,
    g_FtKeyboardKeyNameStorage + 828,
    g_FtKeyboardKeyNameStorage + 820,
    g_FtKeyboardKeyNameStorage + 812,
    g_FtKeyboardKeyNameStorage + 804,
    g_FtKeyboardKeyNameStorage + 796,
    g_FtKeyboardKeyNameStorage + 788,
    g_FtKeyboardKeyNameStorage + 780,
    g_FtKeyboardKeyNameStorage + 772,
    g_FtKeyboardKeyNameStorage + 764,
    g_FtKeyboardKeyNameStorage + 756,
    g_FtKeyboardKeyNameStorage + 748,
    g_FtKeyboardKeyNameStorage + 740,
    g_FtKeyboardKeyNameStorage + 732,
    g_FtKeyboardKeyNameStorage + 724,
    g_FtKeyboardKeyNameStorage + 716,
    g_FtKeyboardKeyNameStorage + 708,
    g_FtKeyboardKeyNameStorage + 700,
    g_FtKeyboardKeyNameStorage + 692,
    g_FtKeyboardKeyNameStorage + 684,
    g_FtKeyboardKeyNameStorage + 676,
    g_FtKeyboardKeyNameStorage + 668,
    g_FtKeyboardKeyNameStorage + 660,
    g_FtKeyboardKeyNameStorage + 652,
    g_FtKeyboardKeyNameStorage + 644,
    g_FtKeyboardKeyNameStorage + 636,
    g_FtKeyboardKeyNameStorage + 628,
    g_FtKeyboardKeyNameStorage + 620,
    g_FtKeyboardKeyNameStorage + 612,
    g_FtKeyboardKeyNameStorage + 604,
    g_FtKeyboardKeyNameStorage + 596,
    g_FtKeyboardKeyNameStorage + 588,
    g_FtKeyboardKeyNameStorage + 580,
    g_FtKeyboardKeyNameStorage + 572,
    g_FtKeyboardKeyNameStorage + 564,
    g_FtKeyboardKeyNameStorage + 552,
    g_FtKeyboardKeyNameStorage + 544,
    g_FtKeyboardKeyNameStorage + 536,
    g_FtKeyboardKeyNameStorage + 528,
    g_FtKeyboardKeyNameStorage + 520,
    g_FtKeyboardKeyNameStorage + 512,
    g_FtKeyboardKeyNameStorage + 504,
    g_FtKeyboardKeyNameStorage + 496,
    g_FtKeyboardKeyNameStorage + 488,
    g_FtKeyboardKeyNameStorage + 480,
    g_FtKeyboardKeyNameStorage + 472,
    g_FtKeyboardKeyNameStorage + 464,
    g_FtKeyboardKeyNameStorage + 456,
    g_FtKeyboardKeyNameStorage + 448,
    g_FtKeyboardKeyNameStorage + 440,
    g_FtKeyboardKeyNameStorage + 432,
    g_FtKeyboardKeyNameStorage + 424,
    g_FtKeyboardKeyNameStorage + 416,
    g_FtKeyboardKeyNameStorage + 408,
    g_FtKeyboardKeyNameStorage + 400,
    (uint8_t *)"GAUCHE",
    g_FtKeyboardKeyNameStorage + 392,
    (uint8_t *)"DROITE",
    g_FtKeyboardKeyNameStorage + 384,
    g_FtKeyboardKeyNameStorage + 380,
    g_FtKeyboardKeyNameStorage + 376,
    g_FtKeyboardKeyNameStorage + 368,
    g_FtKeyboardKeyNameStorage + 360,
    g_FtKeyboardKeyNameStorage + 352,
    g_FtKeyboardKeyNameStorage + 344,
    g_FtKeyboardKeyNameStorage + 336,
    g_FtKeyboardKeyNameStorage + 328,
    g_FtKeyboardKeyNameStorage + 320,
    g_FtKeyboardKeyNameStorage + 312,
    g_FtKeyboardKeyNameStorage + 304,
    g_FtKeyboardKeyNameStorage + 296,
    g_FtKeyboardKeyNameStorage + 288,
    g_FtKeyboardKeyNameStorage + 280,
    g_FtKeyboardKeyNameStorage + 272,
    g_FtKeyboardKeyNameStorage + 264,
    g_FtKeyboardKeyNameStorage + 256,
    g_FtKeyboardKeyNameStorage + 248,
    g_FtKeyboardKeyNameStorage + 240,
    g_FtKeyboardKeyNameStorage + 232,
    g_FtKeyboardKeyNameStorage + 224,
    g_FtKeyboardKeyNameStorage + 216,
    g_FtKeyboardKeyNameStorage + 208,
    g_FtKeyboardKeyNameStorage + 200,
    g_FtKeyboardKeyNameStorage + 192,
    g_FtKeyboardKeyNameStorage + 184,
    g_FtKeyboardKeyNameStorage + 176,
    g_FtKeyboardKeyNameStorage + 168,
    g_FtKeyboardKeyNameStorage + 160,
    g_FtKeyboardKeyNameStorage + 152,
    g_FtKeyboardKeyNameStorage + 144,
    g_FtKeyboardKeyNameStorage + 136,
    g_FtKeyboardKeyNameStorage + 128,
    g_FtKeyboardKeyNameStorage + 120,
    g_FtKeyboardKeyNameStorage + 112,
    g_FtKeyboardKeyNameStorage + 104,
    g_FtKeyboardKeyNameStorage + 96,
    g_FtKeyboardKeyNameStorage + 88,
    g_FtKeyboardKeyNameStorage + 80,
    g_FtKeyboardKeyNameStorage + 72,
    g_FtKeyboardKeyNameStorage + 64,
    g_FtKeyboardKeyNameStorage + 56,
    g_FtKeyboardKeyNameStorage + 48,
    g_FtKeyboardKeyNameStorage + 40,
    g_FtKeyboardKeyNameStorage + 32,
    g_FtKeyboardKeyNameStorage + 24,
    g_FtKeyboardKeyNameStorage + 16,
    g_FtKeyboardKeyNameStorage + 8,
    g_FtKeyboardKeyNameStorage + 0,
};

/* End of moved data. */

extern uint8_t g_FtObservedAbsoluteData_004C4E48[8];

extern uint8_t g_FtObservedAbsoluteData_004C4E54[4];

extern int32_t g_FtInputCounterByOffset4C4E5C;

extern uint8_t g_FtObservedAbsoluteData_004C4FC7[261];

extern FtAddress32 g_FtObservedDataBlock_00404A40_004C50DC;

extern FtAddress32 g_FtInputStateByteTableBase;

extern uint8_t g_FtObservedDataBlock_00404A40_004C50E4[16];

extern int32_t g_FtSoundQueueEnabledByOffset4C50F4;

extern long g_FtObservedAbsoluteData_004C510C;

extern unsigned char g_FtObservedDescriptorBlock_004C5110[32];

extern uint8_t g_FtObservedAbsoluteData_004C5138[4];

extern uint8_t g_FtObservedAbsoluteData_004C5180[8];

} /* extern "C" */
