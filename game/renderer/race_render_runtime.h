#ifndef FUNTRACKS_RACE_RENDER_RUNTIME_H
#define FUNTRACKS_RACE_RENDER_RUNTIME_H
#include "game/base_types.h"
#include "game/simulation/car.h"
#include "game/world/world.h"
#include "render/world/world_scene.h"
#include "game/application/race_presentation.h"
#include "game/renderer/upload_level_palette_and_sync_render_state.h"
#include "game/renderer/configure_race_viewports_and_rasterizer.h"
#include "game/renderer/configure_race_graphics_mode.h"
#include "game/application/race_session.h"
#include "platform/engine/file_utility.h"
#include "platform/engine/memory_resource_management.h"
#include "render/software/graphics_dispatch.h"
#include "platform/engine/application_diagnostics.h"
#include "game/data/global_data_links.h"
#include "render/software/software_render_parameters.h"


#pragma pack(push,4)
/** Vue partielle de l'état auxiliaire d'une voiture (200 octets par voiture,
 *  g_sim_car_camera_base) : réglages de projection de sa vue, posés selon la résolution et
 *  recopiés dans l'état du rendu du monde (+0x80, +0x84, +0x88) avant de dessiner la vue. */
typedef struct FtRenderAuxRecord {
    uint8_t other_state_a[0x58];   /**< +0x00, non lu ici. */
    int32_t projection_scale_x;    /**< +0x58, 200 en 320×200, 425 en 640×480, 550 en 800×600. */
    int32_t projection_scale_y;    /**< +0x5C, 164, 425 et 550. */
    double combined_scale;         /**< +0x60, 25 en 320×200, 10 sinon. */
    uint8_t other_state_b[0x60];   /**< +0x68, non lu ici. */
} FtRenderAuxRecord;
/** Vue partielle de l'enregistrement pointé par le bloc 0x00563C30 (+4) : seul le second mot
 *  est lu, pour assombrir la palette (part = palette_factor / 2 * 0,01). */
typedef struct FtLevelInfo { int32_t not_read_here, palette_factor; } FtLevelInfo;
#pragma pack(pop)
typedef char FtRenderAuxRecordSizeCheck[(sizeof(FtRenderAuxRecord)==0xc8)?1:-1];
extern int __cdecl sprintf(char *, const char *, ...);
extern uint8_t *__cdecl ft_gfx_blend_rgb_palette_toward_color(const uint8_t *,int32_t,int32_t,int32_t,double,const int32_t *);


#pragma pack(push,4)
/** Vue partielle d'un participant de la course (76 octets, g_race_participant_base) : le
 *  rectangle de sa vue à l'écran, en pixels. */
typedef struct FtViewRecord {
    uint8_t other_state_a[0x2c];   /**< +0x00, non lu ici. */
    int32_t left, top, right, bottom; /**< +0x2C. */
    uint8_t other_state_b[0x10];   /**< +0x3C, non lu ici. */
} FtViewRecord;
#pragma pack(pop)
typedef char FtViewRecordSizeCheck[(sizeof(FtViewRecord)==0x4c)?1:-1];

#include <stdlib.h>

/* Same storage as (*(int32_t *)&g_frame_width); declaration location is part of the tested context. */

extern void ft_raster_initialize_kernels(
    uint32_t width,
    uint32_t height,
    uint8_t *context);




/** Palette RGB (256 × 3 octets) rendue par ft_gfx_blend_rgb_palette_toward_color. */
extern uint8_t g_gfx_blended_palette[768];

extern int sprintf(char *destination, const char *format, ...);





#include "platform/engine/graphics.h"

int32_t ft_gfx_present_frame_impl(void);



typedef struct FtByteOne { unsigned char v; } FtByteOne;

void __cdecl ft_gfx_blend_rgb_palette_bytes(const unsigned char *source_a,
    const unsigned char *source_b, unsigned char *destination, int32_t factor);








void ft_gfx_save_indexed_framebuffer_screenshot(void);





#endif
