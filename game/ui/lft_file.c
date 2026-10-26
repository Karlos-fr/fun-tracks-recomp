/**
 * @file lft_file.c
 * @brief Lecture d'une police .LFT (voir lft_file.h).
 *
 * Origine : RegisterLftFontData (FUN_WIN.EXE 0x004563A0), qui lisait l'en-tête et les tables en
 * posant des entiers sur le fichier chargé.
 */
#include "game/ui/lft_file.h"

#include <string.h>

#include "game/io/le_reader.h"

/** Positions dans le fichier. */
enum FtLftFileLayout {
    LFT_VERSION = 100,
    LFT_GLYPH_OFFSETS = 0x0C,
    LFT_GLYPH_WIDTHS = 0x68C,
    LFT_PIXELS = 0x84C
};

/**
 * @brief Lit une police chargée.
 * @param data Octets du fichier (gardés tant que font->pixels sert).
 * @param size Taille du fichier.
 * @param font Rempli si le résultat est FT_LFT_FILE_OK.
 */
FtLftFileResult ft_lft_file_parse(const void *data, size_t size, FtLftFile *font)
{
    FtLeReader reader;
    uint8_t magic[4];
    int glyph;

    ft_le_reader_init(&reader, data, size);
    ft_le_read_bytes(&reader, magic, sizeof(magic));
    if (reader.failed || memcmp(magic, "LFT", 4) != 0) {
        return FT_LFT_FILE_BAD_MAGIC;
    }
    if (ft_le_read_u16(&reader) != LFT_VERSION) {
        return reader.failed ? FT_LFT_FILE_TRUNCATED : FT_LFT_FILE_BAD_VERSION;
    }
    if (size < LFT_PIXELS) {
        return FT_LFT_FILE_TRUNCATED;
    }
    font->header_metric = ft_le_read_u16(&reader);
    font->default_glyph_width = ft_le_read_i16(&reader);
    font->glyph_height = ft_le_read_u16(&reader);
    ft_le_reader_seek(&reader, LFT_GLYPH_OFFSETS);
    for (glyph = 0; glyph < FT_LFT_FILE_GLYPH_COUNT; ++glyph) {
        font->glyph_offsets[glyph] = ft_le_read_i32(&reader);
    }
    ft_le_reader_seek(&reader, LFT_GLYPH_WIDTHS);
    for (glyph = 0; glyph < FT_LFT_FILE_GLYPH_COUNT; ++glyph) {
        font->glyph_widths[glyph] = ft_le_read_u16(&reader);
    }
    font->pixels = (const uint8_t *)data + LFT_PIXELS;

    /* Chaque glyphe présent doit tenir dans le fichier (l'original ne vérifiait rien). Le jeu lit
     * les largeurs en signé : « j » vaut -6 dans mini.lft et small.lft, et n'a aucun pixel. */
    for (glyph = 0; glyph < FT_LFT_FILE_GLYPH_COUNT; ++glyph) {
        int32_t offset = font->glyph_offsets[glyph];
        int32_t width = (int16_t)font->glyph_widths[glyph];

        if (offset == -1) {
            continue;
        }
        if (offset < 0 || (width > 0 && (size_t)offset + (size_t)width * font->glyph_height >
                                            size - LFT_PIXELS)) {
            return FT_LFT_FILE_TRUNCATED;
        }
    }
    return reader.failed ? FT_LFT_FILE_TRUNCATED : FT_LFT_FILE_OK;
}
