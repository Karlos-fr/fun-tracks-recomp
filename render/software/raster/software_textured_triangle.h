/**
 * @file software_textured_triangle.h
 * @brief Triangle texturé du rastériseur et son état.
 */
#ifndef FUNTRACKS_SOFTWARE_TEXTURED_TRIANGLE_H
#define FUNTRACKS_SOFTWARE_TEXTURED_TRIANGLE_H

#include "game/base_types.h"
#include "render/software/raster/software_rasterizer_buffers.h"


/*
 * État du triangle en cours, dans la zone non initialisée des modules assembleur (étiquettes
 * publiques là-bas). Les sommets sont des couples (x, y) en virgule fixe 16.16, x aux indices
 * impairs 1, 3, 5 du tableau de sommets.
 */
/** Plus grande abscisse des trois sommets. Origine : 0x005C4324. */
extern int32_t g_raster_triangle_max_x;
/** Plus petite abscisse des trois sommets. Origine : 0x005C42B0. */
extern int32_t g_raster_triangle_min_x;
/**
 * Indices (1, 3 ou 5) des sommets a (le plus haut), b (celui du milieu) et c (le plus bas).
 * Bizarrerie d'origine : le mot de g_raster_triangle_a_index sert aussi de base à la table
 * des sauts de fin de ligne (g_raster_span_tail_jump_0..3, indices -4 à -1).
 * Origine : 0x005C4300, 0x005C4320 et 0x005C42E4.
 */
extern int32_t g_raster_triangle_a_index;
/** Indice du sommet du milieu. */
extern int32_t g_raster_triangle_b_index;
/** Indice du sommet du bas. */
extern int32_t g_raster_triangle_c_index;
/**
 * Paramètres d'un parcours d'arête : x0, y0, x1, y1, puis u0, v0, u1, v1 pour une arête
 * texturée. Origine : 0x005C42C0.
 */
extern int32_t g_raster_edge_input[8];
/** Destination du tracé gardée entre les deux moitiés du triangle. Origine : 0x005C42E0. */
extern int32_t g_raster_span_saved_destination;
/** Adresse du tampon d'image du rasteriseur. */
extern int32_t g_raster_framebuffer;
/**
 * Triangle texturé en cours, dans l'espace de travail des noyaux (données du module assembleur) :
 * sommets a, b, c (a en haut), coordonnées de texture sur 14 bits multipliées par 4, texture, et
 * largeur signée du triangle à la ligne du sommet du milieu (calculée par le noyau de préparation).
 */
extern int32_t g_raster_triangle_a_x;
/** Y du sommet du haut (16.16). */
extern int32_t g_raster_triangle_a_y;
/** X du sommet du milieu (16.16). */
extern int32_t g_raster_triangle_b_x;
/** Y du sommet du milieu (16.16). */
extern int32_t g_raster_triangle_b_y;
/** X du sommet du bas (16.16). */
extern int32_t g_raster_triangle_c_x;
/** Y du sommet du bas (16.16). */
extern int32_t g_raster_triangle_c_y;
/** U de texture du sommet du haut. */
extern int32_t g_raster_triangle_a_u;
/** V de texture du sommet du haut. */
extern int32_t g_raster_triangle_a_v;
/** U de texture du sommet du milieu. */
extern int32_t g_raster_triangle_b_u;
/** V de texture du sommet du milieu. */
extern int32_t g_raster_triangle_b_v;
/** U de texture du sommet du bas. */
extern int32_t g_raster_triangle_c_u;
/** V de texture du sommet du bas. */
extern int32_t g_raster_triangle_c_v;
/** Texture du triangle en cours. */
extern int32_t g_raster_triangle_texture;
/** Largeur de la ligne du sommet du milieu. */
extern int32_t g_raster_triangle_middle_span;

/*
 * Noyaux à convention par registres du module assembleur 0x005D7000. Les parcours d'arête
 * lisent g_raster_edge_input (ESI) et remplissent un tampon d'arête (EBX).
 */
/** Calcule les pas de texture du triangle et g_raster_triangle_middle_span. Origine : 0x005D7000. */
extern void ft_raster_prepare_textured_triangle(void);
/** Parcourt une arête texturée (x, u, v par ligne), sans découpe. Origine : 0x005D7200. */
extern void ft_raster_walk_textured_edge(void);
/** Parcourt une arête simple (x par ligne), sans découpe. Origine : 0x005D7240. */
extern void ft_raster_walk_plain_edge(void);
/** Parcourt une arête texturée découpée au rectangle de rendu. Origine : 0x005D7270. */
extern void ft_raster_walk_textured_edge_clipped(void);
/** Parcourt une arête simple découpée au rectangle de rendu. Origine : 0x005D7380. */
extern void ft_raster_walk_plain_edge_clipped(void);
/** Trace les lignes d'un demi-triangle texturé, de droite à gauche (ABI registres). */
extern void ft_raster_draw_textured_spans(void);

/** Alloue les zones de travail du second chemin du rastériseur. */
void ft_raster_initialize_textured_triangle_edge_rows(void);
/**
 * @brief Trace un triangle texturé : tri, découpe puis noyaux des deux demi-triangles.
 * @param vertex Sommets (x, y) en [0..5], table des coordonnées de texture en [7], texture en [8].
 */
void ft_raster_rasterize_textured_triangle(int32_t *vertex);

#endif
