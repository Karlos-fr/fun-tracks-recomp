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

void ft_app_draw_track_loading_screen(void);
void ft_app_update_loading_progress(int32_t progress);
void ft_app_initialize_race_session_memory_and_load_level(void);
void ft_app_initialize_world_assets_with_progress(void);
void ft_app_load_level_surface(void);
void ft_app_load_level_data_bundle(void);

/* Existing storage owners remain separate until their layouts are proven. */


/* Staged declarations preserve the six existing exact bodies and improve
 * configuration code from 86.2132% to 96.4154% in the measured MSVC 4.2 unit.
 * Other translation units see all declarations on their first include. */
#if !defined(FT_RACE_LOADING_IMPLEMENTATION) || defined(FT_RACE_LOADING_CONFIGURATION)
#ifndef FUNTRACKS_RACE_LOADING_CONFIGURATION_H
#define FUNTRACKS_RACE_LOADING_CONFIGURATION_H
extern void _exit(int status);
extern void ft_app_set_selected_track_asset_names(void);
extern int sprintf(char *destination, const char *format, ...);

/** Volume de la musique du CD : réglage is_cd_music_enabled multiplié par 10, écrit au départ
 *  de la course et lu par aucun code. */
extern int32_t g_race_cd_music_volume;


void ft_app_load_selected_track_configuration(void);

#endif
#endif

#if !defined(FT_RACE_LOADING_IMPLEMENTATION) || defined(FT_RACE_LOADING_VEHICLES)
#ifndef FUNTRACKS_RACE_LOADING_VEHICLES_H
#define FUNTRACKS_RACE_LOADING_VEHICLES_H
enum FtRaceVehicleSetupConstant {
    FT_PARTICIPANT_COUNT_LIMIT = 8,
    FT_PARTICIPANT_STRIDE = 0x4C,
    /* FT_CAR_STATE_STRIDE : simulation/car.h. */
    FT_VEHICLE_COUNT = 10,
    FT_VEHICLE_CODE_SIZE = 4,
    FT_TUNING_VALUES_PER_VEHICLE = 9,
    FT_SETUP_VALUES_PER_CONFIGURATION = 11,
    /* Lignes de g_sim_player_car_friction_table (configurations des adversaires). */
    FT_PLAYER_FRICTION_CONFIGURATION_COUNT = 4
};




void ft_app_configure_race_participant_vehicles(void);

#endif
#endif

#if !defined(FT_RACE_LOADING_IMPLEMENTATION) || defined(FT_RACE_LOADING_ASSET_NAMES)
#ifndef FUNTRACKS_RACE_LOADING_ASSET_NAMES_H
#define FUNTRACKS_RACE_LOADING_ASSET_NAMES_H


#endif
#endif
#endif
