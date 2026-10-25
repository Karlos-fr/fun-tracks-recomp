#ifndef FUNTRACKS_LFT_FONT_H
#define FUNTRACKS_LFT_FONT_H

#include "base_types.h"
/*
 * LFT font lifecycle, registration, loading, release, measuring, and text drawing.
 *
 * Probable original compilation unit: 0x004562B0-0x00456B62
 * Compiler profile: MSVC 4.2 /O2
 */

#define FT_LFT_FONT_SLOT_COUNT 30
#define FT_LFT_FONT_GLYPH_COUNT 224
#define FT_LFT_FONT_SLOT_SIZE 0x640u
#define FT_LFT_SPACE_CHARACTER 0x20
#define FT_LFT_FONT_ALREADY_INITIALIZED 1010
#define FT_LFT_FONT_NOT_INITIALIZED 1020

typedef struct FtLftFontSlotInitialization {
    int32_t loaded;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    int32_t field_10;
    int32_t field_14;
    uint8_t remaining[FT_LFT_FONT_SLOT_SIZE - 0x18u];
} FtLftFontSlotInitialization;

typedef struct FtLftFontSlot {
    int32_t loaded;
    int32_t horizontal_alignment;
    int32_t field_08;
    int32_t field_0c;
    int32_t field_10;
    int32_t field_14;
    uint16_t metric_06;
    uint16_t metric_08;
    uint16_t metric_0a;
    uint8_t glyph_active[FT_LFT_FONT_GLYPH_COUNT];
    uint8_t padding_0fe[2];
    FtAddress32 glyph_resource[FT_LFT_FONT_GLYPH_COUNT];
    uint16_t glyph_width[FT_LFT_FONT_GLYPH_COUNT];
} FtLftFontSlot;

typedef struct FtLftGlyphResourceDescriptor {
    int32_t unknown_00;
    int32_t width_04;
    int32_t height_08;
    int32_t field_0c;
    FtAddress32 pixels_10;
    int32_t width_14;
    int32_t field_18;
    int32_t field_1c;
} FtLftGlyphResourceDescriptor;

typedef struct FtLftFontReleaseSlot {
    int32_t loaded;
    uint8_t unknown_004[0x1A];
    uint8_t glyph_active[FT_LFT_FONT_GLYPH_COUNT];
    uint8_t unknown_0FE[2];
    FtAddress32 glyph_resource[FT_LFT_FONT_GLYPH_COUNT];
    uint16_t glyph_width[FT_LFT_FONT_GLYPH_COUNT];
} FtLftFontReleaseSlot;

typedef struct FtLftFontTextRenderingFields {
    int32_t loaded_00;
    int32_t horizontal_alignment_04;
    int32_t field_08;
    int32_t use_variable_widths_0c;
    int32_t glyph_spacing_10;
    int32_t field_14;
    uint16_t metric_18;
    int16_t default_glyph_width_1a;
    uint16_t metric_1c;
    uint8_t glyph_active[FT_LFT_FONT_GLYPH_COUNT];
    uint8_t padding_fe[2];
    FtAddress32 glyph_resources[FT_LFT_FONT_GLYPH_COUNT];
    int16_t glyph_widths[FT_LFT_FONT_GLYPH_COUNT];
} FtLftFontTextRenderingFields;

typedef struct FtLftFontRenderSlot {
    int32_t loaded_00;
    int32_t horizontal_alignment_04;
    int32_t field_08;
    int32_t use_variable_widths_0c;
    int32_t glyph_spacing_10;
    int32_t field_14;
    uint16_t metric_18;
    int16_t default_glyph_width_1a;
    uint16_t metric_1c;
    uint8_t glyph_active[FT_LFT_FONT_GLYPH_COUNT];
    uint8_t padding_fe[2];
    FtAddress32 glyph_resources[FT_LFT_FONT_GLYPH_COUNT];
    int16_t glyph_widths[FT_LFT_FONT_GLYPH_COUNT];
} FtLftFontRenderSlot;


extern int32_t g_FtLftFontSubsystemInitialized4BA6BC;
extern int32_t g_render_lft_font_resource_owner;
extern int32_t g_FtLftFontSlotLoadedByOffset5C80B0;
extern FtAddress32 g_render_lft_font_cleanup_name;
extern FtCodePtr32 g_render_lft_font_cleanup_callback;
extern int32_t g_render_lft_font_cleanup_value;
extern int32_t g_diag_last_diagnostic_line;
extern const double g_lft_font_metric_scale;
extern const double g_lft_font_fixed_point_to_integer_scale;

extern int32_t ft_platform_acquire_registered_memory_resource_handle(void);
extern int32_t ft_platform_register_lft_font_cleanup_resource_flag10000(uint32_t owner);
extern int32_t ft_platform_deactivate_registered_memory_resources_by_owner(uint32_t owner);
extern int32_t ft_render_software_renderer_dispatch20(uint32_t a0, uint32_t a1);
extern FtAddress32 ft_file_load_file_into_tracked_allocation(const char *file_name);
extern int32_t ft_platform_release_tracked_allocation(uint32_t arena_index, FtAddress32 allocation);
extern int32_t ft_render_software_renderer_dispatch1c(uint32_t resource, int32_t *position, void *transform);

int32_t ft_render_shutdown_lft_font_system(void);
int32_t ft_render_register_lft_font_data(FtAddress32 font_data, int32_t option);
int32_t ft_render_release_lft_font(int32_t font_index);
int32_t ft_render_initialize_lft_font_system(void);
int32_t ft_render_load_lft_font(const char *file_name, int32_t option);
long ft_render_measure_lft_text_width(const char *text, long font_slot);
int32_t ft_render_lft_text(
    const char *text,
    int32_t font_slot,
    int32_t x,
    int32_t y);

#endif /* FUNTRACKS_LFT_FONT_H */
