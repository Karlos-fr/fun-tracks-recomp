/* Audit 2026-10-17: reconstructed bodies 0x004562B0-0x00456B61 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
#include <string.h>

#include "renderer/lft_font.h"

/* Origine : 0x0047AEC8 g_FtLftFontMetricScale. */
const double g_lft_font_metric_scale = 0.35;

/* Origine : 0x0047AED0 g_FtLftFontFixedPointToIntegerScale. */
const double g_lft_font_fixed_point_to_integer_scale = 0.00390625;

/* Initialized data of this object, 0x004BA6B0-0x004BA6BF, then its code
 * literals "fontExit()" (0x004BA6C0) and "LFT" (0x004BA6CC). The version
 * text is referenced by no code. The zero word 0x004BA6AC before it is the
 * alignment of this object's data (an array: 8 bytes). */
/* Origine : 0x004BA6B0 g_FtString004BA6B0. */
char g_render_font_version_string[] = "Font 1.00.2";
/* Origine : 0x004BA6BC g_FtLftFontSubsystemInitialized4BA6BC. */
int32_t g_render_font_is_initialized = 0;

/*
 * LFT font lifecycle, registration, loading, release, measuring, and text drawing.
 *
 * Probable original compilation unit: 0x004562B0-0x00456B62
 * Compiler profile: MSVC 4.2 /O2
 */

#define FT_LFT_FONT_SUBSYSTEM_INITIALIZED \
    g_render_font_is_initialized
#define FT_LFT_FONT_REGISTRY_HANDLE g_render_lft_font_resource_owner
#define FT_LFT_FONT_CLEANUP_NAME g_render_lft_font_cleanup_name
#define FT_LFT_FONT_CLEANUP_CALLBACK g_render_lft_font_cleanup_callback
#define FT_LFT_FONT_CLEANUP_CONTEXT g_render_lft_font_cleanup_value
#define FT_LFT_FONT_MAGIC "LFT"
#define FT_LAST_DIAGNOSTIC_LINE g_diag_last_diagnostic_line
#define FT_LFT_FONT_SLOTS ((FtLftFontSlot *)(void *)&g_render_lft_font_slots)
#define FT_LFT_FONT_SLOTS_END (FT_LFT_FONT_SLOTS + FT_LFT_FONT_SLOT_COUNT)
#define FT_LFT_SLOT_AT_OFFSET (&FT_LFT_FONT_SLOTS[saved_index])
#define FT_LFT_TEXT_MEASURE_SLOTS FT_LFT_FONT_SLOTS
#define FT_LFT_RENDER_SLOTS FT_LFT_FONT_SLOTS
#define FT_LFT_METRIC_SCALE g_lft_font_metric_scale
#define FT_LFT_FIXED_TO_INTEGER_SCALE g_lft_font_fixed_point_to_integer_scale

/* Recomp (étape 8.3) : le registre appelle sa routine de libération avec la valeur rangée ;
 * l'original y posait ft_render_shutdown_lft_font_system, qui n'a pas de paramètre (sans effet
 * en __cdecl). Ce relais garde un appel bien typé. */
static void __cdecl release_lft_fonts(uint32_t value)
{
    (void)value;
    (void)ft_render_shutdown_lft_font_system();
}

/* Origine : 0x004562B0 InitializeLftFontSystem. */
/*
 * Initializes the LFT font subsystem and clears all 30 font slots.
 *
 * Parameters: none.
 * Returns: 1 on initialization, or 1010 when it was already initialized.
 */
int32_t ft_render_initialize_lft_font_system(void)
{
    FtLftFontSlot *slot;
    int32_t one;
    int32_t zero;

    if (FT_LFT_FONT_SUBSYSTEM_INITIALIZED == 1) {
        return FT_LFT_FONT_ALREADY_INITIALIZED;
    }

    one = 1;
    zero = 0;
    FT_LFT_FONT_SUBSYSTEM_INITIALIZED = one;
    FT_LFT_FONT_REGISTRY_HANDLE = ft_platform_acquire_registered_memory_resource_handle();
    FT_LFT_FONT_CLEANUP_NAME = "fontExit()";
    FT_LFT_FONT_CLEANUP_CALLBACK = release_lft_fonts;
    FT_LFT_FONT_CLEANUP_CONTEXT = zero;
    (void)ft_platform_register_lft_font_cleanup_resource_flag10000(
        (uint32_t)FT_LFT_FONT_REGISTRY_HANDLE);

    slot = FT_LFT_FONT_SLOTS;
    do {
        slot->is_loaded = zero;
        slot->horizontal_alignment = zero;
        slot->is_drawing_disabled = zero;
        slot->use_variable_widths = zero;
        slot->glyph_spacing = one;
        slot->unread_flag = one;
        ++slot;
    } while (slot < FT_LFT_FONT_SLOTS_END);

    return 1;
}

/* Origine : 0x00456340 ShutdownLftFontSystem. */
/*
 * Releases registered LFT font resources and loaded font slots.
 *
 * Parameters: none.
 * Returns: 1 on shutdown, or 1020 when the subsystem was not initialized.
 */
int32_t ft_render_shutdown_lft_font_system(void)
{
    int32_t font_index;
    FtLftFontSlot *slot;

    if (FT_LFT_FONT_SUBSYSTEM_INITIALIZED == 0) {
        return FT_LFT_FONT_NOT_INITIALIZED;
    }

    (void)ft_platform_deactivate_registered_memory_resources_by_owner(
        (uint32_t)FT_LFT_FONT_REGISTRY_HANDLE);
    font_index = 0;
    slot = FT_LFT_FONT_SLOTS;
    FT_LFT_FONT_SUBSYSTEM_INITIALIZED = font_index;
    do {
        if (slot->is_loaded == 1) {
            (void)ft_render_release_lft_font(font_index);
        }
        ++slot;
        ++font_index;
    } while (slot < FT_LFT_FONT_SLOTS_END);

    return 1;
}


/* Origine : 0x004563A0 RegisterLftFontData. */
/*
 * Registers a memory-backed LFT font and creates glyph renderer resources.
 *
 * Parameters:
 *   font_data: address of an LFT font buffer.
 *   option: unused option value preserved from the original call shape.
 * Returns: font slot index, or -1 on validation/slot failure.
 */
int32_t ft_render_register_lft_font_data(uint8_t *font_data, int32_t option)
{
    int slot_index;
    int saved_index;
    int glyph_index;
    FtLftFontSlot *slot;
    const uint16_t *glyph_widths;
    const uint8_t *glyph_pixels;
    FtSpriteDescriptor descriptor;

    (void)option;
    if (FT_LFT_FONT_SUBSYSTEM_INITIALIZED == 0) {
        ft_render_initialize_lft_font_system();
    }

    if (memcmp((const void *)(uintptr_t)font_data, FT_LFT_FONT_MAGIC, 4) != 0) {
        FT_LAST_DIAGNOSTIC_LINE = 1050;
        return -1;
    }
    if (*(const uint16_t *)((uintptr_t)font_data + 4) != FT_LFT_FILE_VERSION) {
        FT_LAST_DIAGNOSTIC_LINE = 1060;
        return -1;
    }

    slot_index = 0;
    slot = FT_LFT_FONT_SLOTS;
    while (slot->is_loaded != 0) {
        ++slot;
        ++slot_index;
        if (slot >= FT_LFT_FONT_SLOTS_END) {
            break;
        }
    }
    if (slot_index == FT_LFT_FONT_SLOT_COUNT) {
        FT_LAST_DIAGNOSTIC_LINE = 1030;
        return -1;
    }

    /* The original saves the scan index only after the free slot is found. */
    saved_index = slot_index;
    FT_LFT_SLOT_AT_OFFSET->header_metric =
        *(const uint16_t *)((uintptr_t)font_data + FT_LFT_FILE_HEADER_METRIC_OFFSET);
    FT_LFT_SLOT_AT_OFFSET->default_glyph_width =
        *(const int16_t *)((uintptr_t)font_data + FT_LFT_FILE_DEFAULT_WIDTH_OFFSET);
    FT_LFT_SLOT_AT_OFFSET->glyph_height =
        *(const uint16_t *)((uintptr_t)font_data + FT_LFT_FILE_HEIGHT_OFFSET);
    glyph_widths = (const uint16_t *)((uintptr_t)font_data + FT_LFT_FILE_GLYPH_WIDTHS_OFFSET);

    glyph_index = 0;
    do {
        FT_LFT_SLOT_AT_OFFSET->glyph_widths[glyph_index] = (int16_t)glyph_widths[glyph_index];
        ++glyph_index;
    } while (glyph_index < FT_LFT_FONT_GLYPH_COUNT);

    /* Keep the offset-array view inline: a cached pointer changes scheduling. */
    glyph_pixels = (const uint8_t *)((uintptr_t)font_data + FT_LFT_FILE_PIXELS_OFFSET);
    glyph_index = 0;
    do {
        if (((const int32_t *)((uintptr_t)font_data + FT_LFT_FILE_GLYPH_OFFSETS_OFFSET))[glyph_index] == -1) {
            FT_LFT_SLOT_AT_OFFSET->glyph_active[glyph_index] = 0;
            FT_LFT_SLOT_AT_OFFSET->glyph_resources[glyph_index] = 0;
        } else {
            FT_LFT_SLOT_AT_OFFSET->glyph_active[glyph_index] = 1;
            descriptor.width = (int16_t)glyph_widths[glyph_index];
            descriptor.height =
                (int16_t)*(const uint16_t *)((uintptr_t)font_data + FT_LFT_FILE_HEIGHT_OFFSET);
            descriptor.reserved_0c = 0;
            descriptor.pixels =
                glyph_pixels + ((const int32_t *)((uintptr_t)font_data + FT_LFT_FILE_GLYPH_OFFSETS_OFFSET))[glyph_index];
            descriptor.pitch = (int16_t)glyph_widths[glyph_index];
            descriptor.origin_x = 0;
            descriptor.origin_y = 0;
            FT_LFT_SLOT_AT_OFFSET->glyph_resources[glyph_index] =
                ft_render_manage_software_resource_handle(&descriptor, 0);
        }
        ++glyph_index;
    } while (glyph_index < FT_LFT_FONT_GLYPH_COUNT);

    FT_LFT_SLOT_AT_OFFSET->is_loaded = 1;
    return saved_index;
}

/* Origine : 0x00456550 LoadLftFont. */
/*
 * Loads an LFT font file, registers it, then releases the temporary buffer.
 *
 * Parameters:
 *   file_name: path to the LFT font file.
 *   option: option passed to ft_render_register_lft_font_data.
 * Returns: registered font slot, or -1 when loading fails.
 */
int32_t ft_render_load_lft_font(const char *file_name, int32_t option)
{
    uint8_t *font_data;
    int32_t font_handle;

    font_data = ft_file_load_file_into_tracked_allocation(file_name);
    if (font_data == 0) {
        FT_LAST_DIAGNOSTIC_LINE = 1000;
        return -1;
    }

    font_handle = ft_render_register_lft_font_data(font_data, option);
    ft_platform_release_tracked_allocation(0u, font_data);
    return font_handle;
}


/* Origine : 0x004565A0 ReleaseLftFont. */
/*
 * Releases all active glyph renderer resources for one LFT font slot.
 *
 * Parameters:
 *   font_index: index of the font slot to release.
 * Returns: 1.
 */
int32_t ft_render_release_lft_font(int32_t font_index)
{
    int32_t glyph_index;
    int32_t one;

    glyph_index = 0;
    one = 1;
    FT_LFT_FONT_SLOTS[font_index].is_loaded = glyph_index;
    while (glyph_index < FT_LFT_FONT_GLYPH_COUNT) {
        if (FT_LFT_FONT_SLOTS[font_index].glyph_active[glyph_index] == one) {
            (void)ft_render_manage_software_resource_handle(
                0,
                FT_LFT_FONT_SLOTS[font_index].glyph_resources[glyph_index]);
        }
        ++glyph_index;
    }

    return 1;
}

/* Origine : 0x00456600 MeasureLftTextWidth. */
/*
 * Measures the display width of an LFT string for one font slot.
 *
 * Parameters:
 *   text: zero-terminated text.
 *   font_slot: index of the LFT font slot.
 * Returns: measured width, or 2 for a disabled field case.
 */


int32_t ft_render_measure_lft_text_width(const char *text, int32_t font_slot)
{
    int32_t width;
    int32_t character_index;
    char character;

    width = 0;
    if (font_slot >= FT_LFT_FONT_SLOT_COUNT ||
        FT_LFT_TEXT_MEASURE_SLOTS[font_slot].is_loaded == 0) {
        FT_LAST_DIAGNOSTIC_LINE = 1040;
    }

    if (FT_LFT_TEXT_MEASURE_SLOTS[font_slot].is_drawing_disabled != 0)
        return 2;

    if (FT_LFT_TEXT_MEASURE_SLOTS[font_slot].use_variable_widths == 0) {
        character_index = 0;
        while (character_index < (int32_t)strlen(text)) {
            character = (char)text[character_index];
            if (character == 0)
                break;
            if (((uint8_t *)FT_LFT_TEXT_MEASURE_SLOTS[font_slot].glyph_active)[character - 0x20] == 1) {
                width += FT_LFT_TEXT_MEASURE_SLOTS[font_slot].glyph_spacing +
                    FT_LFT_TEXT_MEASURE_SLOTS[font_slot].default_glyph_width;
            } else if (character == 0x20)
                width += FT_LFT_TEXT_MEASURE_SLOTS[font_slot].default_glyph_width +
                    FT_LFT_TEXT_MEASURE_SLOTS[font_slot].glyph_spacing;
            ++character_index;
        }
        return width;
    }

    character_index = 0;
    while (character_index < (int32_t)strlen(text)) {
        character = (char)text[character_index];
        if (character == 0)
            break;
        if (FT_LFT_TEXT_MEASURE_SLOTS[font_slot].glyph_active[(int32_t)character - 0x20] == 1) {
            width += FT_LFT_TEXT_MEASURE_SLOTS[font_slot].glyph_widths[(int32_t)character - 0x20] +
                FT_LFT_TEXT_MEASURE_SLOTS[font_slot].glyph_spacing;
        } else if (character == 0x20) {
            width += (int32_t)(
                ((double)(FT_LFT_TEXT_MEASURE_SLOTS[font_slot].default_glyph_width << 8) *
                FT_LFT_METRIC_SCALE) * FT_LFT_FIXED_TO_INTEGER_SCALE);
        }
        ++character_index;
    }
    return width;
}


/* Origine : 0x00456790 RenderLftText. */
/*
 * Draws an LFT string through the software renderer and advances per glyph.
 *
 * Parameters:
 *   text: zero-terminated text.
 *   font_slot: index of the LFT font slot.
 *   x: screen x coordinate.
 *   y: screen y coordinate.
 * Returns: 1 on draw, 2 for a disabled field case, or 1040 for an invalid slot.
 */
int32_t ft_render_lft_text(
    const char *text,
    int32_t font_slot,
    int32_t x,
    int32_t y)
{
    /* The saved alignment x and the last space conversion share the +0x14 slot.
     * A saved member preserves its original store and reloads. */
    union FtLftSavedX {
        int32_t original_x;
        int32_t scaled_width;
    } saved;
    int32_t character_index;
    int32_t glyph_index;
    int32_t glyph_offset;
    int32_t advance;
    /* Three-word submission buffer fits the original 0x14 frame; only x/y
     * are written, as in the other renderer caller pause_menu_overlay. */
    int32_t position[3];
    char character;

    saved.original_x = x;
    if (font_slot >= FT_LFT_FONT_SLOT_COUNT ||
        FT_LFT_RENDER_SLOTS[font_slot].is_loaded == 0) {
        return 1040;
    }

    if (FT_LFT_RENDER_SLOTS[font_slot].is_drawing_disabled != 0)
        return 2;

    if (FT_LFT_RENDER_SLOTS[font_slot].use_variable_widths == 0) {
        if (FT_LFT_RENDER_SLOTS[font_slot].horizontal_alignment != 0) {
            character_index = 0;
            while (character_index < (int32_t)strlen(text)) {
                character = (char)text[character_index];
                if (character == 0)
                    break;
                glyph_index = (int32_t)character;
                if (((uint8_t *)FT_LFT_RENDER_SLOTS[font_slot].glyph_active)[glyph_index - FT_LFT_SPACE_CHARACTER] == 1) {
                    x += FT_LFT_RENDER_SLOTS[font_slot].glyph_spacing +
                        FT_LFT_RENDER_SLOTS[font_slot].default_glyph_width;
                } else if (character == FT_LFT_SPACE_CHARACTER)
                    x += FT_LFT_RENDER_SLOTS[font_slot].default_glyph_width +
                        FT_LFT_RENDER_SLOTS[font_slot].glyph_spacing;
                ++character_index;
            }

            if (FT_LFT_RENDER_SLOTS[font_slot].horizontal_alignment == 1)
                x = saved.original_x + (saved.original_x - x) / 2;
            else if (FT_LFT_RENDER_SLOTS[font_slot].horizontal_alignment == 2)
                x = saved.original_x * 2 - x;
            else
                x = saved.original_x;
        }

        character_index = 0;
        while (character_index < (int32_t)strlen(text)) {
            character = (char)text[character_index];
            if (character == 0)
                break;
            glyph_index = (int32_t)character;
            if (FT_LFT_RENDER_SLOTS[font_slot].glyph_active[glyph_index - FT_LFT_SPACE_CHARACTER] == 1) {
                short glyph_width;
                /* Unsigned capture, signed use preserves the original CMP DX,DI. */
                unsigned short default_width = FT_LFT_RENDER_SLOTS[font_slot].default_glyph_width;
                glyph_offset = 0;
                glyph_width = FT_LFT_RENDER_SLOTS[font_slot].glyph_widths[glyph_index - FT_LFT_SPACE_CHARACTER];
                if (glyph_width != (short)default_width) {
                    glyph_offset = ((short)default_width - glyph_width) / 2;
                }
                position[0] = (x + glyph_offset) << 8;
                position[1] = y << 8;
                ft_render_draw_software_resource(
                    FT_LFT_RENDER_SLOTS[font_slot].glyph_resources[glyph_index - FT_LFT_SPACE_CHARACTER],
                    position,
                    NULL);
                x += FT_LFT_RENDER_SLOTS[font_slot].default_glyph_width +
                    FT_LFT_RENDER_SLOTS[font_slot].glyph_spacing;
            } else if (character == FT_LFT_SPACE_CHARACTER) {
                x += FT_LFT_RENDER_SLOTS[font_slot].default_glyph_width +
                    FT_LFT_RENDER_SLOTS[font_slot].glyph_spacing;
            }
            ++character_index;
        }
    } else {
        if (FT_LFT_RENDER_SLOTS[font_slot].horizontal_alignment != 0) {
            character_index = 0;
            while (character_index < (int32_t)strlen(text)) {
                character = (char)text[character_index];
                if (character == 0)
                    break;
                glyph_index = (int32_t)character;
                if (FT_LFT_RENDER_SLOTS[font_slot].glyph_active[glyph_index - FT_LFT_SPACE_CHARACTER] == 1) {
                    x += FT_LFT_RENDER_SLOTS[font_slot].glyph_widths[glyph_index - FT_LFT_SPACE_CHARACTER] +
                        FT_LFT_RENDER_SLOTS[font_slot].glyph_spacing;
                } else if (character == FT_LFT_SPACE_CHARACTER) {
                    x += (int32_t)(
                        ((double)(FT_LFT_RENDER_SLOTS[font_slot].default_glyph_width << 8) *
                        FT_LFT_METRIC_SCALE) * FT_LFT_FIXED_TO_INTEGER_SCALE);
                }
                ++character_index;
            }

            if (FT_LFT_RENDER_SLOTS[font_slot].horizontal_alignment == 1)
                x = saved.original_x + (saved.original_x - x) / 2;
            else if (FT_LFT_RENDER_SLOTS[font_slot].horizontal_alignment == 2)
                x = saved.original_x * 2 - x;
            else
                x = saved.original_x;
        }

        character_index = 0;
        while (character_index < (int32_t)strlen(text)) {
            character = (char)text[character_index];
            if (character == 0)
                break;
            glyph_index = (int32_t)character;
            if (FT_LFT_RENDER_SLOTS[font_slot].glyph_active[glyph_index - FT_LFT_SPACE_CHARACTER] == 1) {
                /* Recomp (étape 3) : multiplications, x et y pouvant être négatifs. */
                position[0] = x * 256;
                position[1] = y * 256;
                ft_render_draw_software_resource(
                    FT_LFT_RENDER_SLOTS[font_slot].glyph_resources[glyph_index - FT_LFT_SPACE_CHARACTER],
                    position,
                    NULL);
                advance = FT_LFT_RENDER_SLOTS[font_slot].glyph_widths[glyph_index - FT_LFT_SPACE_CHARACTER] +
                    FT_LFT_RENDER_SLOTS[font_slot].glyph_spacing;
                x += advance;
            } else if (character == FT_LFT_SPACE_CHARACTER) {
                saved.scaled_width = FT_LFT_RENDER_SLOTS[font_slot].default_glyph_width << 8;
                x += (int32_t)(((double)saved.scaled_width * FT_LFT_METRIC_SCALE) * FT_LFT_FIXED_TO_INTEGER_SCALE);
            }
            ++character_index;
        }
    }
    return 1;
}

