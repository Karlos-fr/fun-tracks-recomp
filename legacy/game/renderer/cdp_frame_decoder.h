#ifndef FUNTRACKS_CDP_FRAME_DECODER_H
#define FUNTRACKS_CDP_FRAME_DECODER_H

#include "renderer/cdp_decoder.h"

/* Original non-FPO kernel: EAX carries decoder; the wrapper owns the stack
 * argument. This is a register ABI, not an ordinary callable C function.
 */
extern long DecodeCdpFrameRegisterKernel(FtCdpDecoder *decoder);

/* Opcode handlers of the kernel (0x00499AD0..0x00499B8D). They share the
 * kernel's register state and are only reached through the dispatch table. */
void CdpDecodeEscapedLiteral(void);
void CdpDecodeSkip2(void);
void CdpDecodeSkip3(void);
void CdpDecodeSkip4(void);
void CdpDecodeSkip5(void);
void CdpDecodeSkipByteCount(void);
void CdpDecodeSkipWordCount(void);
void CdpDecodeFillRun(void);
void CdpDecodeFillLongRun(void);
void CdpDecodeLiteralPixel(void);
void CdpDecodeEndOfFrame(void);

/* 256 handler addresses indexed by opcode (0x00499B8D) and the decoder saved
 * by the kernel entry (0x00499F8D); both follow the kernel in the original. */
extern FtAddress32 g_FtCdpDecodeDispatchTable[256];
extern FtAddress32 g_FtCdpDecodeKernelDecoder;

#endif
