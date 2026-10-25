/**
 * @file car_track_debug.c
 * @brief Tracés de mise au point de la conduite des adversaires (0x00414BB0-0x00414D7C) ; le
 * tracé de pixel est vide dans le jeu livré.
 *
 * Fichier d'origine prouvé par sa réserve de constantes 0x00479760-0x0047977F (0.0625, 100.0,
 * 160.0, 0.5) ; 100.0 et 0.5 figurent aussi dans celle de 0x00413420. 0x00414CE0, sans
 * constante, reste avec lui.
 */
#include "simulation/car_track_debug.h"

/* Origine : 0x00414BB0 DrawCarDebugLinkedRecordMarkers. */
/* Marque les points intérieurs des nœuds de route de chaque segment autour de la voiture
 * (1/16 d'unité par pixel, centre de l'écran 160, 100). Le tracé de pixel est vide dans le jeu. */
void ft_sim_draw_car_debug_linked_record_markers(int32_t car_index)
{
    int32_t list_index;
    FtAddress32 *lists;
    FtAddress32 *entries;
    FtTrackRoadNode *node;
    int32_t entry_index;
    FtSimCar *car;

    lists = (FtAddress32 *)(uintptr_t)g_track_segment_node_lists;
    for (list_index = 0; list_index < g_sim_track_segment_count; ++list_index) {
        entries = (FtAddress32 *)(uintptr_t)lists[list_index];
        node = (FtTrackRoadNode *)(uintptr_t)entries[0];
        entry_index = 1;
        car = (FtSimCar *)(uintptr_t)g_car_state_base + car_index;
        while (node != 0) {
            ft_track_draw_debug_pixel_no_op(
                (int32_t)(((double)node->inner_a_x - car->position_x) * 0.0625 + 160.0),
                (int32_t)(((double)node->inner_a_z - car->position_z) * 0.0625 + 100.0),
                0x3f);
            ft_track_draw_debug_pixel_no_op(
                (int32_t)(((double)node->inner_b_x - car->position_x) * 0.0625 + 160.0),
                (int32_t)(((double)node->inner_b_z - car->position_z) * 0.0625 + 100.0),
                0);
            entries = (FtAddress32 *)(uintptr_t)lists[list_index];
            node = (FtTrackRoadNode *)(uintptr_t)entries[entry_index];
            ++entry_index;
        }
    }
    ft_track_draw_debug_pixel_no_op(160,100,-120);
}

#define FT_ACTIVE_CAR_COUNT g_sim_active_car_count
#define FT_ACTIVE_CAR_DEBUG_RECORDS g_track_opponent_states
/* Origine : 0x00414CE0 DrawActiveCarDebugBars. */
void ft_sim_draw_active_car_debug_bars(void)
{
    int32_t record_offset;
    int32_t row;
    int32_t car_index;

    car_index = 0;
    if (car_index < FT_ACTIVE_CAR_COUNT) {
        record_offset = 0;
        do {
            row = 0;
            while (row <
                   ((FtTrackOpponentState *)(uintptr_t)(
                        FT_ACTIVE_CAR_DEBUG_RECORDS + record_offset))
                           ->throttle_command /
                       2) {
                ft_track_draw_debug_pixel_no_op(car_index, 50 - row, 0x3f);
                ++row;
            }
            record_offset += sizeof(FtTrackOpponentState);
            ++car_index;
        } while (car_index < FT_ACTIVE_CAR_COUNT);
    }
}
#undef FT_ACTIVE_CAR_COUNT
#undef FT_ACTIVE_CAR_DEBUG_RECORDS

/* Origine : 0x00414D40 DrawDebugVectorEndpoints. */
void ft_sim_draw_debug_vector_endpoints(
    double horizontal_delta,
    int16_t y,
    int8_t color)
{
    ft_track_draw_debug_pixel_no_op(160, 180, -120);
    ft_track_draw_debug_pixel_no_op(
        160 + (int32_t)(
            horizontal_delta * 0.5),
        y,
        color);
}
