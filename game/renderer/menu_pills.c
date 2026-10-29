/**
 * @file menu_pills.c
 * @brief Recomp : textes posés sur leurs capsules (voir menu_pills.h).
 *
 * Origine : aucune ; ajout de la recomp.
 */
#include "game/renderer/menu_pills.h"

#include "game/application/system_graphics_loading.h"
#include "game/renderer/region_rendering.h"
#include "render/ft_render.h"
#include "render/software/lft_font.h"

#include <stddef.h>
#include <stdio.h>
#include <string.h>

/** @brief Largeur d'un texte dans une police des menus (voir menu_pills.h). */
int ft_menu_pill_text_width(const char *text, int font)
{
    return ft_render_measure_lft_text_width(text, g_app_system_font_handles[font]);
}

/** @brief Commence une image (voir menu_pills.h). */
void ft_menu_pills_begin(FtMenuPills *pills, uint8_t *pixels, uint8_t *surface, int pitch, int height)
{
    pills->pixels = pixels;
    pills->surface = surface;
    pills->pitch = pitch;
    pills->height = height;
    pills->count = 0;
    memset(pixels, 0, (size_t)pitch * (size_t)height);
    ft_gfx_reset_region_node_chain();
    ft_render_configure_software_render_target(pixels, (uint32_t)pitch, (uint32_t)pitch, (uint32_t)height, 8);
}

/** @brief Ajoute un texte sur sa capsule (voir menu_pills.h). */
int ft_menu_pills_add(FtMenuPills *pills, const char *text, int font, int x, int row, FtMenuPillAlign align)
{
    FtMenuPillText *item;
    int width = ft_menu_pill_text_width(text, font);
    int is_value = font == FT_MENU_PILL_FONT_VALUE || font == FT_MENU_PILL_FONT_VALUE_CHOSEN ||
                   font == FT_MENU_PILL_FONT_VALUE_GREY;

    if (align == FT_MENU_PILL_ALIGN_CENTER) {
        x -= width / 2;
    }
    if (text[0] == 0 || pills->count >= FT_MENU_PILL_TEXT_MAX) {
        return width;
    }
    item = &pills->texts[pills->count++];
    snprintf(item->text, sizeof(item->text), "%s", text);
    item->font = font;
    item->x = x;
    item->row = row;
    /* La région s'ouvre une marge avant le texte ; la table de correspondance la fait bleue. */
    ft_gfx_append_region_node(x - FT_MENU_PILL_MARGIN, row, width, 0, is_value);
    return width;
}

/** @brief Dessine les capsules puis les textes (voir menu_pills.h). */
void ft_menu_pills_draw(FtMenuPills *pills)
{
    size_t pixel;
    size_t count = (size_t)pills->pitch * (size_t)pills->height;
    int index;

    ft_gfx_render_region_node_chain_to_buffer(pills->pixels, pills->pitch);
    ft_gfx_reset_region_node_chain();
    /* Les textes ne sortent pas de leurs capsules : la surface est connue avant eux. */
    for (pixel = 0; pixel < count; ++pixel) {
        pills->surface[pixel] = pills->pixels[pixel] != 0;
    }
    for (index = 0; index < pills->count; ++index) {
        const FtMenuPillText *item = &pills->texts[index];

        ft_render_lft_text(item->text, g_app_system_font_handles[item->font], item->x, FT_MENU_PILL_TEXT_Y(item->row));
    }
    pills->count = 0;
}

/** @brief Pose l'image dessinée sur une autre (voir menu_pills.h). */
void ft_menu_pills_copy(const FtMenuPills *pills, int height, uint8_t *destination, int destination_pitch)
{
    int y;
    int x;

    if (height > pills->height) {
        height = pills->height;
    }
    ft_render_mark_interface_pixels(destination, destination_pitch, pills->surface, pills->pitch, pills->pitch, height);
    for (y = 0; y < height; ++y) {
        const uint8_t *source_row = pills->pixels + (size_t)y * (size_t)pills->pitch;
        const uint8_t *surface_row = pills->surface + (size_t)y * (size_t)pills->pitch;
        uint8_t *destination_row = destination + (ptrdiff_t)y * destination_pitch;

        for (x = 0; x < pills->pitch; ++x) {
            if (surface_row[x] != 0) {
                destination_row[x] = source_row[x];
            }
        }
    }
}
