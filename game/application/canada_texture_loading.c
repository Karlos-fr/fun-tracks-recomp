/**
 * @file canada_texture_loading.c
 * @brief Textures de la scène du Canada des menus.
 */
#include "game/data/absolute_symbols.h"
#include "platform/engine/file_utility.h"
#include "game/application/canada_texture_loading.h"

enum FtCanadaTextureLimit {
    FT_CANADA_TEXTURE_FILE_COUNT = 8,
    FT_CANADA_TEXTURE_PATH_STRIDE = 0x32,
    FT_CANADA_TEXTURE_MAX_FILE_SIZE = 0x100000,
    FT_CANADA_TEXTURE_PAGE_SIZE = 0x10000
};




/* Origine : 0x004BE660 g_FtCanadaTexturePageTableAnchor. */
uint8_t *g_app_canada_texture_page_table_anchor[30];
/* Origine : 0x004BE898 g_FtCanadaTextureLoadBuffer. */
uint8_t *g_app_canada_texture_load_buffer;
