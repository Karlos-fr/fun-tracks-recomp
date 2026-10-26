/**
 * @file cdp_file.h
 * @brief En-tête d'une vidéo CDP (introductions et menus).
 *
 * Disposition (entiers petit-boutistes) : « CDP » et un zéro, version 100, nombre d'images, mode
 * de boucle, largeur, hauteur, un mot réservé (16 bits chacun) ; la palette (768 octets) à +16 ;
 * les images compressées à +784 (game/video/cdp_frame_decoder.h).
 */
#ifndef FT_CDP_FILE_H
#define FT_CDP_FILE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Décalage de la palette. */
#define FT_CDP_FILE_PALETTE_OFFSET 16
/** Décalage de la première image. */
#define FT_CDP_FILE_FRAMES_OFFSET 784

/** Champs lus de l'en-tête. */
typedef struct FtCdpFileInfo {
    uint16_t frame_count; /**< Nombre d'images. */
    uint16_t loop_mode;   /**< Mode de boucle. */
    uint16_t width;       /**< Largeur des images. */
    uint16_t height;      /**< Hauteur des images. */
} FtCdpFileInfo;

/**
 * @brief Lit l'en-tête d'une vidéo.
 * @param data Octets du fichier.
 * @param size Taille disponible (au moins les 16 octets de l'en-tête).
 * @param info Rempli quand le résultat vaut 1.
 * @return 1 pour une vidéo CDP de version 100, sinon 0.
 */
int ft_cdp_file_read_header(const void *data, size_t size, FtCdpFileInfo *info);

#ifdef __cplusplus
}
#endif

#endif /* FT_CDP_FILE_H */
