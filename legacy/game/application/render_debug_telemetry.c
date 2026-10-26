/* ft_app_render_debug_telemetry and ft_app_draw_car_coordinate_debug_overlay
 * (0x0043EAE0-0x0043EF05). Separate original file: other units lie on both
 * sides (positional_sound 0x0043E830, car_simulation_runtime 0x0043EF10); no
 * constant, the two stay together.
 */
#include "application/render_debug_telemetry.h"
#include "application/race_participant.h"
#include "reconstruction/global_data_links.h"

/* debug telemetry overlay. */
/*
 * Overlay de telemetrie de debug rendu en police bitmap 8 bits.
 *
 * Probable original compilation unit: 0x0043EAE0-0x0043ED87
 * Compiler profile: MSVC 4.2 /O2 /G5
 */


#define FT_TELEMETRY_FT_DEBUG_FRAME_RATE_ENABLED     g_game_debug_frame_rate_enabled
#define FT_TELEMETRY_FT_RECORDING_OVERLAY_ENABLED     g_app_recording_overlay_enabled
#define FT_TELEMETRY_FT_FRAMEBUFFER ((unsigned char *)g_frame_buffer)
#define FT_TELEMETRY_FT_FRAMEBUFFER_STRIDE (*(int32_t *)&g_frame_width)
#define FT_TELEMETRY_FT_DEBUG_FONT ((const void *)g_sim_ignition_bitmap_font_data)
#define FT_TELEMETRY_FT_CAR_STATE ((FtSimCar *)(uintptr_t)g_car_state_base)
#define FT_TELEMETRY_FT_TRACK_RECORD ((FtRaceParticipant *)(uintptr_t)g_race_participant_base)


#define FT_TELEMETRY_DRAW_DEBUG_TEXT_LINE(text_pointer, x_value, y_value, color_value) \
    ft_sim_draw_bitmap_font_text_to_8bit_surface( \
        (x_value), \
        (y_value), \
        (text_pointer), \
        FT_TELEMETRY_FT_FRAMEBUFFER, \
        FT_TELEMETRY_FT_FRAMEBUFFER_STRIDE, \
        FT_TELEMETRY_FT_DEBUG_FONT, \
        (unsigned char)(color_value))

/* Origine : 0x0043EAE0 RenderDebugTelemetry. */
/*
 * Dessine les lignes de telemetrie activees par les flags de debug runtime.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_render_debug_telemetry(void)
{
    /* 32 text bytes plus the compiler integer-to-double scratch give frame 0x24. */
    char text[32];
    int32_t frame_rate_div10;

    if (FT_TELEMETRY_FT_DEBUG_FRAME_RATE_ENABLED != 0) {
        sprintf(text, "FPS %d", g_app_current_frame_rate);
        FT_TELEMETRY_DRAW_DEBUG_TEXT_LINE(text, 270, 0, 20);
    }

    if (FT_TELEMETRY_FT_RECORDING_OVERLAY_ENABLED == 1) {
        sprintf(text, "RECORDING!");
        FT_TELEMETRY_DRAW_DEBUG_TEXT_LINE(text, 150, 10, 20);
    }

    if (g_dynamic_world_object_distance_gate_flag == 1) {
        frame_rate_div10 = g_race_editor_camera_roll / 10;
        sprintf(text, "ROLL %.1f", (double)frame_rate_div10);
        FT_TELEMETRY_DRAW_DEBUG_TEXT_LINE(text, 5, 30, 20);
        return;
    }

    sprintf(text, "OLDROADNR %d", FT_TELEMETRY_FT_CAR_STATE->track_segment);
    FT_TELEMETRY_DRAW_DEBUG_TEXT_LINE(text, 5, 10, 20);

    /* Bizarrerie d'origine : le mot lu (+0x4DAC de la première voiture) tombe dans la seconde
     * voiture, sur is_flattening_locked ; l'étiquette « SQUASHED2 » le confirme. */
    sprintf(text, "SQUASHED2 %d", FT_TELEMETRY_FT_CAR_STATE[1].is_flattening_locked);
    FT_TELEMETRY_DRAW_DEBUG_TEXT_LINE(text, 5, 20, 20);

    sprintf(text, "TYPE1 %d", FT_TELEMETRY_FT_TRACK_RECORD->control_type);
    FT_TELEMETRY_DRAW_DEBUG_TEXT_LINE(text, 0, 40, 20);

    sprintf(text, "TYPE2 %d", FT_TELEMETRY_FT_TRACK_RECORD[1].control_type);
    FT_TELEMETRY_DRAW_DEBUG_TEXT_LINE(text, 0, 50, 20);

    sprintf(text, "SKILLNAD %.3f",
        (double)fabs(FT_TELEMETRY_FT_CAR_STATE->previous_ground_height -
                     FT_TELEMETRY_FT_CAR_STATE->ground_height));
    FT_TELEMETRY_DRAW_DEBUG_TEXT_LINE(text, 0, 60, 20);

    sprintf(text, "SPEED %.3f",
        (double)fabs(FT_TELEMETRY_FT_CAR_STATE->speed_kmh));
    FT_TELEMETRY_DRAW_DEBUG_TEXT_LINE(text, 0, 70, 20);
}

/* car coordinate debug overlay. */
/* Origine : 0x0043ED90 DrawCarCoordinateDebugOverlay. */
void ft_app_draw_car_coordinate_debug_overlay(void)
{
    char buffer[32];

    if (g_car_coordinate_debug_overlay_enabled == 0) {
        return;
    }

    sprintf(buffer, "X %.0f", g_dynamic_world_reference_position2);
    ft_sim_draw_bitmap_font_text_to_8bit_surface(
        0, 0, buffer,
        (uint8_t *)(uint32_t)g_frame_buffer,
        (*(int32_t *)&g_frame_width),
        (const void *)(uint32_t)g_sim_ignition_bitmap_font_data,
        20);

    sprintf(buffer, "Y %.0f", g_dynamic_world_reference_position1);
    ft_sim_draw_bitmap_font_text_to_8bit_surface(
        0, 10, buffer,
        (uint8_t *)(uint32_t)g_frame_buffer,
        (*(int32_t *)&g_frame_width),
        (const void *)(uint32_t)g_sim_ignition_bitmap_font_data,
        20);

    sprintf(buffer, "Z %.0f", g_dynamic_world_reference_position0);
    ft_sim_draw_bitmap_font_text_to_8bit_surface(
        0, 20, buffer,
        (uint8_t *)(uint32_t)g_frame_buffer,
        (*(int32_t *)&g_frame_width),
        (const void *)(uint32_t)g_sim_ignition_bitmap_font_data,
        20);

    sprintf(buffer, "X VIN %.2f", g_car_physics_accumulator0);
    ft_sim_draw_bitmap_font_text_to_8bit_surface(
        0, 30, buffer,
        (uint8_t *)(uint32_t)g_frame_buffer,
        (*(int32_t *)&g_frame_width),
        (const void *)(uint32_t)g_sim_ignition_bitmap_font_data,
        20);

    sprintf(buffer, "Y VIN %.2f", g_car_physics_accumulator2);
    ft_sim_draw_bitmap_font_text_to_8bit_surface(
        0, 40, buffer,
        (uint8_t *)(uint32_t)g_frame_buffer,
        (*(int32_t *)&g_frame_width),
        (const void *)(uint32_t)g_sim_ignition_bitmap_font_data,
        20);
}
