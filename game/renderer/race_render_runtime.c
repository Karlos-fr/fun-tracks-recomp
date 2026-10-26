/* Software render submission, palette blending toward a color and
 * screenshot: original code 0x00445F40-0x004462A0. The next files (0x004462B0
 * onwards) each hold their own copy of the same constants, so this file ends
 * before them. No routine here reads a floating-point constant, so a boundary
 * inside this range is not proven. Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "game/renderer/race_render_runtime.h"
#include "render/software/software_render_parameters.h"
#include <stdlib.h>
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
#include "game/simulation/race_timing_reset.h"
#include "game/simulation/race_world_initialization.h"
#include "game/simulation/world_object_slot_pool.h"
#include "game/ui/pause_menu_overlay.h"
#include "game/world/transparent_sprite_object_update.h"

/** Palette RGB (256 × 3 octets) rendue par ft_gfx_blend_rgb_palette_toward_color. */
/* Origine : 0x004CD8A8 g_FtRgbTripletWorkspace004CD8A8. */
uint8_t g_gfx_blended_palette[768];

/* Origine : 0x00446040 BlendRgbPaletteTowardColor. */
/* Blend RGB palette bytes toward a color, except masked entries.
 * Parameters: source_arg contains 768 bytes; red/green/blue are target channels;
 * amount is the interpolation factor; preserve_mask may be null.
 * Returns: the existing palette workspace. */
uint8_t *ft_gfx_blend_rgb_palette_toward_color(
    const uint8_t *source_arg,
    int32_t red,
    int32_t green,
    int32_t blue,
    double amount,
    const int32_t *preserve_mask)
{
    uint32_t i;
    uint32_t source = (uint32_t)source_arg;
    uintptr_t mask_cursor;
    uint8_t *p;

    for (i = 0; (int32_t)i < 768; ++i) {
        g_gfx_blended_palette[i] =
            ((const uint8_t *)(uintptr_t)source)[i];
    }
    p = g_gfx_blended_palette;
    mask_cursor = (uintptr_t)preserve_mask;
    do {
        if (preserve_mask != 0) {
            if (*(const int32_t *)mask_cursor == 0) {
                p[0] = (uint8_t)(p[0] + (int32_t)((red - p[0]) * amount));
                p[1] = (uint8_t)(p[1] + (int32_t)((green - p[1]) * amount));
                p[2] = (uint8_t)(p[2] + (int32_t)((blue - p[2]) * amount));
            }
        } else {
            p[0] = (uint8_t)(p[0] + (int32_t)((red - p[0]) * amount));
            p[1] = (uint8_t)(p[1] + (int32_t)((green - p[1]) * amount));
            p[2] = (uint8_t)(p[2] + (int32_t)((blue - p[2]) * amount));
        }
        p += 3;
        mask_cursor += 4;
    } while (p < g_gfx_blended_palette + 768);
    return g_gfx_blended_palette;
}

static __inline uint32_t count_screenshot_pixels(void)
{
    uint32_t pixel_count;

    pixel_count = g_frame_width;
    pixel_count *= g_frame_height;
    return pixel_count;
}

/* Origine : 0x00446160 SaveIndexedFramebufferScreenshot. */
/* Write the indexed frame and level palette to the next IGN%d.TGA file.
 * Parameters: none. Returns: nothing. */
void ft_gfx_save_indexed_framebuffer_screenshot(void)
{
    char file_name[16];
    int32_t arena_index;
    uint8_t *output;
    uint8_t *palette_output;
    uint8_t *palette_input;
    uint32_t byte_count;
    int32_t palette_offset;
    int32_t pixel_index;

    arena_index = ft_platform_create_named_memory_arena(NULL);
    sprintf(
        file_name,
        "IGN%d.TGA",
        g_app_screenshot_sequence_number++);

    byte_count = count_screenshot_pixels() + 0x312u;
    output = (uint8_t *)ft_platform_allocate_from_memory_arena(
        arena_index,
        byte_count);

    output[0] = 0;
    output[1] = 1;
    output[2] = 1;
    output[3] = 0;
    output[4] = 0;
    output[5] = 0;
    output[6] = 1;
    output[7] = 0x18;
    output[8] = 0;
    output[9] = 0;
    output[10] = 0;
    output[11] = 0;
    output[12] = 0;
    output[13] = 0;
    output[14] = 0;
    output[15] = 0;
    output[16] = 8;
    output[17] = 0x20;
    /* Largeur et hauteur de l'en-tête TGA, petit-boutistes. */
    output[12] = (uint8_t)g_frame_width;
    output[13] = (uint8_t)((uint32_t)g_frame_width >> 8);
    output[14] = (uint8_t)g_frame_height;
    output[15] = (uint8_t)((uint32_t)g_frame_height >> 8);

    palette_output = output + 0x14;
    /* Both cursors advance in the iteration expression, as in the original. */
    for (palette_offset = 0; palette_offset < 0x300; palette_output += 3, palette_offset += 3) {
        palette_input = (uint8_t *)(uintptr_t)g_level_color_file_buffer;
        palette_output[0] = palette_input[palette_offset + 8];
        palette_input = (uint8_t *)(uintptr_t)g_level_color_file_buffer;
        palette_output[-1] = palette_input[palette_offset + 9];
        palette_input = (uint8_t *)(uintptr_t)g_level_color_file_buffer;
        palette_output[-2] = palette_input[palette_offset + 10];
    }

    /* For-loop increments preserve load/INC/store scheduling. */
    for (pixel_index = 0; (int32_t)count_screenshot_pixels() > pixel_index; ++pixel_index) {
        output[pixel_index + 0x312] = ((uint8_t *)(uintptr_t)g_frame_buffer)[pixel_index];
    }

    byte_count = count_screenshot_pixels() + 0x312u;
    ft_file_write_exact_file_contents(file_name, output, (int32_t)byte_count);
    ft_platform_release_named_memory_arena(arena_index);
}
