/**
 * @file palette.h
 * @brief Table de choix d'octets.
 */
#ifndef FUNTRACKS_PALETTE_H
#define FUNTRACKS_PALETTE_H
#include "game/base_types.h"




/**
 * @brief Remplit une table de 65 536 octets : entrée[ligne × 256 + colonne] vaut ligne si elle n'est pas
 *        nulle, sinon colonne.
 * @param table Table remplie.
 * @return La fin de la table.
 */
uint8_t *ft_gfx_initialize_byte_selection_lookup_table(uint8_t *table);

#endif
