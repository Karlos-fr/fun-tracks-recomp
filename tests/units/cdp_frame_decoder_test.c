/**
 * @file cdp_frame_decoder_test.c
 * @brief Banc d'essai : décodage CDP en C (game/video) contre le noyau assembleur d'origine.
 *
 * Origine de la référence : FUN_WIN.EXE 0x00499AB4 (tests/units/cdp_frame_decoder_asm.asm,
 * octets identiques à l'original après relocation). Des vidéos de codes tirés au hasard sont
 * décodées par les deux ; images, position dans la vidéo et valeurs rendues doivent concorder.
 */
#include "game/video/cdp_frame_decoder.h"
#include "tests/units/unit_test.h"

#include <stdlib.h>
#include <string.h>

#pragma pack(push, 1)
/** Décodeur dans la disposition lue par le noyau (FtCdpDecoder du jeu, 34 octets). */
typedef struct KernelCdpDecoder {
    const uint8_t *file_data;
    uint8_t *output_pixels;
    uint16_t frame_count;
    uint16_t loop_mode;
    uint16_t width;
    uint16_t height;
    const uint8_t *palette;
    uint16_t frame_index;
    uint32_t is_valid;
    const uint8_t *frames_start;
    const uint8_t *cursor;
} KernelCdpDecoder;
#pragma pack(pop)

/** Noyau d'origine (EAX = décodeur ; rend 1 ou 0 dans EAX). */
extern void ft_gfx_decode_cdp_frame_kernel(void);

/**
 * @brief Appelle le noyau d'origine avec ses registres.
 * @param decoder Décodeur du noyau.
 * @return Le résultat du noyau.
 */
static int decode_with_kernel(KernelCdpDecoder *decoder)
{
    int result;

    __asm {
        mov eax, decoder
        call ft_gfx_decode_cdp_frame_kernel
        mov result, eax
    }
    return result;
}

/** Nombre de vidéos essayées. */
#define TRIAL_COUNT 100000
/** Pixels écrits au plus par image (une image de 320 × 200). */
#define FRAME_BUDGET 64000
/** Taille des images de sortie. */
#define OUTPUT_SIZE FRAME_BUDGET
/** Taille maximale d'une vidéo, en octets de codes. */
#define STREAM_SIZE (4 * 80000)

/**
 * @brief Écrit une image de codes au hasard dont l'écriture reste dans le budget.
 * @param code Début de l'image.
 * @return Sa fin.
 */
static uint8_t *write_random_frame(uint8_t *code)
{
    uint32_t written = 0;
    int ops = (int)(ft_unit_random() % 600);

    while (ops-- > 0) {
        uint32_t room = FRAME_BUDGET - written;
        uint32_t kind = ft_unit_random() % 100;

        if (room < 300) {
            break;
        }
        if (kind < 50) {
            *code++ = (uint8_t)(ft_unit_random() % 246);
            written += 1;
        } else if (kind < 60) {
            *code++ = 246;
            *code++ = (uint8_t)ft_unit_random();
            written += 1;
        } else if (kind < 70) {
            uint8_t skip = (uint8_t)(247 + ft_unit_random() % 4);

            *code++ = skip;
            written += (uint32_t)(skip - 247 + 2);
        } else if (kind < 78) {
            uint8_t count = (uint8_t)ft_unit_random();

            *code++ = 251;
            *code++ = count;
            written += count;
        } else if (kind < 82) {
            uint16_t count = (uint16_t)(ft_unit_random() % (room < 2000 ? room : 2000));

            *code++ = 252;
            *code++ = (uint8_t)count;
            *code++ = (uint8_t)(count >> 8);
            written += count;
        } else if (kind < 95) {
            uint8_t count = (uint8_t)ft_unit_random();

            *code++ = 253;
            *code++ = count;
            *code++ = (uint8_t)ft_unit_random();
            written += count == 0 ? 256u : count;
        } else {
            /* Longue suite bornée à la place restante (0, qui vaut 65 536, ne tient pas). */
            uint16_t count = (uint16_t)(1 + ft_unit_random() % (room - 1));

            *code++ = 254;
            *code++ = (uint8_t)count;
            *code++ = (uint8_t)(count >> 8);
            *code++ = (uint8_t)ft_unit_random();
            written += count;
        }
    }
    *code++ = 255;
    return code;
}

/** @brief Banc du décodeur vidéo CDP (voir unit_test.h). */
int ft_unit_test_cdp_frame_decoder(void)
{
    uint8_t *stream = (uint8_t *)malloc(STREAM_SIZE);
    uint8_t *pixels_kernel = (uint8_t *)malloc(OUTPUT_SIZE);
    uint8_t *pixels_c = (uint8_t *)malloc(OUTPUT_SIZE);
    int trial;
    int failures = 0;

    for (trial = 0; trial < TRIAL_COUNT && failures < 5; ++trial) {
        KernelCdpDecoder kernel;
        FtCdpFrameStream video;
        uint16_t frame_count = (uint16_t)(1 + ft_unit_random() % 4);
        uint8_t *end = stream;
        int frame;
        int call;
        size_t index;

        for (frame = 0; frame < frame_count; ++frame) {
            end = write_random_frame(end);
        }
        for (index = 0; index < OUTPUT_SIZE; ++index) {
            pixels_kernel[index] = (uint8_t)ft_unit_random();
        }
        memcpy(pixels_c, pixels_kernel, OUTPUT_SIZE);
        memset(&kernel, 0, sizeof(kernel));
        kernel.output_pixels = pixels_kernel;
        kernel.frame_count = frame_count;
        kernel.loop_mode = (uint16_t)(ft_unit_random() % 3);
        kernel.frames_start = stream;
        kernel.cursor = stream;
        kernel.is_valid = 1;
        video.frames_start = stream;
        video.cursor = stream;
        video.frame_count = frame_count;
        video.frame_index = 0;
        video.loop_mode = kernel.loop_mode;
        /* Toutes les images, puis une de plus (retour au début). */
        for (call = 0; call <= frame_count; ++call) {
            int kernel_result = decode_with_kernel(&kernel);
            int c_result = ft_video_decode_cdp_frame(&video, pixels_c);

            if (kernel_result != c_result || kernel.cursor != video.cursor ||
                kernel.frame_index != video.frame_index ||
                memcmp(pixels_kernel, pixels_c, OUTPUT_SIZE) != 0) {
                ft_unit_report("décodeur CDP", trial, "image %d sur %u, boucle %u, résultat %d/%d", call,
                               (unsigned)frame_count, (unsigned)kernel.loop_mode, kernel_result, c_result);
                ++failures;
                break;
            }
        }
    }
    free(stream);
    free(pixels_kernel);
    free(pixels_c);
    return ft_unit_summary("décodeur CDP", trial, failures);
}
