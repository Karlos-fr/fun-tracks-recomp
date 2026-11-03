/**
 * @file apply_script_player_transform_blend.h
 * @brief Impulsion de choc entre deux voitures.
 */
#ifndef FUNTRACKS_APPLY_SCRIPT_PLAYER_TRANSFORM_BLEND_H
#define FUNTRACKS_APPLY_SCRIPT_PLAYER_TRANSFORM_BLEND_H
#include "game/application/script_player_transform_record.h"

/**
 * @brief Applique aux deux voitures l'impulsion du choc au point (target_x, target_z), selon l'angle du
 *        contact ; écrit l'intensité dans contact_impulse. Garder les deux appels de signe par pas et le
 *        groupement des produits de l'original.
 * @param first_record Corps de contact de la première voiture.
 * @param second_record Corps de contact de la seconde voiture.
 * @param target_x Abscisse du point de contact.
 * @param target_z Profondeur du point de contact.
 * @param blend_angle Angle du contact.
 * @return 1 si l'impulsion est appliquée, 0 si les voitures s'éloignent déjà.
 */
int32_t ft_app_apply_car_pair_contact_impulse(FtCarContactBody *first_record, FtCarContactBody *second_record, double target_x, double target_z, double blend_angle);
#endif
