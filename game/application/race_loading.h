/**
 * @file race_loading.h
 * @brief Chargement d'une course : écran de chargement, mémoire de la session, données du
 * circuit, réglages du circuit choisi et voitures des participants.
 */
#ifndef FUNTRACKS_RACE_LOADING_H
#define FUNTRACKS_RACE_LOADING_H

#include "game/base_types.h"
#include "game/world/world.h"
#include "platform/engine/file_utility.h"
#include "platform/engine/application_diagnostics.h"
#include "game/application/race_participant.h"
#include "game/data/global_data_links.h"
#include "game/math/game_math.h"
#include "game/simulation/car.h"

/** Dessine l'écran de chargement du circuit dans la langue choisie : cadre, titre, légende et
 *  régions de la barre de progression. */
void ft_app_draw_track_loading_screen(void);
/**
 * @brief Avance la barre de progression du chargement et présente l'image.
 * @param progress Avancée, de 0 à 100.
 */
void ft_app_update_loading_progress(int32_t progress);
/** Crée l'arène mémoire de la course, puis charge les réglages et les données du circuit. */
void ft_app_initialize_race_session_memory_and_load_level(void);
/** Prépare le monde (géométrie de la piste, objets, sons...) en avançant la barre de progression. */
void ft_app_initialize_world_assets_with_progress(void);
/** Charge la surface du circuit (fichier SRF), les objets du monde et l'état propre à la course. */
void ft_app_load_level_surface(void);
/** Charge les fichiers du circuit (COL, PAN, PIC, SHD, TAB, POS), puis les placements, maillages,
 *  textures, polices et le panorama. */
void ft_app_load_level_data_bundle(void);

/** Volume de la musique du CD : réglage is_cd_music_enabled multiplié par 10, écrit au départ
 *  de la course et lu par aucun code. */
extern int32_t g_race_cd_music_volume;

/** Choisit les noms des dossiers et fichiers du circuit choisi. */
void ft_app_set_selected_track_asset_names(void);
/** Lit les réglages du circuit choisi, publie les options de la course et remplit les
 *  participants depuis les tables de configuration chargées. */
void ft_app_load_selected_track_configuration(void);

enum FtRaceVehicleSetupConstant {
    FT_PARTICIPANT_COUNT_LIMIT = 8,
    FT_PARTICIPANT_STRIDE = 76,
    /* FT_CAR_STATE_STRIDE : simulation/car.h. */
    FT_VEHICLE_COUNT = 10,
    FT_VEHICLE_CODE_SIZE = 4,
    FT_TUNING_VALUES_PER_VEHICLE = 9,
    FT_SETUP_VALUES_PER_CONFIGURATION = 11,
    /* Lignes de g_sim_player_car_friction_table (configurations des adversaires). */
    FT_PLAYER_FRICTION_CONFIGURATION_COUNT = 4
};

/** Donne aux participants de l'ordinateur les voitures que les joueurs n'ont pas prises, publie
 *  leurs noms, puis règle leurs voitures. */
void ft_app_configure_race_participant_vehicles(void);

#endif
