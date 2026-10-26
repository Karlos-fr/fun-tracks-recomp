/*
 * Recomp (étape 8.3) : images du tableau de bord de la course. Le code d'origine décrivait chaque image
 * dans un tableau de huit mots, l'adresse des pixels dans un mot de 32 bits ; ces fonctions, communes à
 * la création (0x0041E980) et à la mise à jour (0x0041F400), les décrivent par FtSpriteDescriptor.
 */
#include "game/renderer/race_panel_sprites.h"
#include "render/software/graphics_dispatch.h"
#include "game/application/race_session.h"
#include "game/data/global_data_links.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/race_session_loading.h"
#include "game/application/session_asset_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/update_script_player_object_transforms.h"
#include "game/application/world_asset_loading.h"
#include "game/data/unresolved_absolute_tables.h"
#include "game/simulation/active_car_auxiliary_position.h"
#include "game/simulation/active_car_ghost_recording.h"
#include "game/simulation/active_car_sound_response.h"
#include "game/simulation/active_car_surface_effect.h"
#include "game/simulation/animated_object.h"
#include "game/simulation/dynamic_world_object_insert.h"
#include "game/simulation/dynamic_world_object_pool.h"
#include "game/simulation/dynamic_world_object_update.h"
#include "game/simulation/eligible_car_race_times.h"
#include "game/simulation/ghost_car_playback.h"
#include "game/simulation/participant_speed_range_flags.h"
#include "game/simulation/race_participant_vehicles.h"
#include "game/simulation/race_render_configuration.h"
#include "game/simulation/race_timing_reset.h"
#include "game/simulation/race_world_initialization.h"
#include "game/simulation/world_object_slot_pool.h"
#include "game/ui/pause_menu_overlay.h"
#include "game/world/transparent_sprite_object_update.h"

FtSoftwareRendererResourceHandle *ft_gfx_make_picture_sprite(const uint8_t *picture, int32_t pitch, int32_t x,
                                                             int32_t y, int32_t width, int32_t height,
                                                             int32_t origin_x, int32_t origin_y,
                                                             FtSoftwareRendererResourceHandle *handle)
{
    FtSpriteDescriptor descriptor;

    descriptor.reserved_00 = 0;
    descriptor.width = width;
    descriptor.height = height;
    descriptor.reserved_0c = 0;
    descriptor.pixels = picture + FT_PIC_PIXELS_OFFSET + y * pitch + x;
    descriptor.pitch = pitch;
    descriptor.origin_x = origin_x;
    descriptor.origin_y = origin_y;
    return ft_render_manage_software_resource_handle(&descriptor, handle);
}

void ft_gfx_select_race_panel_pictures(void)
{
    if (g_race_render_configuration_index == 0) {
        g_race_panel_picture = g_app_s_pan_gfx_pic_data;
        g_race_panel_secondary_picture = g_app_s_pan_gfx_pic_data;
        g_race_signs_picture = g_app_s_signs_pic_data;
        g_race_hud_configuration = g_race_hud_configuration_s;
        g_race_panel_layout = g_race_panel_layout_s;
        g_race_panel_resource_pitch = 123;
        g_race_panel_picture_pitch = 56;
    }
    if (g_race_render_configuration_index == 1) {
        g_race_panel_picture = g_app_n_pan_gfx_pic_data;
        g_race_panel_secondary_picture = g_app_n_pan_gfx_pic_data;
        g_race_signs_picture = g_app_n_signs_pic_data;
        g_race_hud_configuration = g_race_hud_configuration_n;
        g_race_panel_layout = g_race_panel_layout_n;
        g_race_panel_resource_pitch = 227;
        g_race_panel_picture_pitch = 112;
    }
    if (g_race_render_configuration_index == 2) {
        g_race_panel_picture = g_app_h_pan1_pic_data;
        g_race_panel_secondary_picture = g_app_h_pan2_pic_data;
        g_race_signs_picture = g_app_h_signs_pic_data;
        g_race_hud_configuration = g_race_hud_configuration_h;
        g_race_panel_layout = g_race_panel_layout_h;
        g_race_panel_resource_pitch = 256;
        g_race_panel_picture_pitch = 256;
    }
}

/* Image d'un rectangle du tableau de bord, rangée en g_race_resource_handles[index]. */
static void build_panel_sprite(int is_update, int32_t index, const uint8_t *picture, int32_t pitch, int32_t x,
                               int32_t y, const FtImageRect *rect)
{
    FtSoftwareRendererResourceHandle *handle =
        ft_gfx_make_picture_sprite(picture, pitch, x, y, rect->width, rect->height, 0, 0,
                                   is_update ? g_race_resource_handles[index] : 0);

    if (!is_update || index >= 14) {
        g_race_resource_handles[index] = handle;
    }
}

void ft_gfx_build_race_panel_sprites(int is_update)
{
    static const int32_t k_frame_rects[5] = { 0, 1, 2, 3, 26 };
    const FtImageRect *rects = g_race_panel_layout;
    int32_t pitch = g_race_panel_resource_pitch;
    int32_t index;
    int32_t row;
    int32_t column;

    /* Cadres : rectangles 0 à 3 et 26. */
    for (index = 0; index < 5; ++index) {
        const FtImageRect *rect = &rects[k_frame_rects[index]];

        build_panel_sprite(is_update, index, g_race_panel_picture, pitch, rect->x, rect->y, rect);
    }
    /* Rapports de la boîte de vitesses (rectangles 4 à 12), dans la seconde image du tableau. */
    for (index = 0; index < 9; ++index) {
        const FtImageRect *rect = &rects[4 + index];

        build_panel_sprite(is_update, 5 + index, g_race_panel_secondary_picture, pitch, rect->x, rect->y, rect);
    }
    /* Rectangles 27 à 29. */
    for (index = 0; index < 3; ++index) {
        const FtImageRect *rect = &rects[27 + index];

        build_panel_sprite(is_update, 14 + index, g_race_panel_picture, pitch, rect->x, rect->y, rect);
    }
    /* Quatre bandes l'une sous l'autre (rectangle 33), toujours dans le tableau normal. */
    for (row = 0; row < 4; ++row) {
        const FtImageRect *rect = &rects[33];

        build_panel_sprite(is_update, 29 + row, g_app_n_pan_gfx_pic_data, 227, rect->x, rect->y + rect->height * row,
                           rect);
    }
    /* Panneaux : grille de 4 × 4 (rectangle 34) dans l'image des panneaux. */
    for (row = 0; row < 4; ++row) {
        for (column = 0; column < 4; ++column) {
            const FtImageRect *rect = &rects[34];

            build_panel_sprite(is_update, 33 + row * 4 + column, g_race_signs_picture, g_race_panel_picture_pitch,
                               rect->x + rect->width * column, rect->y + rect->height * row, rect);
        }
    }
}
