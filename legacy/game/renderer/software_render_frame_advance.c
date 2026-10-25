/* Existing storage owner; menu routine moved to main_menu_runtime.c. */
#include "reconstruction/absolute_symbols.h"
#include "renderer/software_render_parameters.h"

/* Software render context 0x00498710-0x0049872F. The rasterizer setup reads
 * it as one structure through its base address (SubmitSoftwareRenderState
 * receives &g_FtSoftwareRenderParameters.world_record_pool_base), and the original keeps it in the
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
// GLOBAL: FUNWIN 0x004be5dc
int32_t g_FtRenderSequenceRecordIndex;
// GLOBAL: FUNWIN 0x004be610
FtAddress32 g_FtActiveLevelShadowData;
// GLOBAL: FUNWIN 0x004be630
FtAddress32 g_FtRenderSequenceRecordTable;
// GLOBAL: FUNWIN 0x004be75c
int32_t g_FtRenderSequenceFrameIndex;
// GLOBAL: FUNWIN 0x004be760
int32_t g_FtRenderSequenceRecordTableByteSize;
// GLOBAL: FUNWIN 0x004be81c
FtAddress32 g_FtSoftwareRenderSharedWorkspace;
