/**
 * @file software_triangle_rasterizer.h
 * @brief Préparation des triangles du rastériseur logiciel.
 */
#ifndef FUNTRACKS_SOFTWARE_TRIANGLE_RASTERIZER_H
#define FUNTRACKS_SOFTWARE_TRIANGLE_RASTERIZER_H

#include "game/base_types.h"
#include "platform/engine/directinput_backend.h"
#include "render/software/raster/software_rasterizer_buffers.h"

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


/** Prépare les écarts de texture, la perspective et les pentes des
 *  trois bords du triangle trié. */
void ft_raster_prepare_software_triangle_edges(void);
/** Trie les sommets du triangle et recopie leurs coordonnées dans l'état
 *  du rastériseur. */
void ft_raster_sort_software_triangle_vertices(const FtSoftwareTrianglePrimitive *primitive);
/** Découpe le triangle en lignes visibles et les passe au
 *  noyau de lignes. */
void ft_raster_prepare_software_triangle_scan_conversion(void);
/** Trace un triangle : tri des sommets, bords puis lignes. */
void ft_raster_rasterize_software_triangle(const FtSoftwareTrianglePrimitive *primitive);

/* Existing second-span word; storage stays in the previous-span block. */
/** Noyau assembleur de préparation des lignes (calcul flottant). */
void ft_raster_prepare_fpu_triangle_scan(void);

#endif
