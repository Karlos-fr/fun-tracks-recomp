#include <string.h>

#include "reconstruction/absolute_symbols.h"

enum FtCanadaShadowSize {
    FT_CANADA_SHADOW_BLOCK_SIZE = 0x10000,
    FT_CANADA_SHADE_ROW_SIZE = 0x100
};

extern int32_t ft_file_read_exact_file_slice_at_offset(
    const char *file_name,
    void *destination,
    uint32_t byte_count,
    int32_t offset);

extern char g_app_canada_shadow_file_name[25];
extern FtAddress32 g_app_canada_shadow_workspace_allocation;

#define FT_CANADA_SHADOW_FILE_NAME g_app_canada_shadow_file_name
#define FT_CANADA_SHADOW_WORKSPACE_ALLOCATION \
    g_app_canada_shadow_workspace_allocation

/* Origine : 0x004BE804 g_FtCanadaShadowWorkspaceAllocation. */
FtAddress32 g_app_canada_shadow_workspace_allocation;
/* Zero-terminated list handed to ft_app_initialize_script_player_from_li_chunks as its
 * secondary lookup values: [0] shadow data, [1] shade lookup table, [2] 0.
 * One datum: the script player copies it entry by entry up to the zero. */
/* Origine : 0x004BE860 g_FtCanadaShadowTables. */
FtAddress32 g_app_canada_shadow_tables[3];
