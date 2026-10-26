#ifndef FUNTRACKS_CDP_FRAME_DECODER_H
#define FUNTRACKS_CDP_FRAME_DECODER_H

#include "renderer/cdp_decoder.h"

/* Original non-FPO kernel: EAX carries decoder; the wrapper owns the stack
 * argument. This is a register ABI, not an ordinary callable C function.
 */
extern int32_t ft_gfx_decode_cdp_frame_kernel(FtCdpDecoder *decoder);

/* Opcode handlers of the kernel (0x00499AD0..0x00499B8D). They share the
 * kernel's register state and are only reached through the dispatch table. */
void ft_gfx_cdp_decode_escaped_literal(void);
void ft_gfx_cdp_decode_skip_2(void);
void ft_gfx_cdp_decode_skip_3(void);
void ft_gfx_cdp_decode_skip_4(void);
void ft_gfx_cdp_decode_skip_5(void);
void ft_gfx_cdp_decode_skip_byte_count(void);
void ft_gfx_cdp_decode_skip_word_count(void);
void ft_gfx_cdp_decode_fill_run(void);
void ft_gfx_cdp_decode_fill_long_run(void);
void ft_gfx_cdp_decode_literal_pixel(void);
void ft_gfx_cdp_decode_end_of_frame(void);

/* 256 handler addresses indexed by opcode (0x00499B8D) and the decoder saved
 * by the kernel entry (0x00499F8D); both follow the kernel in the original. */
extern FtAddress32 g_gfx_cdp_decode_dispatch_table[256];
extern FtAddress32 g_gfx_cdp_decode_kernel_decoder;

#endif
