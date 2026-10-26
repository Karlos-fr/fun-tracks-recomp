/*
 * Releases, builds, selects and updates records derived from level-mesh data.
 *
 * Probable original compilation unit candidate: 0x00401850-0x004022A2
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include <stdlib.h>
#include "render/world/world_scene.h"

#include "game/base_types.h"
#include "game/application/level_mesh_processing.h"

/** Face d'un maillage du décor (commande de 44 octets, genre 17 et plus) : coordonnées de texture
 *  des trois sommets et mot de page de texture. */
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

/**
 * Animation de texture d'un maillage : une suite de positions (coordonnées et mot de page), et
 * pour chacune la liste des faces du décor qui la montrent (liste terminée par 0). À chaque
 * image, chaque liste passe à la position suivante.
 */
typedef struct FtNestedAllocationRecord {
    int allocation_count;                  /**< Nombre de positions. */
    unsigned int frame_slots[2];           /**< Position courante, puis précédente. */
    int *coordinate_pairs;                 /**< Coordonnées (x, y) de chaque position. */
    unsigned int *frame_values;            /**< Mot de page de chaque position. */
    FtLevelMeshEntry ***object_lists;      /**< Faces de chaque position. */
} FtNestedAllocationRecord;

/** Fin de la liste des objets du monde parcourue (g_world_spatial_free_list). */
#define FT_SPATIAL_LIST_END ((FtSpatialObject *)(intptr_t)-1)

#define FT_NESTED_RECORD_COUNT g_app_nested_allocation_record_count
#define FT_NESTED_RECORDS g_app_nested_allocation_record_table
#define FT_CURRENT_NESTED_RECORD FT_NESTED_RECORDS[FT_NESTED_RECORD_COUNT]

/* Origine : 0x0047C044 g_FtNestedAllocationRecordTable. */
FtNestedAllocationRecord **g_app_nested_allocation_record_table = 0;
/* Origine : 0x0047C048 g_FtNestedAllocationRecordCount. */
int g_app_nested_allocation_record_count = 0;

/* Libère toutes les animations et leurs listes. */
static void release_nested_allocation_records(void)
{
    int record_index;
    int allocation_index;
    FtNestedAllocationRecord *record;

    if (g_app_nested_allocation_record_count != 0 && g_app_nested_allocation_record_table != 0) {
        for (record_index = 0; record_index < g_app_nested_allocation_record_count; record_index++) {
            record = g_app_nested_allocation_record_table[record_index];
            for (allocation_index = 0; allocation_index < record->allocation_count; allocation_index++) {
                if (record->object_lists[allocation_index] != NULL) {
                    free(record->object_lists[allocation_index]);
                }
            }
            if (record->coordinate_pairs != 0) {
                free(record->coordinate_pairs);
            }
            if (record->frame_values != 0) {
                free(record->frame_values);
            }
            free(record);
        }
        free(g_app_nested_allocation_record_table);
        g_app_nested_allocation_record_table = NULL;
    }
    g_app_nested_allocation_record_count = 0;
}

/* Origine : 0x00401850 ReleaseNestedAllocationRecordTable. */
/*
 * Releases every nested allocation record and its owned allocations.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_release_nested_allocation_record_table(void)
{
    release_nested_allocation_records();
}


/* Origine : 0x00401950 ReleaseSessionResourceCollection. */
/*
 * Performs the second observed release pass over the session record table (same body).
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_release_session_resource_collection(void)
{
    release_nested_allocation_records();
}


/* Helpers defined after the routines that call them. */
int ft_app_initialize_nested_allocation_record_and_count_mesh_entries(
    unsigned int *mesh_record);
FtLevelMeshEntry **ft_app_collect_accepted_mesh_entries(
    FtLevelMeshEntry **output_cursor,
    unsigned int *mesh_record,
    unsigned int required_tag,
    unsigned int minimum_x,
    unsigned int minimum_y,
    unsigned int maximum_x,
    unsigned int maximum_y);
int32_t ft_app_advance_output_cursor_for_accepted_mesh_entries(
    int32_t accepted_count,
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

/* Vrai si une position antérieure a le même mot de page et les mêmes coordonnées. */
static int is_duplicate_position(const FtNestedAllocationRecord *record, int entry_index)
{
    int previous_index;
    int duplicate = 0;

    for (previous_index = 0; previous_index < entry_index; previous_index++) {
        if (record->frame_values[previous_index] == record->frame_values[entry_index]
            && record->coordinate_pairs[previous_index * 2] == record->coordinate_pairs[entry_index * 2]
            && record->coordinate_pairs[previous_index * 2 + 1] == record->coordinate_pairs[entry_index * 2 + 1])
            duplicate = 1;
    }
    return duplicate;
}

/* Origine : 0x00401A50 BuildNestedAllocationRecordFromLevelMesh. */
/*
 * Builds one nested allocation record and its spatial-object lists.
 *
 * Parameters:
 *   mesh_record: packed level-mesh record to convert.
 *   mode: spatial-source mode required while collecting matching meshes.
 * Returns: nothing.
 */
void ft_app_build_nested_allocation_record_from_level_mesh(unsigned int *mesh_record,int mode)
{
    int32_t record_index;
    int entry_index;
    int previous_index;
    int entry_count;
    int entry_type;
    unsigned int mesh_word_index;
    FtNestedAllocationRecord **old_table;
    FtNestedAllocationRecord *record;
    FtLevelMeshEntry **output_cursor;
    FtSpatialObject *object;
    const FtLevelMeshEntry *entry;
    int32_t accepted_count;
    int x;
    int y;

    /* Grow the record table by one slot and copy the previous pointers. */
    old_table = g_app_nested_allocation_record_table;
    g_app_nested_allocation_record_table = (FtNestedAllocationRecord **)malloc(
        ((unsigned int)g_app_nested_allocation_record_count + 1) * sizeof(FtNestedAllocationRecord *));
    for (record_index = 0; record_index < g_app_nested_allocation_record_count; ++record_index) {
        g_app_nested_allocation_record_table[record_index] = old_table[record_index];
    }

    FT_CURRENT_NESTED_RECORD = (FtNestedAllocationRecord *)malloc(sizeof(FtNestedAllocationRecord));
    if (old_table != NULL) free(old_table);

    entry_count = ft_app_initialize_nested_allocation_record_and_count_mesh_entries(mesh_record);
    record = FT_CURRENT_NESTED_RECORD;
    record->object_lists = (FtLevelMeshEntry ***)malloc((unsigned int)entry_count * sizeof(FtLevelMeshEntry **));
    record->coordinate_pairs = (int *)malloc((unsigned int)entry_count * 2 * sizeof(int));
    record->frame_values = (unsigned int *)malloc((unsigned int)entry_count * sizeof(unsigned int));
    record->allocation_count = 0;
    record->frame_slots[0] = 1;
    record->frame_slots[1] = 0;

    /* Copy the masked coordinates and tags of the accepted mesh entries. */
    entry_count = (int)mesh_record[1];
    mesh_word_index = mesh_record[0] * 3 + 2;
    entry = (const FtLevelMeshEntry *)(mesh_record + mesh_word_index);
    for (entry_index = 0; entry_index < entry_count; ++entry_index, ++entry) {
        entry_type = entry->type_and_flags & 255;
        if (entry_type < 17 || entry_type == 20) break;
        record->coordinate_pairs[entry_index * 2] = entry->first_x & (int)0xFFFFC000u;
        record->coordinate_pairs[entry_index * 2 + 1] = entry->first_y & (int)0xFFFFC000u;
        record->frame_values[entry_index] = entry->tag_and_flags & 0xFFFF0000u;
        ++record->allocation_count;
    }

    if (record->allocation_count > 0) {
        for (entry_index = 0; entry_index < record->allocation_count; entry_index++) {
            x = record->coordinate_pairs[entry_index * 2];
            y = record->coordinate_pairs[entry_index * 2 + 1];
            /* First pass: count the accepted faces, skipping a position that duplicates an
             * earlier one. The object list holds at most 100000 pointers and ends on -1. */
            accepted_count = 0;
            if (!is_duplicate_position(record, entry_index)) {
                for (previous_index = 0; previous_index < 100000; previous_index++) {
                    object = g_world_spatial_free_list[previous_index];
                    if (object == FT_SPATIAL_LIST_END) break;
                    if (object->mesh_04 && object->user_08 == mode)
                        accepted_count = ft_app_advance_output_cursor_for_accepted_mesh_entries(accepted_count,
                            (unsigned int *)object->mesh_04, record->frame_values[entry_index],
                            x, y, x + 0x4000, y + 0x4000);
                }
            }
            /* Room for the terminating zero, plus one unused slot, as in the original. */
            record->object_lists[entry_index] =
                (FtLevelMeshEntry **)malloc(((unsigned int)accepted_count + 2) * sizeof(FtLevelMeshEntry *));
            /* Second pass: fill the list. */
            output_cursor = record->object_lists[entry_index];
            if (!is_duplicate_position(record, entry_index)) {
                for (previous_index = 0; previous_index < 100000; previous_index++) {
                    object = g_world_spatial_free_list[previous_index];
                    if (object == FT_SPATIAL_LIST_END) break;
                    if (object->mesh_04 && object->user_08 == mode)
                        output_cursor = ft_app_collect_accepted_mesh_entries(output_cursor,
                            (unsigned int *)object->mesh_04, record->frame_values[entry_index],
                            x, y, x + 0x4000, y + 0x4000);
                }
            }
            *output_cursor = 0;
        }
        /* The record only counts when it holds at least one entry. */
        ++g_app_nested_allocation_record_count;
    }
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
    const FtLevelMeshEntry *mesh_entry;
    int entry_type;
    FtNestedAllocationRecord *record = FT_CURRENT_NESTED_RECORD;

    record->allocation_count = 0;
    record->frame_slots[0] = 1;
    record->frame_slots[1] = 0;

    entry_index = 0;
    entry_count = (int)mesh_record[1];
    mesh_word_index = mesh_record[0] * 3 + 2;
    mesh_entry = (const FtLevelMeshEntry *)(mesh_record + mesh_word_index);
    for (entry_index = 0; entry_index < entry_count; ++entry_index, ++mesh_entry) {
        entry_type = (int)(mesh_entry->type_and_flags & 255);
        if (entry_type < 17 || entry_type == 20) {
            break;
        }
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
    int allocation_index;
    int allocation_count;
    int previous_slot;
    int current_slot;
    int value_delta;
    int x_delta;
    int y_delta;
    FtNestedAllocationRecord *record;
    FtLevelMeshEntry **object_cursor;
    FtLevelMeshEntry *face;

    for (record_index = 0; record_index < FT_NESTED_RECORD_COUNT; ++record_index) {
        record = FT_NESTED_RECORDS[record_index];
        for (allocation_index = 0; allocation_index < record->allocation_count; ++allocation_index) {
            allocation_count = record->allocation_count;
            previous_slot = ((int)record->frame_slots[1] + allocation_index) % allocation_count;
            current_slot = ((int)record->frame_slots[0] + allocation_index) % allocation_count;
            value_delta = (int)record->frame_values[current_slot] - (int)record->frame_values[previous_slot];
            x_delta = record->coordinate_pairs[current_slot * 2] - record->coordinate_pairs[previous_slot * 2];
            y_delta = record->coordinate_pairs[current_slot * 2 + 1] - record->coordinate_pairs[previous_slot * 2 + 1];
            for (object_cursor = record->object_lists[allocation_index]; *object_cursor != 0; ++object_cursor) {
                face = *object_cursor;
                face->tag_and_flags += value_delta;
                face->first_x += x_delta;
                face->second_x += x_delta;
                face->third_x += x_delta;
                face->first_y += y_delta;
                face->second_y += y_delta;
                face->third_y += y_delta;
            }
        }
        record->frame_slots[1] = record->frame_slots[0];
        ++record->frame_slots[0];
    }
}

/* Origine : 0x00402050 CollectAcceptedMeshEntries. */
/*
 * Collects mesh entries whose three tagged points lie inside the bounds.
 *
 * Parameters:
 *   output_cursor: next output pointer slot.
 *   mesh_record: packed mesh record to scan.
 *   required_tag: tag required on every tested point.
 *   minimum_x: inclusive lower horizontal bound.
 *   minimum_y: inclusive lower vertical bound.
 *   maximum_x: inclusive upper horizontal bound.
 *   maximum_y: inclusive upper vertical bound.
 * Returns: the slot immediately after the last pointer written.
 */
FtLevelMeshEntry **ft_app_collect_accepted_mesh_entries(
    FtLevelMeshEntry **output_cursor,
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
    mesh_entry = (FtLevelMeshEntry *)(mesh_record + mesh_word_index);
    for (entry_index = 0; entry_index < entry_count; ++entry_index, ++mesh_entry) {
        entry_type = (int)(mesh_entry->type_and_flags & 255);
        if (entry_type < 17 || entry_type == 20) {
            break;
        }
        if (ft_app_is_mesh_entry_accepted_by_bounds(
                (unsigned int *)mesh_entry,
                required_tag, minimum_x, minimum_y,
                maximum_x, maximum_y)) {
            *output_cursor++ = mesh_entry;
        }
    }

    return output_cursor;
}


/* Origine : 0x004020E0 AdvanceOutputCursorForAcceptedMeshEntries. */
/*
 * Counts the accepted mesh entries (the original advanced an address by one pointer each).
 *
 * Parameters:
 *   accepted_count: entries already counted.
 *   mesh_record: packed mesh record to scan.
 *   required_tag: tag required on every tested point.
 *   minimum_x: inclusive lower horizontal bound.
 *   minimum_y: inclusive lower vertical bound.
 *   maximum_x: inclusive upper horizontal bound.
 *   maximum_y: inclusive upper vertical bound.
 * Returns: accepted_count plus the accepted entries of this mesh.
 */
int32_t ft_app_advance_output_cursor_for_accepted_mesh_entries(
    int32_t accepted_count,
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
    mesh_entry = (FtLevelMeshEntry *)(mesh_record + mesh_word_index);
    for (entry_index = 0; entry_index < entry_count; ++entry_index, ++mesh_entry) {
        entry_type = (int)(mesh_entry->type_and_flags & 255);
        if (entry_type < 17 || entry_type == 20) {
            break;
        }
        if (ft_app_is_mesh_entry_accepted_by_bounds(
                (unsigned int *)mesh_entry,
                required_tag, minimum_x, minimum_y,
                maximum_x, maximum_y)) {
            ++accepted_count;
        }
    }

    return accepted_count;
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


