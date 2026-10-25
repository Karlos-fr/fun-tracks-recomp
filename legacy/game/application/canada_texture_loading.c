#include "reconstruction/absolute_symbols.h"

enum {
    FT_CANADA_TEXTURE_FILE_COUNT = 8,
    FT_CANADA_TEXTURE_PATH_STRIDE = 0x32,
    FT_CANADA_TEXTURE_MAX_FILE_SIZE = 0x100000,
    FT_CANADA_TEXTURE_PAGE_SIZE = 0x10000
};

extern int32_t ft_file_get_file_size_by_path(const char *file_name);
extern int32_t ft_file_read_exact_file_slice_at_offset(
    const char *file_name,
    void *destination,
    uint32_t byte_count,
    int32_t offset);

extern char g_FtCanadaTextureFileNames[400];
extern char g_FtCanadaShadowFileName[25];
extern FtAddress32 g_FtCanadaTexturePageTableAnchor[30];
extern FtAddress32 g_FtCanadaTextureLoadBuffer;

#define FT_CANADA_TEXTURE_FILE_NAMES \
    ((const char *)&g_FtCanadaTextureFileNames[0])
#define FT_CANADA_TEXTURE_FILE_NAMES_END \
    ((const char *)&g_FtCanadaShadowFileName[0])
#define FT_CANADA_TEXTURE_PAGE_TABLE \
    ((FtAddress32 *)g_FtCanadaTexturePageTableAnchor)
#define FT_CANADA_TEXTURE_LOAD_BUFFER g_FtCanadaTextureLoadBuffer

/* Defined by update_script_player_object_transforms.c (0x00492198). */
extern char g_FtCanadaTextureFileNames[
    FT_CANADA_TEXTURE_FILE_COUNT * FT_CANADA_TEXTURE_PATH_STRIDE];
/* Defined by update_script_player_object_transforms.c (0x00492328). */
extern char g_FtCanadaShadowFileName[25];
// GLOBAL: FUNWIN 0x004BE660
FtAddress32 g_FtCanadaTexturePageTableAnchor[30];
// GLOBAL: FUNWIN 0x004BE898
FtAddress32 g_FtCanadaTextureLoadBuffer;
