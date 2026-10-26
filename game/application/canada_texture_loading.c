#include "game/data/absolute_symbols.h"
#include "platform/engine/file_utility.h"

enum FtCanadaTextureLimit {
    FT_CANADA_TEXTURE_FILE_COUNT = 8,
    FT_CANADA_TEXTURE_PATH_STRIDE = 0x32,
    FT_CANADA_TEXTURE_MAX_FILE_SIZE = 0x100000,
    FT_CANADA_TEXTURE_PAGE_SIZE = 0x10000
};


extern char g_app_canada_texture_file_names[400];
extern char g_app_canada_shadow_file_name[25];
extern uint8_t *g_app_canada_texture_page_table_anchor[30];
extern uint8_t *g_app_canada_texture_load_buffer;


/* Defined by update_script_player_object_transforms.c (0x00492198). */
extern char g_app_canada_texture_file_names[
    FT_CANADA_TEXTURE_FILE_COUNT * FT_CANADA_TEXTURE_PATH_STRIDE];
/* Defined by update_script_player_object_transforms.c (0x00492328). */
extern char g_app_canada_shadow_file_name[25];
/* Origine : 0x004BE660 g_FtCanadaTexturePageTableAnchor. */
uint8_t *g_app_canada_texture_page_table_anchor[30];
/* Origine : 0x004BE898 g_FtCanadaTextureLoadBuffer. */
uint8_t *g_app_canada_texture_load_buffer;
