/*
 * Frame presentation and RGB palette limiting and interpolation: original code
 * 0x00446540-0x0044668C. Not part of race_render_runtime: the files between
 * 0x004462B0 and 0x00446530 each hold their own copy of 0.0 (0x0047AD68,
 * 0x0047AD88, 0x0047AD98, 0x0047ADA8), and a file's code stays in one piece.
 * Whether this code shares the file of ft_math_wrap_to_period (0x004464C0) is not
 * proven (no constant here). Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "game/renderer/palette_blend_present.h"
#include "render/software/graphics_dispatch.h"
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


#define FT_FRAME_PRESENTATION_MODE g_game_frame_presentation_mode
#define FT_PRIMARY_SURFACE_RECORD (&g_graphics_surface_records.primary)
#define FT_SOFTWARE_SURFACE_STATE (g_graphics_surface_records.back_buffers)
#define FT_FRAME_WIDTH g_frame_width
#define FT_FRAME_HEIGHT g_frame_height
#define FT_FRAME_BUFFER g_frame_buffer

/* Origine : 0x00446540 PresentFrameImpl. */
/* Copy the frame to the primary surface in mode 1; otherwise copy to the
 * software surface and present it. Parameters: none. Returns: backend result.
 */
int32_t ft_gfx_present_frame_impl(void)
{
    int32_t presentation_mode;

    presentation_mode = FT_FRAME_PRESENTATION_MODE;
    if (presentation_mode == 1) {
        return ft_render_copy_pixels_to_graphics_surface(
            FT_FRAME_BUFFER,
            FT_FRAME_WIDTH,
            0,
            0,
            FT_FRAME_WIDTH,
            FT_FRAME_HEIGHT,
            FT_PRIMARY_SURFACE_RECORD,
            0,
            0);
    }
    (void)ft_render_copy_pixels_to_graphics_surface(
        FT_FRAME_BUFFER,
        FT_FRAME_WIDTH,
        0,
        0,
        FT_FRAME_WIDTH,
        FT_FRAME_HEIGHT,
        FT_SOFTWARE_SURFACE_STATE,
        0,
        0);
    return ft_render_flip_graphics_surface(FT_SOFTWARE_SURFACE_STATE);
}

/* Origine : 0x00446620 BlendRgbPaletteBytes. */
/* Interpolate 768 RGB bytes; factor >= 256 copies source_b.
 * Parameters: both sources and destination contain 768 bytes; factor uses
 * a scale of 256. Returns: nothing.
 */
void __cdecl ft_gfx_blend_rgb_palette_bytes(
    const unsigned char *source_a, const unsigned char *source_b,
    unsigned char *destination, int32_t factor)
{
    if (factor >= 256) {
        {
            int32_t i_fast;
            const unsigned char *b = source_b;
            unsigned char *d = destination;
            /* Recomp (étape 3) : copie indexée simple ; le decomp employait un pointeur __based
             * (extension MSVC) pour retrouver les octets d'origine. */
            i_fast = 0;
            do {
                d[i_fast] = b[i_fast];
                ++i_fast;
            } while (i_fast < 768);
        }
        return;
    }
    {
        const unsigned char *a = source_a;
        const unsigned char *b2 = source_b;
        unsigned char *d2 = destination;
        int32_t i_blend;
        i_blend = 0;
        do {
            int32_t delta;
            delta = (int32_t)b2[i_blend] - (int32_t)((const FtByteOne *)a)[i_blend].v;
            d2[i_blend] = (unsigned char)((int32_t)((const FtByteOne *)a)[i_blend].v + (delta * factor) / 256);
            ++i_blend;
        } while (i_blend < 768);
    }
}

