#include "game/data/absolute_symbols.h"
#include "game/application/chunk_capacity_li00.h"
#include "game/application/race_session_loading.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/world_asset_loading.h"
#include "game/simulation/active_car_auxiliary_position.h"

typedef struct FtLi00ChunkHeader {
    uint32_t tag;
    int32_t size;
} FtLi00ChunkHeader;




/* Origine : 0x004C4CA8 g_FtMaxSixfoldLi00ChunkSize. */
int32_t g_app_max_sixfold_li00_chunk_size;
