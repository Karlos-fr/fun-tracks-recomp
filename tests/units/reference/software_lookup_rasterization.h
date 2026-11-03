/**
 * @file software_lookup_rasterization.h
 * @brief Rastériseur « lookup » : triangles échantillonnés par table.
 */
#ifndef FUNTRACKS_SOFTWARE_LOOKUP_RASTERIZATION_H
#define FUNTRACKS_SOFTWARE_LOOKUP_RASTERIZATION_H

#include "game/base_types.h"
#include <stdlib.h>
#include "tests/units/reference/software_sample_rasterization.h"

/**
 * Entrée des noyaux d'arête (lue par ESI) : extrémités d'une arête et valeurs d'échantillonnage
 * (A, B) de ses deux sommets, en virgule fixe.
 */
typedef struct FtRasterEdgeInput {
    int32_t x0;
    int32_t y0;
    int32_t x1;
    int32_t y1;
    int32_t a0;
    int32_t b0;
    int32_t a1;
    int32_t b1;
} FtRasterEdgeInput;

/** Entrée des noyaux d'arête du tracé découpé ; les deux derniers mots n'ont pas de lecteur connu. */
typedef struct FtRasterClippedEdgeInput {
    FtRasterEdgeInput edge;
    int32_t unread_tail[2];
} FtRasterClippedEdgeInput;

/** Position d'écriture du triangle en cours : ligne courante du tampon et abscisse minimale. */
typedef struct FtRasterSpanCursor {
    uint8_t *framebuffer_cursor;
    int32_t minimum_x;
} FtRasterSpanCursor;

/**
 * @brief Règle l'échantillonnage « lookup » à partir des écarts (0x0045CAC0).
 * @param first_delta Premier écart.
 * @param second_delta Second écart.
 * @param source Texture.
 * @param lookup_table Table de correspondance.
 */
void ft_render_configure_software_rasterizer_lookup_sampling(
    int32_t first_delta,
    int32_t second_delta,
    const uint8_t *source,
    const uint8_t *lookup_table);

/**
 * @brief Trace une ligne mélangée (0x0045CAE0).
 * @param destination Premier pixel.
 * @param pixel_count Nombre de pixels.
 * @param lookup_accumulator Accumulateur d'échantillonnage.
 * @param source_coordinate Coordonnée dans la texture.
 * @param blend_edge_state État de l'arête de mélange.
 */
void ft_render_draw_software_rasterizer_blended_span(
    uint8_t *destination,
    int32_t pixel_count,
    uint32_t lookup_accumulator,
    uint32_t source_coordinate,
    const struct FtRasterSampleEdgeEntry *blend_edge_state);

/**
 * @brief Trace une ligne échantillonnée par table (0x0045CB00).
 * @param destination Premier pixel.
 * @param pixel_count Nombre de pixels.
 * @param lookup_accumulator Accumulateur d'échantillonnage.
 * @param source_coordinate Coordonnée dans la texture.
 */
void ft_render_draw_software_rasterizer_lookup_span(
    uint8_t *destination,
    int32_t pixel_count,
    uint32_t lookup_accumulator,
    uint32_t source_coordinate);

/** Prépare les zones d'arêtes du rastériseur « lookup ». */
void ft_render_initialize_lookup_edge_buffers(void);

/** Noyau assembleur (arguments dans les registres) : réglage de l'échantillonnage « lookup ». */
extern void ft_raster_configure_lookup_sampling_kernel(void);

/**
 * @brief Noyau assembleur (arguments dans les registres) : ligne mélangée.
 * @param destination Premier pixel.
 * @param pixel_count Nombre de pixels.
 * @param lookup_accumulator Accumulateur d'échantillonnage.
 * @param source_coordinate Coordonnée dans la texture.
 * @param blend_edge_state État de l'arête de mélange.
 */
extern void ft_raster_draw_blended_span_kernel(
    uint8_t *destination,
    int32_t pixel_count,
    uint32_t lookup_accumulator,
    uint32_t source_coordinate,
    const struct FtRasterSampleEdgeEntry *blend_edge_state);

/**
 * @brief Noyau assembleur (arguments dans les registres) : ligne échantillonnée par table.
 * @param destination Premier pixel.
 * @param pixel_count Nombre de pixels.
 * @param lookup_accumulator Accumulateur d'échantillonnage.
 * @param source_coordinate Coordonnée dans la texture.
 */
extern void ft_raster_draw_lookup_span_kernel(
    uint8_t *destination,
    int32_t pixel_count,
    uint32_t lookup_accumulator,
    uint32_t source_coordinate);







typedef struct FtRasterLookupTriangle {
    uint32_t reserved_00;
    int32_t x0_04;
    int32_t y0_08;
    int32_t x1_0c;
    int32_t y1_10;
    int32_t x2_14;
    int32_t y2_18;
    int32_t sample0_a_1c;
    int32_t sample0_b_20;
    int32_t sample1_a_24;
    int32_t sample1_b_28;
    int32_t sample2_a_2c;
    int32_t sample2_b_30;
    const uint8_t *source_34;
    const uint8_t *lookup_38;
} FtRasterLookupTriangle;

/**
 * @brief Trace un triangle « lookup » qui déborde de la découpe (0x0045D2A0).
 * @param triangle Triangle.
 */

extern void __cdecl ft_render_rasterize_clipped_software_triangle_lookup(const FtRasterLookupTriangle *triangle);

/**
 * @brief Pente d'une arête en virgule fixe 8 bits (0x0045D8D0).
 * @param x0 Abscisse du premier point.
 * @param y0 Ordonnée du premier point.
 * @param x1 Abscisse du second point.
 * @param y1 Ordonnée du second point.
 * @return La pente ; pour une arête horizontale, la plus grande pente du signe de l'écart.
 */
extern int32_t __cdecl ft_render_compute_raster_edge_slope_q8(int32_t x0,int32_t y0,int32_t x1,int32_t y1);






/** X du sommet 1. */
extern int32_t g_raster_sample_vertex1_x;

/** Y du sommet 1. */
extern int32_t g_raster_sample_vertex1_y;

/** X du sommet 0. */
extern int32_t g_raster_sample_vertex0_x;

/** Y du sommet 2. */
extern int32_t g_raster_sample_vertex2_y;


/** Y du sommet 0. */
extern int32_t g_raster_sample_vertex0_y;

/** Valeur A du sommet 0. */
extern int32_t g_raster_sample_vertex0_a;

/** Valeur B du sommet 0. */
extern int32_t g_raster_sample_vertex0_b;

/** Valeur A du sommet 1. */
extern int32_t g_raster_sample_vertex1_a;

/** Valeur B du sommet 1. */
extern int32_t g_raster_sample_vertex1_b;

/** Valeur A du sommet 2. */
extern int32_t g_raster_sample_vertex2_a;

/** Valeur B du sommet 2. */
extern int32_t g_raster_sample_vertex2_b;

/** Pas de la valeur A par pixel. */
extern int32_t g_raster_sample_delta_a;

/** Pas de la valeur B par pixel. */
extern int32_t g_raster_sample_delta_b;


/** X du sommet 2. */
extern int32_t g_raster_sample_vertex2_x;









/**
 * @brief Trace un triangle « lookup » : tri des sommets, découpe au besoin, arêtes puis les deux demi-
 *        triangles.
 * @param triangle Triangle.
 */
void ft_render_rasterize_software_triangle_lookup(
    const FtRasterLookupTriangle *triangle);



/** Entrée des noyaux d'arête du tracé découpé. Origine : 0x0051AA00. */
extern FtRasterClippedEdgeInput g_render_lookup_clipped_edge_input;





/** Zones des arêtes haute, longue et basse (définies par le banc d'essai). */
extern uint8_t *g_render_lookup_upper_edge;
/** Zone de l'arête longue. */
extern uint8_t *g_render_lookup_long_edge;
/** Zone de l'arête basse. */
extern uint8_t *g_render_lookup_lower_edge;
/** Remis à zéro à la préparation des zones ; aucune routine ne le lit. */
extern int32_t g_render_lookup_cleared_word;

#endif /* FUNTRACKS_SOFTWARE_LOOKUP_RASTERIZATION_H */
