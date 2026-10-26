/**
 * @file kernel_workspaces.h
 * @brief Zones de travail des noyaux assembleur du rastériseur gardés de 1997.
 */
#ifndef FUNTRACKS_KERNEL_WORKSPACES_H
#define FUNTRACKS_KERNEL_WORKSPACES_H
#include "game/base_types.h"

/** État mêlé (x87 et entiers) du balayage des triangles, opaque ; l'union donne l'alignement
 *  sur 8 octets de l'original. */
typedef union FtTriangleScanWorkspace {
    unsigned char bytes[400];
    double alignment;
} FtTriangleScanWorkspace;

/** Zone de travail du balayage des triangles texturés (pentes, coordonnées de texture). */
extern FtTriangleScanWorkspace g_raster_triangle_scan_workspace;
/** Pas d'une ligne de l'image tracée par le rastériseur, en octets. */
extern int32_t g_raster_framebuffer_pitch;
#endif
