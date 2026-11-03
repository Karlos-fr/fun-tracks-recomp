/**
 * @file software_sample_rasterization.h
 * @brief Rastériseur échantillonné et ses noyaux assembleur.
 */
#ifndef FUNTRACKS_SOFTWARE_SAMPLE_RASTERIZATION_H
#define FUNTRACKS_SOFTWARE_SAMPLE_RASTERIZATION_H

#include "game/base_types.h"
#include <stdlib.h>
#include "render/software/renderer.h"
#include "render/software/resource_memory.h"

/* FtRasterSampleTriangle : render/software/renderer.h. */

/** Une ligne d'une arête : valeurs d'échantillonnage et abscisse à cette ligne (12 octets). */
typedef struct FtRasterSampleEdgeEntry {
    uint32_t sample;                /**< Mot bas : valeur d'échantillonnage en virgule fixe. */
    int32_t source_coordinate;      /**< Coordonnée dans l'image source (octet bas ajouté à sample). */
    int32_t x;                      /**< Abscisse de l'arête sur cette ligne. */
} FtRasterSampleEdgeEntry;

/** Une arête rendue ligne par ligne par les noyaux d'arête : première ligne, nombre de lignes, lignes. */
typedef struct FtRasterSampleEdgeBuffer {
    int32_t first_row;
    int32_t row_count;
    FtRasterSampleEdgeEntry rows[1]; /**< Tableau ouvert : jusqu'à 700 lignes (0x20D8 octets alloués). */
} FtRasterSampleEdgeBuffer;

/**
 * @brief Ligne d'un tampon d'arête.
 * @param buffer Tampon.
 * @param row Rang de la ligne.
 * @return La ligne.
 */
static __inline FtRasterSampleEdgeEntry *ft_raster_edge_entry(uint8_t *buffer, int32_t row)
{
    return ((FtRasterSampleEdgeBuffer *)buffer)->rows + row;
}

/** Prépare les zones d'arêtes du rastériseur échantillonné. */
void ft_render_initialize_sample_edge_buffers(void);
/** Noyau assembleur (arguments dans les registres) : réglage de l'échantillonnage. */
void ft_raster_configure_sampling_kernel(void);

/* Noyaux à registres : EDI destination, ESI nombre de pixels, ECX accumulateur, EBX coordonnée
 * source (et EAX état de l'arête pour le mélange). */
/**
 * @brief Noyau assembleur (EDI destination, ESI nombre de pixels, ECX accumulateur, EBX coordonnée source,
 *        EAX état de l'arête) : ligne échantillonnée mélangée.
 * @param destination Premier pixel.
 * @param pixel_count Nombre de pixels.
 * @param sampling_accumulator Accumulateur d'échantillonnage.
 * @param source_coordinate Coordonnée dans la texture.
 * @param blend_edge_state État de l'arête de mélange.
 */
extern void ft_raster_draw_blended_sample_span_kernel(
    uint8_t *destination,
    int32_t pixel_count,
    uint32_t sampling_accumulator,
    uint32_t source_coordinate,
    const FtRasterSampleEdgeEntry *blend_edge_state);
/**
 * @brief Noyau assembleur (EDI destination, ESI nombre de pixels, ECX accumulateur, EBX coordonnée source) :
 *        ligne échantillonnée.
 * @param destination Premier pixel.
 * @param pixel_count Nombre de pixels.
 * @param sampling_accumulator Accumulateur d'échantillonnage.
 * @param source_coordinate Coordonnée dans la texture.
 */
extern void ft_raster_draw_sample_span_kernel(
    uint8_t *destination,
    int32_t pixel_count,
    uint32_t sampling_accumulator,
    uint32_t source_coordinate);

/* Noyaux d'arête : EBX tampon de sortie, ESI état de l'arête (huit mots à partir de 0x0051AA28). */
/** Noyau assembleur (arguments dans les registres) : début d'un triangle échantillonné. */
extern void ft_raster_begin_sample_triangle_kernel(void);
/** Noyau assembleur (arguments dans les registres) : parcours d'une arête échantillonnée. */
extern void ft_raster_walk_sampled_edge_kernel(void);
/** Noyau assembleur (arguments dans les registres) : parcours d'une arête mélangée. */
extern void ft_raster_walk_blend_edge_kernel(void);
/** Noyau assembleur (arguments dans les registres) : parcours d'une arête échantillonnée découpée. */
extern void ft_raster_walk_clipped_sampled_edge_kernel(void);
/** Noyau assembleur (arguments dans les registres) : parcours d'une arête mélangée découpée. */
extern void ft_raster_walk_clipped_blend_edge_kernel(void);


/** 1 une fois les zones d'arêtes allouées. */
extern int32_t g_render_sample_edges_allocated;






#endif
