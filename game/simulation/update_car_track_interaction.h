/**
 * @file update_car_track_interaction.h
 * @brief Interaction voiture-piste, texte en police bitmap et réglages des voitures.
 */
#ifndef FUNTRACKS_UPDATE_CAR_TRACK_INTERACTION_H
#define FUNTRACKS_UPDATE_CAR_TRACK_INTERACTION_H
#include "game/simulation/car_track_debug.h"
#include "game/simulation/spatial_bounds.h"

/** Hauteur d'un triangle d'objet : somme des hauteurs de ses trois
 *  sommets divisée par -3, plus la hauteur de l'objet ; les deux
 *  autres arguments sont ignorés. */
int32_t ft_sim_average_indexed_triplet_value_with_bias(
    const FtSpatialHit *hit,
    int32_t unused_1,
    int32_t unused_2);
/** Écrit un texte en police bitmap dans une image 8 bits (pixels non
 *  nuls de la police, plus color_bias modulo 256), sans découpage. */
void ft_sim_draw_bitmap_font_text_to_8bit_surface(
    int32_t x,
    int32_t y,
    const char *text,
    unsigned char *surface,
    int32_t stride,
    const void *font_data,
    int color_bias);
/** Met à jour l'interaction de la voiture avec la piste : côté de la route,
 *  direction et commandes employées par la simulation. */
void ft_sim_update_car_track_interaction(char car_index);
/** Police bitmap IGNITION, chargée avec les polices de la course. */
extern uint8_t *g_sim_ignition_bitmap_font_data;
/** Réglages des voitures : neuf doubles par voiture (onze enregistrements). */
extern double g_sim_vehicle_tuning_table[(10 + 1) * 9];

#endif
