#ifndef FUNTRACKS_SOFTWARE_TRIANGLE_RASTERIZER_H
#define FUNTRACKS_SOFTWARE_TRIANGLE_RASTERIZER_H

#include "base_types.h"
#include "renderer/software_rasterizer_buffers.h"
#include "renderer/software_triangle_rasterization.h"

/** Triangle remis au rasteriseur logiciel (enregistrement d'origine, au moins 72 octets). */
typedef struct FtSoftwareTrianglePrimitive {
    long type;                      /**< 21 : le mot workspace_word_b8 est aussi publié. */
    long workspace_word_b4;         /**< Recopié dans l'espace de travail du balayage (+0xB4). */
    unsigned char vertex_and_mapping_data[60];
    long workspace_word_b8;         /**< Recopié (+0xB8) pour un triangle de type 21. */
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
extern unsigned char g_FtSoftwareRasterizerStatePartial5C4338[128];
/** Écarts du dernier triangle préparé : profondeur entre les sommets 2 et 3, hauteurs 1-2 et 2-3. Origine : 0x005C4328 à 0x005C4330. */
extern long g_raster_scan_delta_z_23;
extern long g_raster_scan_delta_y_12;
extern long g_raster_scan_delta_y_23;
/* Existing second-span word; storage stays in the previous-span block. */
/* Interior words of the primary scan record; storage remains in its byte block. */
extern long g_FtRendererClipMinimumYFixed;
extern long g_FtRendererClipMaximumYFixed;
void PrepareFpuTriangleScanRuntime45390C(void);
int ft_platform_reset_direct_input_state(void);

#endif
