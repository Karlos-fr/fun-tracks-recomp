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
// GLOBAL: FUNWIN 0x004BA6BC
int32_t g_FtLftFontSubsystemInitialized4BA6BC = 0;

/*
 * LFT font lifecycle, registration, loading, release, measuring, and text drawing.
 *
 * Probable original compilation unit: 0x004562B0-0x00456B62
 * Compiler profile: MSVC 4.2 /O2
 */

#define FT_LFT_FONT_SUBSYSTEM_INITIALIZED \
    g_FtLftFontSubsystemInitialized4BA6BC
#define FT_LFT_FONT_REGISTRY_HANDLE g_FtLftFontRegistryHandle50E680
#define FT_LFT_FONT_SLOTS_BEGIN (&g_FtLftFontSlotLoadedByOffset5C80B0)
#define FT_LFT_FONT_SLOTS_END \
    ((int32_t *)((unsigned char *)FT_LFT_FONT_SLOTS_BEGIN + \
        FT_LFT_FONT_SLOT_COUNT * FT_LFT_FONT_SLOT_SIZE))
#define FT_LFT_FONT_CLEANUP_NAME g_FtLftFontCleanupName5C5460
#define FT_LFT_FONT_CLEANUP_CALLBACK g_FtLftFontCleanupCallback5C5464
#define FT_LFT_FONT_CLEANUP_CONTEXT g_FtLftFontCleanupContext5C5468
#define FT_LFT_FONT_MAGIC "LFT"
#define FT_LAST_DIAGNOSTIC_LINE g_diag_last_diagnostic_line
#define FT_LFT_FONT_SLOTS ((FtLftFontSlot *)&g_FtLftFontSlotLoadedByOffset5C80B0)
#define FT_LFT_SLOT_AT_OFFSET \
    ((FtLftFontSlot *)((uint8_t *)FT_LFT_FONT_SLOTS + slot_offset))
#define FT_LFT_FONT_LOADED_BY_BYTE_OFFSET(offset) \
    (*(int32_t *)((uint8_t *)&g_FtLftFontSlotLoadedByOffset5C80B0 + (offset)))
#define FT_LFT_TEXT_MEASURE_SLOTS \
    ((FtLftFontTextRenderingFields *)(void *)&g_FtLftFontSlotLoadedByOffset5C80B0)
#define FT_LFT_RENDER_SLOTS \
    ((FtLftFontRenderSlot *)(void *)&g_FtLftFontSlotLoadedByOffset5C80B0)
#define FT_LFT_METRIC_SCALE g_lft_font_metric_scale
#define FT_LFT_FIXED_TO_INTEGER_SCALE g_lft_font_fixed_point_to_integer_scale

/* Origine : 0x004562B0 InitializeLftFontSystem. */
/*
 * Initializes the LFT font subsystem and clears all 30 font slots.
 *
 * Parameters: none.
 * Returns: 1 on initialization, or 1010 when it was already initialized.
 */
int32_t ft_render_initialize_lft_font_system(void)
{
    FtLftFontSlotInitialization *slot;
    int32_t one;
    int32_t zero;

    if (FT_LFT_FONT_SUBSYSTEM_INITIALIZED == 1) {
        return FT_LFT_FONT_ALREADY_INITIALIZED;
    }

    one = 1;
    zero = 0;
    FT_LFT_FONT_SUBSYSTEM_INITIALIZED = one;
    FT_LFT_FONT_REGISTRY_HANDLE = ft_platform_acquire_registered_memory_resource_handle();
    FT_LFT_FONT_CLEANUP_NAME =
        (FtAddress32)(uintptr_t)"fontExit()";
    FT_LFT_FONT_CLEANUP_CALLBACK =
        (FtCodePtr32)(uintptr_t)ft_render_shutdown_lft_font_system;
    FT_LFT_FONT_CLEANUP_CONTEXT = zero;
    (void)ft_platform_register_lft_font_cleanup_resource_flag10000(
        (uint32_t)FT_LFT_FONT_REGISTRY_HANDLE);

    slot = (FtLftFontSlotInitialization *)FT_LFT_FONT_SLOTS_BEGIN;
    do {
        slot->loaded = zero;
        slot->field_04 = zero;
        slot->field_08 = zero;
        slot->field_0c = zero;
        slot->field_10 = one;
        slot->field_14 = one;
        ++slot;
    } while ((int32_t *)slot < FT_LFT_FONT_SLOTS_END);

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
    int32_t *loaded;

    if (FT_LFT_FONT_SUBSYSTEM_INITIALIZED == 0) {
        return FT_LFT_FONT_NOT_INITIALIZED;
    }

    (void)ft_platform_deactivate_registered_memory_resources_by_owner(
        (uint32_t)FT_LFT_FONT_REGISTRY_HANDLE);
    font_index = 0;
    loaded = FT_LFT_FONT_SLOTS_BEGIN;
    FT_LFT_FONT_SUBSYSTEM_INITIALIZED = font_index;
    do {
        if (*loaded == 1) {
            (void)ft_render_release_lft_font(font_index);
        }
        loaded = (int32_t *)((uint8_t *)loaded + FT_LFT_FONT_SLOT_SIZE);
        ++font_index;
    } while (loaded < FT_LFT_FONT_SLOTS_END);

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
int32_t ft_render_register_lft_font_data(FtAddress32 font_data, int32_t option)
{
    int slot_index;
    int slot_offset;
    int saved_index;
    int glyph_index;
    FtLftFontSlot *slot;
    const uint16_t *glyph_widths;
    const uint8_t *glyph_pixels;
    FtLftGlyphResourceDescriptor descriptor;

    (void)option;
    if (FT_LFT_FONT_SUBSYSTEM_INITIALIZED == 0) {
        ft_render_initialize_lft_font_system();
    }

    if (memcmp((const void *)(uintptr_t)font_data, FT_LFT_FONT_MAGIC, 4) != 0) {
        FT_LAST_DIAGNOSTIC_LINE = 1050;
        return -1;
    }
    if (*(const uint16_t *)((uintptr_t)font_data + 4) != 100u) {
        FT_LAST_DIAGNOSTIC_LINE = 1060;
        return -1;
    }

    slot_index = 0;
    slot = FT_LFT_FONT_SLOTS;
    while (slot->loaded != 0) {
        ++slot;
        ++slot_index;
        if ((uintptr_t)slot >= (uintptr_t)FT_LFT_FONT_SLOTS_END) {
            break;
        }
    }
    if (slot_index == FT_LFT_FONT_SLOT_COUNT) {
        FT_LAST_DIAGNOSTIC_LINE = 1030;
        return -1;
    }

    slot_offset = slot_index * FT_LFT_FONT_SLOT_SIZE;
    /* The original saves the scan index only after the free slot is found. */
    saved_index = slot_index;
    FT_LFT_SLOT_AT_OFFSET->metric_06 = *(const uint16_t *)((uintptr_t)font_data + 6);
    FT_LFT_SLOT_AT_OFFSET->metric_08 = *(const uint16_t *)((uintptr_t)font_data + 8);
    FT_LFT_SLOT_AT_OFFSET->metric_0a = *(const uint16_t *)((uintptr_t)font_data + 10);
    glyph_widths = (const uint16_t *)((uintptr_t)font_data + 0x68c);

    glyph_index = 0;
    do {
        FT_LFT_SLOT_AT_OFFSET->glyph_width[glyph_index] = glyph_widths[glyph_index];
        ++glyph_index;
    } while (glyph_index < FT_LFT_FONT_GLYPH_COUNT);

    /* Keep the offset-array view inline: a cached pointer changes scheduling. */
    glyph_pixels = (const uint8_t *)((uintptr_t)font_data + 0x84c);
    glyph_index = 0;
    do {
        if (((const int32_t *)((uintptr_t)font_data + 0x0c))[glyph_index] == -1) {
            FT_LFT_SLOT_AT_OFFSET->glyph_active[glyph_index] = 0;
            FT_LFT_SLOT_AT_OFFSET->glyph_resource[glyph_index] = 0;
        } else {
            FT_LFT_SLOT_AT_OFFSET->glyph_active[glyph_index] = 1;
            descriptor.width_04 = (int16_t)glyph_widths[glyph_index];
            descriptor.height_08 =
                (int16_t)*(const uint16_t *)((uintptr_t)font_data + 10);
            descriptor.field_0c = 0;
            descriptor.pixels_10 = (FtAddress32)(uintptr_t)(
                glyph_pixels + ((const int32_t *)((uintptr_t)font_data + 0x0c))[glyph_index]);
            descriptor.width_14 = (int16_t)glyph_widths[glyph_index];
            descriptor.field_18 = 0;
            descriptor.field_1c = 0;
            FT_LFT_SLOT_AT_OFFSET->glyph_resource[glyph_index] =
                (FtAddress32)ft_render_software_renderer_dispatch20(
                    (uint32_t)(uintptr_t)&descriptor,
                    0);
        }
        ++glyph_index;
    } while (glyph_index < FT_LFT_FONT_GLYPH_COUNT);

    FT_LFT_SLOT_AT_OFFSET->loaded = 1;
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
    FtAddress32 font_data;
    int32_t font_handle;

    font_data = ft_file_load_file_into_tracked_allocation(file_name);
    if (font_data == 0u) {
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
    int32_t font_byte_offset;
    int32_t one;

    glyph_index = 0;
    font_byte_offset = font_index * 5;
    one = 1;
    font_byte_offset *= 5;
    font_byte_offset <<= 6;
    FT_LFT_FONT_LOADED_BY_BYTE_OFFSET(font_byte_offset) = glyph_index;
    while (glyph_index < FT_LFT_FONT_GLYPH_COUNT) {
        if (((uint8_t *)((unsigned char *)&g_FtLftFontSlotLoadedByOffset5C80B0 + 0x1e))[
                font_byte_offset + glyph_index] == one) {
            int32_t resource_index;

            resource_index = font_index * 5;
            resource_index *= 5;
            resource_index <<= 4;
            resource_index += glyph_index;
            (void)ft_render_software_renderer_dispatch20(
                0,
                ((FtAddress32 *)((unsigned char *)&g_FtLftFontSlotLoadedByOffset5C80B0 + 0x100))[resource_index]);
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


long ft_render_measure_lft_text_width(const char *text, long font_slot)
{
    long width;
    long character_index;
    char character;

    width = 0;
    if (font_slot >= FT_LFT_FONT_SLOT_COUNT ||
        FT_LFT_TEXT_MEASURE_SLOTS[font_slot].loaded_00 == 0) {
        FT_LAST_DIAGNOSTIC_LINE = 1040;
    }

    if (FT_LFT_TEXT_MEASURE_SLOTS[font_slot].field_08 != 0)
        return 2;

    if (FT_LFT_TEXT_MEASURE_SLOTS[font_slot].use_variable_widths_0c == 0) {
        character_index = 0;
        while (character_index < (long)strlen(text)) {
            character = (char)text[character_index];
            if (character == 0)
                break;
            if (((uint8_t *)FT_LFT_TEXT_MEASURE_SLOTS[font_slot].glyph_active)[character - 0x20] == 1) {
                width += FT_LFT_TEXT_MEASURE_SLOTS[font_slot].glyph_spacing_10 +
                    FT_LFT_TEXT_MEASURE_SLOTS[font_slot].default_glyph_width_1a;
            } else if (character == 0x20)
                width += FT_LFT_TEXT_MEASURE_SLOTS[font_slot].default_glyph_width_1a +
                    FT_LFT_TEXT_MEASURE_SLOTS[font_slot].glyph_spacing_10;
            ++character_index;
        }
        return width;
    }

    character_index = 0;
    while (character_index < (long)strlen(text)) {
        character = (char)text[character_index];
        if (character == 0)
            break;
        if (FT_LFT_TEXT_MEASURE_SLOTS[font_slot].glyph_active[(long)character - 0x20] == 1) {
            width += FT_LFT_TEXT_MEASURE_SLOTS[font_slot].glyph_widths[(long)character - 0x20] +
                FT_LFT_TEXT_MEASURE_SLOTS[font_slot].glyph_spacing_10;
        } else if (character == 0x20) {
            width += (long)(
                ((double)(FT_LFT_TEXT_MEASURE_SLOTS[font_slot].default_glyph_width_1a << 8) *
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
long ft_render_lft_text(
    const char *text,
    long font_slot,
    long x,
    long y)
{
    /* The saved alignment x and the last space conversion share the +0x14 slot.
     * A saved member preserves its original store and reloads. */
    union {
        long original_x;
        long scaled_width;
    } saved;
    long character_index;
    long glyph_index;
    long glyph_offset;
    long advance;
    /* Three-word submission buffer fits the original 0x14 frame; only x/y
     * are written, as in the other renderer caller pause_menu_overlay. */
    long position[3];
    char character;

    saved.original_x = x;
    if (font_slot >= FT_LFT_FONT_SLOT_COUNT ||
        FT_LFT_RENDER_SLOTS[font_slot].loaded_00 == 0) {
        return 1040;
    }

    if (FT_LFT_RENDER_SLOTS[font_slot].field_08 != 0)
        return 2;

    if (FT_LFT_RENDER_SLOTS[font_slot].use_variable_widths_0c == 0) {
        if (FT_LFT_RENDER_SLOTS[font_slot].horizontal_alignment_04 != 0) {
            character_index = 0;
            while (character_index < (long)strlen(text)) {
                character = (char)text[character_index];
                if (character == 0)
                    break;
                glyph_index = (long)character;
                if (((uint8_t *)FT_LFT_RENDER_SLOTS[font_slot].glyph_active)[glyph_index - FT_LFT_SPACE_CHARACTER] == 1) {
                    x += FT_LFT_RENDER_SLOTS[font_slot].glyph_spacing_10 +
                        FT_LFT_RENDER_SLOTS[font_slot].default_glyph_width_1a;
                } else if (character == FT_LFT_SPACE_CHARACTER)
                    x += FT_LFT_RENDER_SLOTS[font_slot].default_glyph_width_1a +
                        FT_LFT_RENDER_SLOTS[font_slot].glyph_spacing_10;
                ++character_index;
            }

            if (FT_LFT_RENDER_SLOTS[font_slot].horizontal_alignment_04 == 1)
                x = saved.original_x + (saved.original_x - x) / 2;
            else if (FT_LFT_RENDER_SLOTS[font_slot].horizontal_alignment_04 == 2)
                x = saved.original_x * 2 - x;
            else
                x = saved.original_x;
        }

        character_index = 0;
        while (character_index < (long)strlen(text)) {
            character = (char)text[character_index];
            if (character == 0)
                break;
            glyph_index = (long)character;
            if (FT_LFT_RENDER_SLOTS[font_slot].glyph_active[glyph_index - FT_LFT_SPACE_CHARACTER] == 1) {
                short glyph_width;
                /* Unsigned capture, signed use preserves the original CMP DX,DI. */
                unsigned short default_width = FT_LFT_RENDER_SLOTS[font_slot].default_glyph_width_1a;
                glyph_offset = 0;
                glyph_width = FT_LFT_RENDER_SLOTS[font_slot].glyph_widths[glyph_index - FT_LFT_SPACE_CHARACTER];
                if (glyph_width != (short)default_width) {
                    glyph_offset = ((short)default_width - glyph_width) / 2;
                }
                position[0] = (x + glyph_offset) << 8;
                position[1] = y << 8;
                ft_render_software_renderer_dispatch1c(
                    FT_LFT_RENDER_SLOTS[font_slot].glyph_resources[glyph_index - FT_LFT_SPACE_CHARACTER],
                    position,
                    NULL);
                x += FT_LFT_RENDER_SLOTS[font_slot].default_glyph_width_1a +
                    FT_LFT_RENDER_SLOTS[font_slot].glyph_spacing_10;
            } else if (character == FT_LFT_SPACE_CHARACTER) {
                x += FT_LFT_RENDER_SLOTS[font_slot].default_glyph_width_1a +
                    FT_LFT_RENDER_SLOTS[font_slot].glyph_spacing_10;
            }
            ++character_index;
        }
    } else {
        if (FT_LFT_RENDER_SLOTS[font_slot].horizontal_alignment_04 != 0) {
            character_index = 0;
            while (character_index < (long)strlen(text)) {
                character = (char)text[character_index];
                if (character == 0)
                    break;
                glyph_index = (long)character;
                if (FT_LFT_RENDER_SLOTS[font_slot].glyph_active[glyph_index - FT_LFT_SPACE_CHARACTER] == 1) {
                    x += FT_LFT_RENDER_SLOTS[font_slot].glyph_widths[glyph_index - FT_LFT_SPACE_CHARACTER] +
                        FT_LFT_RENDER_SLOTS[font_slot].glyph_spacing_10;
                } else if (character == FT_LFT_SPACE_CHARACTER) {
                    x += (long)(
                        ((double)(FT_LFT_RENDER_SLOTS[font_slot].default_glyph_width_1a << 8) *
                        FT_LFT_METRIC_SCALE) * FT_LFT_FIXED_TO_INTEGER_SCALE);
                }
                ++character_index;
            }

            if (FT_LFT_RENDER_SLOTS[font_slot].horizontal_alignment_04 == 1)
                x = saved.original_x + (saved.original_x - x) / 2;
            else if (FT_LFT_RENDER_SLOTS[font_slot].horizontal_alignment_04 == 2)
                x = saved.original_x * 2 - x;
            else
                x = saved.original_x;
        }

        character_index = 0;
        while (character_index < (long)strlen(text)) {
            character = (char)text[character_index];
            if (character == 0)
                break;
            glyph_index = (long)character;
            if (FT_LFT_RENDER_SLOTS[font_slot].glyph_active[glyph_index - FT_LFT_SPACE_CHARACTER] == 1) {
                /* Recomp (étape 3) : multiplications, x et y pouvant être négatifs. */
                position[0] = x * 256;
                position[1] = y * 256;
                ft_render_software_renderer_dispatch1c(
                    FT_LFT_RENDER_SLOTS[font_slot].glyph_resources[glyph_index - FT_LFT_SPACE_CHARACTER],
                    position,
                    NULL);
                advance = FT_LFT_RENDER_SLOTS[font_slot].glyph_widths[glyph_index - FT_LFT_SPACE_CHARACTER] +
                    FT_LFT_RENDER_SLOTS[font_slot].glyph_spacing_10;
                x += advance;
            } else if (character == FT_LFT_SPACE_CHARACTER) {
                saved.scaled_width = FT_LFT_RENDER_SLOTS[font_slot].default_glyph_width_1a << 8;
                x += (long)(((double)saved.scaled_width * FT_LFT_METRIC_SCALE) * FT_LFT_FIXED_TO_INTEGER_SCALE);
            }
            ++character_index;
        }
    }
    return 1;
}

