/* Audit 2026-10-17: reconstructed bodies 0x00456B70-0x00456F8E inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
#include "renderer/graphics_dispatch.h"

/* Origine : 0x00456B70 InitializeDirectDrawSurfaceRecordPools. */
long ft_render_initialize_direct_draw_surface_record_pools(void)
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

/* Origine : 0x00456C20 ConfigureGraphicsBackend. */
int ft_render_configure_graphics_backend(int backend)
{
    if (backend == 0) {
        ft_platform_register_direct_draw_backend_callbacks();
        ft_render_register_software_renderer_callbacks();
        return 1;
    }
    return 2;
}

/* Origine : 0x00456C40 GraphicsBackendDispatch00. */
long ft_render_graphics_backend_dispatch00(
    unsigned long a0, unsigned long a1, unsigned long a2, unsigned long a3)
{
    return g_FtGraphicsBackendSlot00ByOffset(a0, a1, a2, a3);
}

/* Origine : 0x00456C60 GraphicsBackendDispatch14. */
long ft_render_graphics_backend_dispatch14(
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

/* Origine : 0x00456CA0 GraphicsBackendDispatch18. */
long ft_render_graphics_backend_dispatch18(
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

/* Origine : 0x00456CE0 GraphicsBackendDispatch1C. */
long ft_render_graphics_backend_dispatch1c(unsigned long a0)
{
    return g_FtGraphicsBackendSlot1CByOffset(a0);
}

/* Origine : 0x00456CF0 InitializeGraphicsBackend. */
int ft_render_initialize_graphics_backend(void)
{
    FtNoArgIntFn initialize;

    initialize = g_FtGraphicsBackendInitialize;
    if (!initialize()) {
        return 0;
    }
    return g_FtSoftwareRendererPostInitialize();
}

/* Origine : 0x00456D10 GraphicsBackendDispatch08. */
long ft_render_graphics_backend_dispatch08(void)
{
    return g_FtGraphicsBackendSlot08ByOffset();
}

/* Origine : 0x00456D20 ShutdownGraphicsBackend. */
int ft_render_shutdown_graphics_backend(void)
{
    FtNoArgIntFn shutdown;

    shutdown = g_FtGraphicsBackendSlot0CByOffset;
    if (!shutdown()) {
        return 0;
    }
    return g_FtSoftwareRendererSlot04ByOffset();
}

/* Origine : 0x00456D40 GraphicsBackendDispatch28. */
long ft_render_graphics_backend_dispatch28(unsigned long a0, unsigned long a1)
{
    return g_FtGraphicsBackendSlot28ByOffset(a0, a1);
}

/* Origine : 0x00456D60 GraphicsBackendDispatch2C. */
long ft_render_graphics_backend_dispatch2c(unsigned long a0)
{
    return g_FtGraphicsBackendSlot2CByOffset(a0);
}

/* Origine : 0x00456D70 GraphicsBackendDispatch30. */
long ft_render_graphics_backend_dispatch30(unsigned long a0)
{
    return g_FtGraphicsBackendPaletteOrUpload(a0);
}

/* Origine : 0x00456D80 RestoreGraphicsSurfaces. */
int ft_render_restore_graphics_surfaces(void)
{
    return g_FtGraphicsBackendRestoreSurfaces();
}

/* Origine : 0x00456D90 GraphicsBackendDispatch10. */
long ft_render_graphics_backend_dispatch10(
    unsigned long a0, unsigned long a1, unsigned long a2, unsigned long a3, unsigned long a4)
{
    return g_FtGraphicsBackendSlot10ByOffset(a0, a1, a2, a3, a4);
}

/* Origine : 0x00456DC0 GraphicsBackendDispatch20. */
long ft_render_graphics_backend_dispatch20(unsigned long a0)
{
    return g_FtGraphicsBackendSlot20ByOffset(a0);
}

/* Origine : 0x00456DD0 SoftwareRendererDispatch08. */
long ft_render_software_renderer_dispatch08(void)
{
    return g_FtSoftwareRendererSlot08ByOffset();
}

/* Origine : 0x00456DE0 SoftwareRendererDispatch0C. */
long ft_render_software_renderer_dispatch0c(unsigned long a0)
{
    return g_FtSoftwareRendererSlot0CByOffset(a0);
}

/* Origine : 0x00456DF0 ConfigureSoftwareRenderTarget. */
long ft_render_configure_software_render_target(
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

/* Origine : 0x00456E20 SoftwareRendererDispatch14. */
long ft_render_software_renderer_dispatch14(
    unsigned long a0, unsigned long a1, unsigned long a2, unsigned long a3)
{
    return g_FtSoftwareRendererSetViewport(a0, a1, a2, a3);
}

/* Origine : 0x00456E40 SoftwareRendererDispatch18. */
long ft_render_software_renderer_dispatch18(unsigned long a0)
{
    return g_FtSoftwareRendererSlot18ByOffset(a0);
}

/* Origine : 0x00456E50 SoftwareRendererDispatch1C. */
long ft_render_software_renderer_dispatch1c(
    unsigned long a0, unsigned long a1, unsigned long a2)
{
    return g_FtSoftwareRendererSlot1CByOffset(a0, a1, a2);
}

/* Origine : 0x00456E70 SoftwareRendererDispatch20. */
long ft_render_software_renderer_dispatch20(unsigned long a0, unsigned long a1)
{
    return g_FtSoftwareRendererSlot20ByOffset(a0, a1);
}

/* Origine : 0x00456E90 SoftwareRendererDispatch24. */
long ft_render_software_renderer_dispatch24(unsigned long a0, unsigned long a1)
{
    return g_FtSoftwareRendererSlot24ByOffset(a0, a1);
}

/* Origine : 0x00456EB0 SoftwareRendererDispatch28. */
long ft_render_software_renderer_dispatch28(unsigned long a0)
{
    return g_FtSoftwareRendererSlot28ByOffset(a0);
}

/* Origine : 0x00456EC0 SoftwareRendererDispatch2C. */
long ft_render_software_renderer_dispatch2c(unsigned long a0, unsigned long a1)
{
    return g_FtSoftwareRendererSlot2CByOffset(a0, a1);
}

/* Origine : 0x00456EE0 SoftwareRendererDispatch30. */
long ft_render_software_renderer_dispatch30(unsigned long a0)
{
    return g_FtSoftwareRendererSlot30ByOffset(a0);
}

/* Origine : 0x00456EF0 SoftwareRendererDispatch38. */
long ft_render_software_renderer_dispatch38(unsigned long a0, unsigned long a1)
{
    return g_FtSoftwareRendererSlot38ByOffset(a0, a1);
}

/* Origine : 0x00456F10 SoftwareRendererDispatch34. */
long ft_render_software_renderer_dispatch34(unsigned long a0, unsigned long a1)
{
    return g_FtSoftwareRendererSlot34ByOffset(a0, a1);
}

/* Origine : 0x00456F30 SoftwareRendererDispatch3C. */
long ft_render_software_renderer_dispatch3c(unsigned long a0)
{
    return g_FtSoftwareRendererSlot3CByOffset(a0);
}

/* Origine : 0x00456F40 SoftwareRendererDispatch40. */
long ft_render_software_renderer_dispatch40(unsigned long a0, unsigned long a1)
{
    return g_FtSoftwareRendererSlot40ByOffset(a0, a1);
}

/* Origine : 0x00456F60 SoftwareRendererDispatch44. */
long ft_render_software_renderer_dispatch44(unsigned long a0)
{
    return g_FtSoftwareRendererSlot44ByOffset(a0);
}

/* Origine : 0x00456F70 SoftwareRendererGetConfigDispatch. */
long ft_render_software_renderer_get_config_dispatch(unsigned long a0)
{
    return g_FtSoftwareRendererGetConfig(a0);
}

/* Origine : 0x00456F80 SoftwareRendererApplyConfigDispatch. */
long ft_render_software_renderer_apply_config_dispatch(unsigned long a0)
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
