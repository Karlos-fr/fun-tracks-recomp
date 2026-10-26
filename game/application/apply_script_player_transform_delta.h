/**
 * @file apply_script_player_transform_delta.h
 * @brief Impulsion de choc d'une voiture contre le bord de piste.
 */
#ifndef FUNTRACKS_APPLY_SCRIPT_PLAYER_TRANSFORM_DELTA_H
#define FUNTRACKS_APPLY_SCRIPT_PLAYER_TRANSFORM_DELTA_H
#include "game/application/script_player_transform_record.h"

/** Impulsion de choc d'une voiture contre le bord de piste au point (target_x, target_z) ;
 * contact_impulse reçoit son intensité. Les produits répétés et les appels de signe gardent
 * l'ordre x87 et les arrondis de l'original. */
int32_t ft_app_apply_car_barrier_contact_impulse(FtCarContactBody *record, double target_x, double target_z, double blend_angle);
#endif
