/**
 * @file race_render_runtime.h
 * @brief Rendu de la course : vues, palette, présentation et capture d'écran.
 */
#ifndef FUNTRACKS_RACE_RENDER_RUNTIME_H
#define FUNTRACKS_RACE_RENDER_RUNTIME_H
#include <stdio.h>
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
FT_LAYOUT32_CHECK(FtRenderAuxRecordSizeCheck, (sizeof(FtRenderAuxRecord)==0xc8));
/**
 * @brief Mélange une palette (768 octets) vers une couleur, sauf les entrées masquées.
 * @param source_arg Palette d'origine.
 * @param red Rouge de la couleur visée.
 * @param green Vert de la couleur visée.
 * @param blue Bleu de la couleur visée.
 * @param amount Part de la couleur, de 0 à 1.
 * @param preserve_mask Entrées gardées telles quelles, ou NULL.
 * @return La palette de travail.
 */
uint8_t *__cdecl ft_gfx_blend_rgb_palette_toward_color(const uint8_t *source_arg, int32_t red, int32_t green,
                                                       int32_t blue, double amount, const int32_t *preserve_mask);


#pragma pack(push,4)
/** Vue partielle d'un participant de la course (76 octets, g_race_participant_base) : le
 *  rectangle de sa vue à l'écran, en pixels. */
typedef struct FtViewRecord {
    uint8_t other_state_a[0x2c];   /**< +0x00, non lu ici. */
    int32_t left, top, right, bottom; /**< +0x2C. */
    uint8_t other_state_b[0x10];   /**< +0x3C, non lu ici. */
} FtViewRecord;
#pragma pack(pop)
FT_LAYOUT32_CHECK(FtViewRecordSizeCheck, (sizeof(FtViewRecord)==0x4c));

#include <stdlib.h>


#include "render/software/raster/software_rasterizer_command_list.h"




/** Palette RGB (256 × 3 octets) rendue par ft_gfx_blend_rgb_palette_toward_color. */
extern uint8_t g_gfx_blended_palette[768];






#include "platform/engine/graphics.h"

/**
 * @brief Copie l'image sur la surface principale (mode 1) ou sur la surface logicielle, puis la présente.
 * @return Le code de la copie ou de la présentation.
 */
int32_t ft_gfx_present_frame_impl(void);



typedef struct FtByteOne { unsigned char v; } FtByteOne;

/**
 * @brief Mélange deux palettes de 768 octets.
 * @param source_a Première palette.
 * @param source_b Seconde palette.
 * @param destination Reçoit le mélange.
 * @param factor Part de source_b, sur 256 ; 256 ou plus donne source_b.
 */
void __cdecl ft_gfx_blend_rgb_palette_bytes(const unsigned char *source_a,
    const unsigned char *source_b, unsigned char *destination, int32_t factor);








/** Écrit l'image et la palette du niveau dans le fichier IGN%d.TGA
 *  suivant. */
void ft_gfx_save_indexed_framebuffer_screenshot(void);





#endif
