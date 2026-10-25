#include "reconstruction/absolute_symbols.h"

#define FT_LI_CHUNK_END 0x7878696Cu
#define FT_LI00_CHUNK 0x3030696Cu
#define FT_LI01_CHUNK 0x3130696Cu
#define FT_LI02_CHUNK 0x3230696Cu
#define FT_LI03_CHUNK 0x3330696Cu

typedef struct FtLiChunkHeader {
    uint32_t tag;
    int32_t payload_size;
    uint8_t payload[1];
} FtLiChunkHeader;


extern int32_t ft_platform_create_named_memory_arena(const char *name);
extern FtAddress32 ft_platform_allocate_named_memory_arena_block(
    int32_t arena_index, uint32_t size);
extern void ft_app_update_maximum_sixfold_li00_chunk_size(
    FtAddress32 chunk_address);
extern void ft_app_update_maximum_doubled_chunk_size(
    FtAddress32 chunk_address);
extern int32_t ft_app_load_li02_record_table(
    const FtLiChunkHeader *chunk, const uint32_t *lookup_table);
extern int32_t ft_app_load_li03_record_table(
    const FtLiChunkHeader *chunk,
    const uint32_t *primary_lookup_table,
    const uint32_t *secondary_lookup_table);
extern void ft_app_build_li00_record_table(FtLiChunkHeader *chunk);

extern int32_t g_app_max_sixfold_li00_chunk_size;
extern FtAddress32 g_app_li00_record_table;

#define FT_SCRIPT_PLAYER_ARENA g_script_player_memory_arena_index
#define FT_MAX_LI01_SCRATCH_SIZE g_app_max_doubled_chunk_size
#define FT_MAX_LI00_SCRATCH_SIZE g_app_max_sixfold_li00_chunk_size
#define FT_LI00_RECORD_TABLE g_app_li00_record_table
#define FT_SCRIPT_PLAYER_ARENA_NAME g_script_player_arena_name
#define FT_LI00_QUARTER_SCRATCH g_app_li00_quarter_scratch_buffer
#define FT_LI01_SCRATCH g_app_li01_scratch_buffer
#define FT_LI03_SECONDARY_LOOKUP g_app_li03_secondary_lookup_table
#define FT_LI00_SCRATCH g_app_li00_scratch_buffer

/* Defined by update_script_player_object_transforms.c (0x00492AE0). */
extern char g_script_player_arena_name[14];
/* Origine : 0x004C4C5C g_FtLi00QuarterScratchBuffer. */
FtAddress32 g_app_li00_quarter_scratch_buffer;
/* Origine : 0x004C4C60 g_FtLi01ScratchBuffer. */
FtAddress32 g_app_li01_scratch_buffer;
/* Origine : 0x004C4C68 g_FtLi03SecondaryLookupTable. */
uint32_t g_app_li03_secondary_lookup_table[16];
/* Origine : 0x004C4CAC g_FtLi00ScratchBuffer. */
FtAddress32 g_app_li00_scratch_buffer;


/* Origine : 0x005C30D0 g_FtScriptPlayerMemoryArenaIndex. */
int32_t g_script_player_memory_arena_index;
