/* Original storage owner retained after moving ft_app_reset_race_timing_state.
 * Data layout and original compilation-unit boundary remain unproven. */
#include "game/simulation/race_timing_reset.h"

/* Origine : 0x00525E48 g_FtRaceClockBaselineMilliseconds. */
int32_t g_race_clock_baseline_milliseconds;
/* Origine : 0x0054F9B0 g_FtCurrentLapRecordTime. */
double g_sim_current_lap_record_time;
/* Origine : 0x005A20C0 g_FtActiveCarCount. */
int32_t g_sim_active_car_count;

