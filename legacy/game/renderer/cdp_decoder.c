/* Audit 2026-10-17: reconstructed bodies 0x004124A0-0x0041257F inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
#include "renderer/cdp_decoder.h"
#include "renderer/cdp_frame_decoder.h"

/* Origine : 0x004124A0 UploadCdpPalette. */
long ft_gfx_upload_cdp_palette(const FtCdpDecoder *decoder)
{
    return ft_render_graphics_backend_dispatch30(decoder->file_data + 16);
}

/* Origine : 0x004124C0 InitializeCdpDecoderFromFileData. */
/*
 * Parameters: decoder holds the address of the loaded CDP file.
 * Returns: 1 for a CDP version 100 header, otherwise 0.
 * The file buffer must contain the header; this routine does not check its size.
 */
long ft_gfx_initialize_cdp_decoder_from_file_data(FtCdpDecoder *decoder)
{
    const FtCdpFileHeader *header;

    header = (const FtCdpFileHeader *)decoder->file_data;
    decoder->is_valid = 0;
    /* Signature: "CDP" followed by a zero byte. */
    if (header->signature[0] == 'C' &&
        header->signature[1] == 'D' &&
        header->signature[2] == 'P' &&
        header->signature[3] == 0) {
        if (header->version != 100) {
            return 0;
        }

        decoder->palette = decoder->file_data + 16;
        decoder->frame_stream_start = decoder->file_data + 784;
        decoder->frame_stream_cursor = decoder->file_data + 784;
        decoder->frame_count = header->frame_count;
        decoder->loop_mode = header->loop_mode;
        decoder->width = header->width;
        decoder->height = header->height;
        decoder->is_valid = 1;
        decoder->frame_index = 0;
        return 1;
    }

    return 0;
}

/* The frame decoder kernel takes the decoder in EAX. */
// ABI BRIDGE: FUNWIN 0x00412550
/* Origine : 0x00412550 DecodeNextCdpFrame. */
long ft_gfx_decode_next_cdp_frame(FtCdpDecoder *decoder)
{
    FtCdpDecoder *kernel_decoder;
    long result;

    if (!decoder->is_valid) {
        return -1;
    }

    /* The kernel takes its decoder in EAX; the pointer goes through a local
     * so the asm block loads it from the frame like the original. */
    kernel_decoder = decoder;
#if defined(_MSC_VER) && defined(_M_IX86)
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov eax, kernel_decoder
        call DecodeCdpFrameRegisterKernel
        mov ebx, ebx
        mov esi, esi
        mov edi, edi
        mov result, eax
    }
#else
    result = DecodeCdpFrameRegisterKernel(kernel_decoder);
#endif
    return result;
}

