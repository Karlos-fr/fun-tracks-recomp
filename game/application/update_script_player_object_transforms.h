#ifndef FUNTRACKS_UPDATE_SCRIPT_PLAYER_OBJECT_TRANSFORMS_H
#define FUNTRACKS_UPDATE_SCRIPT_PLAYER_OBJECT_TRANSFORMS_H
#include "game/application/script_player_transform_record.h"
#include "game/data/global_data_links.h"
#include "game/application/apply_script_player_transform_blend.h"


#define FT_CAR_PAIR_CONTACT_X(index) g_app_car_pair_contact_x[index]
#define FT_CAR_PAIR_CONTACT_Z(index) g_app_car_pair_contact_z[index]

/**
 * Cherche les croisements des contours de deux voitures, range le point de contact moyen
 * dans les deux enregistrements, applique l'impulsion du choc puis recalcule les contours.
 *
 * Parameters:
 *   first_record, second_record: mouvement des deux voitures, modifié sur place.
 * Returns: 1 when at least one valid contact span was applied; otherwise 0.
 */
int32_t ft_app_resolve_car_pair_contact(FtCarContactBody *first_record, FtCarContactBody *second_record);
extern char g_app_canada_shadow_file_name[25];
extern char g_app_canada_texture_file_names[8 * 50];
extern int32_t g_app_car_outline_edges[16];
extern double g_app_car_pair_contact_x[8];
extern double g_app_car_pair_contact_z[8];
extern double g_app_drive_response_divisors[11];
extern double g_app_drive_response_mode_one_divisor;
extern double g_app_drive_response_mode_one_threshold;
extern int32_t g_app_drive_response_step_counts[11];
extern double g_app_drive_response_thresholds[11];
extern int32_t g_app_vehicle_initial_motion_values[12];
extern int32_t g_race_points_by_place[6];
extern char g_script_player_arena_name[14];
extern int32_t g_sim_car_drive_profiles[33][8];
extern double g_sim_car_effect_rate_by_model[12];
/** Coefficient d'effet des voitures de l'ordinateur, par modèle (les joueurs :
 *  g_sim_player_car_effect_coefficient). */
extern int32_t g_sim_computer_car_effect_coefficient_by_model[11];
extern double g_sim_computer_car_power_by_model[11];
extern double g_sim_computer_difficulty_power[4];
extern int32_t g_sim_player_car_effect_coefficient;
extern double g_sim_player_car_power_factor;
extern double g_sim_player_difficulty_power[4];
extern int32_t g_sim_player_drive_profiles[3][8];

#endif
