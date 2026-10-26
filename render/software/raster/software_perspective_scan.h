/**
 * @file software_perspective_scan.h
 * @brief Lignes des triangles texturés avec perspective (commandes de type 20 et 21), en C.
 *
 * Origine : FUN_WIN.EXE 0x0045390C-0x00454676 (`ft_raster_prepare_fpu_triangle_scan` et ses
 * lignes) et 0x00453D64 (`ft_raster_initialize_triangle_scan`, tables). Le noyau lit la zone de
 * travail g_raster_triangle_scan_workspace remplie par software_triangle_rasterizer.c.
 */
#ifndef FUNTRACKS_SOFTWARE_PERSPECTIVE_SCAN_H
#define FUNTRACKS_SOFTWARE_PERSPECTIVE_SCAN_H

#include <stdint.h>

#include "render/software/ft_render_flat.h"

/** Image, découpe et textures du triangle en cours (posés avant la préparation du triangle). */
typedef struct FtPerspectiveScanTarget {
    FtRenderFlatTarget image;   /**< Image et rectangle de découpe. */
    const uint8_t *texture_page; /**< Page de texture (256 × 256). */
    const uint8_t *blend_table;  /**< Table de mélange (type 21), ou NULL. */
} FtPerspectiveScanTarget;

/** Cible du triangle en cours, lue par ft_raster_scan_perspective_rows. */
extern FtPerspectiveScanTarget g_raster_perspective_target;

/**
 * Trace les lignes d'une moitié de triangle préparée dans la zone de travail (0x0045390C).
 * Les calculs suivent ceux du coprocesseur réglé en simple précision par l'original.
 */
void ft_raster_scan_perspective_rows(void);

#endif
