/* Existing storage retained after phase-1 routine grouping.
 * Its original object layout and external DATA_EXACT remain separate proofs. */
#include "game/simulation/car_simulation_runtime.h"

/* Defined by update_script_player_object_transforms.c (0x00492408). */
extern double g_app_drive_response_thresholds[11];
/* Defined by update_script_player_object_transforms.c (0x00492460). */
extern double g_app_drive_response_mode_one_threshold;
/* Defined by update_script_player_object_transforms.c (0x00492468). */
extern double g_app_drive_response_divisors[11];
/* Defined by update_script_player_object_transforms.c (0x004924C0). */
extern double g_app_drive_response_mode_one_divisor;
/* Defined by update_script_player_object_transforms.c (0x004924C8). */
extern int32_t g_app_drive_response_step_counts[11];
