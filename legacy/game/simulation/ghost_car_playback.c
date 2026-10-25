/* Existing storage retained after phase-1 routine grouping.
 * Its original object layout and external DATA_EXACT remain separate proofs. */
#include "simulation/car_simulation_runtime.h"

// GLOBAL: FUNWIN 0x00525e40
FtAddress32 g_FtGhostObjectTransforms;
// GLOBAL: FUNWIN 0x00552e60
FtAddress32 g_FtGhostWheelMeshTableAnchor[44];
// GLOBAL: FUNWIN 0x00563d30
long g_FtGhostPlaybackCarIndex;
/* Ghost body mesh copy: vertex count, polygon count, then the mesh data
 * (shades from word 6). The block keeps the name of its first word. */
// GLOBAL: FUNWIN 0x0058a470
long g_FtGhostBodyMeshVertexCount[2000];
