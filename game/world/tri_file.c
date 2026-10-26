/**
 * @file tri_file.c
 * @brief Lecture des lignes d'un fichier .TRI (voir tri_file.h).
 *
 * Origine : LoadTrackTriangleData (FUN_WIN.EXE 0x00414D80), qui posait une
 * structure compactée sur chaque ligne du fichier chargé.
 */
#include "game/world/tri_file.h"

#include <string.h>

#include "game/io/le_reader.h"

/**
 * @brief Lit les lignes d'un fichier .TRI chargé.
 * @param data Octets du fichier.
 * @param size Taille du fichier ; une ligne qui n'y tient pas entièrement est mise à zéro.
 * @param row_count Nombre de lignes voulues (nombre de placements du circuit).
 * @param rows row_count lignes écrites.
 */
void ft_tri_file_decode_rows(const void *data, size_t size, int32_t row_count, FtTrackTriangleRow *rows)
{
    const uint8_t *bytes = (const uint8_t *)data;
    int32_t index;

    for (index = 0; index < row_count; ++index) {
        size_t start = FT_TRI_FILE_HEADER_SIZE + (size_t)index * FT_TRI_FILE_ROW_SIZE;
        FtTrackTriangleRow *row = &rows[index];

        memset(row, 0, sizeof(*row));
        if (start + FT_TRI_FILE_ROW_SIZE > size) {
            continue;
        }
        row->surface_code = bytes[start];
        row->edge_a_vertex = (int16_t)ft_le_u16_at(bytes, start + 1);
        row->edge_b_vertex = (int16_t)ft_le_u16_at(bytes, start + 23);
        row->split_mode = bytes[start + 109];
    }
}
