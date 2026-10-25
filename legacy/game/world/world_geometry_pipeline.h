#ifndef FUNTRACKS_WORLD_GEOMETRY_PIPELINE_H
#define FUNTRACKS_WORLD_GEOMETRY_PIPELINE_H

/* Load, serialize and collect world geometry (SRF level data). */

#include "base_types.h"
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
    long row_count;                  /* +0x0C */
    long view_width;                 /* +0x10 SRF header word 0 */
    long cell_width;                 /* +0x14 SRF header word 3 */
    FtAddress32 list_a_cursor;       /* +0x18 */
    FtAddress32 list_b_allocation;   /* +0x1C SRF second pointer list */
    FtAddress32 list_b_cursor;       /* +0x20 */
    long cell_height;                /* +0x24 SRF header word 2 */
    long column_count;               /* +0x28 */
    long view_height;                /* +0x2C SRF header word 1 */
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

typedef struct FtWorldGeometryVertex00412CB0 {
    int32_t x;
    int32_t field_04;
    int32_t y;
} FtWorldGeometryVertex00412CB0;

typedef struct FtWorldGeometryFace00412CB0 {
    int32_t field_00;
    int32_t first_vertex;
    int32_t middle_vertex;
    int32_t last_vertex;
    uint8_t rest[0x1c];
} FtWorldGeometryFace00412CB0;


extern FtAddress32 g_FtLoadedSrfBuffer;
extern FtWorldGeometryState g_FtWorldGeometryCollectionState;

extern FtAddress32 LoadFileIntoTrackedAllocation(const char *file_name);
extern int32_t ReleaseTrackedAllocation(uint32_t arena_index, FtAddress32 allocation);
extern long WriteExactFileContents(const char *file_name, const void *source,
                                           unsigned long byte_count);

int32_t ComputeSignedQ16Ratio(int32_t numerator, int32_t denominator);
int32_t LoadSrfLevelData(const char *file_name, int32_t pointer_bias);
void ReleaseLoadedSrfBuffer(void);
long BuildWorldGeometrySubmissionLists(
    FtAddress32 *spatial_objects,
    long view_height,
    long view_width,
    long span,
    long cell_width,
    long cell_height);
long SerializeWorldGeometryToFile(const char *file_name, FtAddress32 owner_base);
void CollectVisibleWorldGeometryRecords(
    FtWorldGeometryCellSubmission *output,
    int32_t min_x,
    int32_t scan_y);
void CollectWorldSpatialObjectGeometryRecursive(FtSpatialObject *object);
void CollectWorldSpatialObjectGeometry(
    int32_t *owner,
    int32_t coord_0c,
    int32_t coord_10,
    int32_t coord_14,
    FtSpatialObject *object);

#endif /* FUNTRACKS_WORLD_GEOMETRY_PIPELINE_H */
