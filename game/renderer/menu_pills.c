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
    pills->slider_count = 0;
    memset(pixels, 0, (size_t)pitch * (size_t)height);
    /* Menus tracés par la carte graphique (docs/TEXTURE_PACKS_PLAN.md) : image suivie, sprites effacés. */
    ft_render_track_menu_image(pixels, pitch, height);
    ft_render_drop_menu_sprites(pixels, pitch, pitch, height);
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

/** @brief Ajoute un curseur sur une capsule de valeur (voir menu_pills.h). */
int ft_menu_pills_add_slider(FtMenuPills *pills, const char *text, int font, int x, int row, int position,
                             int position_count)
{
    int text_width = ft_menu_pill_text_width(text, font);
    int width = FT_MENU_PILL_SLIDER_WIDTH + FT_MENU_PILL_SLIDER_GAP + text_width;
    FtMenuPillSlider *slider;
    FtMenuPillText *item;

    if (pills->count >= FT_MENU_PILL_TEXT_MAX || position_count < 2) {
        return width;
    }
    slider = &pills->sliders[pills->slider_count++];
    slider->x = x;
    slider->row = row;
    slider->position = position;
    slider->position_count = position_count;
    slider->is_grey = font == FT_MENU_PILL_FONT_VALUE_GREY;
    item = &pills->texts[pills->count++];
    snprintf(item->text, sizeof(item->text), "%s", text);
    item->font = font;
    item->x = x + FT_MENU_PILL_SLIDER_WIDTH + FT_MENU_PILL_SLIDER_GAP;
    item->row = row;
    ft_gfx_append_region_node(x - FT_MENU_PILL_MARGIN, row, width, 0, 1);
    return width;
}

/**
 * @brief Remplit un rectangle de l'image d'une couleur, coupé à ses bords.
 * @param pills Image.
 * @param left Bord gauche.
 * @param top Bord haut.
 * @param width Largeur.
 * @param height Hauteur.
 * @param color Couleur de la palette.
 */
static void fill_rect(FtMenuPills *pills, int left, int top, int width, int height, uint8_t color)
{
    int y;
    int x;

    for (y = top; y < top + height; ++y) {
        for (x = left; x < left + width; ++x) {
            if (x >= 0 && x < pills->pitch && y >= 0 && y < pills->height) {
                pills->pixels[(size_t)y * (size_t)pills->pitch + (size_t)x] = color;
            }
        }
    }
}

/**
 * @brief Dessine la barre d'un curseur sur sa capsule déjà tracée, dans les couleurs de son bord
 *        (lues sur la capsule : le fond au milieu, puis en remontant le liseré clair et le trait
 *        sombre) : rainure sombre, part remplie claire jusqu'au repère, repère clair cerclé de sombre.
 * @param pills Image, capsules tracées.
 * @param slider Curseur.
 */
static void draw_slider(FtMenuPills *pills, const FtMenuPillSlider *slider)
{
    int middle = FT_MENU_PILL_TEXT_Y(slider->row) + 7;
    int column = slider->x + FT_MENU_PILL_SLIDER_WIDTH / 2;
    int knob = slider->x + 2 + slider->position * (FT_MENU_PILL_SLIDER_WIDTH - 5) / (slider->position_count - 1);
    uint8_t fill;
    uint8_t light;
    uint8_t dark;
    int y;

    if (middle < 0 || middle >= pills->height || column < 0 || column >= pills->pitch) {
        return;
    }
    fill = pills->pixels[(size_t)middle * (size_t)pills->pitch + (size_t)column];
    light = 0;
    dark = 0;
    /* Bord de la capsule, de haut en bas : liseré clair puis trait sombre. */
    for (y = middle - FT_MENU_PILL_ROW_HEIGHT < 0 ? 0 : middle - FT_MENU_PILL_ROW_HEIGHT; y < middle; ++y) {
        uint8_t color = pills->pixels[(size_t)y * (size_t)pills->pitch + (size_t)column];

        if (light == 0) {
            light = color;
        } else if (color != light) {
            dark = color;
            break;
        }
    }
    if (light == 0 || dark == 0) {
        return;
    }
    fill_rect(pills, slider->x, middle - 2, FT_MENU_PILL_SLIDER_WIDTH, 4, dark);
    if (!slider->is_grey) {
        fill_rect(pills, slider->x + 1, middle - 1, knob - slider->x - 1, 2, light);
    }
    fill_rect(pills, knob - 3, middle - 5, 7, 10, dark);
    fill_rect(pills, knob - 2, middle - 4, 5, 8, slider->is_grey ? fill : light);
}

/** @brief Dessine les capsules, les curseurs puis les textes (voir menu_pills.h). */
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
    for (index = 0; index < pills->slider_count; ++index) {
        draw_slider(pills, &pills->sliders[index]);
    }
    pills->slider_count = 0;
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
    ft_render_copy_menu_sprites(pills->pixels, pills->pitch, pills->pitch, height, destination, destination_pitch);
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
