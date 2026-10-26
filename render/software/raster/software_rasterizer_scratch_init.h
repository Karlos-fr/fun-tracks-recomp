/**
 * @file software_rasterizer_scratch_init.h
 * @brief Zones de travail du rastériseur.
 */
#ifndef FUNTRACKS_SOFTWARE_RASTERIZER_SCRATCH_INIT_H
#define FUNTRACKS_SOFTWARE_RASTERIZER_SCRATCH_INIT_H

#include "game/base_types.h"
#include "render/software/raster/software_rasterizer_buffers.h"

/** Alloue une fois les deux zones de travail communes. */
void ft_raster_initialize_software_rasterizer_scratch_buffers(void);

#endif
