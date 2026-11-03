/**
 * @file palette.c
 * @brief Table de choix d'octets (0x00402320-0x0040296C).
 */
/* Palette grids, search tables, color arithmetic and nearest-color searches.
 * Audited reconstructed range: 0x00402320-0x0040296C (boundary retained). */
#include "game/renderer/palette.h"


/* Origine : 0x00402940 InitializeByteSelectionLookupTable. */
/**
 * @brief Remplit une table de 65 536 octets : entrée[ligne × 256 + colonne] vaut ligne si elle n'est pas
 *        nulle, sinon colonne (voir palette.h).
 */
uint8_t *ft_gfx_initialize_byte_selection_lookup_table(uint8_t *table)
{
    uint8_t *entry;
    int32_t row;
    int32_t column;

    column = 0;
    do {
        entry = table + column;
        row = 0;
        do {
            *entry = (unsigned char)column;
            if (row != 0) {
                *entry = (unsigned char)row;
            }
            entry += 256;
            ++row;
        } while (row < 256);
        ++column;
    } while (column < 256);

    return entry;
}
