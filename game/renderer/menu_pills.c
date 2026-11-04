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
#include "render/ft_render_scene.h"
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

    /* Menus tracés par la carte graphique (pack de textures) : rectangle plein au-dessus de la capsule HD. */
    if (width > 0 && height > 0 && left >= 0 && top >= 0 &&
        ft_render_takes_menu_sprite(pills->pixels, pills->pitch)) {
        FtRenderSceneSprite sprite;
        int corner;

        memset(&sprite, 0, sizeof(sprite));
        sprite.image = -1;
        sprite.color = color;
        for (corner = 0; corner < 4; ++corner) {
            sprite.x[corner] = (float)((corner & 1) ? width : 0);
            sprite.y[corner] = (float)((corner >> 1) ? height : 0);
        }
        sprite.clip.right = width - 1;
        sprite.clip.bottom = height - 1;
        ft_render_add_menu_sprite(&sprite, pills->pixels + (size_t)top * (size_t)pills->pitch + (size_t)left,
                                  pills->pitch);
        return;
    }

    for (y = top; y < top + height; ++y) {
        for (x = left; x < left + width; ++x) {
            if (x >= 0 && x < pills->pitch && y >= 0 && y < pills->height) {
                pills->pixels[(size_t)y * (size_t)pills->pitch + (size_t)x] = color;
            }
        }
    }
}

/**
 * @brief Couleurs d'une capsule de valeur lues dans une image : le fond au milieu, puis en remontant le
 *        liseré clair et le trait sombre de son bord.
 * @param pixels Image.
 * @param pitch Octets d'une ligne de l'image.
 * @param height Hauteur de l'image.
 * @param middle Ligne du milieu de la capsule.
 * @param column Colonne lue.
 * @param fill Reçoit le fond.
 * @param light Reçoit le liseré clair.
 * @param dark Reçoit le trait sombre.
 * @return Non nul si la capsule est dans l'image (bord trouvé).
 */
static int read_pill_colors(const uint8_t *pixels, int pitch, int height, int middle, int column, uint8_t *fill,
                            uint8_t *light, uint8_t *dark)
{
    int y;

    if (middle < 0 || middle >= height || column < 0 || column >= pitch) {
        return 0;
    }
    *fill = pixels[(size_t)middle * (size_t)pitch + (size_t)column];
    *light = 0;
    *dark = 0;
    for (y = middle - FT_MENU_PILL_ROW_HEIGHT < 0 ? 0 : middle - FT_MENU_PILL_ROW_HEIGHT; y < middle; ++y) {
        uint8_t color = pixels[(size_t)y * (size_t)pitch + (size_t)column];

        if (*light == 0) {
            *light = color;
        } else if (color != *light) {
            *dark = color;
            return *dark != 0;
        }
    }
    return 0;
}

/** Largeur en pixels de l'image où est tracée la capsule d'échantillon (sample_pill_colors). */
#define PILL_SAMPLE_WIDTH 96

/**
 * @brief Couleurs d'une capsule de valeur quand la capsule n'est pas dans l'image (tracée par la carte
 *        graphique avec un pack de textures) : lues sur une capsule d'échantillon, tracée par le jeu dans
 *        une petite image à part, sous une autre capsule comme dans une page (le bord lu est celui qu'elles
 *        partagent).
 * @param fill Reçoit le fond.
 * @param light Reçoit le liseré clair.
 * @param dark Reçoit le trait sombre.
 * @return Non nul si les couleurs sont lues.
 */
static int sample_pill_colors(uint8_t *fill, uint8_t *light, uint8_t *dark)
{
    static uint8_t sample[PILL_SAMPLE_WIDTH * FT_MENU_PILL_ROW_HEIGHT * 4];

    memset(sample, 0, sizeof(sample));
    ft_gfx_reset_region_node_chain();
    ft_gfx_append_region_node(FT_MENU_PILL_MARGIN, 0, 32, 0, 1);
    ft_gfx_append_region_node(FT_MENU_PILL_MARGIN, 1, 32, 0, 1);
    ft_gfx_render_region_node_chain_to_buffer(sample, PILL_SAMPLE_WIDTH);
    ft_gfx_reset_region_node_chain();
    return read_pill_colors(sample, PILL_SAMPLE_WIDTH, FT_MENU_PILL_ROW_HEIGHT * 4, FT_MENU_PILL_TEXT_Y(1) + 7,
                            FT_MENU_PILL_MARGIN + 16, fill, light, dark);
}

/**
 * @brief Dessine la barre d'un curseur sur sa capsule déjà tracée, dans les couleurs de son bord (lues
 *        sur la capsule, ou sur une capsule d'échantillon si elle est tracée par la carte graphique) :
 *        rainure sombre, part remplie claire jusqu'au repère, repère clair cerclé de sombre.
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

    /* Capsule d'échantillon seulement si les capsules sont tracées par la carte graphique : sans pack, le
     * curseur reste comme avant (absent là où son bord ne se lit pas). */
    if (!read_pill_colors(pills->pixels, pills->pitch, pills->height, middle, column, &fill, &light, &dark) &&
        !(ft_render_takes_menu_sprite(pills->pixels, pills->pitch) && sample_pill_colors(&fill, &light, &dark))) {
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
