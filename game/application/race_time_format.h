/**
 * @file race_time_format.h
 * @brief Tampons des temps de course écrits.
 */
/**
 * @file race_time_format.h
 * @brief Données globales définies par race_time_format.c.
 */
#ifndef FT_GAME_APPLICATION_RACE_TIME_FORMAT_H
#define FT_GAME_APPLICATION_RACE_TIME_FORMAT_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Temps écrit pour les écrans de résultats. */
extern char g_race_result_time_text_buffer[32];
/** Temps écrit par ft_app_format_race_time. */
extern char g_race_time_text_buffer[32];

#ifdef __cplusplus
}
#endif

#endif
