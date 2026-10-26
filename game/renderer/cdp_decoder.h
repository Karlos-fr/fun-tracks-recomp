/**
 * @file cdp_decoder.h
 * @brief Vidéos CDP : palette, préparation du décodeur et image suivante.
 */
#ifndef FUNTRACKS_CDP_DECODER_H
#define FUNTRACKS_CDP_DECODER_H

#include "game/base_types.h"
#include "render/software/graphics_dispatch.h"
#include "game/renderer/cdp_types.h"



/** Envoie au pilote graphique les 256 couleurs qui suivent l'en-tête du fichier CDP. */
int32_t ft_gfx_upload_cdp_palette(const FtCdpDecoder *decoder);
/* Returns 1 for a CDP version 100 header, otherwise 0; no buffer-size check. */
/** Prépare le décodeur depuis le fichier CDP chargé ; rend 1 pour
 *  un en-tête CDP de version 100, sinon 0. */
int32_t ft_gfx_initialize_cdp_decoder_from_file_data(FtCdpDecoder *decoder);
/* Returns -1 for an invalid descriptor, otherwise the kernel status (0 or 1). */
/** Décode l'image suivante de la vidéo ; rend 0 en fin de vidéo. */
int32_t ft_gfx_decode_next_cdp_frame(FtCdpDecoder *decoder);


#endif
