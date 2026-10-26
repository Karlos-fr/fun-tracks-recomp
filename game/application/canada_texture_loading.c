#include "game/data/absolute_symbols.h"
#include "platform/engine/file_utility.h"
#include "game/application/canada_texture_loading.h"
#include "game/application/race_session_loading.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/world_asset_loading.h"
#include "game/simulation/active_car_auxiliary_position.h"

enum FtCanadaTextureLimit {
    FT_CANADA_TEXTURE_FILE_COUNT = 8,
    FT_CANADA_TEXTURE_PATH_STRIDE = 0x32,
    FT_CANADA_TEXTURE_MAX_FILE_SIZE = 0x100000,
    FT_CANADA_TEXTURE_PAGE_SIZE = 0x10000
};




/* Defined by update_script_player_object_transforms.c (0x00492198). */
/* Defined by update_script_player_object_transforms.c (0x00492328). */
/* Origine : 0x004BE660 g_FtCanadaTexturePageTableAnchor. */
uint8_t *g_app_canada_texture_page_table_anchor[30];
/* Origine : 0x004BE898 g_FtCanadaTextureLoadBuffer. */
uint8_t *g_app_canada_texture_load_buffer;
