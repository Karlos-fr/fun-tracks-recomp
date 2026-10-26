/**
 * @file render_debug_telemetry.c
 * @brief Affichages de mise au point en course (0x0043EAE0-0x0043EF05).
 *
 * Fichier d'origine à part : d'autres fichiers l'entourent (positional_sound 0x0043E830,
 * car_simulation_runtime 0x0043EF10) ; sans constante, les deux routines restent ensemble.
 */
#include "game/application/render_debug_telemetry.h"
#include "game/application/race_participant.h"
#include "game/data/global_data_links.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/simulation/car_physics_initialization.h"


/* Origine : 0x0043ED90 DrawCarCoordinateDebugOverlay. */
/** Affiche les coordonnées de la voiture (réglage de mise au point). */
void ft_app_draw_car_coordinate_debug_overlay(void)
{
    char buffer[32];

    if (g_car_coordinate_debug_overlay_enabled == 0) {
        return;
    }

    sprintf(buffer, "X %.0f", g_dynamic_world_reference_position2);
    ft_sim_draw_bitmap_font_text_to_8bit_surface(
        0, 0, buffer,
        (uint8_t *)g_frame_buffer,
        (*(int32_t *)&g_frame_width),
        (const void *)g_sim_ignition_bitmap_font_data,
        20);

    sprintf(buffer, "Y %.0f", g_dynamic_world_reference_position1);
    ft_sim_draw_bitmap_font_text_to_8bit_surface(
        0, 10, buffer,
        (uint8_t *)g_frame_buffer,
        (*(int32_t *)&g_frame_width),
        (const void *)g_sim_ignition_bitmap_font_data,
        20);

    sprintf(buffer, "Z %.0f", g_dynamic_world_reference_position0);
    ft_sim_draw_bitmap_font_text_to_8bit_surface(
        0, 20, buffer,
        (uint8_t *)g_frame_buffer,
        (*(int32_t *)&g_frame_width),
        (const void *)g_sim_ignition_bitmap_font_data,
        20);

    sprintf(buffer, "X VIN %.2f", g_car_physics_accumulator0);
    ft_sim_draw_bitmap_font_text_to_8bit_surface(
        0, 30, buffer,
        (uint8_t *)g_frame_buffer,
        (*(int32_t *)&g_frame_width),
        (const void *)g_sim_ignition_bitmap_font_data,
        20);

    sprintf(buffer, "Y VIN %.2f", g_car_physics_accumulator2);
    ft_sim_draw_bitmap_font_text_to_8bit_surface(
        0, 40, buffer,
        (uint8_t *)g_frame_buffer,
        (*(int32_t *)&g_frame_width),
        (const void *)g_sim_ignition_bitmap_font_data,
        20);
}
