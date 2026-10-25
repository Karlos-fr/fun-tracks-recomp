/*
 * Harnais (étape 2 du plan) : relevé de l'état de la course pour la trace, lu aux mêmes
 * adresses que le pilote de l'oracle (tests/harness/oracle_driver.py) dans l'original :
 * g_FtCarStateBase 0x00563DC0, g_FtActiveCarCount 0x005A20C0, g_FtRaceElapsedSeconds 0x00553090.
 */
#include "base_types.h"
#include "tests/harness/ft_harness.h"

#include <string.h>

/* Enregistrement d'une voiture ; x, y, z en double à +0, +8, +16. */
#define FT_HARNESS_PROBE_CAR_RECORD_SIZE 0x484C

extern FtAddress32 g_FtCarStateBase;
extern int32_t g_FtActiveCarCount;
extern double g_FtRaceElapsedSeconds;

void ft_harness_probe_read_race_state(FtHarnessRaceState *state)
{
    int index;

    memset(state, 0, sizeof(*state));
    state->race_seconds = g_FtRaceElapsedSeconds;
    if (g_FtCarStateBase == 0 || g_FtActiveCarCount <= 0 ||
        g_FtActiveCarCount > FT_HARNESS_CAR_COUNT_MAX) {
        return;
    }
    state->car_count = g_FtActiveCarCount;
    for (index = 0; index < g_FtActiveCarCount; ++index) {
        memcpy(&state->cars[index],
               (const unsigned char *)(uintptr_t)g_FtCarStateBase +
                   index * FT_HARNESS_PROBE_CAR_RECORD_SIZE,
               sizeof(state->cars[index]));
    }
}
