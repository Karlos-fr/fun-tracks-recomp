/**
 * @file ghost_file.h
 * @brief Fichier GHOSTS\\<circuit>.GST : la voiture fantôme du meilleur temps en course contre la
 * montre.
 *
 * Disposition (entiers petit-boutistes, 302 412 octets) :
 * - +0 rang de la voiture, +2 circuit, +4 temps en centièmes de seconde (16 bits signés) ;
 * - +6 nom du pilote, écrit avec son zéro final puis recouvert par les images à partir de +10 :
 *   seuls ses quatre premiers octets restent ; le jeu le relit jusqu'au premier octet nul, au-delà
 *   s'il le faut, dans les images ;
 * - +10 : 21 600 images de 7 entiers de 16 bits signés (FtGhostCarFrame) ;
 * - deux octets de fin, jamais lus.
 */
#ifndef FT_GHOST_FILE_H
#define FT_GHOST_FILE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Taille du fichier. */
#define FT_GHOST_FILE_SIZE 302412
/** Nombre d'images enregistrées. */
#define FT_GHOST_FILE_FRAME_COUNT 21600
/** Entiers de 16 bits d'une image. */
#define FT_GHOST_FILE_FRAME_VALUES 7
/** Place du nom du pilote dans le tableau du jeu, zéro final compris. */
#define FT_GHOST_FILE_NAME_LENGTH 16

/** En-tête d'un fichier fantôme. */
typedef struct FtGhostFileHeader {
    int16_t car_index;   /**< Voiture du fantôme. */
    int16_t track_index; /**< Circuit de l'enregistrement. */
    int16_t time_cs;     /**< Temps de la course, en centièmes de seconde. */
    char driver_name[FT_GHOST_FILE_NAME_LENGTH]; /**< Nom relu (voir l'en-tête du fichier). */
} FtGhostFileHeader;

/**
 * @brief Lit un fichier fantôme.
 * @param file FT_GHOST_FILE_SIZE octets.
 * @param header En-tête lu ; le nom est coupé à 15 caractères (l'original pouvait déborder).
 * @param frames FT_GHOST_FILE_FRAME_COUNT × 7 entiers, ou 0 pour ne lire que l'en-tête.
 */
void ft_ghost_file_decode(const uint8_t *file, FtGhostFileHeader *header, int16_t *frames);

/**
 * @brief Écrit un fichier fantôme.
 * @param header En-tête ; seuls les quatre premiers octets du nom tiennent dans le fichier.
 * @param frames FT_GHOST_FILE_FRAME_COUNT × 7 entiers.
 * @param file FT_GHOST_FILE_SIZE octets écrits.
 */
void ft_ghost_file_encode(const FtGhostFileHeader *header, const int16_t *frames, uint8_t *file);

#ifdef __cplusplus
}
#endif

#endif /* FT_GHOST_FILE_H */
