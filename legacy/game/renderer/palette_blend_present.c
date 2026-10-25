/*
 * Frame presentation and RGB palette limiting and interpolation: original code
 * 0x00446540-0x0044668C. Not part of race_render_runtime: the files between
 * 0x004462B0 and 0x00446530 each hold their own copy of 0.0 (0x0047AD68,
 * 0x0047AD88, 0x0047AD98, 0x0047ADA8), and a file's code stays in one piece.
 * Whether this code shares the file of WrapValueToPeriod (0x004464C0) is not
 * proven (no constant here). Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "renderer/palette_blend_present.h"
#include <stdlib.h>


#define FT_FRAME_PRESENTATION_MODE g_FtFramePresentationModeByOffset4949A4
#define FT_PRIMARY_SURFACE_RECORD ((unsigned long)(g_FtGraphicsSurfaceStateByOffset50E688 + 240))
#define FT_SOFTWARE_SURFACE_STATE ((unsigned long)g_FtGraphicsSurfaceStateByOffset50E688)
#define FT_FRAME_WIDTH g_FtFrameWidth
#define FT_FRAME_HEIGHT g_FtFrameHeight
#define FT_FRAME_BUFFER g_FtFrameBuffer

// FUNCTION: FUNWIN 0x00446540
/* Copy the frame to the primary surface in mode 1; otherwise copy to the
 * software surface and present it. Parameters: none. Returns: backend result.
 */
long PresentFrameImpl(void)
{
    long presentation_mode;

    presentation_mode = FT_FRAME_PRESENTATION_MODE;
    if (presentation_mode == 1) {
        return GraphicsBackendDispatch18(
            FT_FRAME_BUFFER,
            FT_FRAME_WIDTH,
            0,
            0,
            FT_FRAME_WIDTH,
            FT_FRAME_HEIGHT,
            FT_PRIMARY_SURFACE_RECORD,
            0,
            0);
    }
    (void)GraphicsBackendDispatch18(
        FT_FRAME_BUFFER,
        FT_FRAME_WIDTH,
        0,
        0,
        FT_FRAME_WIDTH,
        FT_FRAME_HEIGHT,
        FT_SOFTWARE_SURFACE_STATE,
        0,
        0);
    return GraphicsBackendDispatch20(FT_SOFTWARE_SURFACE_STATE);
}

// FUNCTION: FUNWIN 0x004465B0
/* Limit each of 768 RGB bytes to threshold steps from source_a toward source_b.
 * Parameters: source palettes and destination contain 768 bytes; threshold is
 * the signed maximum difference tested by the original. Returns: nothing.
 */
void __cdecl ClampRgbPaletteDifference(
    const unsigned char *source_a, const unsigned char *source_b,
    unsigned char *destination, long threshold)
{
    long i;
    unsigned char a;
    /* The union preserves the proven four-byte stack slot for this byte. */
    union BLocal { unsigned char b; long align; } bslot;
    long ai;
    i = 0;
    do {
        a = source_a[i];
        ai = (long)a;
        bslot.b = source_b[i];
        if (abs(ai - (long)bslot.b) <= threshold) {
            destination[i] = bslot.b;
        } else if ((long)bslot.b - ai < 0) {
            destination[i] = (unsigned char)(a - threshold);
        } else {
            destination[i] = (unsigned char)(a + threshold);
        }
        ++i;
    } while (i < 768);
}

// FUNCTION: FUNWIN 0x00446620
/* Interpolate 768 RGB bytes; factor >= 256 copies source_b.
 * Parameters: both sources and destination contain 768 bytes; factor uses
 * a scale of 256. Returns: nothing.
 */
void __cdecl BlendRgbPaletteBytes(
    const unsigned char *source_a, const unsigned char *source_b,
    unsigned char *destination, long factor)
{
    if (factor >= 256) {
        {
            long i_fast;
            const unsigned char *b = source_b;
            unsigned char *d = destination;
            /* MSVC based pointer retains indexed loads in the exact copy loop. */
            typedef const unsigned char __based(b) *BBP;
            BBP q;
            i_fast = 0;
            do {
                q = (BBP)(unsigned long)i_fast;
                d[i_fast] = *q;
                ++i_fast;
            } while (i_fast < 768);
        }
        return;
    }
    {
        const unsigned char *a = source_a;
        const unsigned char *b2 = source_b;
        unsigned char *d2 = destination;
        long i_blend;
        i_blend = 0;
        do {
            long delta;
            delta = (long)b2[i_blend] - (long)((const FtByteOne *)a)[i_blend].v;
            d2[i_blend] = (unsigned char)((long)((const FtByteOne *)a)[i_blend].v + (delta * factor) / 256);
            ++i_blend;
        } while (i_blend < 768);
    }
}

