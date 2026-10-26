/**
 * @file software_rasterizer_buffers.h
 * @brief Zones de travail du rastériseur et sauts du noyau de ligne texturée.
 */
#ifndef FUNTRACKS_SOFTWARE_RASTERIZER_BUFFERS_H
#define FUNTRACKS_SOFTWARE_RASTERIZER_BUFFERS_H
#include "game/base_types.h"
/*
 * Sauts du noyau de ligne texturée (0x00454678) : fin de ligne selon les 0 à 3 pixels restants
 * (lus par [index*4 + g_raster_triangle_a_index], index -4 à -1), et entrée de la boucle par
 * 4 pixels selon l'alignement de la destination : adresses d'étiquettes du module assembleur.
 * Origine : 0x005C42F0 à 0x005C431C.
 */
/** Fin de ligne, 0 pixel restant. */
extern const void *g_raster_span_tail_jump_0;
/** Fin de ligne, 1 pixel restant. */
extern const void *g_raster_span_tail_jump_1;
/** Fin de ligne, 2 pixels restants. */
extern const void *g_raster_span_tail_jump_2;
/** Fin de ligne, 3 pixels restants. */
extern const void *g_raster_span_tail_jump_3;
/** Entrée de la boucle, destination alignée. */
extern const void *g_raster_span_head_jump_0;
/** Entrée de la boucle, destination décalée de 1. */
extern const void *g_raster_span_head_jump_1;
/** Entrée de la boucle, destination décalée de 2. */
extern const void *g_raster_span_head_jump_2;
/** Entrée de la boucle, destination décalée de 3. */
extern const void *g_raster_span_head_jump_3;
/**
 * Tampons d'arête des noyaux de triangle texturé : abscisse seule par ligne (2408 octets : en-tête
 * de 8 octets et 600 lignes de 4) et abscisse avec coordonnées de texture (7208 octets : 600 lignes
 * de 12). Origine : 0x005C42E8 et 0x005C42EC.
 */
extern uint8_t *g_raster_plain_edge_rows;
/** Zone des bords des triangles texturés (7 208 octets). */
extern uint8_t *g_raster_textured_edge_rows;
#endif
