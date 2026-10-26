/**
 * @file software_rasterizer_branch_tables_init.h
 * @brief Zones de travail et sauts du noyau de ligne texturée.
 */
#ifndef FUNTRACKS_SOFTWARE_RASTERIZER_BRANCH_TABLES_INIT_H
#define FUNTRACKS_SOFTWARE_RASTERIZER_BRANCH_TABLES_INIT_H

#include "game/base_types.h"
#include "render/software/raster/software_rasterizer_buffers.h"

/** Alloue les zones de travail et pose les huit sauts du noyau de ligne texturée. */
void ft_raster_initialize_software_rasterizer_scratch_buffers_and_branch_tables(void);

#endif
