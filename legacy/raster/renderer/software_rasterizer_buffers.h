#ifndef FUNTRACKS_SOFTWARE_RASTERIZER_BUFFERS_H
#define FUNTRACKS_SOFTWARE_RASTERIZER_BUFFERS_H
#include "base_types.h"
extern FtCodePtr32 g_FtSoftwareRasterizerBranchTargetByOffset5C42F0;
extern FtCodePtr32 g_FtSoftwareRasterizerBranchTargetByOffset5C42F4;
extern FtCodePtr32 g_FtSoftwareRasterizerBranchTargetByOffset5C42F8;
extern FtCodePtr32 g_FtSoftwareRasterizerBranchTargetByOffset5C42FC;
extern FtCodePtr32 g_FtSoftwareRasterizerBranchTargetByOffset5C4310;
extern FtCodePtr32 g_FtSoftwareRasterizerBranchTargetByOffset5C4314;
extern FtCodePtr32 g_FtSoftwareRasterizerBranchTargetByOffset5C4318;
extern FtCodePtr32 g_FtSoftwareRasterizerBranchTargetByOffset5C431C;
/** 1 une fois les deux tampons d'arête alloués (données du module assembleur). */
extern int32_t g_raster_edge_rows_allocated;
/**
 * Tampons d'arête des noyaux de triangle texturé : abscisse seule par ligne (2408 octets : en-tête
 * de 8 octets et 600 lignes de 4) et abscisse avec coordonnées de texture (7208 octets : 600 lignes
 * de 12). Origine : 0x005C42E8 et 0x005C42EC.
 */
extern FtAddress32 g_raster_plain_edge_rows;
extern FtAddress32 g_raster_textured_edge_rows;
#endif
