/**
 * @file menu_canvas.c
 * @brief Recomp (docs/MENU_PLAN.md) : image des menus plus grande en 3D (voir menu_canvas.h).
 *
 * Origine : aucune ; ajout de la recomp.
 */
#include "game/application/menu_canvas.h"

#include <stdlib.h>
#include <string.h>

#include "game/data/global_data_links.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "render/ft_render.h"
#include "render/software/graphics_dispatch.h"

/** Largeur et hauteur de la grande image. */
#define TALL_WIDTH (FT_MENU_CANVAS_BAND_WIDTH + 2 * FT_MENU_CANVAS_MARGIN_X)
#define TALL_HEIGHT (FT_MENU_CANVAS_BAND_HEIGHT + 2 * FT_MENU_CANVAS_MARGIN)
/** Octets d'une image (plus une ligne de marge, comme les 64 321 octets alloués par le jeu). */
#define CANVAS_BYTES (TALL_WIDTH * (TALL_HEIGHT + 1))
/** Images des menus suivies (image affichée et image des pages). */
#define MAX_CANVASES 2

/** Une image : son bloc alloué et le pointeur du jeu sur sa bande. */
typedef struct MenuCanvas {
    uint8_t *base;
    uint8_t **owner;
} MenuCanvas;

static MenuCanvas s_canvases[MAX_CANVASES];
/** Non nul : grande image affichée (moteur 3D). */
static int s_is_tall;

/**
 * @brief Début de la bande d'un bloc dans la taille en service.
 * @param base Bloc alloué.
 * @return Premier pixel de la bande.
 */
static uint8_t *band_of(uint8_t *base)
{
    return base + ft_menu_canvas_margin() * ft_menu_canvas_pitch() + ft_menu_canvas_margin_x();
}

/** @brief Alloue une image des menus (voir menu_canvas.h). */
void ft_menu_canvas_allocate(uint8_t **owner)
{
    int index;

    for (index = 0; index < MAX_CANVASES; ++index) {
        if (s_canvases[index].base == NULL) {
            s_canvases[index].base = (uint8_t *)calloc(1, CANVAS_BYTES);
            s_canvases[index].owner = owner;
            *owner = s_canvases[index].base != NULL ? band_of(s_canvases[index].base) : NULL;
            return;
        }
    }
    *owner = NULL;
}

/** @brief Libère une image des menus (voir menu_canvas.h). */
void ft_menu_canvas_free(uint8_t **owner)
{
    int index;

    for (index = 0; index < MAX_CANVASES; ++index) {
        if (s_canvases[index].owner == owner && s_canvases[index].base != NULL) {
            free(s_canvases[index].base);
            s_canvases[index].base = NULL;
            s_canvases[index].owner = NULL;
        }
    }
    *owner = NULL;
}

/**
 * @brief Change de taille : bandes replacées (pointeurs du jeu suivis) et images effacées.
 * @param is_tall Non nul pour la grande image.
 */
static void resize(int is_tall)
{
    int index;

    s_is_tall = is_tall;
    for (index = 0; index < MAX_CANVASES; ++index) {
        if (s_canvases[index].base != NULL) {
            memset(s_canvases[index].base, 0, CANVAS_BYTES);
            *s_canvases[index].owner = band_of(s_canvases[index].base);
        }
    }
}

/** @brief Choisit la taille de l'image affichée (voir menu_canvas.h). */
void ft_menu_canvas_set_tall(int is_tall)
{
    unsigned char palette[3 * 256];

    if ((is_tall != 0) == s_is_tall) {
        return;
    }
    resize(is_tall != 0);
    /* La page est redessinée dans l'image replacée ; l'affichage prend la nouvelle taille (surfaces
     * recréées). Le rendu remet alors sa palette à zéro (noir et blanc) : celle des menus est gardée et
     * remise, sinon le retour d'une course aux menus restait en noir et blanc. */
    g_menu_needs_redraw = 1;
    g_graphics_width = ft_menu_canvas_pitch();
    g_graphics_height = ft_menu_canvas_height();
    ft_render_get_palette(palette);
    ft_render_reinitialize_graphics_backend();
    ft_render_set_palette(palette);
}

/** @brief Revient à l'image du jeu sans recréer l'affichage (voir menu_canvas.h). */
void ft_menu_canvas_reset(void)
{
    if (s_is_tall) {
        resize(0);
    }
}

/** @brief Marge en service en haut et en bas (voir menu_canvas.h). */
int32_t ft_menu_canvas_margin(void)
{
    return s_is_tall ? FT_MENU_CANVAS_MARGIN : 0;
}

/** @brief Marge en service à gauche et à droite (voir menu_canvas.h). */
int32_t ft_menu_canvas_margin_x(void)
{
    return s_is_tall ? FT_MENU_CANVAS_MARGIN_X : 0;
}

/** @brief Octets d'une ligne des images des menus (voir menu_canvas.h). */
int32_t ft_menu_canvas_pitch(void)
{
    return FT_MENU_CANVAS_BAND_WIDTH + 2 * ft_menu_canvas_margin_x();
}

/** @brief Hauteur de l'image affichée (voir menu_canvas.h). */
int32_t ft_menu_canvas_height(void)
{
    return FT_MENU_CANVAS_BAND_HEIGHT + 2 * ft_menu_canvas_margin();
}

/** @brief Efface une image des menus en entier (voir menu_canvas.h). */
void ft_menu_canvas_clear(uint8_t *band)
{
    memset(ft_menu_canvas_top(band), 0, (size_t)ft_menu_canvas_pitch() * (size_t)ft_menu_canvas_height());
    /* Recomp : menus tracés par la carte graphique (docs/TEXTURE_PACKS_PLAN.md) : l'image est suivie, et
     * ses sprites en attente sont effacés avec elle. */
    ft_render_track_menu_image(ft_menu_canvas_top(band), ft_menu_canvas_pitch(), ft_menu_canvas_height());
    ft_render_drop_menu_sprites(ft_menu_canvas_top(band), ft_menu_canvas_pitch(), ft_menu_canvas_pitch(),
                                ft_menu_canvas_height());
}

/** @brief Coin haut gauche de l'image affichée (voir menu_canvas.h). */
uint8_t *ft_menu_canvas_top(uint8_t *band)
{
    return band - ft_menu_canvas_margin() * ft_menu_canvas_pitch() - ft_menu_canvas_margin_x();
}

/** @brief Ordonnée d'une ligne de la bande dans l'image affichée (voir menu_canvas.h). */
int32_t ft_menu_canvas_image_y(int32_t band_y)
{
    return band_y + ft_menu_canvas_margin();
}

/** @brief Recopie une image de 320 × 200 dans une bande (voir menu_canvas.h). */
void ft_menu_canvas_copy_band(uint8_t *band, const uint8_t *source)
{
    int32_t row;

    for (row = 0; row < FT_MENU_CANVAS_BAND_HEIGHT; ++row) {
        memcpy(band + row * ft_menu_canvas_pitch(), source + row * FT_MENU_CANVAS_BAND_WIDTH,
               FT_MENU_CANVAS_BAND_WIDTH);
    }
}
