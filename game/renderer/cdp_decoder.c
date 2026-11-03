/**
 * @file cdp_decoder.c
 * @brief Vidéos CDP : palette, préparation du décodeur et image suivante (0x004124A0-0x0041257F).
 */
#include "game/renderer/cdp_decoder.h"
#include "render/software/graphics_dispatch.h"
#include "game/video/cdp_frame_decoder.h"

/* Origine : 0x004124A0 UploadCdpPalette. */
/**
 * @brief Envoie au pilote graphique les 256 couleurs qui suivent l'en-tête du fichier CDP
 *        (voir cdp_decoder.h).
 */
int32_t ft_gfx_upload_cdp_palette(const FtCdpDecoder *decoder)
{
    return ft_render_upload_graphics_palette(decoder->file_data + 16);
}

/* Origine : 0x004124C0 InitializeCdpDecoderFromFileData. */
/**
 * @brief Prépare le décodeur depuis le fichier CDP chargé (sans contrôle de la taille du tampon)
 *        (voir cdp_decoder.h).
 */
int32_t ft_gfx_initialize_cdp_decoder_from_file_data(FtCdpDecoder *decoder)
{
    FtCdpFileInfo info;

    decoder->is_valid = 0;
    /* En-tête lu champ par champ (game/video/cdp_file.c). */
    if (ft_cdp_file_read_header(decoder->file_data, FT_CDP_FILE_FRAMES_OFFSET, &info) == 0) {
        return 0;
    }
    decoder->palette = decoder->file_data + FT_CDP_FILE_PALETTE_OFFSET;
    decoder->frame_stream_start = decoder->file_data + FT_CDP_FILE_FRAMES_OFFSET;
    decoder->frame_stream_cursor = decoder->file_data + FT_CDP_FILE_FRAMES_OFFSET;
    decoder->frame_count = info.frame_count;
    decoder->loop_mode = info.loop_mode;
    decoder->width = info.width;
    decoder->height = info.height;
    decoder->is_valid = 1;
    decoder->frame_index = 0;
    return 1;
}

/* Origine : 0x00412550 DecodeNextCdpFrame. */
/** @brief Décode l'image suivante de la vidéo (voir cdp_decoder.h). */
int32_t ft_gfx_decode_next_cdp_frame(FtCdpDecoder *decoder)
{
    FtCdpFrameStream stream;
    int32_t result;

    if (!decoder->is_valid) {
        return -1;
    }

    /* Recomp (étape 8.1) : le noyau assembleur 0x00499AB4 est remplacé par
     * ft_video_decode_cdp_frame (game/video), vérifié contre lui par tests/units. */
    stream.frames_start = decoder->frame_stream_start;
    stream.cursor = decoder->frame_stream_cursor;
    stream.frame_count = decoder->frame_count;
    stream.frame_index = decoder->frame_index;
    stream.loop_mode = decoder->loop_mode;
    result = ft_video_decode_cdp_frame(&stream, decoder->output_pixels);
    /* Le flux des images est dans le fichier chargé, que le décodeur ne modifie pas. */
    decoder->frame_stream_cursor = (uint8_t *)stream.cursor;
    decoder->frame_index = stream.frame_index;
    return result;
}

