/* Audit 2026-10-17: reconstructed bodies 0x00456B70-0x00456F8E inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
#include "renderer/graphics_dispatch.h"

// FUNCTION: FUNWIN 0x00456B70
long InitializeDirectDrawSurfaceRecordPools(void)
{
    FtDirectDrawSurfaceRecord *record;

    record = FT_DIRECTDRAW_PRIMARY_RECORD;
    do {
        InitializeDirectDrawSurfaceRecord(record, 0);
        ++record;
    } while (record < FT_DIRECTDRAW_SECOND_RECORDS);

    record = FT_DIRECTDRAW_FIRST_RECORDS;
    do {
        InitializeDirectDrawSurfaceRecord(record, 1);
        ++record;
    } while (record < FT_DIRECTDRAW_PRIMARY_RECORD);

    record = FT_DIRECTDRAW_SECOND_RECORDS;
    do {
        InitializeDirectDrawSurfaceRecord(record, 2);
        ++record;
    } while (record < FT_DIRECTDRAW_SECOND_RECORDS_END);

    return 1;
}

// FUNCTION: FUNWIN 0x00456C20
int ConfigureGraphicsBackend(int backend)
{
    if (backend == 0) {
        RegisterDirectDrawBackendCallbacks();
        RegisterSoftwareRendererCallbacks();
        return 1;
    }
    return 2;
}

// FUNCTION: FUNWIN 0x00456C40
long GraphicsBackendDispatch00(
    unsigned long a0, unsigned long a1, unsigned long a2, unsigned long a3)
{
    return g_FtGraphicsBackendSlot00ByOffset(a0, a1, a2, a3);
}

// FUNCTION: FUNWIN 0x00456C60
long GraphicsBackendDispatch14(
    unsigned long a0,
    unsigned long a1,
    unsigned long a2,
    unsigned long a3,
    unsigned long a4,
    unsigned long a5,
    unsigned long a6,
    unsigned long a7)
{
    return g_FtGraphicsBackendDispatch14(
        a0, a1, a2, a3, a4, a5, a6, a7);
}

// FUNCTION: FUNWIN 0x00456CA0
long GraphicsBackendDispatch18(
    unsigned long a0,
    unsigned long a1,
    unsigned long a2,
    unsigned long a3,
    unsigned long a4,
    unsigned long a5,
    unsigned long a6,
    unsigned long a7,
    unsigned long a8)
{
    return g_FtGraphicsBackendSlot18ByOffset(
        a0, a1, a2, a3, a4, a5, a6, a7, a8);
}

// FUNCTION: FUNWIN 0x00456CE0
long GraphicsBackendDispatch1C(unsigned long a0)
{
    return g_FtGraphicsBackendSlot1CByOffset(a0);
}

// FUNCTION: FUNWIN 0x00456CF0
int InitializeGraphicsBackend(void)
{
    FtNoArgIntFn initialize;

    initialize = g_FtGraphicsBackendInitialize;
    if (!initialize()) {
        return 0;
    }
    return g_FtSoftwareRendererPostInitialize();
}

// FUNCTION: FUNWIN 0x00456D10
long GraphicsBackendDispatch08(void)
{
    return g_FtGraphicsBackendSlot08ByOffset();
}

// FUNCTION: FUNWIN 0x00456D20
int ShutdownGraphicsBackend(void)
{
    FtNoArgIntFn shutdown;

    shutdown = g_FtGraphicsBackendSlot0CByOffset;
    if (!shutdown()) {
        return 0;
    }
    return g_FtSoftwareRendererSlot04ByOffset();
}

// FUNCTION: FUNWIN 0x00456D40
long GraphicsBackendDispatch28(unsigned long a0, unsigned long a1)
{
    return g_FtGraphicsBackendSlot28ByOffset(a0, a1);
}

// FUNCTION: FUNWIN 0x00456D60
long GraphicsBackendDispatch2C(unsigned long a0)
{
    return g_FtGraphicsBackendSlot2CByOffset(a0);
}

// FUNCTION: FUNWIN 0x00456D70
long GraphicsBackendDispatch30(unsigned long a0)
{
    return g_FtGraphicsBackendPaletteOrUpload(a0);
}

// FUNCTION: FUNWIN 0x00456D80
int RestoreGraphicsSurfaces(void)
{
    return g_FtGraphicsBackendRestoreSurfaces();
}

// FUNCTION: FUNWIN 0x00456D90
long GraphicsBackendDispatch10(
    unsigned long a0, unsigned long a1, unsigned long a2, unsigned long a3, unsigned long a4)
{
    return g_FtGraphicsBackendSlot10ByOffset(a0, a1, a2, a3, a4);
}

// FUNCTION: FUNWIN 0x00456DC0
long GraphicsBackendDispatch20(unsigned long a0)
{
    return g_FtGraphicsBackendSlot20ByOffset(a0);
}

// FUNCTION: FUNWIN 0x00456DD0
long SoftwareRendererDispatch08(void)
{
    return g_FtSoftwareRendererSlot08ByOffset();
}

// FUNCTION: FUNWIN 0x00456DE0
long SoftwareRendererDispatch0C(unsigned long a0)
{
    return g_FtSoftwareRendererSlot0CByOffset(a0);
}

// FUNCTION: FUNWIN 0x00456DF0
long ConfigureSoftwareRenderTarget(
    unsigned long target,
    unsigned long width,
    unsigned long height,
    unsigned long parameter4,
    unsigned long parameter5)
{
    FtConfigureTargetFn configure;

    configure = g_FtSoftwareRendererConfigureTarget;
    return configure(target, width, height, parameter4, parameter5);
}

// FUNCTION: FUNWIN 0x00456E20
long SoftwareRendererDispatch14(
    unsigned long a0, unsigned long a1, unsigned long a2, unsigned long a3)
{
    return g_FtSoftwareRendererSetViewport(a0, a1, a2, a3);
}

// FUNCTION: FUNWIN 0x00456E40
long SoftwareRendererDispatch18(unsigned long a0)
{
    return g_FtSoftwareRendererSlot18ByOffset(a0);
}

// FUNCTION: FUNWIN 0x00456E50
long SoftwareRendererDispatch1C(
    unsigned long a0, unsigned long a1, unsigned long a2)
{
    return g_FtSoftwareRendererSlot1CByOffset(a0, a1, a2);
}

// FUNCTION: FUNWIN 0x00456E70
long SoftwareRendererDispatch20(unsigned long a0, unsigned long a1)
{
    return g_FtSoftwareRendererSlot20ByOffset(a0, a1);
}

// FUNCTION: FUNWIN 0x00456E90
long SoftwareRendererDispatch24(unsigned long a0, unsigned long a1)
{
    return g_FtSoftwareRendererSlot24ByOffset(a0, a1);
}

// FUNCTION: FUNWIN 0x00456EB0
long SoftwareRendererDispatch28(unsigned long a0)
{
    return g_FtSoftwareRendererSlot28ByOffset(a0);
}

// FUNCTION: FUNWIN 0x00456EC0
long SoftwareRendererDispatch2C(unsigned long a0, unsigned long a1)
{
    return g_FtSoftwareRendererSlot2CByOffset(a0, a1);
}

// FUNCTION: FUNWIN 0x00456EE0
long SoftwareRendererDispatch30(unsigned long a0)
{
    return g_FtSoftwareRendererSlot30ByOffset(a0);
}

// FUNCTION: FUNWIN 0x00456EF0
long SoftwareRendererDispatch38(unsigned long a0, unsigned long a1)
{
    return g_FtSoftwareRendererSlot38ByOffset(a0, a1);
}

// FUNCTION: FUNWIN 0x00456F10
long SoftwareRendererDispatch34(unsigned long a0, unsigned long a1)
{
    return g_FtSoftwareRendererSlot34ByOffset(a0, a1);
}

// FUNCTION: FUNWIN 0x00456F30
long SoftwareRendererDispatch3C(unsigned long a0)
{
    return g_FtSoftwareRendererSlot3CByOffset(a0);
}

// FUNCTION: FUNWIN 0x00456F40
long SoftwareRendererDispatch40(unsigned long a0, unsigned long a1)
{
    return g_FtSoftwareRendererSlot40ByOffset(a0, a1);
}

// FUNCTION: FUNWIN 0x00456F60
long SoftwareRendererDispatch44(unsigned long a0)
{
    return g_FtSoftwareRendererSlot44ByOffset(a0);
}

// FUNCTION: FUNWIN 0x00456F70
long SoftwareRendererGetConfigDispatch(unsigned long a0)
{
    return g_FtSoftwareRendererGetConfig(a0);
}

// FUNCTION: FUNWIN 0x00456F80
long SoftwareRendererApplyConfigDispatch(unsigned long a0)
{
    return g_FtSoftwareRendererApplyConfig(a0);
}


/* Display mode (0x004BA6D8-0x004BA6E7). The engine library's data follows
 * the order in which LINK pulled its members: this block sits between the
 * data of the LFT font object (pulled second) and the software renderer's
 * (pulled fourth), so it belongs to this object, pulled third. In
 * directdraw_backend.c it made LINK pull that object at the first game
 * reference, ten members too early. */
/* Version string opening the file's data; no routine reads it. */
// GLOBAL: FUNWIN 0x004BA6D0
char g_FtString004BA6D0[] = "1.01.0";
// GLOBAL: FUNWIN 0x004BA6D8
int32_t g_FtGraphicsWidth=640;
// GLOBAL: FUNWIN 0x004BA6DC
int32_t g_FtGraphicsHeight=480;
// GLOBAL: FUNWIN 0x004BA6E0
int32_t g_FtGraphicsColorDepth=8;
// GLOBAL: FUNWIN 0x004BA6E4
int32_t g_FtGraphicsOptionByOffset4BA6E4=1;

/* Defined by game_lifecycle_graphics.c (0x004949A4). */
extern long g_FtFramePresentationModeByOffset4949A4;

// GLOBAL: FUNWIN 0x0050E688
unsigned char g_FtGraphicsSurfaceStateByOffset50E688[1248];

/* Unread words closing the file's data (0, then 1.0f). */
// GLOBAL: FUNWIN 0x004BA6E8
unsigned char g_FtObservedAbsoluteData_004BA6E8[8] = { 0, 0, 0, 0, 0, 0, 0x80, 0x3F };
