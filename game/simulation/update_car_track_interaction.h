#ifndef FUNTRACKS_UPDATE_CAR_TRACK_INTERACTION_H
#define FUNTRACKS_UPDATE_CAR_TRACK_INTERACTION_H
/* Shared car/track records and declarations live in car_track_debug.h. */
#include "game/simulation/car_track_debug.h"
#include "game/simulation/spatial_bounds.h"

int32_t ft_sim_average_indexed_triplet_value_with_bias(
    const FtSpatialHit *hit,
    int32_t unused_1,
    int32_t unused_2);
void ft_sim_draw_bitmap_font_text_to_8bit_surface(
    int32_t x,
    int32_t y,
    const char *text,
    unsigned char *surface,
    int32_t stride,
    const void *font_data,
    int color_bias);
void ft_sim_update_car_track_interaction(char car_index);
extern uint8_t *g_sim_ignition_bitmap_font_data;
extern FtSimOpponentSpeedLimit g_sim_opponent_speed_limits[FT_SIM_SPEED_LIMIT_TRACK_COUNT][FT_SIM_SPEED_LIMITS_PER_TRACK];
extern double g_sim_vehicle_tuning_table[(10 + 1) * 9];
extern int16_t g_track_interaction_configuration[92];

#endif
