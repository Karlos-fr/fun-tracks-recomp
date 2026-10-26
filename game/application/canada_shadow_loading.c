#include <string.h>

#include "game/data/absolute_symbols.h"
#include "platform/engine/file_utility.h"
#include "game/application/canada_shadow_loading.h"
#include "game/application/race_session_loading.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/world_asset_loading.h"
#include "game/simulation/active_car_auxiliary_position.h"

enum FtCanadaShadowSize {
    FT_CANADA_SHADOW_BLOCK_SIZE = 0x10000,
    FT_CANADA_SHADE_ROW_SIZE = 0x100
};




/* Origine : 0x004BE804 g_FtCanadaShadowWorkspaceAllocation. */
uint8_t *g_app_canada_shadow_workspace_allocation;
/* Zero-terminated list handed to ft_app_initialize_script_player_from_li_chunks as its
 * secondary lookup values: [0] shadow data, [1] shade lookup table, [2] 0.
 * One datum: the script player copies it entry by entry up to the zero. */
/* Origine : 0x004BE860 g_FtCanadaShadowTables. */
uint8_t *g_app_canada_shadow_tables[3];
