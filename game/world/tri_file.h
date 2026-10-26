/**
 * @file tri_file.h
 * @brief Fichier .TRI d'un circuit : une ligne de 500 octets par placement, après un mot d'en-tête.
 *
 * Le jeu ne lit que quatre champs de chaque ligne, pour construire les nœuds de la route que
 * suivent les voitures de l'ordinateur : le code de surface (+0, 8 bits), les sommets des deux
 * bords de la route dans le maillage du placement (+1 et +23, 16 bits signés) et le mode de
 * séparation de la route (+109, 8 bits). Le reste n'est pas lu.
 */
#ifndef FT_TRI_FILE_H
#define FT_TRI_FILE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Octets avant la première ligne. */
#define FT_TRI_FILE_HEADER_SIZE 4
/** Taille d'une ligne. */
#define FT_TRI_FILE_ROW_SIZE 500

/** Champs lus d'une ligne. */
typedef struct FtTrackTriangleRow {
    uint8_t surface_code;  /**< Code de surface. */
    int16_t edge_a_vertex; /**< Sommet du bord A dans le maillage du placement. */
    int16_t edge_b_vertex; /**< Sommet du bord B. */
    uint8_t split_mode;    /**< Séparation de la route. */
} FtTrackTriangleRow;

/**
 * @brief Lit les lignes d'un fichier .TRI chargé.
 * @param data Octets du fichier.
 * @param size Taille du fichier ; une ligne qui n'y tient pas entièrement est mise à zéro.
 * @param row_count Nombre de lignes voulues (nombre de placements du circuit).
 * @param rows row_count lignes écrites.
 */
void ft_tri_file_decode_rows(const void *data, size_t size, int32_t row_count, FtTrackTriangleRow *rows);

#ifdef __cplusplus
}
#endif

#endif /* FT_TRI_FILE_H */
