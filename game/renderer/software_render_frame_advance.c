/* Existing storage owner; menu routine moved to main_menu_runtime.c. */
#include "game/data/absolute_symbols.h"
#include "render/software/software_render_parameters.h"
#include "game/application/race_session_loading.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/world_asset_loading.h"
#include "game/renderer/software_render_frame_advance.h"
#include "game/simulation/active_car_auxiliary_position.h"

/* Software render context 0x00498710-0x0049872F. The rasterizer setup reads
 * it as one structure through its base address (SubmitSoftwareRenderState
 * receives &g_software_render_parameters), and the original keeps it in the
 * initialized .data because of the 319/199 viewport defaults. Every field is
 * therefore an initialized definition here, in address order, so the eight
 * fields stay contiguous in one object instead of being split between .data
 * and the uninitialized block. */
/* Defined by game_lifecycle_graphics.c (0x00498710). */
/* Defined by game_lifecycle_graphics.c (0x00498714). */
/* Defined by game_lifecycle_graphics.c (0x00498718). */
/* Defined by game_lifecycle_graphics.c (0x0049871C). */
/* Defined by game_lifecycle_graphics.c (0x00498720). */
/* Defined by game_lifecycle_graphics.c (0x00498724). */
/* Defined by game_lifecycle_graphics.c (0x00498728). */
/* Defined by game_lifecycle_graphics.c (0x0049872C). */
/* 0049CA2C shares the clip maximum X owner in renderer_bucket_type2_emit.c. */
/* Origine : 0x004BE5DC g_FtRenderSequenceRecordIndex. */
int32_t g_render_sequence_record_index;
/* Origine : 0x004BE610 g_FtActiveLevelShadowData. */
uint8_t *g_gfx_active_level_shadow_data;
/* Origine : 0x004BE630 g_FtRenderSequenceRecordTable. */
int32_t *g_render_sequence_record_table;
/* Origine : 0x004BE75C g_FtRenderSequenceFrameIndex. */
int32_t g_render_sequence_frame_index;
/* Origine : 0x004BE760 g_FtRenderSequenceRecordTableByteSize. */
int32_t g_render_sequence_record_table_byte_size;
/* Origine : 0x004BE81C g_FtSoftwareRenderSharedWorkspace. */
uint8_t *g_software_render_shared_workspace;
