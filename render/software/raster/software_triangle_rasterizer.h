#ifndef FUNTRACKS_SOFTWARE_TRIANGLE_RASTERIZER_H
#define FUNTRACKS_SOFTWARE_TRIANGLE_RASTERIZER_H

#include "game/base_types.h"
#include "platform/engine/directinput_backend.h"
#include "render/software/raster/software_rasterizer_buffers.h"
#include "render/software/raster/software_triangle_rasterization.h"

/** Triangle remis au rasteriseur logiciel (enregistrement d'origine, au moins 72 octets). */
typedef struct FtSoftwareTrianglePrimitive {
    int32_t type;                      /**< 21 : le mot workspace_word_b8 est aussi publié. */
    int32_t workspace_word_b4;         /**< Recopié dans l'espace de travail du balayage (+0xB4). */
    unsigned char vertex_and_mapping_data[60];
    int32_t workspace_word_b8;         /**< Recopié (+0xB8) pour un triangle de type 21. */
} FtSoftwareTrianglePrimitive;

/** Constante de .rdata du rasteriseur : 1.0f, puis un mot nul. */
typedef struct FtRasterUnitConstant {
    float one;
    float zero;
} FtRasterUnitConstant;


void ft_raster_prepare_software_triangle_edges(void);
void ft_raster_sort_software_triangle_vertices(const FtSoftwareTrianglePrimitive *primitive);
void ft_raster_prepare_software_triangle_scan_conversion(void);
void ft_raster_rasterize_software_triangle(const FtSoftwareTrianglePrimitive *primitive);

/* Existing second-span word; storage stays in the previous-span block. */
void ft_raster_prepare_fpu_triangle_scan(void);

#endif
