/**
 * @file menu_canvas.c
 * @brief Recomp (docs/MENU_PLAN.md) : image des menus plus haute en 3D (voir menu_canvas.h).
 *
 * Origine : aucune ; ajout de la recomp.
 */
#include "game/application/menu_canvas.h"

#include <stdlib.h>
#include <string.h>

#include "render/software/graphics_dispatch.h"

/** Octets d'une image des menus à la taille haute (plus une ligne de marge, comme les 64 321
 *  octets alloués par le jeu pour 64 000). */
#define CANVAS_BYTES (FT_MENU_CANVAS_WIDTH * (FT_MENU_CANVAS_BAND_HEIGHT + 2 * FT_MENU_CANVAS_MARGIN + 1))

/** Non nul : image haute affichée (moteur 3D). */
static int s_is_tall;

/** @brief Alloue une image des menus à la taille haute (voir menu_canvas.h). */
uint8_t *ft_menu_canvas_allocate(void)
{
    uint8_t *canvas = (uint8_t *)calloc(1, CANVAS_BYTES);

    return canvas != NULL ? canvas + FT_MENU_CANVAS_MARGIN * FT_MENU_CANVAS_WIDTH : NULL;
}

/** @brief Libère une image des menus (voir menu_canvas.h). */
void ft_menu_canvas_free(uint8_t *band)
{
    if (band != NULL) {
        free(band - FT_MENU_CANVAS_MARGIN * FT_MENU_CANVAS_WIDTH);
    }
}

/** @brief Choisit la taille de l'image affichée (voir menu_canvas.h). */
void ft_menu_canvas_set_tall(int is_tall)
{
    if ((is_tall != 0) == s_is_tall) {
        return;
    }
    s_is_tall = is_tall != 0;
    /* L'affichage prend la nouvelle hauteur (surfaces recréées, palette gardée par le rendu). */
    g_graphics_height = ft_menu_canvas_height();
    ft_render_reinitialize_graphics_backend();
}

/** @brief Revient à l'image du jeu sans recréer l'affichage (voir menu_canvas.h). */
void ft_menu_canvas_reset(void)
{
    s_is_tall = 0;
}

/** @brief Marge en service (voir menu_canvas.h). */
int32_t ft_menu_canvas_margin(void)
{
    return s_is_tall ? FT_MENU_CANVAS_MARGIN : 0;
}

/** @brief Hauteur de l'image affichée (voir menu_canvas.h). */
int32_t ft_menu_canvas_height(void)
{
    return FT_MENU_CANVAS_BAND_HEIGHT + 2 * ft_menu_canvas_margin();
}

/** @brief Efface une image des menus dans toute sa hauteur (voir menu_canvas.h). */
void ft_menu_canvas_clear(uint8_t *band)
{
    memset(band - FT_MENU_CANVAS_MARGIN * FT_MENU_CANVAS_WIDTH, 0,
           FT_MENU_CANVAS_WIDTH * (FT_MENU_CANVAS_BAND_HEIGHT + 2 * FT_MENU_CANVAS_MARGIN));
}

/** @brief Ordonnée d'une ligne de la bande dans l'image affichée (voir menu_canvas.h). */
int32_t ft_menu_canvas_image_y(int32_t band_y)
{
    return band_y + ft_menu_canvas_margin();
}

/** @brief Début de l'image affichée (voir menu_canvas.h). */
uint8_t *ft_menu_canvas_top(uint8_t *band)
{
    return band - ft_menu_canvas_margin() * FT_MENU_CANVAS_WIDTH;
}
