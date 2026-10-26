/**
 * @file palette.h
 * @brief Table de choix d'octets.
 */
#ifndef FUNTRACKS_PALETTE_H
#define FUNTRACKS_PALETTE_H
#include "game/base_types.h"




/** Remplit une table de 65 536 octets : entrée[ligne × 256 + colonne]
 *  vaut ligne si elle n'est pas nulle, sinon colonne. Rend la fin. */
uint8_t *ft_gfx_initialize_byte_selection_lookup_table(uint8_t *table);

#endif
