/**
 * @file cdp_frame_decoder.h
 * @brief Décodage d'une image d'une vidéo CDP (animations des menus) dans une image 8 bits.
 *
 * Origine : FUN_WIN.EXE 0x00499AB4 (noyau assembleur appelé par DecodeNextCdpFrame 0x00412550).
 * Chaque image est une suite de codes d'un octet qui écrivent l'image de gauche à droite et de
 * haut en bas ; les pixels sautés gardent la couleur de l'image précédente :
 * - 0 à 245 : un pixel de cette couleur ;
 * - 246 : un pixel de la couleur de l'octet suivant ;
 * - 247 à 250 : 2 à 5 pixels sautés ;
 * - 251 : pixels sautés, nombre sur l'octet suivant ; 252 : nombre sur les deux suivants ;
 * - 253 : mot suivant : nombre (octet bas, 0 vaut 256) et couleur (octet haut) d'une suite ;
 * - 254 : nombre sur deux octets (0 vaut 65 536), puis la couleur d'une suite ;
 * - 255 : fin de l'image.
 * Les nombres sur deux octets sont petit-boutistes.
 */
#ifndef FT_CDP_FRAME_DECODER_H
#define FT_CDP_FRAME_DECODER_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Position dans les images d'une vidéo CDP. */
typedef struct FtCdpFrameStream {
    const uint8_t *frames_start; /**< Première image (fin de l'en-tête et de la palette). */
    const uint8_t *cursor;       /**< Prochaine image à décoder. */
    uint16_t frame_count;        /**< Nombre d'images de la vidéo. */
    uint16_t frame_index;        /**< Numéro de la prochaine image. */
    uint16_t loop_mode;          /**< 1 : la vidéo recommence après sa dernière image. */
} FtCdpFrameStream;

/**
 * @brief Décode l'image suivante dans pixels et avance la vidéo.
 * @param stream Vidéo ; après la dernière image, elle revient au début.
 * @param pixels Image 8 bits, modifiée sur place (les pixels sautés restent).
 * @return 1 si la vidéo continue, 0 si sa dernière image vient d'être décodée et qu'elle ne
 *         boucle pas. Origine : 0x00499AB4.
 */
int ft_video_decode_cdp_frame(FtCdpFrameStream *stream, uint8_t *pixels);

#ifdef __cplusplus
}
#endif

#endif /* FT_CDP_FRAME_DECODER_H */
