#ifndef FUNTRACKS_MENU_CANADA_RESOURCES_H
#define FUNTRACKS_MENU_CANADA_RESOURCES_H

#include "base_types.h"

#define FT_CANADA_TEXTURE_FILE_COUNT 8
#define FT_CANADA_TEXTURE_PATH_STRIDE 50
#define FT_CANADA_TEXTURE_MAX_FILE_SIZE 1048576
#define FT_CANADA_TEXTURE_PAGE_SIZE 65536
#define FT_CANADA_SHADOW_BLOCK_SIZE 65536
#define FT_CANADA_SHADE_ROW_SIZE 256

extern long ft_render_measure_lft_text_width(const char *text, long font_slot);
extern long ft_render_lft_text(const char *text, long font_slot, long x, long y);
extern void ft_gfx_present_software_framebuffer(void);
extern void ft_render_graphics_backend_dispatch30(FtAddress32 value);
extern long ft_file_get_file_size_by_path(const char *file_name);
extern long ft_file_read_exact_file_slice_at_offset(
    const char *file_name,
    void *destination,
    unsigned long byte_count,
    long offset);
extern long ft_app_initialize_script_player_from_li_chunks(
    void *first_chunk,
    const unsigned long *primary_lookup_table,
    const unsigned long *secondary_lookup_values);
extern long ft_scene_build_texture_mipmaps(
    FtAddress32 state,
    long width,
    long height,
    long x,
    long y,
    long count,
    FtAddress32 table_a,
    FtAddress32 table_b,
    FtAddress32 palette);
extern long ft_scene_allocate_world_spatial_object(
    FtAddress32 owner_slot,
    FtAddress32 bounds,
    FtAddress32 user,
    unsigned long field_1e,
    unsigned long field_20,
    long radius,
    unsigned long field_24);
extern void *memset(void *destination, int value, unsigned long count);

extern FtAddress32 g_FtSoftwareFramebufferByOffset4BE840;
extern uint8_t g_FtObservedAbsoluteData_004BE5F4[28];
extern int32_t g_FtSystemFontHandles[8];
extern uint8_t g_FtObservedAbsoluteData_004BE5A8[12];
extern FtAddress32 g_FtCanadaTextureLoadBuffer;
extern FtAddress32 g_FtCanadaShadowWorkspaceAllocation;
extern int32_t g_FtRenderSequenceRecordTableByteSize;
extern FtAddress32 g_FtRenderSequenceRecordTable;
extern int32_t g_FtRenderSequenceRecordIndex;
extern int32_t g_FtRenderSequenceFrameIndex;
extern long g_FtObservedAbsoluteData_004BE734;
extern FtAddress32 g_FtCanadaTexturePageTableAnchor[30];
extern FtAddress32 g_FtCanadaShadowTables[3];
extern uint8_t g_FtObservedAbsoluteData_004BF570[12];
extern long g_FtMenuPlacementStateB;
extern long g_FtMenuCarPlacementFileSize;
extern long g_FtObservedAbsoluteData_004BE814;
extern uint8_t g_FtObservedAbsoluteData_004BE658[4];
extern FtAddress32 g_FtWorldDwordPool1000;
extern FtAddress32 g_FtActiveLevelShadowData;
extern FtAddress32 g_FtMainRenderStateAddress;
extern long g_FtDisplayModeIndexByOffset4BE730;
extern unsigned long g_FtDisplayDimensions[];
extern FtAddress32 g_FtMenuWorldObjectRecords;
extern char g_FtCanadaTextureFileNames[];
extern char g_FtCanadaShadowFileName[];

void ft_app_initialize_menu_canada_scene_resources(void);
void LoadMenuCarSceneResources(void);
long ft_app_load_canada_texture_files_into_page_table(void);
long ft_app_load_canada_shadow_data_and_build_shade_table(void);

#endif
