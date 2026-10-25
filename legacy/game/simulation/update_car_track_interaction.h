#ifndef FUNTRACKS_UPDATE_CAR_TRACK_INTERACTION_H
#define FUNTRACKS_UPDATE_CAR_TRACK_INTERACTION_H
/* Shared car/track records and declarations live in car_track_debug.h. */
#include "simulation/car_track_debug.h"

long ft_sim_average_indexed_triplet_value_with_bias(
    const FtIndexedTripletContext *context,
    unsigned long unused_1,
    unsigned long unused_2);
void ft_sim_draw_bitmap_font_text_to_8bit_surface(
    long x,
    long y,
    const char *text,
    unsigned char *surface,
    long stride,
    const void *font_data,
    int color_bias);
void ft_sim_update_car_track_interaction(char car_index);
void ft_sim_draw_debug_integer_label_and_advance_row(
    const char *label,
    int32_t value);
void ft_sim_draw_debug_float_label_and_advance_row(
    const char *label,
    double value);
#endif
