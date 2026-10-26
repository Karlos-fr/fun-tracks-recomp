/**
 * @file chunk_capacity.h
 * @brief Plus grande taille de bloc doublée, pour la réserve du lecteur de séquences.
 */
/**
 * @file chunk_capacity.h
 * @brief Données globales définies par chunk_capacity.c.
 */
#ifndef FT_GAME_APPLICATION_CHUNK_CAPACITY_H
#define FT_GAME_APPLICATION_CHUNK_CAPACITY_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Plus grande taille de bloc vue, doublée : taille de la zone de travail du lecteur de scripts. */
extern int32_t g_app_max_doubled_chunk_size;

#ifdef __cplusplus
}
#endif

#endif
