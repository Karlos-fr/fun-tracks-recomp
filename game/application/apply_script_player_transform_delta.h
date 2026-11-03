/**
 * @file apply_script_player_transform_delta.h
 * @brief Impulsion de choc d'une voiture contre le bord de piste.
 */
#ifndef FUNTRACKS_APPLY_SCRIPT_PLAYER_TRANSFORM_DELTA_H
#define FUNTRACKS_APPLY_SCRIPT_PLAYER_TRANSFORM_DELTA_H
#include "game/application/script_player_transform_record.h"

/**
 * @brief Impulsion de choc d'une voiture contre le bord de piste au point (target_x, target_z) ;
 *        contact_impulse reçoit son intensité. Les produits répétés et les appels de signe gardent l'ordre
 *        x87 et les arrondis de l'original.
 * @param record Corps de contact de la voiture.
 * @param target_x Abscisse du point de contact.
 * @param target_z Profondeur du point de contact.
 * @param blend_angle Angle du bord au point de contact.
 * @return 1 si l'impulsion est appliquée, 0 si la voiture s'éloigne déjà du bord.
 */
int32_t ft_app_apply_car_barrier_contact_impulse(FtCarContactBody *record, double target_x, double target_z, double blend_angle);
#endif
