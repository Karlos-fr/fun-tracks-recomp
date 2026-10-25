/* Audit 2026-10-17: reconstructed bodies 0x00414D80-0x004171A0 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/* Load track triangles, build connectivity and surface geometry, and release work buffers.
 * Canonical grouping 00414D80..00416190; original object boundary unproven.
 */
#include "world/track_geometry_loading.h"
#include "settings/game_settings.h"

#include <math.h>
/* Only sprintf is used here; retain the opaque 32-bit stream declarations below. */
extern int __cdecl sprintf(char *, const char *, ...);
#include <stdlib.h>

#include "base_types.h"
/* Narrow declarations keep unrelated generated symbols out of this CU. */
#include "base_types.h"


// GLOBAL: FUNWIN 0x005C28F0
uint8_t g_FtObservedAbsoluteData_005C28F0[20];

/* Origine : 0x005C2910 g_FtTrackRetainedTriangleIndices. */
int g_track_retained_triangle_indices[50];

// GLOBAL: FUNWIN 0x005C29D8
uint8_t g_FtObservedAbsoluteData_005C29D8[20];

// GLOBAL: FUNWIN 0x005C2D10
FtAddress32 g_FtObservedAbsoluteData_005C2D10;

/* Origine : 0x005C2D20 g_FtTrackSelectedVertexIndices. */
int g_track_selected_vertex_indices[50];

// GLOBAL: FUNWIN 0x005C2DE8
FtAddress32 g_FtWorkAllocationByOffset5C2DE8;

// GLOBAL: FUNWIN 0x005C2DEC
FtAddress32 g_FtWorkAllocationByOffset5C2DEC;

// GLOBAL: FUNWIN 0x005C2DF0
volatile long g_FtObservedAbsoluteData_005C2DF0;

// GLOBAL: FUNWIN 0x005C2DF4
FtAddress32 g_FtWorkAllocationByOffset5C2DF4;

// GLOBAL: FUNWIN 0x005C2DF8
long g_FtObservedAbsoluteData_005C2DF8;

// GLOBAL: FUNWIN 0x005C2E00
long g_FtObservedAbsoluteData_005C2E00;

/* Name of the level's .TRI file; 256 bytes up to the next datum (0x005C2F10). */
/* Origine : 0x005C2E10 g_FtTrackTriangleFileName. */
char g_track_triangle_file_name[256];

// GLOBAL: FUNWIN 0x005C2F10
FtAddress32 g_FtObservedAbsoluteData_005C2F10;

// GLOBAL: FUNWIN 0x005C2F14
FtAddress32 g_FtWorkAllocationByOffset5C2F14;

// GLOBAL: FUNWIN 0x005C2F18
FtAddress32 g_FtWorkAllocationByOffset5C2F18;

// GLOBAL: FUNWIN 0x005C2F20
uint8_t g_FtObservedAbsoluteData_005C2F20[12];

// GLOBAL: FUNWIN 0x005C2F30
FtAddress32 g_FtObservedAbsoluteData_005C2F30;

// GLOBAL: FUNWIN 0x005C2F34
FtAddress32 g_FtObservedAbsoluteData_005C2F34;
extern FtAddress32 g_car_state_base;

/*
 * Loads track triangle and per-car track interaction data for the race session.
 *
 * Probable original compilation unit: 0x00414D80-0x00415DC4
 * Compiler profile: MSVC 4.2 /O2 /G5
 */

#define FT_BYTE_PTR(address) ((unsigned char *)(uintptr_t)(address))
#define FT_TRACK_ORDER_TABLE ((short *)(void *)g_FtObservedAbsoluteData_004C5488)
#define FT_TRACK_SOURCE_RECORD(index) \
    ((unsigned char *)g_sim_vehicle_tuning_table + ((long)(index) << 3) * 9)
#define FT_WORK_RECORD(offset) \
    (FT_BYTE_PTR(g_FtWorkAllocationByOffset5C2DE8) + (offset))
#define FT_PARTICIPANT_LONG(offset) \
    (*(long *)(void *)(FT_BYTE_PTR(g_race_participant_base) + (offset)))

extern double g_sim_vehicle_tuning_table[];
extern unsigned char g_FtObservedAbsoluteData_004C5488[120];
extern long g_sim_active_car_count;
extern long g_FtRaceParticipantCountByOffset5287F8;
extern FtAddress32 g_race_participant_base;
extern FtAddress32 g_FtWorkAllocationByOffset5C2DE8;
extern FtAddress32 g_FtWorkAllocationByOffset5C2DEC;
extern FtAddress32 g_FtWorkAllocationByOffset5C2DF4;
extern FtAddress32 g_FtWorkAllocationByOffset5C2F14;
extern FtAddress32 g_FtWorkAllocationByOffset5C2F18;
extern unsigned char g_FtObservedAbsoluteData_005C2F20[12];
extern FtAddress32 g_FtObservedAbsoluteData_005C2F30;
extern FtAddress32 g_FtObservedAbsoluteData_005C2F34;

extern void ft_track_build_track_triangle_connectivity_index(void);
extern void ft_track_find_next_valid_track_grid_entry(short entry, short side, short step);
extern long ft_file_read_exact_file_slice_at_offset(const char *name, void *buffer,
    unsigned long size, long offset);
extern FtAddress32 g_level_mesh_data;
extern FtAddress32 g_sim_animated_object_count_pointer;
extern char g_track_region_name[128];
extern char g_track_directory_prefix[64];
extern unsigned char g_FtObservedAbsoluteData_005C28F0[20];
extern unsigned char g_FtObservedAbsoluteData_005C29D8[20];
extern long g_FtObservedAbsoluteData_005C2DF8;
extern long g_FtObservedAbsoluteData_005C2E00;
extern FtAddress32 g_FtObservedAbsoluteData_005C2F10;

#define FT_VERTEX_BASE (*(FtAddress32 *)(void *)g_FtObservedAbsoluteData_005C28F0)
#define FT_MESH (*(FtAddress32 *)(g_FtObservedAbsoluteData_005C28F0 + 0x4))
#define FT_TRANSLATION (*(FtAddress32 *)(g_FtObservedAbsoluteData_005C28F0 + 0xc))
#define FT_MESH_TAIL g_FtObservedAbsoluteData_005C2F34
#define FT_TRI_TABLE (*(FtAddress32 *)(void *)g_FtObservedAbsoluteData_005C29D8)
#define FT_TRI_BUFFER (*(FtAddress32 *)(void *)(g_FtObservedAbsoluteData_005C29D8+4))
#define FT_CONTEXT_MEAN_Z (*(long *)(void *)(g_FtObservedAbsoluteData_005C28F0+16))
#define FT_ROAD_CURSOR g_FtObservedAbsoluteData_005C2F30
#define FT_MARKER_CURSOR g_FtObservedAbsoluteData_005C2F10
#define FT_ROWS ((FtAddress32 *)(uintptr_t)g_FtWorkAllocationByOffset5C2DF4)
#define FT_POINTERS ((FtAddress32 *)(uintptr_t)g_FtWorkAllocationByOffset5C2F18)
#define FT_TRI_ROW(index) ((unsigned char *)(uintptr_t)(((FtAddress32 *)(uintptr_t)FT_TRI_TABLE)[index]))
#define FT_LONG_IN(base,offset) (*(long *)(void *)(FT_BYTE_PTR(base)+(offset)))
#define FT_TRI_FILENAME g_track_triangle_file_name

#define FT_ROAD ((FtTriangleLoadedRoad *)(uintptr_t)FT_ROAD_CURSOR)
/* Origine : 0x00414D80 LoadTrackTriangleData. */
/* Loads TRI records and constructs the two-sided track lookup geometry.
 * Parameters: none. Returns: 1; the file-reader status is ignored in the ASM.
 */
long ft_track_load_track_triangle_data(void)
{
    /* The angle calls use signed integer differences directly. Keep the
     * separate signed halves in midpoint angles: odd coordinates truncate. */
    int participant_offset;
    long pointer_count;
    int car_index;
    long converted_seed;
    long mode;
    long work_offset;
    long row_offset, direction_offset, direction_index;
    long model_index, vertex_a, vertex_b, vertex_offset;
    long saved_x, saved_y, saved_z;
    long delta_z, delta_x;
    /* MSVC keeps this addressed coordinate workspace as a 76-byte stack home
     * after forwarding its stores. This reproduces the original 96-byte frame. */
    FtTriangleLoadedRoad translated_road;
    unsigned char *translated_bytes = (unsigned char *)&translated_road;

    unsigned char *record_bytes;
    FtTriangleLoadedRoad *current, *next;

    /* Ordered views prevent MSVC from hoisting the next two stores before
     * the saved registers. This is a measured scheduling constraint. */
    ((short *)(void *)g_FtObservedAbsoluteData_004C5488)[5] = 0;
    ((short *)(void *)g_FtObservedAbsoluteData_004C5488)[1] = 2;
    car_index = 1;
    ((short *)(void *)g_FtObservedAbsoluteData_004C5488)[2] = 3;
    FT_TRACK_ORDER_TABLE[0] = (short)car_index;
    FT_TRACK_ORDER_TABLE[4] = 4;
    FT_TRACK_ORDER_TABLE[6] = 5;
    FT_TRACK_ORDER_TABLE[3] = 6;

    g_FtWorkAllocationByOffset5C2DE8 =
        (FtAddress32)(uintptr_t)calloc((unsigned long)g_sim_active_car_count, 124);

    if (g_sim_active_car_count > car_index) {
        participant_offset = 76;
        work_offset = 124;
        do {
            mode = g_settings_race.difficulty;
            switch ((unsigned long)mode) {
            case 0:
                *(double *)(void *)FT_WORK_RECORD(work_offset) =
                    *(double *)(void *)FT_TRACK_SOURCE_RECORD(FT_PARTICIPANT_LONG(participant_offset));
                break;
            case 1:
                *(double *)(void *)FT_WORK_RECORD(work_offset) = *(double *)(void *)FT_TRACK_SOURCE_RECORD(FT_PARTICIPANT_LONG(participant_offset)) *
                    0.7;
                break;
            case 2:
            case 3:
                *(double *)(void *)FT_WORK_RECORD(work_offset) = *(double *)(void *)FT_TRACK_SOURCE_RECORD(FT_PARTICIPANT_LONG(participant_offset)) *
                    0.4;
                break;
            }

            *(double *)(void *)(FT_WORK_RECORD(work_offset) + 8) =
                *(double *)(void *)(FT_TRACK_SOURCE_RECORD(FT_PARTICIPANT_LONG(participant_offset)) + 8);
            *(double *)(void *)(FT_WORK_RECORD(work_offset) + 16) =
                *(double *)(void *)(FT_TRACK_SOURCE_RECORD(FT_PARTICIPANT_LONG(participant_offset)) + 16);
            *(double *)(void *)(FT_WORK_RECORD(work_offset) + 24) =
                *(double *)(void *)(FT_TRACK_SOURCE_RECORD(FT_PARTICIPANT_LONG(participant_offset)) + 24);
            *(double *)(void *)(FT_WORK_RECORD(work_offset) + 32) =
                *(double *)(void *)(FT_TRACK_SOURCE_RECORD(FT_PARTICIPANT_LONG(participant_offset)) + 32);
            *(double *)(void *)(FT_WORK_RECORD(work_offset) + 40) =
                *(double *)(void *)(FT_TRACK_SOURCE_RECORD(FT_PARTICIPANT_LONG(participant_offset)) + 40);
            *(double *)(void *)(FT_WORK_RECORD(work_offset) + 56) =
                *(double *)(void *)(FT_TRACK_SOURCE_RECORD(FT_PARTICIPANT_LONG(participant_offset)) + 48);
            *(double *)(void *)(FT_WORK_RECORD(work_offset) + 64) =
                *(double *)(void *)(FT_TRACK_SOURCE_RECORD(FT_PARTICIPANT_LONG(participant_offset)) + 56);

            converted_seed = (long)*(double *)(void *)(FT_TRACK_SOURCE_RECORD(FT_PARTICIPANT_LONG(participant_offset)) + 64);
            *(long *)(void *)(FT_WORK_RECORD(work_offset) + 72) = converted_seed;

            participant_offset += 76;
            work_offset += 124;
            /* Literal zeros let MSVC share EBX; each pair below uses one base load. */
            *(long *)(void *)(FT_WORK_RECORD(work_offset - 124) + 96) = 0;
            *(short *)(void *)(FT_WORK_RECORD(work_offset - 124) + 100) = 0;
            *(long *)(void *)(FT_WORK_RECORD(work_offset - 124) + 104) = 0;
            *(float *)(void *)(FT_WORK_RECORD(work_offset - 124) + 108) = 0.0f;
            *(float *)(void *)(FT_WORK_RECORD(work_offset - 124) + 112) = 0.0f;
            *(float *)(void *)(FT_WORK_RECORD(work_offset - 124) + 116) = 0.0f;
            *(float *)(void *)(FT_WORK_RECORD(work_offset - 124) + 120) = 0.0f;
            ++car_index;
        } while (g_sim_active_car_count > car_index);
    }

    converted_seed = (long)*(double *)(uintptr_t)g_car_state_base;
    srand((short)converted_seed);

    g_FtWorkAllocationByOffset5C2DEC =
        (FtAddress32)(uintptr_t)calloc(1500, 75);
    g_FtWorkAllocationByOffset5C2F14 =
        (FtAddress32)(uintptr_t)calloc(50, 1);
    g_FtWorkAllocationByOffset5C2F18 =
        (FtAddress32)(uintptr_t)calloc(3000, 4);
    g_FtWorkAllocationByOffset5C2DF4 =
        (FtAddress32)(uintptr_t)calloc((unsigned long)g_FtRaceParticipantCountByOffset5287F8, 4);

    /* The original clears the pointer count here, before the cursor setup. */
    pointer_count = 0;
    FT_MARKER_CURSOR = g_FtWorkAllocationByOffset5C2F14;
    FT_ROAD_CURSOR = g_FtWorkAllocationByOffset5C2DEC;
    *(FtAddress32 *)(void *)(g_FtObservedAbsoluteData_005C2F20 + 8) =
        g_FtWorkAllocationByOffset5C2DF4;
    /* The placement is read again for the mesh after writing FT_TRANSLATION,
     * as in the original; retaining only the captured index loses that read. */
    model_index = FT_LONG_IN((*(FtAddress32 *)(g_track_region_name + 0x20)),
        (g_FtRaceParticipantCountByOffset5287F8 - 1) * 24);
    FT_TRANSLATION = g_sim_animated_object_count_pointer + model_index * 20 + 12;
    FT_MESH = g_level_mesh_data + FT_LONG_IN(g_sim_animated_object_count_pointer, FT_LONG_IN((*(FtAddress32 *)(g_track_region_name + 0x20)), (g_FtRaceParticipantCountByOffset5287F8 - 1) * 24) * 20 + 4) * 4;
    FT_VERTEX_BASE = FT_MESH + 8;
    FT_MESH_TAIL = FT_MESH + FT_LONG_IN(FT_MESH,0) * 12 + 8;
    ft_track_build_track_triangle_connectivity_index();
    g_FtObservedAbsoluteData_005C2E00 = (*(long *)(g_FtObservedAbsoluteData_005C29D8 + 0x8));
    FT_CONTEXT_MEAN_Z = (*(long *)(g_FtObservedAbsoluteData_005C29D8 + 0x10));
    sprintf(FT_TRI_FILENAME, "LEVELS\\%s%s.TRI",
        g_track_directory_prefix, g_track_region_name);
    g_FtObservedAbsoluteData_005C2DF8 = FT_LONG_IN(g_sim_animated_object_count_pointer,0) * 500 + 4;
    FT_TRI_BUFFER = (FtAddress32)(uintptr_t)malloc(g_FtObservedAbsoluteData_005C2DF8);
    FT_TRI_TABLE = (FtAddress32)(uintptr_t)malloc(FT_LONG_IN(g_sim_animated_object_count_pointer,0) * 4);
    model_index = 0;
    if (FT_LONG_IN(g_sim_animated_object_count_pointer,0) > model_index) {
        row_offset = 0;
        do {
            ((FtAddress32 *)(uintptr_t)FT_TRI_TABLE)[model_index] = FT_TRI_BUFFER + row_offset + 4;
            row_offset += 500;
            ++model_index;
        } while (FT_LONG_IN(g_sim_animated_object_count_pointer,0) > model_index);
    }
    /* Cleared before the read: its zero register also supplies the offset 0.
     * Each row offset is cleared only once the loop is known to run. */
    direction_offset = 0;
    ft_file_read_exact_file_slice_at_offset(FT_TRI_FILENAME, FT_BYTE_PTR(FT_TRI_BUFFER),
        g_FtObservedAbsoluteData_005C2DF8, 0);
    direction_index = 0;
    if (g_FtRaceParticipantCountByOffset5287F8 > direction_index) {
        row_offset = 0;
        do {
            vertex_offset = pointer_count * 4;
            *(FtAddress32 *)(void *)(FT_BYTE_PTR(g_FtWorkAllocationByOffset5C2DF4)+row_offset) =
                g_FtWorkAllocationByOffset5C2F18 + vertex_offset;
            model_index = FT_LONG_IN((*(FtAddress32 *)(g_track_region_name + 0x20)),direction_offset);
            if (model_index >= 0) {
                FT_TRANSLATION = g_sim_animated_object_count_pointer + model_index * 20 + 12;
                FT_MESH = g_level_mesh_data + FT_LONG_IN(g_sim_animated_object_count_pointer, FT_LONG_IN((*(FtAddress32 *)(g_track_region_name + 0x20)), direction_offset) * 20 + 4) * 4;
                FT_VERTEX_BASE = FT_MESH + 8;
                FT_MESH_TAIL = FT_MESH + FT_LONG_IN(FT_MESH,0) * 12 + 8;
                ft_track_build_track_triangle_connectivity_index();
                if (row_offset != 0)
                    ft_track_find_next_valid_track_grid_entry((short)(direction_index-1),0,-1);
                model_index = FT_LONG_IN((*(FtAddress32 *)(g_track_region_name + 0x20)),direction_offset);
                record_bytes = FT_TRI_ROW(model_index);
                vertex_a = *(short *)(void *)(record_bytes+1);
                vertex_b = *(short *)(void *)(record_bytes+23);
                FT_ROAD->field_00 = 0;
                FT_ROAD->field_01 = FT_TRI_ROW(model_index)[0];
                vertex_offset = vertex_a * 12;
                *(long *)(void *)(translated_bytes + 2) = FT_LONG_IN(FT_VERTEX_BASE,vertex_offset+0) + FT_LONG_IN(FT_TRANSLATION,0) + 25600;
                FT_ROAD->x0_02 = translated_road.x0_02;
                *(long *)(void *)(translated_bytes + 6) = FT_LONG_IN(FT_VERTEX_BASE,vertex_offset+4) + FT_LONG_IN(FT_TRANSLATION,4);
                FT_ROAD->y0_06 = translated_road.y0_06;
                *(long *)(void *)(translated_bytes + 10) = FT_LONG_IN(FT_VERTEX_BASE,vertex_offset+8) + FT_LONG_IN(FT_TRANSLATION,8) + 25600;
                FT_ROAD->z0_0a = translated_road.z0_0a;
                vertex_offset = vertex_b * 12;
                *(long *)(void *)(translated_bytes + 14) = FT_LONG_IN(FT_VERTEX_BASE,vertex_offset+0) + FT_LONG_IN(FT_TRANSLATION,0) + 25600;
                FT_ROAD->x1_0e = translated_road.x1_0e;
                *(long *)(void *)(translated_bytes + 18) = FT_LONG_IN(FT_VERTEX_BASE,vertex_offset+4) + FT_LONG_IN(FT_TRANSLATION,4);
                FT_ROAD->y1_12 = translated_road.y1_12;
                *(long *)(void *)(translated_bytes + 22) = FT_LONG_IN(FT_VERTEX_BASE,vertex_offset+8) + FT_LONG_IN(FT_TRANSLATION,8) + 25600;
                FT_ROAD->z1_16 = translated_road.z1_16;
                /* Two separate increments: the original emits two INC EBX. */
                ++pointer_count;
                FT_ROAD->mode_4a = FT_TRI_ROW(model_index)[109];
                ++pointer_count;
                FT_POINTERS[pointer_count-2] = FT_ROAD_CURSOR;
                FT_POINTERS[pointer_count-1] = 0;
                FT_ROAD_CURSOR += 75;
                mode = FT_TRI_ROW(model_index)[109];
                if (mode == 1) {
                    FT_ROAD_CURSOR -= 75;
                    saved_x = FT_ROAD->x0_02;
                    saved_y = FT_ROAD->y0_06;
                    saved_z = FT_ROAD->z0_0a;
                    FT_ROAD->x0_02 = saved_x + (FT_ROAD->x1_0e-saved_x)/2;
                    FT_ROAD->y0_06 = saved_y + (FT_ROAD->y1_12-saved_y)/2;
                    FT_ROAD->z0_0a = saved_z + (FT_ROAD->z1_16-saved_z)/2;
                    FT_ROAD_CURSOR += 75;
                    FT_ROAD->field_00 = 0;
                    FT_ROAD->field_01 = FT_TRI_ROW(model_index)[0];
                    FT_ROAD->x0_02 = saved_x;
                    FT_ROAD->y0_06 = saved_y;
                    FT_ROAD->z0_0a = saved_z;
                    ++pointer_count;
                    FT_ROAD->x1_0e = saved_x + (FT_LONG_IN(FT_ROAD_CURSOR,-61)-saved_x)/2;
                    FT_ROAD->y1_12 = saved_y + (FT_LONG_IN(FT_ROAD_CURSOR,-57)-saved_y)/2;
                    FT_ROAD->z1_16 = saved_z + (FT_LONG_IN(FT_ROAD_CURSOR,-53)-saved_z)/2;
                    FT_ROAD->mode_4a = FT_TRI_ROW(model_index)[109];
                    FT_POINTERS[pointer_count-2] = FT_ROAD_CURSOR;
                    FT_POINTERS[pointer_count-1] = 0;
                    FT_ROAD_CURSOR += 75;
                    goto next_direction;
                }
                if (mode == 2) {
                    FT_ROAD_CURSOR -= 75;
                    saved_x = FT_ROAD->x1_0e;
                    saved_y = FT_ROAD->y1_12;
                    saved_z = FT_ROAD->z1_16;
                    FT_ROAD->x1_0e = FT_ROAD->x0_02 + (saved_x-FT_ROAD->x0_02)/2;
                    FT_ROAD->y1_12 = FT_ROAD->y0_06 + (saved_y-FT_ROAD->y0_06)/2;
                    FT_ROAD->z1_16 = FT_ROAD->z0_0a + (saved_z-FT_ROAD->z0_0a)/2;
                    FT_ROAD_CURSOR += 75;
                    FT_ROAD->field_00 = 0;
                    FT_ROAD->field_01 = FT_TRI_ROW(model_index)[0];
                    FT_ROAD->x0_02 = FT_LONG_IN(FT_ROAD_CURSOR,-73) + (saved_x-FT_LONG_IN(FT_ROAD_CURSOR,-73))/2;
                    ++pointer_count;
                    FT_ROAD->y0_06 = FT_LONG_IN(FT_ROAD_CURSOR,-69) + (saved_y-FT_LONG_IN(FT_ROAD_CURSOR,-69))/2;
                    FT_ROAD->z0_0a = FT_LONG_IN(FT_ROAD_CURSOR,-65) + (saved_z-FT_LONG_IN(FT_ROAD_CURSOR,-65))/2;
                    FT_ROAD->x1_0e = saved_x;
                    FT_ROAD->y1_12 = saved_y;
                    FT_ROAD->z1_16 = saved_z;
                    FT_ROAD->mode_4a = FT_TRI_ROW(model_index)[109];
                    FT_POINTERS[pointer_count-2] = FT_ROAD_CURSOR;
                    FT_POINTERS[pointer_count-1] = 0;
                    FT_ROAD_CURSOR += 75;
                    goto next_direction;
                }
            } else if (model_index == -2) {
                /* Marker pair stored before the count advances: the first slot
                 * reuses the row-start index computed at the loop top. */
                *FT_BYTE_PTR(FT_MARKER_CURSOR) = 1;
                FT_POINTERS[pointer_count] = FT_MARKER_CURSOR;
                FT_POINTERS[pointer_count+1] = 0;
                ++pointer_count;
                ++pointer_count;
                ++FT_MARKER_CURSOR;
            }
            model_index = FT_LONG_IN((*(FtAddress32 *)(g_track_region_name + 0x20)),direction_offset+12);
            if (model_index >= 0) {
                FT_TRANSLATION = g_sim_animated_object_count_pointer + model_index * 20 + 12;
                FT_MESH = g_level_mesh_data + FT_LONG_IN(g_sim_animated_object_count_pointer, FT_LONG_IN((*(FtAddress32 *)(g_track_region_name + 0x20)), direction_offset + 12) * 20 + 4) * 4;
                FT_VERTEX_BASE = FT_MESH + 8;
                FT_MESH_TAIL = FT_MESH + FT_LONG_IN(FT_MESH,0) * 12 + 8;
                ft_track_build_track_triangle_connectivity_index();
                if (row_offset != 0)
                    ft_track_find_next_valid_track_grid_entry((short)(direction_index-1),1,-1);
                model_index = FT_LONG_IN((*(FtAddress32 *)(g_track_region_name + 0x20)),direction_offset+12);
                record_bytes = FT_TRI_ROW(model_index);
                vertex_a = *(short *)(void *)(record_bytes+1);
                vertex_b = *(short *)(void *)(record_bytes+23);
                FT_ROAD->field_00 = 0;
                FT_ROAD->field_01 = FT_TRI_ROW(model_index)[0];
                vertex_offset = vertex_a * 12;
                *(long *)(void *)(translated_bytes + 2) = FT_LONG_IN(FT_VERTEX_BASE,vertex_offset+0) + FT_LONG_IN(FT_TRANSLATION,0) + 25600;
                FT_ROAD->x0_02 = translated_road.x0_02;
                *(long *)(void *)(translated_bytes + 6) = FT_LONG_IN(FT_VERTEX_BASE,vertex_offset+4) + FT_LONG_IN(FT_TRANSLATION,4);
                FT_ROAD->y0_06 = translated_road.y0_06;
                *(long *)(void *)(translated_bytes + 10) = FT_LONG_IN(FT_VERTEX_BASE,vertex_offset+8) + FT_LONG_IN(FT_TRANSLATION,8) + 25600;
                FT_ROAD->z0_0a = translated_road.z0_0a;
                vertex_offset = vertex_b * 12;
                *(long *)(void *)(translated_bytes + 14) = FT_LONG_IN(FT_VERTEX_BASE,vertex_offset+0) + FT_LONG_IN(FT_TRANSLATION,0) + 25600;
                FT_ROAD->x1_0e = translated_road.x1_0e;
                *(long *)(void *)(translated_bytes + 18) = FT_LONG_IN(FT_VERTEX_BASE,vertex_offset+4) + FT_LONG_IN(FT_TRANSLATION,4);
                FT_ROAD->y1_12 = translated_road.y1_12;
                *(long *)(void *)(translated_bytes + 22) = FT_LONG_IN(FT_VERTEX_BASE,vertex_offset+8) + FT_LONG_IN(FT_TRANSLATION,8) + 25600;
                FT_ROAD->z1_16 = translated_road.z1_16;
                ++pointer_count;
                FT_ROAD->mode_4a = FT_TRI_ROW(model_index)[109];
                FT_POINTERS[pointer_count-2] = FT_ROAD_CURSOR;
                FT_POINTERS[pointer_count-1] = 0;
                FT_ROAD_CURSOR += 75;
            } else if (model_index == -2) {
                ++pointer_count;
                *FT_BYTE_PTR(FT_MARKER_CURSOR) = 1;
                FT_POINTERS[pointer_count-2] = FT_MARKER_CURSOR;
                FT_POINTERS[pointer_count-1] = 0;
                ++FT_MARKER_CURSOR;
            }
next_direction:
            direction_offset += 24;
            row_offset += 4;
            ++direction_index;
        } while (g_FtRaceParticipantCountByOffset5287F8 > direction_index);
    }
    direction_index = 0;
    if (g_FtRaceParticipantCountByOffset5287F8 > direction_index) {
        do {
            current = (FtTriangleLoadedRoad *)(uintptr_t)((FtAddress32 *)(uintptr_t)FT_ROWS[direction_index])[0];
            if (current->field_00 == 0) {
                ft_track_find_next_valid_track_grid_entry((short)(direction_index+1),0,1);
                next = (FtTriangleLoadedRoad *)(uintptr_t)((FtAddress32 *)(uintptr_t)
                    FT_ROWS[*(short *)(void *)g_FtObservedAbsoluteData_005C2F20])[
                    *(short *)(void *)(g_FtObservedAbsoluteData_005C2F20+2)];
                current->angle_2a = (float)atan2((double)(next->z0_0a - current->z0_0a),
                    (double)(next->x0_02 - current->x0_02));
                /* Signed half differences preserve truncation for odd coordinates. */
                delta_z = (next->z1_16-next->z0_0a)/2 + (current->z0_0a-current->z1_16)/2;
                delta_z = delta_z - current->z0_0a + next->z0_0a;
                delta_x = (current->x0_02-current->x1_0e)/2 + (next->x1_0e-next->x0_02)/2;
                delta_x = delta_x - current->x0_02 + next->x0_02;
                current->angle_2e = (float)atan2((double)delta_z,(double)delta_x);
                current->angle_32 = (float)atan2((double)(next->z1_16 - current->z1_16),
                    (double)(next->x1_0e - current->x1_0e));
                current->angle_36 = (float)atan2((double)(next->y0_06 - current->y0_06),
                    (double)(next->x0_02 - current->x0_02));
                delta_z = (current->y0_06-current->y1_12)/2 + (next->y1_12-next->y0_06)/2;
                delta_z = delta_z - current->y0_06 + next->y0_06;
                delta_x = (current->x0_02-current->x1_0e)/2 + (next->x1_0e-next->x0_02)/2;
                delta_x = delta_x - current->x0_02 + next->x0_02;
                current->angle_3a = (float)atan2((double)delta_z,(double)delta_x);
                current->angle_3e = (float)atan2((double)(next->y1_12 - current->y1_12),
                    (double)(next->x1_0e - current->x1_0e));
                current->angle_42 = (float)atan2((double)(current->z1_16 - current->z0_0a),
                    (double)(current->x1_0e - current->x0_02));
                current->angle_46 = (float)atan2((double)(current->z0_0a - current->z1_16),
                    (double)(current->x0_02 - current->x1_0e));
                current->x0_inner_1a = (long)((double)current->x0_02 +
                    cos((double)current->angle_42) * 18.0);
                current->z0_inner_1e = (long)((double)current->z0_0a +
                    sin((double)current->angle_42) * 18.0);
                current->x1_inner_22 = (long)((double)current->x1_0e +
                    cos((double)current->angle_46) * 18.0);
                current->z1_inner_26 = (long)((double)current->z1_16 +
                    sin((double)current->angle_46) * 18.0);
            }
            current = (FtTriangleLoadedRoad *)(uintptr_t)((FtAddress32 *)(uintptr_t)FT_ROWS[direction_index])[1];
            if (current != 0 && current->field_00 == 0) {
                ft_track_find_next_valid_track_grid_entry((short)(direction_index+1),1,1);
                next = (FtTriangleLoadedRoad *)(uintptr_t)((FtAddress32 *)(uintptr_t)
                    FT_ROWS[*(short *)(void *)g_FtObservedAbsoluteData_005C2F20])[
                    *(short *)(void *)(g_FtObservedAbsoluteData_005C2F20+2)];
                current->angle_2a = (float)atan2((double)(next->z0_0a - current->z0_0a),
                    (double)(next->x0_02 - current->x0_02));
                /* Signed half differences preserve truncation for odd coordinates. */
                delta_z = (next->z1_16-next->z0_0a)/2 + (current->z0_0a-current->z1_16)/2;
                delta_z = delta_z - current->z0_0a + next->z0_0a;
                delta_x = (current->x0_02-current->x1_0e)/2 + (next->x1_0e-next->x0_02)/2;
                delta_x = delta_x - current->x0_02 + next->x0_02;
                current->angle_2e = (float)atan2((double)delta_z,(double)delta_x);
                current->angle_32 = (float)atan2((double)(next->z1_16 - current->z1_16),
                    (double)(next->x1_0e - current->x1_0e));
                current->angle_36 = (float)atan2((double)(next->y0_06 - current->y0_06),
                    (double)(next->x0_02 - current->x0_02));
                delta_z = (current->y0_06-current->y1_12)/2 + (next->y1_12-next->y0_06)/2;
                delta_z = delta_z - current->y0_06 + next->y0_06;
                delta_x = (current->x0_02-current->x1_0e)/2 + (next->x1_0e-next->x0_02)/2;
                delta_x = delta_x - current->x0_02 + next->x0_02;
                current->angle_3a = (float)atan2((double)delta_z,(double)delta_x);
                current->angle_3e = (float)atan2((double)(next->y1_12 - current->y1_12),
                    (double)(next->x1_0e - current->x1_0e));
                current->angle_42 = (float)atan2((double)(current->z1_16 - current->z0_0a),
                    (double)(current->x1_0e - current->x0_02));
                current->angle_46 = (float)atan2((double)(current->z0_0a - current->z1_16),
                    (double)(current->x0_02 - current->x1_0e));
                current->x0_inner_1a = (long)((double)current->x0_02 +
                    cos((double)current->angle_42) * 18.0);
                current->z0_inner_1e = (long)((double)current->z0_0a +
                    sin((double)current->angle_42) * 18.0);
                current->x1_inner_22 = (long)((double)current->x1_0e +
                    cos((double)current->angle_46) * 18.0);
                current->z1_inner_26 = (long)((double)current->z1_16 +
                    sin((double)current->angle_46) * 18.0);
            }
            ++direction_index;
        } while (g_FtRaceParticipantCountByOffset5287F8 > direction_index);
    }
    free(FT_BYTE_PTR(FT_TRI_BUFFER));
    free(FT_BYTE_PTR(FT_TRI_TABLE));
    return 1;
}
#undef FT_BYTE_PTR
#undef FT_TRACK_ORDER_TABLE
#undef FT_TRACK_SOURCE_RECORD
#undef FT_WORK_RECORD
#undef FT_PARTICIPANT_LONG
#undef FT_VERTEX_BASE
#undef FT_MESH
#undef FT_TRANSLATION
#undef FT_MESH_TAIL
#undef FT_TRI_TABLE
#undef FT_TRI_BUFFER
#undef FT_CONTEXT_MEAN_Z
#undef FT_ROAD_CURSOR
#undef FT_MARKER_CURSOR
#undef FT_ROWS
#undef FT_POINTERS
#undef FT_TRI_ROW
#undef FT_LONG_IN
#undef FT_TRI_FILENAME
#undef FT_ROAD

/* Narrow declarations keep unrelated generated symbols out of this CU. */
#include "base_types.h"
extern FtAddress32 g_FtWorkAllocationByOffset5C2DE8;
extern FtAddress32 g_FtWorkAllocationByOffset5C2DEC;
extern FtAddress32 g_FtWorkAllocationByOffset5C2DF4;
extern FtAddress32 g_FtWorkAllocationByOffset5C2F14;
extern FtAddress32 g_FtWorkAllocationByOffset5C2F18;

#define FT_WORK_ALLOCATION_5C2DE8 g_FtWorkAllocationByOffset5C2DE8
#define FT_WORK_ALLOCATION_5C2DEC g_FtWorkAllocationByOffset5C2DEC
#define FT_WORK_ALLOCATION_5C2F14 g_FtWorkAllocationByOffset5C2F14
#define FT_WORK_ALLOCATION_5C2F18 g_FtWorkAllocationByOffset5C2F18
#define FT_WORK_ALLOCATION_5C2DF4 g_FtWorkAllocationByOffset5C2DF4

extern void free(void *allocation);
/* Origine : 0x00415DD0 ReleaseFiveGlobalWorkAllocations. */
/*
 * Releases the five shared work allocations used by the application.
 *
 * Parameters: none.
 * Returns: 1 after all allocations have been released.
 */
int32_t ft_track_release_five_global_work_allocations(void)
{
    free((void *)(uintptr_t)FT_WORK_ALLOCATION_5C2DE8);
    free((void *)(uintptr_t)FT_WORK_ALLOCATION_5C2DEC);
    free((void *)(uintptr_t)FT_WORK_ALLOCATION_5C2F14);
    free((void *)(uintptr_t)FT_WORK_ALLOCATION_5C2F18);
    free((void *)(uintptr_t)FT_WORK_ALLOCATION_5C2DF4);
    return 1;
}
#undef FT_WORK_ALLOCATION_5C2DE8
#undef FT_WORK_ALLOCATION_5C2DEC
#undef FT_WORK_ALLOCATION_5C2F14
#undef FT_WORK_ALLOCATION_5C2F18
#undef FT_WORK_ALLOCATION_5C2DF4

/* Track triangle and vertex index scratch lists.
 * Compiler profile: MSVC 4.2 /O2 /G5; original CU unproven.
 */
#include "base_types.h"

extern int g_track_retained_triangle_indices[50];
extern int g_track_selected_vertex_indices[50];

extern FtAddress32 g_FtObservedAbsoluteData_005C2D10;
extern volatile long g_FtObservedAbsoluteData_005C2DF0;
extern FtAddress32 g_FtObservedAbsoluteData_005C2F34;

#define FT_TRACK_PRIMARY_TABLE (*(FtAddress32 *)(void *)g_FtObservedAbsoluteData_005C28F0)
#define FT_TRACK_PRIMARY_RECORD (*(FtAddress32 *)(g_FtObservedAbsoluteData_005C28F0 + 0x4))
#define FT_TRACK_FIRST_CURSOR (*(FtAddress32 *)(g_FtObservedAbsoluteData_005C28F0 + 0x8))
#define FT_TRACK_OUTPUT_BASE (*(FtAddress32 *)(g_FtObservedAbsoluteData_005C28F0 + 0xc))
#define FT_TRACK_SUM_X (*(long *)(g_FtObservedAbsoluteData_005C29D8 + 0x8))
#define FT_TRACK_SECOND_COUNT (*(long *)(g_FtObservedAbsoluteData_005C29D8 + 0xc))
#define FT_TRACK_SUM_Y (*(long *)(g_FtObservedAbsoluteData_005C29D8 + 0x10))
#define FT_TRACK_SECOND_CURSOR g_FtObservedAbsoluteData_005C2D10
#define FT_TRACK_FIRST_COUNT g_FtObservedAbsoluteData_005C2DF0
#define FT_TRACK_TRIANGLE_TABLE g_FtObservedAbsoluteData_005C2F34
/* Origine : 0x00415E20 BuildTrackTriangleConnectivityIndex. */
/*
 * Builds two temporary index lists from the active track triangle records, then
 * averages the selected coordinate sums around the retained list.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_track_build_track_triangle_connectivity_index(void)
{
    /* The byte offset later holds the reference countdown.
     * This declaration order preserves the exact reference scan in MSVC 4.2. */
    int index, offset;
    int *cursor;
    int tag, vertex;
    int *record;
    int references;
    FT_TRACK_FIRST_CURSOR = (FtAddress32)g_track_retained_triangle_indices;
    index = 0;
    /* Ordinary accesses here restore the original first-loop publications;
     * the inherited view remains available to the other routines. */
    (*(long *)&FT_TRACK_FIRST_COUNT) = 0;
    if (((int *)FT_TRACK_PRIMARY_RECORD)[1] > index) {
        offset = 0;
        do {
            tag = (unsigned int)*(int *)(FT_TRACK_TRIANGLE_TABLE + offset) >> 16;
            if (tag < 40 && tag % 10 != 5 && tag % 10 != 6 && tag % 10 != 7) {
                *(int *)FT_TRACK_FIRST_CURSOR = index;
                FT_TRACK_FIRST_CURSOR += sizeof(int);
                if (++(*(long *)&FT_TRACK_FIRST_COUNT) == 50)
                    break;
            }
            offset += 44;
            ++index;
        } while (((int *)FT_TRACK_PRIMARY_RECORD)[1] > index);
    }
    FT_TRACK_SECOND_COUNT = 0;
    FT_TRACK_SECOND_CURSOR = (FtAddress32)g_track_selected_vertex_indices;
    vertex = 0;
    if (*(int *)FT_TRACK_PRIMARY_RECORD > vertex) {
        do {
            references = 0;
            offset = (*(long *)&FT_TRACK_FIRST_COUNT);
            if (offset > 0) {
                cursor = g_track_retained_triangle_indices;
                do {
                    record = (int *)(FT_TRACK_TRIANGLE_TABLE + *cursor * 44);
                    if (record[1] == vertex) ++references;
                    if (record[2] == vertex) ++references;
                    if (record[3] == vertex) ++references;
                    ++cursor;
                } while (--offset);
            }
            if (references == 1 || references == 2) {
                *(int *)FT_TRACK_SECOND_CURSOR = vertex;
                FT_TRACK_SECOND_CURSOR += sizeof(int);
                if (++FT_TRACK_SECOND_COUNT == 50)
                    break;
            }
            ++vertex;
        } while (*(int *)FT_TRACK_PRIMARY_RECORD > vertex);
    }
    FT_TRACK_SUM_X = 0;
    FT_TRACK_SUM_Y = 0;
    if (FT_TRACK_SECOND_COUNT > 0) {
        /* Group the traversal values in this order so MSVC 4.2 gives them the
         * original registers. These fields describe local traversal state;
         * no stored game record is inferred. */
        struct {
            int *translation_z;
            int *next;
            int remaining;
        } selected;
        selected.next = g_track_selected_vertex_indices;
        selected.translation_z = *(int **)&FT_TRACK_OUTPUT_BASE + 2;
        selected.remaining = FT_TRACK_SECOND_COUNT;
        do {
            /* Native pointer views retain both fresh base reads. The finished
             * category temporary captures X through a narrow read;
             * this preserves the original separate X load and point address. */
            record = *(int **)&FT_TRACK_PRIMARY_TABLE + *selected.next * 3;
            tag = *(int *)record;
            FT_TRACK_SUM_X += **(int **)&FT_TRACK_OUTPUT_BASE + tag + 25600;
            FT_TRACK_SUM_Y += record[2] + *selected.translation_z + 25600;
            ++selected.next;
        } while (--selected.remaining);
    }
    if (FT_TRACK_SECOND_COUNT > 0) {
        FT_TRACK_SUM_X /= FT_TRACK_SECOND_COUNT;
        FT_TRACK_SUM_Y /= FT_TRACK_SECOND_COUNT;
    }
}

#undef FT_TRACK_PRIMARY_TABLE
#undef FT_TRACK_PRIMARY_RECORD
#undef FT_TRACK_FIRST_CURSOR
#undef FT_TRACK_OUTPUT_BASE
#undef FT_TRACK_SUM_X
#undef FT_TRACK_SECOND_COUNT
#undef FT_TRACK_SUM_Y
#undef FT_TRACK_SECOND_CURSOR
#undef FT_TRACK_FIRST_COUNT
#undef FT_TRACK_TRIANGLE_TABLE

#include "base_types.h"

/* Origine : 0x00415FE0 DrawDebugPixelNoOp. */
void ft_track_draw_debug_pixel_no_op(
    int32_t x,
    int32_t y,
    int8_t color)
{
    (void)x;
    (void)y;
    (void)color;
}

#include "base_types.h"

/*
 * Recherche la prochaine entree valide dans la grille de selection des circuits.
 *
 * Probable original compilation unit: 0x00415FF0-0x004160FA
 * Compiler profile: MSVC 4.2 /O2 /G5
 */

extern long g_FtRaceParticipantCountByOffset5287F8;
extern FtAddress32 g_FtWorkAllocationByOffset5C2DF4;
extern long g_app_selected_track_index;
extern unsigned char g_FtObservedAbsoluteData_005C2F20[12];

#define FT_INT_AT(addr) (*(int *)(uintptr_t)(addr))
#define FT_BYTE_AT(addr) (*(unsigned char *)(uintptr_t)(addr))

#define FT_SELECTED_GRID_ENTRY \
    (*(short *)(void *)(g_FtObservedAbsoluteData_005C2F20))
#define FT_SELECTED_GRID_SIDE \
    (*(short *)(void *)(g_FtObservedAbsoluteData_005C2F20 + 2))
#define FT_SELECTED_TRACK_ID \
    (*(short *)(void *)(g_FtObservedAbsoluteData_005C2F20 + 4))
#define FT_TRACK_GRID_LABEL_TABLE \
    (*(FtAddress32 *)(void *)(g_FtObservedAbsoluteData_005C2F20 + 8))
/* Origine : 0x00415FF0 FindNextValidTrackGridEntry. */
/*
 * Normalizes a track-grid index, probes the requested side and advances by the
 * signed step until a selectable entry is found.
 *
 * Parameters:
 *   entry_index: initial signed grid entry index.
 *   side: requested entry side, 0 or 1.
 *   step: signed index delta used when the entry is rejected.
 * Returns: nothing.
 */
void ft_track_find_next_valid_track_grid_entry(short entry_index, short side,
    short step)
{
    long *entry_row;
    /* The previous-index wrap and sign test use the low 16 bits. */
    short previous_entry;

    if (entry_index >= g_FtRaceParticipantCountByOffset5287F8) {
        entry_index -= (short)g_FtRaceParticipantCountByOffset5287F8;
    } else if (entry_index < 0) {
        entry_index += (short)g_FtRaceParticipantCountByOffset5287F8;
    }

    for (;;) {
        previous_entry = entry_index - 1;
        if (previous_entry < 0) {
            previous_entry = 0;
        }
        entry_row = (long *)FT_INT_AT(
            g_FtWorkAllocationByOffset5C2DF4 + entry_index * 4);
        if (entry_row[side] == 0) {
            side = 1 - side;
        }
        if (FT_BYTE_AT(FT_INT_AT(
                FT_INT_AT(FT_TRACK_GRID_LABEL_TABLE + entry_index * 4) +
                side * 4)) == 0 &&
            (entry_row[1] != 0 ||
             FT_INT_AT(FT_INT_AT(g_FtWorkAllocationByOffset5C2DF4 + previous_entry * 4) + 4) == 0) &&
            (g_app_selected_track_index != 0 || entry_index < 171 || entry_index > 173)) {
            break;
        }
        entry_index += step;
        if (entry_index >= g_FtRaceParticipantCountByOffset5287F8) {
            entry_index -= (short)g_FtRaceParticipantCountByOffset5287F8;
        } else if (entry_index < 0) {
            entry_index += (short)g_FtRaceParticipantCountByOffset5287F8;
        }
    }

    FT_SELECTED_GRID_ENTRY = entry_index;
    FT_SELECTED_GRID_SIDE = side;
    if (side == 0) {
        FT_SELECTED_TRACK_ID = (short)FT_INT_AT((*(FtAddress32 *)(g_track_region_name + 0x20)) + entry_index * 24);
    } else {
        FT_SELECTED_TRACK_ID = (short)FT_INT_AT((*(FtAddress32 *)(g_track_region_name + 0x20)) + entry_index * 24 + 12);
    }
}
#undef FT_INT_AT
#undef FT_BYTE_AT
#undef FT_SELECTED_GRID_ENTRY
#undef FT_SELECTED_GRID_SIDE
#undef FT_SELECTED_TRACK_ID
#undef FT_TRACK_GRID_LABEL_TABLE

/*
 * Writes the environment pointer lists and entry type bytes to ailists.txt.
 *
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
/* Narrow declarations keep unrelated generated symbols out of this CU. */
#include "base_types.h"
extern FtAddress32 g_FtWorkAllocationByOffset5C2DF4;

#include <stdio.h>

#define FT_AI_LIST_NULL_TEXT "  NULL\n"
#define FT_AI_LIST_ENTRY_FORMAT "  0x%.8x(type%3d)"
#define FT_AI_ENVIRONMENT_HEADER_FORMAT "appsEnv[%d]:\0110x%.8x points to:"
#define FT_AI_LISTS_DUMP_FILE_NAME "ailists.txt"
#define FT_TEXT_WRITE_MODE "w"

typedef char *FtAiEnvironmentEntry;

#define FT_AI_ENVIRONMENT_LISTS \
    ((FtAiEnvironmentEntry **)(uintptr_t)g_FtWorkAllocationByOffset5C2DF4)

/* Origine : 0x00416100 DumpAiEnvironmentLists. */
/*
 * Parameters: environment_count is the signed number of lists to dump.
 * Returns: nothing; an open failure leaves the lists untouched.
 */
void ft_track_dump_ai_environment_lists(long environment_count)
{
    FILE *stream;
    FtAiEnvironmentEntry *entry_cursor;
    FtAiEnvironmentEntry entry;
    long environment_index;

    stream = fopen(FT_AI_LISTS_DUMP_FILE_NAME, FT_TEXT_WRITE_MODE);
    if (stream != 0) {
        for (environment_index = 0; environment_index < environment_count; ++environment_index) {
            fprintf(stream, FT_AI_ENVIRONMENT_HEADER_FORMAT,
                environment_index, FT_AI_ENVIRONMENT_LISTS[environment_index]);
            entry_cursor = FT_AI_ENVIRONMENT_LISTS[environment_index];
            while (*entry_cursor != 0) {
                entry = *entry_cursor++;
                fprintf(stream, FT_AI_LIST_ENTRY_FORMAT, entry, (long)*entry);
            }
            fprintf(stream, FT_AI_LIST_NULL_TEXT);
        }
        fclose(stream);
    }
}
#undef FT_AI_LIST_NULL_TEXT
#undef FT_AI_LIST_ENTRY_FORMAT
#undef FT_AI_ENVIRONMENT_HEADER_FORMAT
#undef FT_AI_LISTS_DUMP_FILE_NAME
#undef FT_TEXT_WRITE_MODE
#undef FT_AI_ENVIRONMENT_LISTS

#include <math.h>
#include <string.h>
#include "base_types.h"

/* Recenter level mesh placements and order the forward/reverse track geometry.
 * Compiler profile: MSVC 4.2 /O2 /G5. Original CU boundary unproven.
 */
extern FtAddress32 g_sim_animated_object_count_pointer;
extern FtAddress32 g_level_mesh_data;
extern FtAddress32 g_FtMainMemoryArenaByOffset55307C;
extern long g_FtRaceParticipantCountByOffset5287F8;
extern uint8_t g_FtObservedAbsoluteData_00553780[12];
extern uint8_t g_FtObservedAbsoluteData_00553070[12];
extern FtAddress32 ft_platform_allocate_from_memory_arena(FtAddress32 arena,unsigned long size);

#define FT_BYTE_PTR(address) ((unsigned char *)(uintptr_t)(address))
#define FT_PLACEMENT_BASE (*(unsigned char **)&g_sim_animated_object_count_pointer)
#define FT_PLACEMENT_COUNT (*(long *)(void *)FT_PLACEMENT_BASE)
#define FT_PLACEMENT_LONG(offset,field) (*(long *)(void *)(FT_PLACEMENT_BASE+(offset)+(field)))
/* Native pointer lvalue views preserve the repeated pointer reads observed in
 * this phase. The x86 address words stay in their existing storage owners. */
#define FT_MESH_LONG(offset) ((*(long **)&g_level_mesh_data)[offset])
#define FT_ZERO 0.0
#define FT_TWO_PI 6.2831853071796
#define FT_SURFACE_INDICES ((FtSurfaceDirectionHalf *)(uintptr_t)(*(FtAddress32 *)(g_FtObservedAbsoluteData_00553780 + 0x4)))
#define FT_DIRECTIONS ((FtSurfaceDirection *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20)))
#define FT_RELEVANT_COUNT (*(long *)(void *)&(*(FtAddress32 *)(g_FtObservedAbsoluteData_00553070 + 0x4)))
/* Origine : 0x00416190 BuildTrackSurfaceGeometry. */
/* Parameters: none. The sole original return leaves EAX zero. */
long ft_track_build_track_surface_geometry(void)
{
    /* Keep the work values and the staged distance sums: their lifetimes
     * control the measured MSVC 4.2 stack and x87 allocation. */
    double heading, distance, best_distance;
    long dx, dy, dz;
    long branch_cursor;
    long current, nearest, scan, start_placement;
    int direction_count;
    long *scan_record;
    long classification, kind;
    long facet_offset;
    long *facet, *coordinates, *model;
    /* Measured order of the three live mesh sums. */
    long sum_x, sum_z, sum_y;
    long vertex_index, vertex_offset;
    long placement_offset;
    /* Measured local stack groups, not game object types: keep the two
     * loop-counter homes adjacent and the traversal controls together. */
    struct { long sample_count, placement_index; } loop_counts;
    struct { long relevant_count, branch_byte_origin, loop_limit; } traversal;
    /* These two real header values share the mesh-processing lifetime.
     * Keeping them together improves allocation; this is a local work group,
     * not a recovered game record. Their finished slots also serve the fork. */
    struct { long facet_count, mesh_index; } mesh_work;
    unsigned char visited[1500];

    placement_offset = 0;
    traversal.relevant_count = 0;
    loop_counts.placement_index = 0;
    if (FT_PLACEMENT_COUNT > loop_counts.placement_index) {
        do {
            if (FT_PLACEMENT_LONG(placement_offset,8) == 300) {
                mesh_work.mesh_index = FT_PLACEMENT_LONG(placement_offset,4);
                vertex_index = 0;
                if (FT_MESH_LONG(mesh_work.mesh_index) > vertex_index) {
                    vertex_offset = 0;
                    do {
                        FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)+vertex_offset+2) += FT_PLACEMENT_LONG(placement_offset,12);
                        FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)+vertex_offset+3) -= FT_PLACEMENT_LONG(placement_offset,16);
                        FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)+vertex_offset+4) += FT_PLACEMENT_LONG(placement_offset,20);
                        ++vertex_index;
                        vertex_offset += 3;
                    } while (FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)) > vertex_index);
                }
                sum_x = 0;
                sum_y = 0;
                sum_z = 0;
                mesh_work.mesh_index = FT_PLACEMENT_LONG(placement_offset,4);
                {
                    long *vertex_coordinates;
                    model = &FT_MESH_LONG(mesh_work.mesh_index);
                    vertex_index = 0;
                    if (model[0] > vertex_index) {
                        int vertex_remaining;
                        vertex_coordinates = model+2;
                        /* Keep this vertex countdown separate from the later
                         * facet counter; MSVC 4.2 assigns different registers. */
                        vertex_remaining = model[0];
                        do {
                            sum_x += vertex_coordinates[0];
                            sum_y -= vertex_coordinates[1];
                            sum_z += vertex_coordinates[2];
                            vertex_coordinates += 3;
                        } while (--vertex_remaining);
                    }
                }
                /* These transient sums have no durable store in the original. */
                mesh_work.mesh_index = FT_PLACEMENT_LONG(placement_offset,4);
                vertex_index = 0;
                if (FT_MESH_LONG(mesh_work.mesh_index) > vertex_index) {
                    vertex_offset = 0;
                    do {
                        FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)+vertex_offset+2) -= FT_PLACEMENT_LONG(placement_offset,12);
                        FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)+vertex_offset+3) += FT_PLACEMENT_LONG(placement_offset,16);
                        FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)+vertex_offset+4) -= FT_PLACEMENT_LONG(placement_offset,20);
                        ++vertex_index;
                        vertex_offset += 3;
                    } while (FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)) > vertex_index);
                }
            }
            placement_offset += 20;
            ++loop_counts.placement_index;
        } while (FT_PLACEMENT_COUNT > loop_counts.placement_index);
    }
    (*(FtAddress32 *)(g_FtObservedAbsoluteData_00553780 + 0x4)) =
        ft_platform_allocate_from_memory_arena(g_FtMainMemoryArenaByOffset55307C,18000);
    (*(FtAddress32 *)(g_track_region_name + 0x20)) =
        ft_platform_allocate_from_memory_arena(g_FtMainMemoryArenaByOffset55307C,36000);
    placement_offset = 0;
    loop_counts.placement_index = 0;
    if (FT_PLACEMENT_COUNT > loop_counts.placement_index) {
        do {
            if (FT_PLACEMENT_LONG(placement_offset,8) <= 50) {
                mesh_work.mesh_index = FT_PLACEMENT_LONG(placement_offset,4);
                vertex_index = 0;
                if (FT_MESH_LONG(mesh_work.mesh_index) > vertex_index) {
                    vertex_offset = 0;
                    do {
                        FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)+vertex_offset+2) += FT_PLACEMENT_LONG(placement_offset,12);
                        FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)+vertex_offset+3) -= FT_PLACEMENT_LONG(placement_offset,16);
                        FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)+vertex_offset+4) += FT_PLACEMENT_LONG(placement_offset,20);
                        ++vertex_index;
                        vertex_offset += 3;
                    } while (FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)) > vertex_index);
                }
                mesh_work.mesh_index = FT_PLACEMENT_LONG(placement_offset,4);
                model = &FT_MESH_LONG(mesh_work.mesh_index);
                facet_offset = mesh_work.mesh_index + model[0]*3 + 2;
                sum_x = 0;
                sum_y = 0;
                sum_z = 0;
                /* The original reads the facet count after clearing the sums. */
                mesh_work.facet_count = model[1];
                loop_counts.sample_count = 0;
                if (mesh_work.facet_count > 0) {
                    facet = &FT_MESH_LONG(facet_offset+1);
                    /* The previous vertex counter is free for this facet walk;
                     * the next vertex traversal initializes it again. */
                    vertex_index = mesh_work.facet_count;
                    do {
                        classification = (unsigned long)facet[-1] >> 16;
                        if (classification < 40)
                            classification %= 10;
                        if (classification < 5 || classification == 6) {
                            coordinates = &FT_MESH_LONG(mesh_work.mesh_index+facet[0]*3);
                            sum_x += coordinates[2];
                            sum_y += coordinates[3];
                            sum_z += coordinates[4];
                            coordinates = &FT_MESH_LONG(mesh_work.mesh_index+facet[1]*3);
                            sum_x += coordinates[2];
                            sum_y += coordinates[3];
                            sum_z += coordinates[4];
                            coordinates = &FT_MESH_LONG(mesh_work.mesh_index+facet[2]*3);
                            sum_x += coordinates[2];
                            sum_y += coordinates[3];
                            sum_z += coordinates[4];
                            loop_counts.sample_count += 3;
                        }
                        facet += 11;

                    } while (--vertex_index);
                }
                if (loop_counts.sample_count == 0) {
                    sum_x = 0;
                    sum_y = 0;
                    sum_z = 0;
                    loop_counts.sample_count = 0;
                    facet_offset = mesh_work.mesh_index + FT_MESH_LONG(mesh_work.mesh_index)*3 + 2;
                    if (mesh_work.facet_count > 0) {
                        facet = &FT_MESH_LONG(facet_offset+1);
                        vertex_index = mesh_work.facet_count;
                        do {
                            classification = (unsigned long)facet[-1] >> 16;
                            if (classification < 40) {
                                coordinates = &FT_MESH_LONG(mesh_work.mesh_index+facet[0]*3);
                                sum_x += coordinates[2];
                                sum_y += coordinates[3];
                                sum_z += coordinates[4];
                                coordinates = &FT_MESH_LONG(mesh_work.mesh_index+facet[1]*3);
                                sum_x += coordinates[2];
                                sum_y += coordinates[3];
                                sum_z += coordinates[4];
                                coordinates = &FT_MESH_LONG(mesh_work.mesh_index+facet[2]*3);
                                sum_x += coordinates[2];
                                sum_y += coordinates[3];
                                sum_z += coordinates[4];
                                loop_counts.sample_count += 3;
                            }
                            facet += 11;

                        } while (--vertex_index);
                    }
                }
                if (loop_counts.sample_count != 0) {
                    FT_PLACEMENT_LONG(placement_offset,12) = sum_x/loop_counts.sample_count;
                    FT_PLACEMENT_LONG(placement_offset,16) = sum_y/loop_counts.sample_count;
                    FT_PLACEMENT_LONG(placement_offset,20) = sum_z/loop_counts.sample_count;
                } else {
                    sum_x = 0;
                    sum_y = 0;
                    sum_z = 0;
                    loop_counts.sample_count = 0;
                    facet_offset = mesh_work.mesh_index + FT_MESH_LONG(mesh_work.mesh_index)*3 + 2;
                    if (mesh_work.facet_count > 0) {
                        facet = &FT_MESH_LONG(facet_offset+1);
                        /* This last narrow read retains the measured fallback
                         * allocation; an ordinary read adds spills with MSVC 4.2. */
                        vertex_index = *(long *)&mesh_work.facet_count;
                        /* All facets contribute three vertex indices here. */
                        loop_counts.sample_count = vertex_index*3;
                        do {
                            coordinates = &FT_MESH_LONG(mesh_work.mesh_index+facet[0]*3);
                            sum_x += coordinates[2];
                            sum_y += coordinates[3];
                            sum_z += coordinates[4];
                            coordinates = &FT_MESH_LONG(mesh_work.mesh_index+facet[1]*3);
                            sum_x += coordinates[2];
                            sum_y += coordinates[3];
                            sum_z += coordinates[4];
                            coordinates = &FT_MESH_LONG(mesh_work.mesh_index+facet[2]*3);
                            sum_x += coordinates[2];
                            sum_y += coordinates[3];
                            sum_z += coordinates[4];
                            facet += 11;

                        } while (--vertex_index);
                    }
                    /* No zero-divisor guard is present in the original fallback. */
                    FT_PLACEMENT_LONG(placement_offset,12) = sum_x/loop_counts.sample_count;
                    FT_PLACEMENT_LONG(placement_offset,16) = sum_y/loop_counts.sample_count;
                    FT_PLACEMENT_LONG(placement_offset,20) = sum_z/loop_counts.sample_count;
                }
                /* Undo with the newly stored means, rather than the old translation. */
                mesh_work.mesh_index = FT_PLACEMENT_LONG(placement_offset,4);
                vertex_index = 0;
                vertex_offset = 0; /* cleared before the test, as in the original */
                if (FT_MESH_LONG(mesh_work.mesh_index) > vertex_index) {
                    do {
                        FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)+vertex_offset+2) -= FT_PLACEMENT_LONG(placement_offset,12);
                        FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)+vertex_offset+3) += FT_PLACEMENT_LONG(placement_offset,16);
                        vertex_index++;
                        FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)+vertex_offset+4) -= FT_PLACEMENT_LONG(placement_offset,20);
                        vertex_offset += 3;
                    } while (FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)) > vertex_index);
                }
                kind = FT_PLACEMENT_LONG(placement_offset,8);
                if (kind < 50 && kind != 8)
                    ++traversal.relevant_count;
            }
            placement_offset += 20;
            ++loop_counts.placement_index;
        } while (FT_PLACEMENT_COUNT > loop_counts.placement_index);
    }
    memset(visited,0,sizeof(visited));
    vertex_offset = 0;
    do {
        *(long *)((unsigned char *)FT_SURFACE_INDICES+vertex_offset) = 10000; /* Byte cursor; no quotient. */
        vertex_offset += 12;
    } while (vertex_offset < 18000);
    /* Both searches start from zero, cleared together in the original. */
    start_placement = 0;
    current = 0;
    while (FT_PLACEMENT_LONG(start_placement*20,8) != 0)
        ++start_placement;
    while (FT_PLACEMENT_LONG(current*20,8) != 1)
        ++current;
    dx = FT_PLACEMENT_LONG(start_placement*20,12)-FT_PLACEMENT_LONG(current*20,12);
    dz = FT_PLACEMENT_LONG(start_placement*20,20)-FT_PLACEMENT_LONG(current*20,20);
    /* The observed FPU operand order is -atan2(X difference,Z difference). */
    heading = -atan2((double)dx,(double)dz);
    if (heading < FT_ZERO)
        heading += FT_TWO_PI;
    if (heading >= FT_TWO_PI)
        heading -= FT_TWO_PI;
    visited[start_placement] = 1;
    FT_SURFACE_INDICES[start_placement].placement = 0;
    FT_SURFACE_INDICES[start_placement].heading = heading;
    FT_DIRECTIONS[0].forward.placement = start_placement;
    FT_DIRECTIONS[0].forward.heading = heading;
    FT_DIRECTIONS[0].reverse.placement = -1;
    FT_DIRECTIONS[0].reverse.heading = -1.0;
    direction_count = 1;
    loop_counts.placement_index = 0;
    traversal.loop_limit = traversal.relevant_count-3;
    if (traversal.loop_limit > 0) {
        do {
            scan = 0;
            best_distance = 99999999.0;
            loop_counts.sample_count = FT_PLACEMENT_COUNT;
            if (loop_counts.sample_count > scan) {
                scan_record = (long *)(FT_PLACEMENT_BASE+8);
                do {
                    if (scan != current && visited[scan] == 0) {
                        kind = scan_record[0];
                        if (kind == 2 || kind == 3 || kind == 7 || kind == 9) {
                            dx = FT_PLACEMENT_LONG(current*20,12)-scan_record[1];
                            dy = FT_PLACEMENT_LONG(current*20,16)-scan_record[2];
                            dy += dy;
                            dz = FT_PLACEMENT_LONG(current*20,20)-scan_record[3];
                            /* Complete X/Y before Z, as in the original x87 sum. */
                            distance = (double)dx*dx + (double)dy*dy;
                            distance = sqrt(distance + (double)dz*dz);
                            if (distance < best_distance) {
                                best_distance = distance;
                                nearest = scan;
                            }
                        }
                    }
                    scan_record = (long *)((unsigned char *)scan_record+20);
                    ++scan;
                } while (loop_counts.sample_count > scan);
            }
            dx = FT_PLACEMENT_LONG(current*20,12)-FT_PLACEMENT_LONG(nearest*20,12);
            dz = FT_PLACEMENT_LONG(current*20,20)-FT_PLACEMENT_LONG(nearest*20,20);
            /* The observed FPU operand order is -atan2(X difference,Z difference). */
            heading = -atan2((double)dx,(double)dz);
            if (heading < FT_ZERO)
                heading += FT_TWO_PI;
            if (heading >= FT_TWO_PI)
                heading -= FT_TWO_PI;
            visited[current] = 1;
            FT_SURFACE_INDICES[current].placement = direction_count;
            FT_SURFACE_INDICES[current].heading = heading;
            FT_DIRECTIONS[direction_count].forward.placement = current;
            FT_DIRECTIONS[direction_count].forward.heading = heading;
            FT_DIRECTIONS[direction_count].reverse.placement = -1;
            FT_DIRECTIONS[direction_count].reverse.heading = -1.0;
            ++direction_count;
            current = nearest;
            if (FT_PLACEMENT_LONG(current*20,8) == 3) {
                /* Reuse finished mesh locals for the branch origin and saved
                 * direction count, matching the measured MSVC 4.2 slot sharing. */
                mesh_work.facet_count = current;
                traversal.branch_byte_origin = direction_count*24;
                mesh_work.mesh_index = direction_count;
                branch_cursor = traversal.branch_byte_origin;
                do {
                    scan = 0;
                    best_distance = 99999999.0;
                    loop_counts.sample_count = FT_PLACEMENT_COUNT;
                    if (loop_counts.sample_count > scan) {
                        scan_record = (long *)(FT_PLACEMENT_BASE+8);
                        do {
                            if (scan != current) {
                                kind = scan_record[0];
                                if ((kind == 4 || kind == 6) && visited[scan] == 0) {
                                    dx = FT_PLACEMENT_LONG(current*20,12)-scan_record[1];
                                    dy = FT_PLACEMENT_LONG(current*20,16)-scan_record[2];
                                    dy += dy;
                                    dz = FT_PLACEMENT_LONG(current*20,20)-scan_record[3];
                                    distance = (double)dx*dx + (double)dy*dy;
                                    distance = sqrt(distance + (double)dz*dz);
                                    if (distance < best_distance) {
                                        best_distance = distance;
                                        nearest = scan;
                                    }
                                }
                            }
                            scan_record = (long *)((unsigned char *)scan_record+20);
                            ++scan;
                        } while (loop_counts.sample_count > scan);
                    }
                    dx = FT_PLACEMENT_LONG(current*20,12)-FT_PLACEMENT_LONG(nearest*20,12);
                    dz = FT_PLACEMENT_LONG(current*20,20)-FT_PLACEMENT_LONG(nearest*20,20);
                    /* The observed FPU operand order is -atan2(X difference,Z difference). */
                    heading = -atan2((double)dx,(double)dz);
                    if (heading < FT_ZERO)
                        heading += FT_TWO_PI;
                    if (heading >= FT_TWO_PI)
                        heading -= FT_TWO_PI;
                    visited[current] = 1;
                    FT_SURFACE_INDICES[current].placement = direction_count;
                    FT_SURFACE_INDICES[current].heading = heading;
                    ((FtSurfaceDirection *)((unsigned char *)FT_DIRECTIONS+branch_cursor))->forward.placement = current;
                    ((FtSurfaceDirection *)((unsigned char *)FT_DIRECTIONS+branch_cursor))->forward.heading = heading;
                    ((FtSurfaceDirection *)((unsigned char *)FT_DIRECTIONS+branch_cursor))->reverse.placement = -2;
                    ((FtSurfaceDirection *)((unsigned char *)FT_DIRECTIONS+branch_cursor))->reverse.heading = -2.0;
                    branch_cursor += 24;
                    current = nearest;
                    ++direction_count;
                    if (FT_PLACEMENT_LONG(current*20,8) == 6)
                        break;
                    ++loop_counts.placement_index;
                } while (1);
                current = mesh_work.facet_count;
                /* Preserve the forward end count while the reverse pass reuses
                 * mesh_work.facet_count as its byte cursor. The previous cursor is finished. */
                branch_cursor = direction_count;
                mesh_work.facet_count = traversal.branch_byte_origin;
                direction_count = mesh_work.mesh_index;
                do {
                    scan = 0;
                    best_distance = 99999999.0;
                    loop_counts.sample_count = FT_PLACEMENT_COUNT;
                    if (loop_counts.sample_count > scan) {
                        scan_record = (long *)(FT_PLACEMENT_BASE+8);
                        do {
                            if (scan != current) {
                                kind = scan_record[0];
                                if ((kind == 5 || kind == 6) && visited[scan] == 0) {
                                    dx = FT_PLACEMENT_LONG(current*20,12)-scan_record[1];
                                    dy = FT_PLACEMENT_LONG(current*20,16)-scan_record[2];
                                    dy += dy;
                                    dz = FT_PLACEMENT_LONG(current*20,20)-scan_record[3];
                                    distance = (double)dx*dx + (double)dy*dy;
                                    distance = sqrt(distance + (double)dz*dz);
                                    if (distance < best_distance) {
                                        best_distance = distance;
                                        nearest = scan;
                                    }
                                }
                            }
                            scan_record = (long *)((unsigned char *)scan_record+20);
                            ++scan;
                        } while (loop_counts.sample_count > scan);
                    }
                    dx = FT_PLACEMENT_LONG(current*20,12)-FT_PLACEMENT_LONG(nearest*20,12);
                    dz = FT_PLACEMENT_LONG(current*20,20)-FT_PLACEMENT_LONG(nearest*20,20);
                    /* The observed FPU operand order is -atan2(X difference,Z difference). */
                    heading = -atan2((double)dx,(double)dz);
                    if (heading < FT_ZERO)
                        heading += FT_TWO_PI;
                    if (heading >= FT_TWO_PI)
                        heading -= FT_TWO_PI;
                    FT_SURFACE_INDICES[current].placement = -direction_count;
                    visited[current] = 1;
                    FT_SURFACE_INDICES[current].heading = heading;
                    mesh_work.facet_count += 24;
                    ((FtSurfaceDirection *)((unsigned char *)FT_DIRECTIONS+mesh_work.facet_count-24))->reverse.placement = current;
                    ((FtSurfaceDirection *)((unsigned char *)FT_DIRECTIONS+mesh_work.facet_count-24))->reverse.heading = heading;
                    ++direction_count;
                    current = nearest;
                    if (FT_PLACEMENT_LONG(current*20,8) == 6)
                        break;
                    ++loop_counts.placement_index;
                } while (1);
                direction_count = branch_cursor;
            }
            if (FT_PLACEMENT_LONG(current*20,8) == 7) {
                best_distance = 99999999.0;
                scan = 0;
                loop_counts.sample_count = FT_PLACEMENT_COUNT;
                if (loop_counts.sample_count > scan) {
                    scan_record = (long *)(FT_PLACEMENT_BASE+8);
                    do {
                        if (scan != current) {
                            kind = scan_record[0];
                            if ((kind == 7) && visited[scan] == 0) {
                                dx = FT_PLACEMENT_LONG(current*20,12)-scan_record[1];
                                dy = FT_PLACEMENT_LONG(current*20,16)-scan_record[2];
                                dy += dy;
                                dz = FT_PLACEMENT_LONG(current*20,20)-scan_record[3];
                                distance = (double)dx*dx + (double)dy*dy;
                                distance = sqrt(distance + (double)dz*dz);
                                if (distance < best_distance) {
                                    best_distance = distance;
                                    nearest = scan;
                                }
                            }
                        }
                        scan_record = (long *)((unsigned char *)scan_record+20);
                        ++scan;
                    } while (loop_counts.sample_count > scan);
                }
                dx = FT_PLACEMENT_LONG(current*20,12)-FT_PLACEMENT_LONG(20 * nearest,12);
                dz = FT_PLACEMENT_LONG(current*20,20)-FT_PLACEMENT_LONG(nearest*20,20);
                /* The observed FPU operand order is -atan2(X difference,Z difference). */
                heading = -atan2((double)dx,(double)dz);
                if (heading < FT_ZERO)
                    heading += FT_TWO_PI;
                if (heading >= FT_TWO_PI)
                    heading -= FT_TWO_PI;
                visited[current] = 1;
                FT_SURFACE_INDICES[current].placement = direction_count;
                FT_SURFACE_INDICES[current].heading = heading;
                FT_DIRECTIONS[direction_count].forward.placement = current;
                FT_DIRECTIONS[direction_count].forward.heading = heading;
                FT_DIRECTIONS[direction_count].reverse.placement = -1;
                FT_DIRECTIONS[direction_count].reverse.heading = -1.0;
                ++direction_count;
                current = nearest;
            }
            ++loop_counts.placement_index;
        } while (traversal.loop_limit > loop_counts.placement_index);
    }
    scan = 0;
    if (FT_PLACEMENT_COUNT > scan) {
        do {
            if (FT_PLACEMENT_LONG(scan*20,8) == 0) {
                nearest = scan;
                break;
            }
            ++scan;
        } while (FT_PLACEMENT_COUNT > scan);
    }
    dx = FT_PLACEMENT_LONG(current*20,12)-FT_PLACEMENT_LONG(nearest*20,12);
    dz = FT_PLACEMENT_LONG(current*20,20)-FT_PLACEMENT_LONG(nearest*20,20);
    /* The observed FPU operand order is -atan2(X difference,Z difference). */
    heading = -atan2((double)dx,(double)dz);
    if (heading < FT_ZERO)
        heading += FT_TWO_PI;
    if (heading >= FT_TWO_PI)
        heading -= FT_TWO_PI;
    visited[current] = 1;
    FT_SURFACE_INDICES[current].placement = direction_count;
    FT_SURFACE_INDICES[current].heading = heading;
    FT_DIRECTIONS[direction_count].forward.placement = current;
    FT_DIRECTIONS[direction_count].forward.heading = heading;
    FT_DIRECTIONS[direction_count].reverse.placement = -1;
    FT_DIRECTIONS[direction_count].reverse.heading = -1.0;
    FT_RELEVANT_COUNT = traversal.relevant_count;
    g_FtRaceParticipantCountByOffset5287F8 = direction_count+1;
    return 0;
}
#undef FT_BYTE_PTR
#undef FT_PLACEMENT_BASE
#undef FT_PLACEMENT_COUNT
#undef FT_PLACEMENT_LONG
#undef FT_MESH_LONG
#undef FT_ZERO
#undef FT_TWO_PI
#undef FT_SURFACE_INDICES
#undef FT_DIRECTIONS
#undef FT_RELEVANT_COUNT
