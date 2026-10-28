/**
 * @file ft_render_webgpu_sprites.h
 * @brief Interface du jeu tracée par WebGPU en mode 3D : les sprites (textes, compteurs, jauges,
 * cadres) que le jeu copie après le décor, posés sur la scène 3D.
 *
 * Origine : FUN_WIN.EXE 0x00465CE5 (noyau de copie d'un sprite) et 0x00468DA0 (sprite tourné).
 * Le noyau écrit table[texel × 256 + pixel à l'écran] : la carte graphique ne lit pas l'écran,
 * chaque ligne de la table est donc ajustée en une couleur c et une transparence a
 * (ft_render_webgpu_fit_blend_row), puis posée en c + (1 - a) × écran, comme les faces
 * translucides du décor.
 */
#ifndef FT_RENDER_WEBGPU_SPRITES_H
#define FT_RENDER_WEBGPU_SPRITES_H

#include <webgpu/webgpu.h>

#include "render/ft_render_webgpu_scene.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Prépare le tracé des sprites (pipeline, pages, tables).
 * @param device Périphérique WebGPU.
 * @param queue File de commandes.
 * @param color_format Format de la surface de la fenêtre.
 * @return 1 en cas de succès, 0 sinon.
 */
int ft_render_webgpu_sprites_create(WGPUDevice device, WGPUQueue queue, WGPUTextureFormat color_format);

/** @brief Libère le pipeline, les pages et les tables. */
void ft_render_webgpu_sprites_destroy(void);

/**
 * @brief Trace les sprites d'interface de l'image (ft_render_scene) par-dessus la surface.
 * @param encoder Encodeur de commandes de l'image.
 * @param color_view Image de la surface, déjà remplie (son contenu est gardé).
 * @param surface_width Largeur de la surface en pixels.
 * @param surface_height Hauteur de la surface en pixels.
 * @param area Zone d'affichage de l'image du jeu.
 * @param palette Palette courante, 256 mots 0xAARRGGBB.
 * @param wide_image_width Largeur de l'image élargie de l'interface (écran large : elle couvre
 *        wide_x à wide_x + wide_width, et chaque sprite y est décalé selon son accroche), ou la
 *        largeur de l'image du jeu.
 */
void ft_render_webgpu_sprites_draw(WGPUCommandEncoder encoder, WGPUTextureView color_view,
                                   int surface_width, int surface_height,
                                   const FtRenderDisplayArea *area, const uint32_t *palette,
                                   int wide_image_width);

/**
 * @brief Oublie les pages et tables tirées d'une zone libérée ; leurs places resservent.
 * @param resource Numéro de la zone (ft_render_resources.h), ou -1 pour tout oublier.
 */
void ft_render_webgpu_sprites_forget_resource(int resource);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_WEBGPU_SPRITES_H */
