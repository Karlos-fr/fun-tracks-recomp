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
extern void BuildLi00RecordTable(FtLiChunkHeader *chunk);

extern int32_t g_FtMaxSixfoldLi00ChunkSize;
extern FtAddress32 g_FtLi00RecordTable;

#define FT_SCRIPT_PLAYER_ARENA g_FtScriptPlayerMemoryArenaIndex
#define FT_MAX_LI01_SCRATCH_SIZE g_FtMaxDoubledChunkSizeByOffset4C4C54
#define FT_MAX_LI00_SCRATCH_SIZE g_FtMaxSixfoldLi00ChunkSize
#define FT_LI00_RECORD_TABLE g_FtLi00RecordTable
#define FT_SCRIPT_PLAYER_ARENA_NAME g_FtScriptPlayerArenaName
#define FT_LI00_QUARTER_SCRATCH g_FtLi00QuarterScratchBuffer
#define FT_LI01_SCRATCH g_FtLi01ScratchBuffer
#define FT_LI03_SECONDARY_LOOKUP g_FtLi03SecondaryLookupTable
#define FT_LI00_SCRATCH g_FtLi00ScratchBuffer

/* Defined by update_script_player_object_transforms.c (0x00492AE0). */
extern char g_FtScriptPlayerArenaName[14];
// GLOBAL: FUNWIN 0x004C4C5C
FtAddress32 g_FtLi00QuarterScratchBuffer;
// GLOBAL: FUNWIN 0x004C4C60
FtAddress32 g_FtLi01ScratchBuffer;
// GLOBAL: FUNWIN 0x004C4C68
uint32_t g_FtLi03SecondaryLookupTable[16];
// GLOBAL: FUNWIN 0x004C4CAC
FtAddress32 g_FtLi00ScratchBuffer;


// GLOBAL: FUNWIN 0x005C30D0
int32_t g_FtScriptPlayerMemoryArenaIndex;
