#ifndef FUNTRACKS_SOFTWARE_RASTERIZER_BUFFERS_H
#define FUNTRACKS_SOFTWARE_RASTERIZER_BUFFERS_H
#include "game/base_types.h"
/*
 * Sauts du noyau de ligne texturée (0x00454678) : fin de ligne selon les 0 à 3 pixels restants
 * (lus par [index*4 + g_raster_triangle_a_index], index -4 à -1), et entrée de la boucle par
 * 4 pixels selon l'alignement de la destination : adresses d'étiquettes du module assembleur.
 * Origine : 0x005C42F0 à 0x005C431C.
 */
extern const void *g_raster_span_tail_jump_0;
extern const void *g_raster_span_tail_jump_1;
extern const void *g_raster_span_tail_jump_2;
extern const void *g_raster_span_tail_jump_3;
extern const void *g_raster_span_head_jump_0;
extern const void *g_raster_span_head_jump_1;
extern const void *g_raster_span_head_jump_2;
extern const void *g_raster_span_head_jump_3;
/** 1 une fois les deux tampons d'arête alloués (données du module assembleur). */
extern int32_t g_raster_edge_rows_allocated;
/**
 * Tampons d'arête des noyaux de triangle texturé : abscisse seule par ligne (2408 octets : en-tête
 * de 8 octets et 600 lignes de 4) et abscisse avec coordonnées de texture (7208 octets : 600 lignes
 * de 12). Origine : 0x005C42E8 et 0x005C42EC.
 */
extern uint8_t *g_raster_plain_edge_rows;
extern uint8_t *g_raster_textured_edge_rows;
#endif
