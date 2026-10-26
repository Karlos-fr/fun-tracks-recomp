#ifndef FUNTRACKS_WORLD_GEOMETRY_PIPELINE_H
#define FUNTRACKS_WORLD_GEOMETRY_PIPELINE_H

/* Load, serialize and collect world geometry (SRF level data). */

#include "base_types.h"
#include "platform/memory_resource_management.h"
#include "runtime/file_utility.h"
#include "world/world.h"
#include <stdlib.h>
#include <string.h>

/*
 * World geometry state (0x004C53A4, 13 DWORDs). The SRF loader fills the
 * same block: its header words are the view and cell sizes, its cell table
 * is the grid, its record and pointer tables are the record and list bases.
 */
typedef struct FtWorldGeometryState {
    FtAddress32 list_a_allocation;   /* +0x00 SRF pointer table */
    FtAddress32 record_base;         /* +0x04 24-byte geometry records */
    FtAddress32 record_cursor;       /* +0x08 */
    int32_t row_count;                  /* +0x0C */
    int32_t view_width;                 /* +0x10 SRF header word 0 */
    int32_t cell_width;                 /* +0x14 SRF header word 3 */
    FtAddress32 list_a_cursor;       /* +0x18 */
    FtAddress32 list_b_allocation;   /* +0x1C SRF second pointer list */
    FtAddress32 list_b_cursor;       /* +0x20 */
    int32_t cell_height;                /* +0x24 SRF header word 2 */
    int32_t column_count;               /* +0x28 */
    int32_t view_height;                /* +0x2C SRF header word 1 */
    FtAddress32 grid_allocation;     /* +0x30 12-byte cell submissions */
} FtWorldGeometryState;

typedef struct FtWorldGeometryCellSubmission {
    FtAddress32 positive_list_00; /* 0x00 */
    FtAddress32 negative_list_04; /* 0x04 */
    short negative_count_08;      /* 0x08 */
    short positive_count_0a;      /* 0x0a */
} FtWorldGeometryCellSubmission;

typedef struct FtWorldGeometryRecordPartial {
    int32_t x_00;
    int32_t y_04;
    int32_t slope_a_08;
    int32_t slope_b_0c;
    int16_t span_10;
    int16_t source_index_12;
    FtAddress32 owner_14;
} FtWorldGeometryRecordPartial;


extern uint8_t *g_track_loaded_srf_buffer;
extern FtWorldGeometryState g_world_geometry_collection_state;


int32_t ft_track_load_srf_level_data(const char *file_name, int32_t pointer_bias);
void ft_track_release_loaded_srf_buffer(void);

#endif /* FUNTRACKS_WORLD_GEOMETRY_PIPELINE_H */
