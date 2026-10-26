/**
 * @file cdp_types.h
 * @brief Fichier CDP et état du décodeur, d'après 0x004124C0 et 0x00412550.
 */
#ifndef FUNTRACKS_CDP_TYPES_H
#define FUNTRACKS_CDP_TYPES_H

#include "game/base_types.h"
#include "game/video/cdp_file.h"

/* CDP file and decoder layouts proved by 0x004124C0 and 0x00412550. */
#pragma pack(push, 1)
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
