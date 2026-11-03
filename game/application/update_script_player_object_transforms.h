/**
 * @file update_script_player_object_transforms.h
 * @brief Choc entre deux voitures et tables des voitures et de la scène du Canada.
 */
#ifndef FUNTRACKS_UPDATE_SCRIPT_PLAYER_OBJECT_TRANSFORMS_H
#define FUNTRACKS_UPDATE_SCRIPT_PLAYER_OBJECT_TRANSFORMS_H
#include "game/application/script_player_transform_record.h"
#include "game/data/global_data_links.h"
#include "game/application/apply_script_player_transform_blend.h"


#define FT_CAR_PAIR_CONTACT_X(index) g_app_car_pair_contact_x[index]
#define FT_CAR_PAIR_CONTACT_Z(index) g_app_car_pair_contact_z[index]

/**
 * @brief Cherche les croisements des contours de deux voitures, range le point de contact moyen dans les deux
 *        enregistrements, applique l'impulsion du choc puis recalcule les contours.
 * @param first_record Mouvement de la première voiture, modifié sur place.
 * @param second_record Mouvement de la seconde voiture, modifié sur place.
 * @return 1 si au moins un contact a été appliqué, 0 sinon.
 */
int32_t ft_app_resolve_car_pair_contact(FtCarContactBody *first_record, FtCarContactBody *second_record);
/** Fichier des ombres de la scène du Canada. */
extern char g_app_canada_shadow_file_name[25];
/** Fichiers de textures de la scène du Canada (huit noms de 50 caractères). */
extern char g_app_canada_texture_file_names[8 * 50];
/** Arêtes des contours de voiture : paires d'indices des quatre points (deux suites de quatre
 *  paires, pour le contour complet et le contour réduit). */
extern int32_t g_app_car_outline_edges[16];
/** Pente de la direction selon la vitesse, par modèle de voiture : sous le
 *  seuil, le rapport vaut (seuil - vitesse) / diviseur + 0,3. */
extern double g_app_drive_response_divisors[11];
/** Diviseur de la direction pour les participants de genre 1. */
extern double g_app_drive_response_mode_one_divisor;
/** Seuil de vitesse de la direction pour les participants de genre 1. */
extern double g_app_drive_response_mode_one_threshold;
/** Pas de la direction par modèle de voiture. */
extern int32_t g_app_drive_response_step_counts[11];
/** Seuil de vitesse de la direction, par modèle de voiture. */
extern double g_app_drive_response_thresholds[11];
/** Masse de chaque modèle de voiture (kg). */
extern int32_t g_app_vehicle_initial_motion_values[12];
/** Points du championnat par place d'arrivée (1re à 6e). */
extern int32_t g_race_points_by_place[6];
/** Nom de l'arène mémoire du lecteur de séquences. */
extern char g_script_player_arena_name[14];
/** Profils de conduite des voitures de l'ordinateur : 11 modèles × 3 niveaux, huit mots chacun
 *  (le cinquième sert de diviseur de rapport, le huitième de commande de repli). */
extern int32_t g_sim_car_drive_profiles[33][8];
/** Progression d'un effet de voiture à chaque image, par modèle (jusqu'à 100). */
extern double g_sim_car_effect_rate_by_model[12];
/** Coefficient d'effet des voitures de l'ordinateur, par modèle (les joueurs :
 *  g_sim_player_car_effect_coefficient). */
extern int32_t g_sim_computer_car_effect_coefficient_by_model[11];
/** Facteur de puissance des voitures de l'ordinateur, par modèle (multiplie l'état +0x148). */
extern double g_sim_computer_car_power_by_model[11];
/** Facteur de puissance des voitures de l'ordinateur, par niveau de difficulté. */
extern double g_sim_computer_difficulty_power[4];
/** Coefficient d'effet des voitures des joueurs (145), en place du coefficient par modèle. */
extern int32_t g_sim_player_car_effect_coefficient;
/** Facteur de puissance des voitures des joueurs (1,3). */
extern double g_sim_player_car_power_factor;
/** Diviseur de puissance des joueurs, par niveau de difficulté. */
extern double g_sim_player_difficulty_power[4];
/** Profils de conduite des voitures des joueurs, par niveau (même disposition). */
extern int32_t g_sim_player_drive_profiles[3][8];

#endif
