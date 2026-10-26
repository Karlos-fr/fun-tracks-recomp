/**
 * @file cdp_file.c
 * @brief Lecture de l'en-tête d'une vidéo CDP (voir cdp_file.h).
 *
 * Origine : InitializeCdpDecoderFromFileData (FUN_WIN.EXE 0x004124C0), qui posait une structure
 * compactée sur le début du fichier.
 */
#include "game/video/cdp_file.h"

#include <string.h>

#include "game/io/le_reader.h"

/**
 * @brief Lit l'en-tête d'une vidéo.
 * @param data Octets du fichier.
 * @param size Taille disponible (au moins les 16 octets de l'en-tête).
 * @param info Rempli quand le résultat vaut 1.
 * @return 1 pour une vidéo CDP de version 100, sinon 0.
 */
int ft_cdp_file_read_header(const void *data, size_t size, FtCdpFileInfo *info)
{
    FtLeReader reader;
    uint8_t signature[4];
    uint16_t version;
    FtCdpFileInfo read;

    ft_le_reader_init(&reader, data, size);
    ft_le_read_bytes(&reader, signature, sizeof(signature));
    version = ft_le_read_u16(&reader);
    read.frame_count = ft_le_read_u16(&reader);
    read.loop_mode = ft_le_read_u16(&reader);
    read.width = ft_le_read_u16(&reader);
    read.height = ft_le_read_u16(&reader);
    if (reader.failed || memcmp(signature, "CDP", 4) != 0 || version != 100) {
        return 0;
    }
    *info = read;
    return 1;
}
