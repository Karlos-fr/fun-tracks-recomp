#include "reconstruction/absolute_symbols.h"

/* Data only: ft_platform_allocate_from_memory_arena (0x0045B0E0) is in
 * memory_resource_management.c, between its neighbours 0x0045AF40 and
 * 0x0045B130. The file of origin of these uninitialized globals is not
 * proven. */

/* Defined by game_lifecycle_graphics.c (0x00494960). */
extern uint32_t g_FtArenaAllocatedByteCountByOffset494960;
// GLOBAL: FUNWIN 0x0055307c
FtAddress32 g_FtMainMemoryArenaByOffset55307C;
// GLOBAL: FUNWIN 0x00563cf8
FtAddress32 g_FtRendererByteLookupAllocationByOffset563CF8;
// GLOBAL: FUNWIN 0x00568c34
FtAddress32 g_FtRendererStateByOffset568C34;
// GLOBAL: FUNWIN 0x005c53c4
FtAddress32 g_FtRenderDataByOffset5C53C4;

// GLOBAL: FUNWIN 0x005C5384
FtAddress32 g_FtRenderDataByOffset5C5384;
