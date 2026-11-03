/**
 * @file cdp_frame_decoder.c
 * @brief Décodage d'une image CDP en C, à l'identique du noyau assembleur d'origine.
 *
 * Origine : FUN_WIN.EXE 0x00499AB4-0x00499B8C (cdp_frame_decoder_asm.asm du decomp : entrée et
 * routines des codes, table de saut 0x00499B8D). Vérifié contre l'assembleur d'origine par
 * tests/units/cdp_frame_decoder_test.c.
 */
#include "game/video/cdp_frame_decoder.h"

/** Codes de l'interpréteur (les codes 0 à 245 sont des pixels). */
enum CdpCode {
    CDP_ESCAPED_PIXEL = 246,
    CDP_SKIP_2 = 247,
    CDP_SKIP_3 = 248,
    CDP_SKIP_4 = 249,
    CDP_SKIP_5 = 250,
    CDP_SKIP_BYTE_COUNT = 251,
    CDP_SKIP_WORD_COUNT = 252,
    CDP_SHORT_RUN = 253,
    CDP_LONG_RUN = 254,
    CDP_END_OF_FRAME = 255
};

/**
 * @brief Mot petit-boutiste de deux octets.
 * @param bytes Octets.
 * @return Le mot.
 */
static uint16_t read_word(const uint8_t *bytes)
{
    return (uint16_t)(bytes[0] | (bytes[1] << 8));
}

/**
 * @brief Décode l'image suivante dans pixels et avance la vidéo.
 * @param stream Vidéo ; après la dernière image, elle revient au début.
 * @param pixels Image 8 bits, modifiée sur place (les pixels sautés restent).
 * @return 1 si la vidéo continue, 0 si sa dernière image vient d'être décodée et qu'elle ne
 *         boucle pas. Origine : 0x00499AB4.
 */
int ft_video_decode_cdp_frame(FtCdpFrameStream *stream, uint8_t *pixels)
{
    const uint8_t *code = stream->cursor;
    uint8_t *out = pixels;

    for (;;) {
        uint8_t value = *code++;

        if (value < CDP_ESCAPED_PIXEL) {
            *out++ = value;
            continue;
        }
        switch (value) {
        case CDP_ESCAPED_PIXEL:
            *out++ = *code++;
            break;
        case CDP_SKIP_2:
        case CDP_SKIP_3:
        case CDP_SKIP_4:
        case CDP_SKIP_5:
            out += value - CDP_SKIP_2 + 2;
            break;
        case CDP_SKIP_BYTE_COUNT:
            out += *code++;
            break;
        case CDP_SKIP_WORD_COUNT:
            out += read_word(code);
            code += 2;
            break;
        case CDP_SHORT_RUN: {
            /* Octet bas : nombre (0 vaut 256, la boucle décompte avant de tester) ; octet haut :
             * couleur. */
            uint8_t count = code[0];
            uint8_t color = code[1];

            code += 2;
            do {
                *out++ = color;
            } while (--count != 0);
            break;
        }
        case CDP_LONG_RUN: {
            uint16_t count = read_word(code);
            uint8_t color = code[2];

            code += 3;
            do {
                *out++ = color;
            } while (--count != 0);
            break;
        }
        default: /* CDP_END_OF_FRAME */
            stream->cursor = code;
            ++stream->frame_index;
            if (stream->frame_index == stream->frame_count) {
                stream->cursor = stream->frames_start;
                stream->frame_index = 0;
                if (stream->loop_mode != 1) {
                    return 0;
                }
            }
            return 1;
        }
    }
}
