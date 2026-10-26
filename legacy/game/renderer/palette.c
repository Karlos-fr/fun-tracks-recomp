/* Audit 2026-10-17: reconstructed bodies 0x00402320-0x0040296C inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/* Palette grids, search tables, color arithmetic and nearest-color searches.
 * Audited reconstructed range: 0x00402320-0x0040296C (boundary retained). */
#include "renderer/palette.h"


/* Origine : 0x00402940 InitializeByteSelectionLookupTable. */
/* Initializes 65536 bytes: entry[row * 256 + column] selects row when
 * nonzero, otherwise column. The table is passed as an address and the
 * final cursor is returned, as its caller expects. */
uint32_t ft_gfx_initialize_byte_selection_lookup_table(uint32_t table)
{
    unsigned char *entry;
    int32_t row;
    int32_t column;

    column = 0;
    do {
        entry = (unsigned char *)table + column;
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

    return (uint32_t)entry;
}
