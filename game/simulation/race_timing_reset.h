/**
 * @file race_timing_reset.h
 * @brief Horloge de départ, record du tour et nombre de voitures de la course.
 */
#ifndef FUNTRACKS_RACE_TIMING_RESET_H
#define FUNTRACKS_RACE_TIMING_RESET_H

#include "game/base_types.h"

/** Horloge du jeu au départ de la course (millisecondes). */
extern int32_t g_race_clock_baseline_milliseconds;
/** Record du tour du circuit. */
extern double g_sim_current_lap_record_time;
/** Nombre de voitures de la course. */
extern int32_t g_sim_active_car_count;

#endif
