/*
 * Releases, builds, selects and updates records derived from level-mesh data.
 *
 * Probable original compilation unit candidate: 0x00401850-0x004022A2
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include <stdlib.h>

#include "base_types.h"
#include "application/level_mesh_processing.h"

typedef struct FtNestedAllocationRecord {
    int allocation_count;
    unsigned int frame_slots[2];
    FtAddress32 coordinate_pairs;
    FtAddress32 frame_values;
    void **object_lists;
} FtNestedAllocationRecord;

typedef struct FtLevelMeshEntry {
    unsigned int type_and_flags;
    unsigned int words_after_type[3];      /* non lus ici */
    int first_x;
    int first_y;
    int second_x;
    int second_y;
    int third_x;
    int third_y;
    unsigned int tag_and_flags;
} FtLevelMeshEntry;

typedef struct FtWorldSpatialMeshSource {
    unsigned int first_word;               /* non écrit ici, lu par l'allocateur d'objets */
    FtAddress32 mesh_record;
    int mode;
} FtWorldSpatialMeshSource;

#define FT_NESTED_RECORD_TABLE g_app_nested_allocation_record_table
#define FT_NESTED_RECORD_COUNT g_app_nested_allocation_record_count
#define FT_NESTED_RECORDS g_app_nested_allocation_record_table
#define FT_CURRENT_NESTED_RECORD FT_NESTED_RECORDS[FT_NESTED_RECORD_COUNT]
#define FT_CURRENT_NESTED_RECORD_PLAIN g_app_nested_allocation_record_table[g_app_nested_allocation_record_count]
#define FT_NESTED_RECORD_AT_OFFSET(byte_offset) \
    (*(FtNestedAllocationRecord **)((char *)FT_NESTED_RECORD_TABLE + (unsigned int)(byte_offset)))

/* Defined by the world scene file (0x005C5390). */
extern FtAddress32 g_world_spatial_free_list;
/* Defined by the palette file (its first datum, 0x0047C67C). */
extern FtAddress32 g_gfx_secondary_signed_square_lookup_center_pointer;

/* Origine : 0x0047C044 g_FtNestedAllocationRecordTable. */
FtNestedAllocationRecord **g_app_nested_allocation_record_table = 0;
/* Origine : 0x0047C048 g_FtNestedAllocationRecordCount. */
int g_app_nested_allocation_record_count = 0;

/* Squares of -299..299. The code addresses the table from its centre
 * (index 299, 0x005C3AA0) and writes both halves from there. */
/* Origine : 0x005C35F4 g_FtSecondarySignedSquareLookupCenter. */
int g_app_secondary_signed_square_lookup_center[599];

/* Origine : 0x00401850 ReleaseNestedAllocationRecordTable. */
/*
 * Releases every nested allocation record and its owned allocations.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_release_nested_allocation_record_table(void)
{
    int record_index;
    int allocation_index;

    if (g_app_nested_allocation_record_count != 0 && g_app_nested_allocation_record_table != 0) {
        for (record_index = 0; record_index < g_app_nested_allocation_record_count; record_index++) {
            for (allocation_index = 0;
                 allocation_index < g_app_nested_allocation_record_table[record_index]->allocation_count;
                 allocation_index++) {
                if (g_app_nested_allocation_record_table[record_index]->object_lists[allocation_index] != NULL) {
                    free(g_app_nested_allocation_record_table[record_index]->object_lists[allocation_index]);
                }
            }
            if (g_app_nested_allocation_record_table[record_index]->coordinate_pairs != 0) {
                free((void *)(uintptr_t)g_app_nested_allocation_record_table[record_index]->coordinate_pairs);
            }
            if (g_app_nested_allocation_record_table[record_index]->frame_values != 0) {
                free((void *)(uintptr_t)g_app_nested_allocation_record_table[record_index]->frame_values);
            }
            if (g_app_nested_allocation_record_table[record_index] != NULL) {
                free(g_app_nested_allocation_record_table[record_index]);
            }
        }
        free(g_app_nested_allocation_record_table);
        g_app_nested_allocation_record_table = NULL;
    }
    g_app_nested_allocation_record_count = 0;
}


/* Origine : 0x00401950 ReleaseSessionResourceCollection. */
/*
 * Performs the second observed release pass over the session record table.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_release_session_resource_collection(void)
{
    int record_index;
    int allocation_index;

    if (g_app_nested_allocation_record_count != 0 && g_app_nested_allocation_record_table != 0) {
        for (record_index = 0; record_index < g_app_nested_allocation_record_count; record_index++) {
            for (allocation_index = 0;
                 allocation_index < g_app_nested_allocation_record_table[record_index]->allocation_count;
                 allocation_index++) {
                if (g_app_nested_allocation_record_table[record_index]->object_lists[allocation_index] != NULL) {
                    free(g_app_nested_allocation_record_table[record_index]->object_lists[allocation_index]);
                }
            }
            if (g_app_nested_allocation_record_table[record_index]->coordinate_pairs != 0) {
                free((void *)(uintptr_t)g_app_nested_allocation_record_table[record_index]->coordinate_pairs);
            }
            if (g_app_nested_allocation_record_table[record_index]->frame_values != 0) {
                free((void *)(uintptr_t)g_app_nested_allocation_record_table[record_index]->frame_values);
            }
            if (g_app_nested_allocation_record_table[record_index] != NULL) {
                free(g_app_nested_allocation_record_table[record_index]);
            }
        }
        free(g_app_nested_allocation_record_table);
        g_app_nested_allocation_record_table = NULL;
    }
    g_app_nested_allocation_record_count = 0;
}


/* Helpers defined after the routines that call them. */
int ft_app_initialize_nested_allocation_record_and_count_mesh_entries(
    unsigned int *mesh_record);
FtAddress32 ft_app_collect_accepted_mesh_entries(
    FtAddress32 output_cursor,
    unsigned int *mesh_record,
    unsigned int required_tag,
    unsigned int minimum_x,
    unsigned int minimum_y,
    unsigned int maximum_x,
    unsigned int maximum_y);
FtAddress32 ft_app_advance_output_cursor_for_accepted_mesh_entries(
    FtAddress32 output_cursor,
    unsigned int *mesh_record,
    unsigned int required_tag,
    unsigned int minimum_x,
    unsigned int minimum_y,
    unsigned int maximum_x,
    unsigned int maximum_y);
int ft_app_is_mesh_entry_accepted_by_bounds(
    unsigned int *mesh_entry, int required_tag,
    int minimum_x, int minimum_y, int maximum_x, int maximum_y);
int ft_app_is_tagged_point_within_bounds(
    int tag,
    int x,
    int y,
    int required_tag,
    int minimum_x,
    int minimum_y,
    int maximum_x,
    int maximum_y);

/* Origine : 0x00401A50 BuildNestedAllocationRecordFromLevelMesh. */
/*
 * Builds one nested allocation record and its spatial-object lists.
 *
 * Parameters:
 *   mesh_record: packed level-mesh record to convert.
 *   mode: spatial-source mode required while collecting matching meshes.
 * Returns: nothing.
 *
 * The main loop is written with plain indexed accesses through
 * table[count]: MSVC 4.2 hoists the record itself into EBP/EBX over each
 * duplicate scan and derives the byte offsets, exactly as the original.
 * A distinct byte counter (accepted_count) serves the first pass and the
 * list pointer (output_cursor) the second; sharing one variable moves the
 * list reload registers. Remaining known difference: ECX/EDX swapped for the
 * count/table pair in the first collection call and the list reload.
 */
void ft_app_build_nested_allocation_record_from_level_mesh(unsigned int *mesh_record,int mode)
{
    int32_t record_index;
    int entry_index;
    int previous_index;
    int entry_count;
    int duplicate;
    int masked_value;
    int entry_type;
    unsigned int mesh_word_index;
    FtNestedAllocationRecord **old_table;
    FtAddress32 output_cursor;
    FtAddress32 source_address;
    unsigned char *entry_cursor;
    unsigned int accepted_count;

    /* Grow the record table by one slot and copy the previous pointers. */
    old_table = g_app_nested_allocation_record_table;
    g_app_nested_allocation_record_table = (FtNestedAllocationRecord **)malloc((unsigned int)g_app_nested_allocation_record_count * sizeof(FtAddress32) + sizeof(FtAddress32));

    entry_count = g_app_nested_allocation_record_count;
    record_index = 0;
    if (entry_count > record_index) {
        do {
            ((FtAddress32 *)(uintptr_t)FT_NESTED_RECORD_TABLE)[record_index] = ((FtAddress32 *)(uintptr_t)old_table)[record_index];
            ++record_index;
        } while (g_app_nested_allocation_record_count > record_index);
    }

    FT_CURRENT_NESTED_RECORD = (FtNestedAllocationRecord *)malloc(sizeof(FtNestedAllocationRecord));
    if (old_table != NULL) free(old_table);

    entry_count = ft_app_initialize_nested_allocation_record_and_count_mesh_entries(mesh_record);
    FT_CURRENT_NESTED_RECORD->object_lists = (void **)malloc((unsigned int)entry_count * sizeof(FtAddress32));
    FT_CURRENT_NESTED_RECORD->coordinate_pairs = (FtAddress32)(uintptr_t)malloc((unsigned int)entry_count * 2 * sizeof(int));
    FT_NESTED_RECORDS[g_app_nested_allocation_record_count]->frame_values = (FtAddress32)(uintptr_t)malloc((unsigned int)entry_count * sizeof(unsigned int));
    FT_CURRENT_NESTED_RECORD->allocation_count = 0;
    source_address = (FtAddress32)(uintptr_t)FT_CURRENT_NESTED_RECORD;
    ((FtNestedAllocationRecord *)(uintptr_t)source_address)->frame_slots[0] = 1;
    FT_CURRENT_NESTED_RECORD->frame_slots[1] = 0;

    /* Copy the masked coordinates and tags of the accepted mesh entries. */
    entry_count = (int)mesh_record[1];
    mesh_word_index = mesh_record[0] * 3 + 2;
    entry_index = 0;
    if (entry_count > 0) {
        entry_cursor = (unsigned char *)(mesh_record + mesh_word_index);
        do {
            entry_type = *(unsigned int *)entry_cursor & 255;
            if (entry_type < 17 || entry_type == 20) break;
            masked_value = *(int *)(entry_cursor + 16) & (int)0xFFFFC000u;
            ((int *)(uintptr_t)FT_CURRENT_NESTED_RECORD->coordinate_pairs)[entry_index * 2] = masked_value;
            masked_value = *(int *)(entry_cursor + 20) & (int)0xFFFFC000u;
            ((int *)(uintptr_t)FT_NESTED_RECORDS[g_app_nested_allocation_record_count]->coordinate_pairs)[entry_index * 2 + 1] = masked_value;
            masked_value = *(int *)(entry_cursor + 40) & (int)0xFFFF0000u;
            ((unsigned int *)(uintptr_t)FT_NESTED_RECORDS[g_app_nested_allocation_record_count]->frame_values)[entry_index] = (unsigned int)masked_value;
            ++FT_CURRENT_NESTED_RECORD_PLAIN->allocation_count;
            entry_cursor += sizeof(FtLevelMeshEntry);
            ++entry_index;
        } while (entry_count > entry_index);
    }

    /* Per-entry views of the current record; the compiler reloads
     * table[count] after every call or store, as the original does. */
#define FT_CURRENT_RECORD FT_CURRENT_NESTED_RECORD_PLAIN
#define FT_CURRENT_FRAME_VALUES ((unsigned int *)(uintptr_t)FT_CURRENT_RECORD->frame_values)
#define FT_CURRENT_COORDINATES ((int *)(uintptr_t)FT_CURRENT_RECORD->coordinate_pairs)
#define FT_CURRENT_OBJECT_LISTS ((FtAddress32 *)(uintptr_t)FT_CURRENT_RECORD->object_lists)
#define FT_SPATIAL_SOURCE ((FtWorldSpatialMeshSource *)(uintptr_t)source_address)
    entry_count = FT_CURRENT_RECORD->allocation_count;
    if (entry_count > 0) {
        for (entry_index = 0; entry_index < FT_CURRENT_RECORD->allocation_count; entry_index++) {
            /* First pass: count the bytes of the accepted objects, skipping
             * an entry that duplicates an earlier tag and cell. */
            accepted_count = 0;
            duplicate = 0;
            for (previous_index = 0; previous_index < entry_index; previous_index++) {
                if (FT_CURRENT_FRAME_VALUES[previous_index] == FT_CURRENT_FRAME_VALUES[entry_index]
                    && FT_CURRENT_COORDINATES[previous_index * 2] == FT_CURRENT_COORDINATES[entry_index * 2]
                    && FT_CURRENT_COORDINATES[previous_index * 2 + 1] == FT_CURRENT_COORDINATES[entry_index * 2 + 1])
                    duplicate = 1;
            }
            if (!duplicate) {
                /* The spatial free list holds at most 100000 pointers and ends on -1. */
                for (previous_index = 0; previous_index < 100000; previous_index++) {
                    source_address = ((FtAddress32 *)(uintptr_t)g_world_spatial_free_list)[previous_index];
                    if (source_address == (FtAddress32)-1) break;
                    if (FT_SPATIAL_SOURCE->mesh_record && FT_SPATIAL_SOURCE->mode == mode)
                        accepted_count = ft_app_advance_output_cursor_for_accepted_mesh_entries(accepted_count, (unsigned int *)(uintptr_t)FT_SPATIAL_SOURCE->mesh_record,
                            FT_CURRENT_FRAME_VALUES[entry_index],
                            FT_CURRENT_COORDINATES[entry_index * 2], FT_CURRENT_COORDINATES[entry_index * 2 + 1],
                            FT_CURRENT_COORDINATES[entry_index * 2] + 0x4000, FT_CURRENT_COORDINATES[entry_index * 2 + 1] + 0x4000);
                }
            }
            /* Bytes to pointers, shifted in place (SHR then LEA in the original),
             * plus room for the terminating zero. */
            accepted_count >>= 2;
            FT_CURRENT_RECORD->object_lists[entry_index] = malloc(accepted_count * 4 + 8);
            /* Second pass: fill the list, re-reading it through the record. */
            output_cursor = FT_CURRENT_OBJECT_LISTS[entry_index];
            duplicate = 0;
            for (previous_index = 0; previous_index < entry_index; previous_index++) {
                if (FT_CURRENT_FRAME_VALUES[previous_index] == FT_CURRENT_FRAME_VALUES[entry_index]
                    && FT_CURRENT_COORDINATES[previous_index * 2] == FT_CURRENT_COORDINATES[entry_index * 2]
                    && FT_CURRENT_COORDINATES[previous_index * 2 + 1] == FT_CURRENT_COORDINATES[entry_index * 2 + 1])
                    duplicate = 1;
            }
            if (!duplicate) {
                for (previous_index = 0; previous_index < 100000; previous_index++) {
                    source_address = ((FtAddress32 *)(uintptr_t)g_world_spatial_free_list)[previous_index];
                    if (source_address == (FtAddress32)-1) break;
                    if (FT_SPATIAL_SOURCE->mesh_record && FT_SPATIAL_SOURCE->mode == mode)
                        output_cursor = ft_app_collect_accepted_mesh_entries(output_cursor, (unsigned int *)(uintptr_t)FT_SPATIAL_SOURCE->mesh_record,
                            FT_CURRENT_FRAME_VALUES[entry_index],
                            FT_CURRENT_COORDINATES[entry_index * 2], FT_CURRENT_COORDINATES[entry_index * 2 + 1],
                            FT_CURRENT_COORDINATES[entry_index * 2] + 0x4000, FT_CURRENT_COORDINATES[entry_index * 2 + 1] + 0x4000);
                }
            }
            *(FtAddress32 *)(uintptr_t)output_cursor = 0;
        }
        /* The record only counts when it holds at least one entry. */
        ++g_app_nested_allocation_record_count;
    }
#undef FT_CURRENT_RECORD
#undef FT_CURRENT_FRAME_VALUES
#undef FT_CURRENT_COORDINATES
#undef FT_CURRENT_OBJECT_LISTS
#undef FT_SPATIAL_SOURCE
}


/* Origine : 0x00401E90 InitializeNestedAllocationRecordAndCountMeshEntries. */
/*
 * Initializes the current record and counts its eligible mesh entries.
 *
 * Parameters:
 *   mesh_record: packed mesh record containing its count and entry offset.
 * Returns: number of entries visited before a terminating entry type.
 */
int ft_app_initialize_nested_allocation_record_and_count_mesh_entries(
    unsigned int *mesh_record)
{
    int entry_index;
    int entry_count;
    unsigned int mesh_word_index;
    unsigned int *mesh_entry;
    int entry_type;
    FtNestedAllocationRecord **records;

    FT_NESTED_RECORDS[FT_NESTED_RECORD_COUNT]->allocation_count = 0;
    records = FT_NESTED_RECORDS;
    records[g_app_nested_allocation_record_count]->frame_slots[0] = 1;
    FT_NESTED_RECORDS[FT_NESTED_RECORD_COUNT]->frame_slots[1] = 0;

    entry_index = 0;
    entry_count = (int)mesh_record[1];
    mesh_word_index = mesh_record[0] * 3 + 2;
    if (entry_count > 0) {
        mesh_entry = mesh_record + mesh_word_index;
        do {
            entry_type = (int)(*mesh_entry & 255);
            if (entry_type < 17 || entry_type == 20) {
                break;
            }
            mesh_entry += 44 / sizeof(unsigned int);
            ++entry_index;
        } while (entry_count > entry_index);
    }

    return entry_index;
}


/* Origine : 0x00401F00 ApplyNestedAllocationRecordFrameDeltas. */
/*
 * Applies the difference between two recorded frames to every linked object.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_apply_nested_allocation_record_frame_deltas(void)
{
    int record_index;
    unsigned int record_offset;
    int record_count;
    int allocation_index;
    int allocation_count;
    int previous_slot;
    int current_slot;
    int previous_value;
    int current_value;
    int current_x;
    int previous_x;
    int previous_y;
    int current_y;
    FtNestedAllocationRecord *record;
    int *coordinate_pairs;
    int *frame_values;
    FtAddress32 *object_cursor;

    record_index = 0;
    record_count = FT_NESTED_RECORD_COUNT;
    if (record_count > record_index) {
        record_offset = 0;
        do {
            allocation_index = 0;
            record = FT_NESTED_RECORD_AT_OFFSET(record_offset);
            if (record->allocation_count > 0) {
                do {
                    record = FT_NESTED_RECORD_AT_OFFSET(record_offset);
                    allocation_count = record->allocation_count;
                    previous_slot =
                        ((int)record->frame_slots[1] + allocation_index) %
                        allocation_count;
                    frame_values = (int *)(uintptr_t)record->frame_values;
                    previous_value = frame_values[previous_slot];
                    current_slot =
                        ((int)record->frame_slots[0] + allocation_index) %
                        allocation_count;
                    current_value = frame_values[current_slot];
                    coordinate_pairs =
                        (int *)(uintptr_t)record->coordinate_pairs;
                    previous_x = coordinate_pairs[previous_slot * 2];
                    current_x = coordinate_pairs[current_slot * 2];
                    previous_y =
                        coordinate_pairs[previous_slot * 2 + 1];
                    current_y =
                        coordinate_pairs[current_slot * 2 + 1];
                    object_cursor = (FtAddress32 *)
                        record->object_lists[allocation_index];
                    while (*object_cursor != 0) {
                        ((int *)(uintptr_t)*object_cursor++)[10] +=
                            current_value - previous_value;
                        ((int *)(uintptr_t)object_cursor[-1])[4] +=
                            current_x - previous_x;
                        ((int *)(uintptr_t)object_cursor[-1])[6] +=
                            current_x - previous_x;
                        ((int *)(uintptr_t)object_cursor[-1])[8] +=
                            current_x - previous_x;
                        ((int *)(uintptr_t)object_cursor[-1])[5] +=
                            current_y - previous_y;
                        ((int *)(uintptr_t)object_cursor[-1])[7] +=
                            current_y - previous_y;
                        ((int *)(uintptr_t)object_cursor[-1])[9] +=
                            current_y - previous_y;
                    }
                    ++allocation_index;
                    record = FT_NESTED_RECORD_AT_OFFSET(record_offset);
                } while (record->allocation_count > allocation_index);
            }
            record = FT_NESTED_RECORD_AT_OFFSET(record_offset);
            record->frame_slots[1] = record->frame_slots[0];
            record = FT_NESTED_RECORD_AT_OFFSET(record_offset);
            ++record->frame_slots[0];
            record_offset += sizeof(FtAddress32);
            ++record_index;
            record_count = FT_NESTED_RECORD_COUNT;
        } while (record_count > record_index);
    }
}

/* Origine : 0x00402050 CollectAcceptedMeshEntries. */
/*
 * Collects mesh entries whose three tagged points lie inside the bounds.
 *
 * Parameters:
 *   output_cursor: address of the next output pointer slot.
 *   mesh_record: packed mesh record to scan.
 *   required_tag: tag required on every tested point.
 *   minimum_x: inclusive lower horizontal bound.
 *   minimum_y: inclusive lower vertical bound.
 *   maximum_x: inclusive upper horizontal bound.
 *   maximum_y: inclusive upper vertical bound.
 * Returns: address immediately after the last pointer written.
 */
FtAddress32 ft_app_collect_accepted_mesh_entries(
    FtAddress32 output_cursor,
    unsigned int *mesh_record,
    unsigned int required_tag,
    unsigned int minimum_x,
    unsigned int minimum_y,
    unsigned int maximum_x,
    unsigned int maximum_y)
{
    int entry_index;
    FtLevelMeshEntry *mesh_entry;
    int entry_count;
    unsigned int mesh_word_index;
    int entry_type;

    entry_count = (int)mesh_record[1];
    mesh_word_index = mesh_record[0] * 3 + 2;
    entry_index = 0;
    if (entry_count > 0) {
        mesh_entry = (FtLevelMeshEntry *)(mesh_record + mesh_word_index);
        do {
            entry_type = (int)(mesh_entry->type_and_flags & 255);
            if (entry_type < 17 || entry_type == 20) {
                break;
            }
            if (ft_app_is_mesh_entry_accepted_by_bounds(
                    (unsigned int *)mesh_entry,
                    required_tag, minimum_x, minimum_y,
                    maximum_x, maximum_y)) {
                *(FtAddress32 *)(uintptr_t)output_cursor =
                    (FtAddress32)(uintptr_t)mesh_entry;
                output_cursor += sizeof(FtAddress32);
            }
            ++mesh_entry;
            ++entry_index;
        } while (entry_count > entry_index);
    }

    return output_cursor;
}


/* Origine : 0x004020E0 AdvanceOutputCursorForAcceptedMeshEntries. */
/*
 * Advances an output cursor once for each accepted mesh entry.
 *
 * Parameters:
 *   output_cursor: address of the next hypothetical output slot.
 *   mesh_record: packed mesh record to scan.
 *   required_tag: tag required on every tested point.
 *   minimum_x: inclusive lower horizontal bound.
 *   minimum_y: inclusive lower vertical bound.
 *   maximum_x: inclusive upper horizontal bound.
 *   maximum_y: inclusive upper vertical bound.
 * Returns: address immediately after the accepted entries.
 */
FtAddress32 ft_app_advance_output_cursor_for_accepted_mesh_entries(
    FtAddress32 output_cursor,
    unsigned int *mesh_record,
    unsigned int required_tag,
    unsigned int minimum_x,
    unsigned int minimum_y,
    unsigned int maximum_x,
    unsigned int maximum_y)
{
    FtLevelMeshEntry *mesh_entry;
    int entry_count;
    int entry_index;
    unsigned int mesh_word_index;
    int entry_type;

    entry_count = (int)mesh_record[1];
    mesh_word_index = mesh_record[0] * 3 + 2;
    entry_index = 0;
    if (entry_count > 0) {
        mesh_entry = (FtLevelMeshEntry *)(mesh_record + mesh_word_index);
        do {
            entry_type = (int)(mesh_entry->type_and_flags & 255);
            if (entry_type < 17 || entry_type == 20) {
                break;
            }
            if (ft_app_is_mesh_entry_accepted_by_bounds(
                    (unsigned int *)mesh_entry,
                    required_tag, minimum_x, minimum_y,
                    maximum_x, maximum_y)) {
                output_cursor += sizeof(FtAddress32);
            }
            ++mesh_entry;
            ++entry_index;
        } while (entry_count > entry_index);
    }

    return output_cursor;
}

/* Origine : 0x00402170 IsMeshEntryAcceptedByBounds. */
/*
 * Verifies that all three tagged points of a mesh entry lie in the bounds.
 *
 * Parameters:
 *   mesh_entry: packed mesh entry containing three coordinate pairs and a tag.
 *   required_tag: tag required on every point.
 *   minimum_x: inclusive lower horizontal bound.
 *   minimum_y: inclusive lower vertical bound.
 *   maximum_x: inclusive upper horizontal bound.
 *   maximum_y: inclusive upper vertical bound.
 * Returns: 1 when all three points are accepted, otherwise 0.
 */
int ft_app_is_mesh_entry_accepted_by_bounds(
    unsigned int *mesh_entry,
    int required_tag,
    int minimum_x,
    int minimum_y,
    int maximum_x,
    int maximum_y)
{
    if (!ft_app_is_tagged_point_within_bounds(
            (int)mesh_entry[10], (int)mesh_entry[4], (int)mesh_entry[5],
            required_tag, minimum_x, minimum_y, maximum_x, maximum_y)) {
        goto rejected;
    }
    if (!ft_app_is_tagged_point_within_bounds(
            (int)mesh_entry[10], (int)mesh_entry[6], (int)mesh_entry[7],
            required_tag, minimum_x, minimum_y, maximum_x, maximum_y)) {
        goto rejected;
    }
    if (!ft_app_is_tagged_point_within_bounds(
            (int)mesh_entry[10], (int)mesh_entry[8], (int)mesh_entry[9],
            required_tag, minimum_x, minimum_y, maximum_x, maximum_y)) {
        goto rejected;
    }
    return 1;

rejected:
    return 0;
}


/* Origine : 0x00402210 IsTaggedPointWithinBounds. */
/*
 * Tests one tagged point against an inclusive rectangle.
 *
 * Parameters:
 *   tag: tag carried by the point.
 *   x: horizontal coordinate.
 *   y: vertical coordinate.
 *   required_tag: tag required by the caller.
 *   minimum_x: inclusive lower horizontal bound.
 *   minimum_y: inclusive lower vertical bound.
 *   maximum_x: inclusive upper horizontal bound.
 *   maximum_y: inclusive upper vertical bound.
 * Returns: 1 when the tag and coordinates are accepted, otherwise 0.
 */
int ft_app_is_tagged_point_within_bounds(
    int tag,
    int x,
    int y,
    int required_tag,
    int minimum_x,
    int minimum_y,
    int maximum_x,
    int maximum_y)
{


    if (required_tag != tag) {
        return 0;
    }
    if (x >= minimum_x && x <= maximum_x) {
        if (y >= minimum_y && y <= maximum_y) {
            return 1;
        }
    }
    return 0;
}


/* Origine : 0x00402250 NoOpOneArgument. */
/*
 * Accepts one value and intentionally performs no operation.
 *
 * Parameters:
 *   unused: ignored value retained by the original call contract.
 * Returns: nothing.
 */
void ft_app_no_op_one_argument(int unused)
{
    (void)unused;
}


/* Origine : 0x00402260 InitializeSecondarySignedSquareLookupTable. */
/*
 * Lazily fills the secondary lookup table with squares for -299 through 299.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_initialize_secondary_signed_square_lookup_table(void)
{
    int byte_offset;
    int index;
    int *center;

    center = &g_app_secondary_signed_square_lookup_center[299];
    if ((int *)(uintptr_t)g_gfx_secondary_signed_square_lookup_center_pointer
            != center) {
        g_gfx_secondary_signed_square_lookup_center_pointer =
            (FtAddress32)(uintptr_t)center;
        index = 0;
        do {
            byte_offset = (unsigned int)index * sizeof(int);
            *(int *)(uintptr_t)(
                byte_offset + g_gfx_secondary_signed_square_lookup_center_pointer) =
                    index * index;
            *(int *)(uintptr_t)(
                g_gfx_secondary_signed_square_lookup_center_pointer - byte_offset) =
                    *(int *)(uintptr_t)(
                        byte_offset
                        + g_gfx_secondary_signed_square_lookup_center_pointer);
            ++index;
        } while (index < 300);
    }
}
