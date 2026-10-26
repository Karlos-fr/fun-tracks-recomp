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

/** Origine : 0x0047AEC0. */
extern const FtRasterUnitConstant g_raster_unit_constant;
extern unsigned char g_render_triangle_rasterizer_state[128];
/** Écarts du dernier triangle préparé : profondeur entre les sommets 2 et 3, hauteurs 1-2 et 2-3. Origine : 0x005C4328 à 0x005C4330. */
extern int32_t g_raster_scan_delta_z_23;
extern int32_t g_raster_scan_delta_y_12;
extern int32_t g_raster_scan_delta_y_23;
/* Existing second-span word; storage stays in the previous-span block. */
/* Interior words of the primary scan record; storage remains in its byte block. */
extern int32_t g_raster_clip_min_y_fixed;
extern int32_t g_raster_clip_max_y_fixed;
void ft_raster_prepare_fpu_triangle_scan(void);

#endif
