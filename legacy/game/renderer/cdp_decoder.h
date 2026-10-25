#ifndef FUNTRACKS_CDP_DECODER_H
#define FUNTRACKS_CDP_DECODER_H

#include "base_types.h"
#include "renderer/cdp_types.h"

/* This unit owns no global data. */


/* Upload the 256 RGB colors stored immediately after the file header. */
long ft_gfx_upload_cdp_palette(const FtCdpDecoder *decoder);
/* Returns 1 for a CDP version 100 header, otherwise 0; no buffer-size check. */
long ft_gfx_initialize_cdp_decoder_from_file_data(FtCdpDecoder *decoder);
/* Returns -1 for an invalid descriptor, otherwise the kernel status (0 or 1). */
long ft_gfx_decode_next_cdp_frame(FtCdpDecoder *decoder);

extern long ft_render_graphics_backend_dispatch30(unsigned long palette_data);

#endif
