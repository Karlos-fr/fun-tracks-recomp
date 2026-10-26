/**
 * @file race_panel_sprites.h
 * @brief Images du tableau de bord de la course.
 */
#ifndef FUNTRACKS_RENDERER_RACE_PANEL_SPRITES_H
#define FUNTRACKS_RENDERER_RACE_PANEL_SPRITES_H

/* Images du tableau de bord de la course, tirées des images PIC chargées au démarrage. */

#include "game/base_types.h"
#include "render/software/sprite_descriptor.h"

/* Les pixels d'une image PIC suivent son en-tête et sa palette. */
#define FT_PIC_PIXELS_OFFSET 846

/** Image du rendu logiciel tirée du rectangle (x, y, width, height) d'une image PIC de pitch octets par
 * ligne, d'origine (origin_x, origin_y) en 1/256 de pixel. Met à jour handle, ou en crée une s'il est
 * nul ; rend la poignée. */
FtSoftwareRendererResourceHandle *ft_gfx_make_picture_sprite(const uint8_t *picture, int32_t pitch, int32_t x,
                                                             int32_t y, int32_t width, int32_t height,
                                                             int32_t origin_x, int32_t origin_y,
                                                             FtSoftwareRendererResourceHandle *handle);

/** Images, rectangles et positions du tableau de bord de la configuration de rendu de la course
 * (g_race_render_configuration_index : 0 petit écran, 1 normal, 2 haute résolution). */
void ft_gfx_select_race_panel_pictures(void);

/** Images du tableau de bord tirées de ses rectangles (g_race_resource_handles 0 à 16 et 29 à 48) :
 * créées, ou mises à jour si is_update (les quatorze premières gardent alors leur poignée). */
void ft_gfx_build_race_panel_sprites(int is_update);

#endif /* FUNTRACKS_RENDERER_RACE_PANEL_SPRITES_H */
