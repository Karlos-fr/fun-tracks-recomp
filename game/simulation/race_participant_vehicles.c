/* Existing vehicle tables; routine bodies belong to race_loading.c. */
#include "game/application/race_loading.h"
#include "game/application/race_session_loading.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/world_asset_loading.h"
#include "game/simulation/active_car_auxiliary_position.h"
#include "game/simulation/race_participant_vehicles.h"

/* Defined by update_car_track_interaction.c (0x00493940). */
/* Defined by game_lifecycle_graphics.c (0x004971E0). */
/* Origine : 0x004997D8 g_FtComputerVehicleAssignmentTable. */
int32_t g_sim_computer_vehicle_assignment_table[40] = {
    1, 3, 5, 0, 2, 6, 9, 4, 7, 8,
    6, 1, 4, 8, 7, 3, 9, 0, 5, 2,
    9, 6, 1, 3, 5, 4, 7, 0, 8, 2,
    9, 6, 1, 3, 5, 4, 7, 0, 8, 2
};
/* Origine : 0x00499878 g_FtVehicleSetupValueTable. */
int32_t g_sim_vehicle_setup_value_table[44] = {
    0, -8, -3, -6, -9, -6, -4, -7, -13, -7, -16,
    0, -1, 3, 1, -3, -2, 5, -3, -5, 0, -5,
    0, 6, 8, 7, 7, 6, 8, 5, 2, 7, 0,
    0, 9, 10, 9, 10, 8, 12, 7, 7, 10, 4
};
/* Coefficient de frottement de la voiture du joueur, une ligne par configuration des
 * adversaires (g_sim_opponent_configuration_index), une colonne par emplacement de réglage
 * (g_sim_vehicle_setup_lookup_table[modèle]) ; multiplié par l'adhérence et
 * g_sim_player_car_power_factor. Les deux dernières lignes sont identiques.
 * Origine : 0x00499928 g_FtObservedInitializedBlock_00499928. */
double g_sim_player_car_friction_table[FT_PLAYER_FRICTION_CONFIGURATION_COUNT * FT_SETUP_VALUES_PER_CONFIGURATION] = {
    1.4, 1.37, 1.4, 1.4, 1.33, 1.37, 1.33, 1.29, 1.29, 1.24, 1.24,
    1.55, 1.5, 1.55, 1.55, 1.45, 1.5, 1.45, 1.4, 1.4, 1.3, 1.3,
    1.7, 1.65, 1.7, 1.7, 1.6, 1.65, 1.6, 1.55, 1.55, 1.45, 1.45,
    1.7, 1.65, 1.7, 1.7, 1.6, 1.65, 1.6, 1.55, 1.55, 1.45, 1.45
};
/* Origine : 0x00499A88 g_FtVehicleSetupLookupTable. */
int32_t g_sim_vehicle_setup_lookup_table[FT_SETUP_VALUES_PER_CONFIGURATION] = {
    8, 3, 10, 5, 4, 6, 2, 7, 9, 1, 0
};
/* Origine : 0x00563CE8 g_FtOpponentConfigurationIndex. */
int32_t g_sim_opponent_configuration_index;
