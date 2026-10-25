/*
 * Car simulation data shared by several original source files (or by
 * routines of other units); no routine of its own. The routines that
 * used to live here are now one file each (src/simulation/update_car_*.c,
 * ...), split along their constant pools.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "simulation/car_simulation_runtime.h"
#include "reconstruction/global_data_links.h"

/* Defined by update_script_player_object_transforms.c (0x00492348). */

/* Defined by update_script_player_object_transforms.c (0x004923A0). */

/* Defined by update_script_player_object_transforms.c (0x004923A8). */
extern int32_t g_app_vehicle_initial_motion_values[12];

/* Defined by update_script_player_object_transforms.c (0x004924F8). */

/* Defined by update_script_player_object_transforms.c (0x00492978). */


/* Defined by race_participant_vehicles.c (0x00499928). */
extern uint8_t g_FtObservedInitializedBlock_00499928[352];

/* Eleven car mesh buffers of 8000 bytes: vertex count, polygon count,
 * then the mesh data. */
/* Origine : 0x0058C8B0 g_FtCarMeshBufferAnchor. */
uint32_t g_car_mesh_buffer_anchor[22000];

// GLOBAL: FUNWIN 0x005A20D0
long g_FtObservedAbsoluteData_005A20D0;
