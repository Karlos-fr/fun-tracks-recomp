#include "game/data/absolute_symbols.h"
#include "game/application/script_player_runtime.h"
#include "platform/engine/memory_resource_management.h"

#define FT_LI_CHUNK_END 0x7878696Cu
#define FT_LI00_CHUNK 0x3030696Cu
#define FT_LI01_CHUNK 0x3130696Cu
#define FT_LI02_CHUNK 0x3230696Cu
#define FT_LI03_CHUNK 0x3330696Cu



extern int32_t g_app_max_sixfold_li00_chunk_size;


/* Defined by update_script_player_object_transforms.c (0x00492AE0). */
extern char g_script_player_arena_name[14];
/* Origine : 0x004C4C5C g_FtLi00QuarterScratchBuffer. */
void **g_app_li00_quarter_scratch_buffer;
/* Origine : 0x004C4C60 g_FtLi01ScratchBuffer. */
int32_t *g_app_li01_scratch_buffer;
/* Origine : 0x004C4C68 g_FtLi03SecondaryLookupTable. */
uint8_t *g_app_li03_secondary_lookup_table[16];
/* Origine : 0x004C4CAC g_FtLi00ScratchBuffer. */
uint32_t *g_app_li00_scratch_buffer;


/* Origine : 0x005C30D0 g_FtScriptPlayerMemoryArenaIndex. */
int32_t g_script_player_memory_arena_index;
