/**
 * @file lft_font.c
 * @brief Polices LFT : démarrage, enregistrement, chargement, libération, mesure et tracé du
 * texte (0x004562B0-0x00456B61).
 */
#include <string.h>

#include "render/software/lft_font.h"
#include "render/ft_render_texture_pack.h"

#include <stdio.h>
#include "game/data/global_data_links.h"
#include "game/renderer/font_shutdown.h"
#include "platform/engine/application_diagnostics.h"

/* Origine : 0x0047AEC8 g_FtLftFontMetricScale. */
const double g_lft_font_metric_scale = 0.35;

/* Origine : 0x0047AED0 g_FtLftFontFixedPointToIntegerScale. */
const double g_lft_font_fixed_point_to_integer_scale = 0.00390625;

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
#define FT_LAST_DIAGNOSTIC_LINE g_diag_last_diagnostic_line
#define FT_LFT_FONT_SLOTS g_render_lft_font_slots
#define FT_LFT_FONT_SLOTS_END (FT_LFT_FONT_SLOTS + FT_LFT_FONT_SLOT_COUNT)
#define FT_LFT_SLOT_AT_OFFSET (&FT_LFT_FONT_SLOTS[saved_index])
#define FT_LFT_TEXT_MEASURE_SLOTS FT_LFT_FONT_SLOTS
#define FT_LFT_RENDER_SLOTS FT_LFT_FONT_SLOTS
#define FT_LFT_METRIC_SCALE g_lft_font_metric_scale
#define FT_LFT_FIXED_TO_INTEGER_SCALE g_lft_font_fixed_point_to_integer_scale

/**
 * @brief Recomp (étape 8.3) : le registre appelle sa routine de libération avec la valeur rangée ; l'original
 *        y posait ft_render_shutdown_lft_font_system, qui n'a pas de paramètre (sans effet en __cdecl). Ce
 *        relais garde un appel bien typé.
 * @param value Valeur rangée par le registre (ignorée).
 */
static void __cdecl release_lft_fonts(uint32_t value)
{
    (void)value;
    (void)ft_render_shutdown_lft_font_system();
}

/* Origine : 0x004562B0 InitializeLftFontSystem. */
/** @brief Démarre les polices LFT et vide les 30 places (voir lft_font.h). */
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
    (void)ft_platform_register_lft_font_cleanup_resource(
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
/** @brief Libère les polices LFT (voir lft_font.h). */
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


/** Recomp : chemin du fichier de la police en cours de chargement (ft_render_load_lft_font), ou NULL. */
static const char *s_loading_font_path;

/* Origine : 0x004563A0 RegisterLftFontData. */
/** @brief Enregistre une police LFT en mémoire et crée les images de ses caractères (voir lft_font.h). */
int32_t ft_render_register_lft_font_data(const uint8_t *font_data, size_t font_size, int32_t option)
{
    int slot_index;
    int saved_index;
    int glyph_index;
    FtLftFontSlot *slot;
    FtLftFile font;
    FtLftFileResult result;
    FtSpriteDescriptor descriptor;

    (void)option;
    if (FT_LFT_FONT_SUBSYSTEM_INITIALIZED == 0) {
        ft_render_initialize_lft_font_system();
    }

    /* Recomp (étape 8.4) : le fichier est lu champ par champ (game/ui/lft_file.c). Un fichier
     * incomplet, que l'original lisait au-delà de sa fin, est refusé comme un en-tête faux. */
    result = ft_lft_file_parse(font_data, font_size, &font);
    if (result == FT_LFT_FILE_BAD_MAGIC || result == FT_LFT_FILE_TRUNCATED) {
        FT_LAST_DIAGNOSTIC_LINE = 1050;
        return -1;
    }
    if (result == FT_LFT_FILE_BAD_VERSION) {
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

    /* L'original ne garde l'indice qu'une fois la place libre trouvée. */
    saved_index = slot_index;
    FT_LFT_SLOT_AT_OFFSET->header_metric = font.header_metric;
    FT_LFT_SLOT_AT_OFFSET->default_glyph_width = font.default_glyph_width;
    FT_LFT_SLOT_AT_OFFSET->glyph_height = font.glyph_height;

    glyph_index = 0;
    do {
        FT_LFT_SLOT_AT_OFFSET->glyph_widths[glyph_index] = (int16_t)font.glyph_widths[glyph_index];
        ++glyph_index;
    } while (glyph_index < FT_LFT_FONT_GLYPH_COUNT);

    glyph_index = 0;
    do {
        if (font.glyph_offsets[glyph_index] == -1) {
            FT_LFT_SLOT_AT_OFFSET->glyph_active[glyph_index] = 0;
            FT_LFT_SLOT_AT_OFFSET->glyph_resources[glyph_index] = 0;
        } else {
            FT_LFT_SLOT_AT_OFFSET->glyph_active[glyph_index] = 1;
            descriptor.width = (int16_t)font.glyph_widths[glyph_index];
            descriptor.height = (int16_t)font.glyph_height;
            descriptor.reserved_0c = 0;
            descriptor.pixels = font.pixels + font.glyph_offsets[glyph_index];
            descriptor.pitch = (int16_t)font.glyph_widths[glyph_index];
            descriptor.origin_x = 0;
            descriptor.origin_y = 0;
            /* Recomp : la lettre est une image du pack de textures, <police>/<code> (docs/TEXTURE_PACKS_PLAN.md). */
            if (s_loading_font_path != NULL) {
                char pack_path[160];

                snprintf(pack_path, sizeof(pack_path), "%s/%04x", s_loading_font_path,
                         (unsigned)(glyph_index + FT_LFT_SPACE_CHARACTER));
                ft_render_texture_pack_note_image(pack_path, descriptor.pixels, descriptor.pitch, descriptor.width,
                                                  descriptor.height);
            }
            FT_LFT_SLOT_AT_OFFSET->glyph_resources[glyph_index] =
                ft_render_manage_software_resource_handle(&descriptor, 0);
            ft_render_texture_pack_forget_image(descriptor.pixels);
        }
        ++glyph_index;
    } while (glyph_index < FT_LFT_FONT_GLYPH_COUNT);

    FT_LFT_SLOT_AT_OFFSET->is_loaded = 1;
    return saved_index;
}

/* Origine : 0x00456550 LoadLftFont. */
/** @brief Charge un fichier LFT et l'enregistre (voir lft_font.h). */
int32_t ft_render_load_lft_font(const char *file_name, int32_t option)
{
    uint8_t *font_data;
    int32_t font_handle;

    font_data = ft_file_load_file_into_tracked_allocation(file_name);
    if (font_data == 0) {
        FT_LAST_DIAGNOSTIC_LINE = 1000;
        return -1;
    }

    s_loading_font_path = file_name;
    font_handle = ft_render_register_lft_font_data(font_data, (size_t)ft_file_get_file_size_by_path(file_name),
                                                   option);
    s_loading_font_path = NULL;
    ft_platform_release_tracked_allocation(0u, font_data);
    return font_handle;
}


/* Origine : 0x004565A0 ReleaseLftFont. */
/** @brief Libère les images des caractères d'une police (voir lft_font.h). */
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


/** @brief Largeur affichée d'un texte dans une police (voir lft_font.h). */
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
            if (((uint8_t *)FT_LFT_TEXT_MEASURE_SLOTS[font_slot].glyph_active)[character - FT_LFT_SPACE_CHARACTER] == 1) {
                width += FT_LFT_TEXT_MEASURE_SLOTS[font_slot].glyph_spacing +
                    FT_LFT_TEXT_MEASURE_SLOTS[font_slot].default_glyph_width;
            } else if (character == FT_LFT_SPACE_CHARACTER)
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
        if (FT_LFT_TEXT_MEASURE_SLOTS[font_slot].glyph_active[(int32_t)character - FT_LFT_SPACE_CHARACTER] == 1) {
            width += FT_LFT_TEXT_MEASURE_SLOTS[font_slot].glyph_widths[(int32_t)character - FT_LFT_SPACE_CHARACTER] +
                FT_LFT_TEXT_MEASURE_SLOTS[font_slot].glyph_spacing;
        } else if (character == FT_LFT_SPACE_CHARACTER) {
            width += (int32_t)(
                ((double)(FT_LFT_TEXT_MEASURE_SLOTS[font_slot].default_glyph_width << 8) *
                FT_LFT_METRIC_SCALE) * FT_LFT_FIXED_TO_INTEGER_SCALE);
        }
        ++character_index;
    }
    return width;
}


/* Origine : 0x00456790 RenderLftText. */
/** @brief Trace un texte dans une police (voir lft_font.h). */
int32_t ft_render_lft_text(
    const char *text,
    int32_t font_slot,
    int32_t x,
    int32_t y)
{
    union FtLftSavedX {
        int32_t original_x;
        int32_t scaled_width;
    } saved;
    int32_t character_index;
    int32_t glyph_index;
    int32_t glyph_offset;
    int32_t advance;
    /* Tampon de trois mots ; seuls x et y sont écrits. */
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

