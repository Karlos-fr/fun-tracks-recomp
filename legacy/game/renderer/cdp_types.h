#ifndef FUNTRACKS_CDP_TYPES_H
#define FUNTRACKS_CDP_TYPES_H

#include "base_types.h"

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
    uint8_t *file_data;
    uint8_t *output_pixels;
    uint16_t frame_count;
    uint16_t loop_mode;
    uint16_t width;
    uint16_t height;
    uint8_t *palette;
    uint16_t frame_index;
    uint32_t is_valid;
    uint8_t *frame_stream_start;
    uint8_t *frame_stream_cursor;
} FtCdpDecoder;
#pragma pack(pop)

#endif
