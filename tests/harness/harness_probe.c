/*
 * Harnais (étape 2 du plan) : relevé de l'état de la course pour la trace, lu aux mêmes
 * adresses que le pilote de l'oracle (tests/harness/oracle_driver.py) dans l'original :
 * g_car_state_base 0x00563DC0, g_sim_active_car_count 0x005A20C0, g_race_elapsed_seconds 0x00553090.
 */
#include "game/base_types.h"
#include "game/simulation/car.h"
#include "tests/harness/ft_harness.h"

#include <string.h>

extern FtSimCar *g_car_state_base;
extern int32_t g_sim_active_car_count;
extern double g_race_elapsed_seconds;

/** @brief Relève l'état de la course pour la trace du harnais (voir ft_harness.h). */
void ft_harness_probe_read_race_state(FtHarnessRaceState *state)
{
    int index;

    memset(state, 0, sizeof(*state));
    state->race_seconds = g_race_elapsed_seconds;
    if (g_car_state_base == 0 || g_sim_active_car_count <= 0 ||
        g_sim_active_car_count > FT_HARNESS_CAR_COUNT_MAX) {
        return;
    }
    state->car_count = g_sim_active_car_count;
    /* Position de chaque voiture (x, y, z), lue comme le pilote de l'oracle à +0, +8, +16. */
    for (index = 0; index < g_sim_active_car_count; ++index) {
        state->cars[index].x = g_car_state_base[index].position_x;
        state->cars[index].y = g_car_state_base[index].position_y;
        state->cars[index].z = g_car_state_base[index].position_z;
    }
}
