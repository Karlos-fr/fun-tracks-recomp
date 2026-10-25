#ifndef FUNTRACKS_CDP_DECODER_H
#define FUNTRACKS_CDP_DECODER_H

#include "base_types.h"

/* This unit owns no global data. */

/* CDP file and decoder layouts proved by 0x004124C0 and 0x00412550. */
#pragma pack(push, 1)
typedef struct FtCdpFileHeader {
    uint8_t signature[4];
    uint16_t version;
    uint16_t frame_count;
    uint16_t loop_mode;
    uint16_t width;
    uint16_t height;
    uint16_t reserved;
} FtCdpFileHeader;

typedef struct FtCdpDecoder {
    FtAddress32 file_data;
    FtAddress32 output_pixels;
    uint16_t frame_count;
    uint16_t loop_mode;
    uint16_t width;
    uint16_t height;
    FtAddress32 palette;
    uint16_t frame_index;
    uint32_t is_valid;
    FtAddress32 frame_stream_start;
    FtAddress32 frame_stream_cursor;
} FtCdpDecoder;
#pragma pack(pop)

/* Upload the 256 RGB colors stored immediately after the file header. */
long ft_gfx_upload_cdp_palette(const FtCdpDecoder *decoder);
/* Returns 1 for a CDP version 100 header, otherwise 0; no buffer-size check. */
long ft_gfx_initialize_cdp_decoder_from_file_data(FtCdpDecoder *decoder);
/* Returns -1 for an invalid descriptor, otherwise the kernel status (0 or 1). */
long ft_gfx_decode_next_cdp_frame(FtCdpDecoder *decoder);

extern long ft_render_graphics_backend_dispatch30(unsigned long palette_data);

#endif
