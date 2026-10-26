/* Audit 2026-10-17: reconstructed bodies 0x00412580-0x00412EF8 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/* Load, serialize and collect world geometry.
 * Canonical grouping 00412580..00412CB0; original object boundary unproven.
 */
#include "world/world_geometry_pipeline.h"
#include "game/math/fixed_point.h"

/* Origine : 0x00412580 ComputeSignedQ16Ratio. */
/* Returns (numerator << 16) / denominator with a 64-bit dividend. */
int32_t ft_track_compute_signed_q16_ratio(
    int32_t numerator,
    int32_t denominator)
{
    int32_t ratio;

    /* Recomp (étape 8.1) : calcul en C (game/math/fixed_point.c). */
    ratio = ft_math_q16_ratio(numerator, denominator);
    return ratio;
}

/* Origine : 0x0049379C g_FtLoadedSrfBuffer. */
FtAddress32 g_track_loaded_srf_buffer = 0;
/* Origine : 0x004125B0 LoadSrfLevelData. */
/*
 * Loads an SRF file and turns its stored offsets back into pointers.
 * Parameters: file_name selects the SRF file; pointer_bias relocates the
 * owner of each 24-byte record. Returns 1 after relocation.
 */
int32_t ft_track_load_srf_level_data(const char *file_name, int32_t pointer_bias)
{
    FtAddress32 file_base;
    const int32_t *header;
    int32_t record_count;
    int32_t list_a_count;
    int32_t list_b_count;
    int32_t index;

    file_base = ft_file_load_file_into_tracked_allocation(file_name);
    g_track_loaded_srf_buffer = file_base;

    header = (const int32_t *)file_base;
    g_world_geometry_collection_state.view_width = header[0];
    g_world_geometry_collection_state.view_height = header[1];
    g_world_geometry_collection_state.cell_height = header[2];
    g_world_geometry_collection_state.cell_width = header[3];
    g_world_geometry_collection_state.column_count = header[4];
    g_world_geometry_collection_state.row_count = header[5];
    record_count = header[6];
    list_a_count = header[7];
    list_b_count = header[8];

    /* The cell grid starts after the nine header words; the sections are
     * read back through the state on every use, as in the original. */
    g_world_geometry_collection_state.grid_allocation = (FtAddress32)(header + 9);
    g_world_geometry_collection_state.record_base = (FtAddress32)(
        (const FtWorldGeometryCellSubmission *)(header + 9) +
        g_world_geometry_collection_state.column_count *
            g_world_geometry_collection_state.row_count);
    g_world_geometry_collection_state.list_a_allocation =
        g_world_geometry_collection_state.record_base + record_count * 24;
    g_world_geometry_collection_state.list_b_allocation =
        g_world_geometry_collection_state.list_a_allocation + list_a_count * 4;

    for (index = 0;
         index < g_world_geometry_collection_state.column_count *
                     g_world_geometry_collection_state.row_count;
         ++index) {
        ft_relocate_address(&((FtWorldGeometryCellSubmission *)g_world_geometry_collection_state.grid_allocation)
            [index].positive_list_00, g_world_geometry_collection_state.list_b_allocation);
        ft_relocate_address(&((FtWorldGeometryCellSubmission *)g_world_geometry_collection_state.grid_allocation)
            [index].negative_list_04, g_world_geometry_collection_state.list_a_allocation);
    }

    for (index = 0; index < record_count; ++index) {
        ((FtWorldGeometryRecordPartial *)g_world_geometry_collection_state.record_base)
            [index].owner_14 += (uint32_t)pointer_bias;
    }

    for (index = 0; index < list_a_count + list_b_count; ++index) {
        ft_relocate_address(&((FtAddress32 *)g_world_geometry_collection_state.list_a_allocation)[index],
                            g_world_geometry_collection_state.record_base);
    }

    return 1;
}

/* Origine : 0x004126E0 ReleaseLoadedSrfBuffer. */
void ft_track_release_loaded_srf_buffer(void)
{
    if (g_track_loaded_srf_buffer != 0) {
        ft_platform_release_tracked_allocation(0, g_track_loaded_srf_buffer);
        g_track_loaded_srf_buffer = 0;
    }
}

/* Origine : 0x00412700 SerializeWorldGeometryToFile. */
/*
 * Serializes the transient world geometry collection buffers into a packed
 * file block: a 9-DWORD header, the cell submissions, the geometry records
 * and the two index lists, with stored pointers rewritten as offsets.
 *
 * Parameters:
 *   file_name: destination file path passed to the binary write helper.
 *   owner_base: base address subtracted from serialized owner pointers.
 * Returns: 1 after the temporary block is written and freed.
 */
int32_t ft_track_serialize_world_geometry_to_file(
    const char *file_name,
    FtAddress32 owner_base)
{
    unsigned char *block;
    int32_t *header;
    unsigned char *write_cursor;
    FtWorldGeometryCellSubmission *cell;
    FtWorldGeometryRecordPartial *record;
    FtAddress32 *list;
    int32_t record_count;
    int32_t list_a_count;
    int32_t list_b_count;
    int32_t index;

    block = (unsigned char *)malloc(2000000);

    record_count = ((int32_t)g_world_geometry_collection_state.record_cursor -
                    (int32_t)g_world_geometry_collection_state.record_base) / 24;
    list_a_count = ((int32_t)g_world_geometry_collection_state.list_a_cursor -
                    (int32_t)g_world_geometry_collection_state.list_a_allocation) >> 2;
    list_b_count = ((int32_t)g_world_geometry_collection_state.list_b_cursor -
                    (int32_t)g_world_geometry_collection_state.list_b_allocation) >> 2;

    header = (int32_t *)block;
    header[0] = g_world_geometry_collection_state.view_width;
    header[1] = g_world_geometry_collection_state.view_height;
    header[2] = g_world_geometry_collection_state.cell_height;
    header[3] = g_world_geometry_collection_state.cell_width;
    header[4] = g_world_geometry_collection_state.column_count;
    header[5] = g_world_geometry_collection_state.row_count;
    header[6] = record_count;
    header[7] = list_a_count;
    header[8] = list_b_count;

    write_cursor = block + 36;
    for (index = 0;
         index < g_world_geometry_collection_state.column_count * g_world_geometry_collection_state.row_count;
         ++index) {
        *(FtWorldGeometryCellSubmission *)write_cursor =
            ((FtWorldGeometryCellSubmission *)g_world_geometry_collection_state.grid_allocation)[index];
        write_cursor += 12;
    }
    for (index = 0; index < record_count; ++index) {
        memcpy(write_cursor,
               (FtWorldGeometryRecordPartial *)g_world_geometry_collection_state.record_base + index, 24);
        write_cursor += 24;
    }
    for (index = 0; index < list_a_count; ++index) {
        *(FtAddress32 *)write_cursor = ((FtAddress32 *)g_world_geometry_collection_state.list_a_allocation)[index];
        write_cursor += 4;
    }
    for (index = 0; index < list_b_count; ++index) {
        *(FtAddress32 *)write_cursor = ((FtAddress32 *)g_world_geometry_collection_state.list_b_allocation)[index];
        write_cursor += 4;
    }

    /* Rewrite the stored pointers as offsets. */
    cell = (FtWorldGeometryCellSubmission *)(block + 36);
    for (index = 0;
         index < g_world_geometry_collection_state.column_count * g_world_geometry_collection_state.row_count;
         ++index) {
        ft_unrelocate_address(&cell->positive_list_00, g_world_geometry_collection_state.list_b_allocation);
        ft_unrelocate_address(&cell->negative_list_04, g_world_geometry_collection_state.list_a_allocation);
        ++cell;
    }
    record = (FtWorldGeometryRecordPartial *)cell;
    for (index = 0; index < record_count; ++index) {
        ft_unrelocate_address(&record[index].owner_14, owner_base);
    }
    list = (FtAddress32 *)(record + record_count);
    for (index = 0; index < list_a_count + list_b_count; ++index) {
        ft_unrelocate_address(&list[index], g_world_geometry_collection_state.record_base);
    }

    ft_file_write_exact_file_contents(file_name, block,
                           (uint32_t)((unsigned char *)(list + index) - block));
    free(block);
    return 1;
}

/* Add a record whose edge goes down from y_04 when it crosses the cell. */
static __inline void collect_descending_geometry_record(
    FtWorldGeometryCellSubmission *output, FtWorldGeometryRecordPartial *record,
    int32_t min_x, int32_t scan_y, int32_t span)
{
    int32_t start_y;
    int32_t clipped_delta;
    int32_t projected_x;

    if (g_world_geometry_collection_state.cell_height + scan_y < record->y_04) {
        return;
    }
    start_y = record->y_04;
    projected_x = start_y + span;
    if (projected_x < scan_y) {
        return;
    }
    clipped_delta = span;
    if (projected_x >= g_world_geometry_collection_state.cell_height + scan_y) {
        clipped_delta = g_world_geometry_collection_state.cell_height - start_y + scan_y;
    }

    if (record->slope_a_08 < 0) {
        projected_x = ((clipped_delta * record->slope_a_08) >> 16) + record->x_00;
    } else if (start_y > scan_y) {
        projected_x = record->x_00;
    } else {
        projected_x = ((start_y - scan_y) * record->slope_a_08 >> 16) + record->x_00;
    }
    if (g_world_geometry_collection_state.cell_width + min_x < projected_x) {
        return;
    }

    if (record->slope_b_0c > 0) {
        projected_x = ((clipped_delta * record->slope_b_0c) >> 16) + record->x_00;
    } else if (start_y > scan_y) {
        projected_x = record->x_00;
    } else {
        projected_x = ((start_y - scan_y) * record->slope_b_0c >> 16) + record->x_00;
    }
    if (projected_x < min_x) {
        return;
    }

    if (output->positive_count_0a == 0) {
        output->positive_list_00 = g_world_geometry_collection_state.list_b_cursor;
    }
    output->positive_count_0a++;
    *(FtAddress32 *)g_world_geometry_collection_state.list_b_cursor = (FtAddress32)record;
    g_world_geometry_collection_state.list_b_cursor += 4;
}

/* Add a record whose edge goes up to y_04 when it crosses the cell. */
static __inline void collect_ascending_geometry_record(
    FtWorldGeometryCellSubmission *output, FtWorldGeometryRecordPartial *record,
    int32_t min_x, int32_t scan_y, int32_t span)
{
    int32_t start_y;
    int32_t clipped_delta;
    int32_t limit_y;
    int32_t projected_x;

    start_y = record->y_04;
    projected_x = start_y + span;
    limit_y = g_world_geometry_collection_state.cell_height + scan_y;
    if (limit_y < projected_x) {
        return;
    }
    if (start_y < scan_y) {
        return;
    }
    clipped_delta = span;
    if (projected_x < scan_y) {
        clipped_delta = scan_y - start_y;
    }

    if (record->slope_a_08 > 0) {
        projected_x = ((clipped_delta * record->slope_a_08) >> 16) + record->x_00;
    } else if (limit_y > start_y) {
        projected_x = record->x_00;
    } else {
        projected_x = ((g_world_geometry_collection_state.cell_height - start_y + scan_y) *
                       record->slope_a_08 >> 16) + record->x_00;
    }
    if (g_world_geometry_collection_state.cell_width + min_x < projected_x) {
        return;
    }

    if (record->slope_b_0c < 0) {
        projected_x = ((clipped_delta * record->slope_b_0c) >> 16) + record->x_00;
    } else if (limit_y > start_y) {
        projected_x = record->x_00;
    } else {
        projected_x = ((g_world_geometry_collection_state.cell_height - start_y + scan_y) *
                       record->slope_b_0c >> 16) + record->x_00;
    }
    if (projected_x < min_x) {
        return;
    }

    if (output->negative_count_08 == 0) {
        output->negative_list_04 = g_world_geometry_collection_state.list_a_cursor;
    }
    output->negative_count_08++;
    *(FtAddress32 *)g_world_geometry_collection_state.list_a_cursor = (FtAddress32)record;
    g_world_geometry_collection_state.list_a_cursor += 4;
}

/* Origine : 0x00412910 BuildWorldGeometrySubmissionLists. */
/*
 * Allocates and fills the transient geometry submission lists used by the world
 * renderer for a rectangular view divided into cells.
 *
 * Parameters:
 *   spatial_objects: table of spatial object addresses to collect from.
 *   view_height: view height used to compute the number of columns.
 *   view_width: view width used to compute the number of rows.
 *   span: scaling span used for both dimension divisions.
 *   cell_width: width step passed to each cell collection.
 *   cell_height: height step passed to each cell collection.
 * Returns: 1 on successful allocation and collection, 0 on allocation failure.
 */
int32_t ft_track_build_world_geometry_submission_lists(
    FtAddress32 *spatial_objects,
    int32_t view_height,
    int32_t view_width,
    int32_t span,
    int32_t cell_width,
    int32_t cell_height)
{
    int32_t object_count;
    int32_t row;
    int32_t column;

    g_world_geometry_collection_state.view_width = view_width;
    g_world_geometry_collection_state.view_height = view_height;
    g_world_geometry_collection_state.cell_width = cell_width;
    g_world_geometry_collection_state.cell_height = cell_height;

    g_world_geometry_collection_state.column_count = view_height * span / cell_width + 1;
    g_world_geometry_collection_state.row_count = span * view_width / cell_height + 1;

    g_world_geometry_collection_state.grid_allocation = (FtAddress32)malloc(
        g_world_geometry_collection_state.column_count *
        g_world_geometry_collection_state.row_count * 12);
    if (g_world_geometry_collection_state.grid_allocation == 0) {
        return 0;
    }

    g_world_geometry_collection_state.record_base = (FtAddress32)malloc(2400000);
    if (g_world_geometry_collection_state.record_base == 0) {
        return 0;
    }
    g_world_geometry_collection_state.record_cursor = g_world_geometry_collection_state.record_base;

    for (object_count = view_height * view_width; object_count > 0; --object_count) {
        if (*spatial_objects != 0) {
            ft_track_collect_world_spatial_object_geometry_recursive((FtSpatialObject *)*spatial_objects);
        }
        ++spatial_objects;
    }

    g_world_geometry_collection_state.list_a_allocation = (FtAddress32)malloc(1200000);
    if (g_world_geometry_collection_state.list_a_allocation == 0) {
        return 0;
    }
    g_world_geometry_collection_state.list_a_cursor = g_world_geometry_collection_state.list_a_allocation;

    g_world_geometry_collection_state.list_b_allocation = (FtAddress32)malloc(1200000);
    if (g_world_geometry_collection_state.list_b_allocation == 0) {
        return 0;
    }
    g_world_geometry_collection_state.list_b_cursor = g_world_geometry_collection_state.list_b_allocation;

    for (row = 0; row < g_world_geometry_collection_state.row_count; ++row) {
        for (column = 0; column < g_world_geometry_collection_state.column_count; ++column) {
            ft_track_collect_visible_world_geometry_records(
                (FtWorldGeometryCellSubmission *)g_world_geometry_collection_state.grid_allocation +
                    row * g_world_geometry_collection_state.column_count + column,
                column * g_world_geometry_collection_state.cell_width,
                row * g_world_geometry_collection_state.cell_height);
        }
    }

    return 1;
}

/* Origine : 0x004C53A4 g_FtWorldGeometryCollectionState. */
FtWorldGeometryState g_world_geometry_collection_state;
/* Origine : 0x00412A90 CollectVisibleWorldGeometryRecords. */
/* Collect the geometry edge records crossing the cell at (min_x, scan_y)
 * into its two lists; output receives both list starts and counts. */
void ft_track_collect_visible_world_geometry_records(
    FtWorldGeometryCellSubmission *output,
    int32_t min_x,
    int32_t scan_y)
{
    FtWorldGeometryRecordPartial *record;
    short span;

    output->negative_count_08 = 0;
    output->positive_list_00 = 0;
    output->negative_list_04 = 0;
    output->positive_count_0a = 0;

    for (record = (FtWorldGeometryRecordPartial *)g_world_geometry_collection_state.record_base;
         (FtAddress32)record < g_world_geometry_collection_state.record_cursor;
         ++record) {
        span = record->span_10;
        if (span > 0) {
            collect_descending_geometry_record(output, record, min_x, scan_y, span);
        } else {
            collect_ascending_geometry_record(output, record, min_x, scan_y, span);
        }
    }
}

/* Origine : 0x00412C70 CollectWorldSpatialObjectGeometryRecursive. */
void ft_track_collect_world_spatial_object_geometry_recursive(FtSpatialObject *object)
{
    if (object->next_26 != 0) {
        ft_track_collect_world_spatial_object_geometry_recursive((FtSpatialObject *)object->next_26);
    }
    if (object->object_tag < 100) {
        ft_track_collect_world_spatial_object_geometry(
            (int32_t *)object->mesh_04,
            object->coord_0c,
            object->coord_10,
            object->coord_14,
            object);
    }
}

/* Origine : 0x00412CB0 CollectWorldSpatialObjectGeometry. */
/* Turn each face of a mesh into one or two edge records (vertices sorted by
 * Y), appended at the geometry record cursor. */
void ft_track_collect_world_spatial_object_geometry(
    int32_t *owner,
    int32_t coord_0c,
    int32_t coord_10,
    int32_t coord_14,
    FtSpatialObject *object)
{
    FtWorldGeometryVertex *vertex_base;
    int32_t face_index;
    FtWorldGeometryFace *face;
    FtWorldGeometryVertex *first;
    FtWorldGeometryVertex *last;
    FtWorldGeometryVertex *middle;
    FtWorldGeometryVertex *swap;
    FtWorldGeometryRecordPartial *record;
    int32_t slope;

    vertex_base = (FtWorldGeometryVertex *)(owner + 2);
    face = (FtWorldGeometryFace *)(owner + owner[0] * 3 + 2);
    for (face_index = 0; face_index < owner[1]; face_index++) {
        first = &vertex_base[face->first_vertex];
        middle = &vertex_base[face->middle_vertex];
        last = &vertex_base[face->last_vertex];

        if (first->y > middle->y) {
            swap = first;
            first = middle;
            middle = swap;
        }
        if (middle->y > last->y) {
            swap = middle;
            middle = last;
            last = swap;
        }
        if (first->y > middle->y) {
            swap = first;
            first = middle;
            middle = swap;
        }

        if (middle->y != first->y) {
            record = (FtWorldGeometryRecordPartial *)g_world_geometry_collection_state.record_cursor;
            record->x_00 = first->x + coord_0c;
            record->y_04 = first->y + coord_14;
            record->slope_a_08 = ft_track_compute_signed_q16_ratio(middle->x - first->x, middle->y - first->y);
            record->slope_b_0c = ft_track_compute_signed_q16_ratio(last->x - first->x, last->y - first->y);
            slope = record->slope_a_08;
            if (slope > record->slope_b_0c) {
                record->slope_a_08 = record->slope_b_0c;
                record->slope_b_0c = slope;
            }
            record->span_10 = (int16_t)(middle->y - first->y);
            record->source_index_12 = (int16_t)(((uint8_t *)face - (uint8_t *)owner) >> 2);
            record->owner_14 = (FtAddress32)object;
            g_world_geometry_collection_state.record_cursor += sizeof(FtWorldGeometryRecordPartial);
        }

        if (last->y != middle->y) {
            record = (FtWorldGeometryRecordPartial *)g_world_geometry_collection_state.record_cursor;
            record->x_00 = last->x + coord_0c;
            record->y_04 = last->y + coord_14;
            record->slope_a_08 = ft_track_compute_signed_q16_ratio(last->x - middle->x, last->y - middle->y);
            record->slope_b_0c = ft_track_compute_signed_q16_ratio(last->x - first->x, last->y - first->y);
            slope = record->slope_a_08;
            if (record->slope_b_0c > slope) {
                record->slope_a_08 = record->slope_b_0c;
                record->slope_b_0c = slope;
            }
            record->span_10 = (int16_t)(middle->y - last->y);
            record->source_index_12 = (int16_t)(((uint8_t *)face - (uint8_t *)owner) >> 2);
            record->owner_14 = (FtAddress32)object;
            g_world_geometry_collection_state.record_cursor += sizeof(FtWorldGeometryRecordPartial);
        }

        face++;
    }
}
