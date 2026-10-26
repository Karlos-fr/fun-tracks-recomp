/* Existing storage retained after phase-1 routine grouping.
 * Its original object layout and external DATA_EXACT remain separate proofs. */
#include "game/simulation/car_simulation_runtime.h"
#include "game/world/world.h"
#include "game/simulation/ghost_car_playback.h"

/* Origine : 0x00525E40 g_FtGhostObjectTransforms. */
FtAnimatedObjectTransform *g_ghost_object_transforms;
/* Origine : 0x00552E60 g_FtGhostWheelMeshTableAnchor. */
FtWorldMesh *g_ghost_wheel_mesh_table_anchor[44];
/* Origine : 0x00563D30 g_FtGhostPlaybackCarIndex. */
int32_t g_ghost_playback_car_index;
/* Ghost body mesh copy: vertex count, polygon count, then the mesh data
 * (shades from word 6). The block keeps the name of its first word. */
/* Origine : 0x0058A470 g_FtGhostBodyMeshVertexCount. */
int32_t g_ghost_body_mesh_vertex_count[2000];
