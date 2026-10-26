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
/** Bord d'un triangle du décor vu de la grille (24 octets dans le fichier .SRF). */
typedef struct FtSpatialBoundItem {
    int32_t base_position;           /* 0x00 */
    int32_t bound_position;          /* 0x04 */
    int32_t slope_from_lower;        /* 0x08 */
    int32_t slope_from_upper;        /* 0x0C */
    short span;                      /* 0x10 */
    unsigned short triplet_index;    /* 0x12 */
    void *owner;                     /* 0x14, objet du monde (FtSpatialObject) */
} FtSpatialBoundItem;

/** Cellule de la grille : ses deux listes de bords (12 octets dans le fichier .SRF). */
typedef struct FtSpatialCell {
    FtSpatialBoundItem **lower_items; /* 0x00 */
    FtSpatialBoundItem **upper_items; /* 0x04 */
    unsigned short upper_count;       /* 0x08 */
    unsigned short lower_count;       /* 0x0A */
} FtSpatialCell;

typedef struct FtWorldGeometryState {
    FtSpatialBoundItem **list_a_allocation; /* +0x00 SRF pointer table (upper_items) */
    FtSpatialBoundItem *record_base;        /* +0x04 24-byte geometry records */
    int32_t unread_08;                      /* +0x08 */
    int32_t row_count;                  /* +0x0C */
    int32_t view_width;                 /* +0x10 SRF header word 0 */
    int32_t cell_width;                 /* +0x14 SRF header word 3 */
    int32_t unread_18;                      /* +0x18 */
    FtSpatialBoundItem **list_b_allocation; /* +0x1C SRF second pointer list (lower_items) */
    int32_t unread_20;                      /* +0x20 */
    int32_t cell_height;                /* +0x24 SRF header word 2 */
    int32_t column_count;               /* +0x28 */
    int32_t view_height;                /* +0x2C SRF header word 1 */
    FtSpatialCell *grid_allocation;         /* +0x30 cell grid */
} FtWorldGeometryState;


extern uint8_t *g_track_loaded_srf_buffer;
extern FtWorldGeometryState g_world_geometry_collection_state;


int32_t ft_track_load_srf_level_data(const char *file_name, FtSpatialObject *owner_base);
void ft_track_release_loaded_srf_buffer(void);

#endif /* FUNTRACKS_WORLD_GEOMETRY_PIPELINE_H */
