/* Audit 2026-10-17: reconstructed bodies 0x004124A0-0x0041257F inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
#include "game/renderer/cdp_decoder.h"
#include "render/software/graphics_dispatch.h"
#include "game/video/cdp_frame_decoder.h"

/* Origine : 0x004124A0 UploadCdpPalette. */
int32_t ft_gfx_upload_cdp_palette(const FtCdpDecoder *decoder)
{
    return ft_render_upload_graphics_palette(decoder->file_data + 16);
}

/* Origine : 0x004124C0 InitializeCdpDecoderFromFileData. */
/*
 * Parameters: decoder holds the address of the loaded CDP file.
 * Returns: 1 for a CDP version 100 header, otherwise 0.
 * The file buffer must contain the header; this routine does not check its size.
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

/* The frame decoder kernel takes the decoder in EAX. */
/* Origine : 0x00412550 DecodeNextCdpFrame. */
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

