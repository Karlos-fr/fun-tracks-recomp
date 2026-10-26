/* Audit 2026-10-17: reconstructed bodies 0x00412580-0x00412EF8 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/* Load, serialize and collect world geometry.
 * Canonical grouping 00412580..00412CB0; original object boundary unproven.
 */
#include "world/world_geometry_pipeline.h"
#include "game/math/fixed_point.h"

/* Origine : 0x0049379C g_FtLoadedSrfBuffer. */
uint8_t *g_track_loaded_srf_buffer = 0;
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

/* Origine : 0x004C53A4 g_FtWorldGeometryCollectionState. */
FtWorldGeometryState g_world_geometry_collection_state;
