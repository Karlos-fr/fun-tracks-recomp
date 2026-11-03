/**
 * @file lft_file.h
 * @brief Fichier de police .LFT : glyphes 8 bits des caractères 0x20 à 0xFF.
 *
 * Disposition (entiers petit-boutistes) : « LFT » et un zéro, version 100 (16 bits), une mesure
 * jamais utilisée (+6), la largeur par défaut (+8, signée), la hauteur des glyphes (+10) ; à +0x0C
 * le décalage des pixels de chaque glyphe depuis +0x84C (32 bits, -1 si le glyphe manque) ; à
 * +0x68C la largeur de chaque glyphe (16 bits) ; à +0x84C les pixels, ligne par ligne, une ligne
 * de la largeur du glyphe.
 */
#ifndef FT_LFT_FILE_H
#define FT_LFT_FILE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Glyphes d'une police, caractères 0x20 à 0xFF. */
#define FT_LFT_FILE_GLYPH_COUNT 224

/** Résultat de la lecture. */
typedef enum FtLftFileResult {
    FT_LFT_FILE_OK = 1,          /**< Police lue. */
    FT_LFT_FILE_BAD_MAGIC = 2,   /**< Pas de « LFT » au début. */
    FT_LFT_FILE_BAD_VERSION = 3, /**< Version autre que 100. */
    FT_LFT_FILE_TRUNCATED = 4    /**< En-tête ou tables incomplets, ou glyphe hors du fichier. */
} FtLftFileResult;

/** Police lue. */
typedef struct FtLftFile {
    uint16_t header_metric;      /**< Mot +6, gardé mais jamais utilisé par le jeu. */
    int16_t default_glyph_width; /**< Largeur fixe et largeur de l'espace. */
    uint16_t glyph_height;       /**< Hauteur de tous les glyphes. */
    int32_t glyph_offsets[FT_LFT_FILE_GLYPH_COUNT]; /**< Décalage des pixels, -1 si le glyphe manque. */
    uint16_t glyph_widths[FT_LFT_FILE_GLYPH_COUNT]; /**< Largeur de chaque glyphe. */
    const uint8_t *pixels;       /**< Pixels des glyphes (dans le bloc lu, +0x84C). */
} FtLftFile;

/**
 * @brief Lit une police chargée.
 * @param data Octets du fichier (gardés tant que font->pixels sert).
 * @param size Taille du fichier.
 * @param font Rempli si le résultat est FT_LFT_FILE_OK.
 * @return FT_LFT_FILE_OK, FT_LFT_FILE_BAD_MAGIC, FT_LFT_FILE_BAD_VERSION ou FT_LFT_FILE_TRUNCATED.
 */
FtLftFileResult ft_lft_file_parse(const void *data, size_t size, FtLftFile *font);

#ifdef __cplusplus
}
#endif

#endif /* FT_LFT_FILE_H */
