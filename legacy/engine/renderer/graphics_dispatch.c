/* Audit 2026-10-17: reconstructed bodies 0x00456B70-0x00456F8E inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
#include "renderer/graphics_dispatch.h"

/* Origine : 0x00456B70 InitializeDirectDrawSurfaceRecordPools. */
long ft_render_initialize_direct_draw_surface_record_pools(void)
{
    FtGraphicsSurfaceRecord *record;

    record = &g_graphics_surface_records.primary;
    do {
        initialize_direct_draw_surface_record(record, FT_GRAPHICS_SURFACE_POOL_PRIMARY);
        ++record;
    } while (record < g_graphics_surface_records.offscreen);

    record = g_graphics_surface_records.back_buffers;
    do {
        initialize_direct_draw_surface_record(record, FT_GRAPHICS_SURFACE_POOL_BACK_BUFFER);
        ++record;
    } while (record < &g_graphics_surface_records.primary);

    record = g_graphics_surface_records.offscreen;
    do {
        initialize_direct_draw_surface_record(record, FT_GRAPHICS_SURFACE_POOL_OFFSCREEN);
        ++record;
    } while (record < g_graphics_surface_records.offscreen + FT_GRAPHICS_MAX_OFFSCREEN_SURFACES);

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
    return g_graphics_backend_slot00_by_offset(a0, a1, a2, a3);
}

/* Origine : 0x00456C60 GraphicsBackendDispatch14. */
long ft_render_blit_graphics_surface(
    unsigned long a0,
    unsigned long a1,
    unsigned long a2,
    unsigned long a3,
    unsigned long a4,
    unsigned long a5,
    unsigned long a6,
    unsigned long a7)
{
    return g_graphics_backend_dispatch14(
        a0, a1, a2, a3, a4, a5, a6, a7);
}

/* Origine : 0x00456CA0 GraphicsBackendDispatch18. */
long ft_render_copy_pixels_to_graphics_surface(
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
    return g_graphics_backend_slot18_by_offset(
        a0, a1, a2, a3, a4, a5, a6, a7, a8);
}

/* Origine : 0x00456CE0 GraphicsBackendDispatch1C. */
long ft_render_clear_graphics_surface(unsigned long a0)
{
    return g_graphics_backend_slot1c_by_offset(a0);
}

/* Origine : 0x00456CF0 InitializeGraphicsBackend. */
int ft_render_initialize_graphics_backend(void)
{
    FtNoArgIntFn initialize;

    initialize = g_graphics_backend_initialize;
    if (!initialize()) {
        return 0;
    }
    return g_software_renderer_post_initialize();
}

/* Origine : 0x00456D10 GraphicsBackendDispatch08. */
long ft_render_reinitialize_graphics_backend(void)
{
    return g_graphics_backend_slot08_by_offset();
}

/* Origine : 0x00456D20 ShutdownGraphicsBackend. */
int ft_render_shutdown_graphics_backend(void)
{
    FtNoArgIntFn shutdown;

    shutdown = g_graphics_backend_slot0c_by_offset;
    if (!shutdown()) {
        return 0;
    }
    return g_software_renderer_slot04_by_offset();
}

/* Origine : 0x00456D40 GraphicsBackendDispatch28. */
long ft_render_lock_graphics_surface(unsigned long a0, unsigned long a1)
{
    return g_graphics_backend_slot28_by_offset(a0, a1);
}

/* Origine : 0x00456D60 GraphicsBackendDispatch2C. */
long ft_render_unlock_graphics_surface(unsigned long a0)
{
    return g_graphics_backend_slot2c_by_offset(a0);
}

/* Origine : 0x00456D70 GraphicsBackendDispatch30. */
long ft_render_upload_graphics_palette(unsigned long a0)
{
    return g_graphics_backend_palette_or_upload(a0);
}

/* Origine : 0x00456D80 RestoreGraphicsSurfaces. */
int ft_render_restore_graphics_surfaces(void)
{
    return g_graphics_backend_restore_surfaces();
}

/* Origine : 0x00456D90 GraphicsBackendDispatch10. */
long ft_render_graphics_backend_dispatch10(
    unsigned long a0, unsigned long a1, unsigned long a2, unsigned long a3, unsigned long a4)
{
    return g_graphics_backend_slot10_by_offset(a0, a1, a2, a3, a4);
}

/* Origine : 0x00456DC0 GraphicsBackendDispatch20. */
long ft_render_flip_graphics_surface(unsigned long a0)
{
    return g_graphics_backend_slot20_by_offset(a0);
}

/* Origine : 0x00456DD0 SoftwareRendererDispatch08. */
long ft_render_software_renderer_dispatch08(void)
{
    return g_software_renderer_slot08_by_offset();
}

/* Origine : 0x00456DE0 SoftwareRendererDispatch0C. */
long ft_render_software_renderer_dispatch0c(unsigned long a0)
{
    return g_software_renderer_slot0c_by_offset(a0);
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

    configure = g_software_renderer_configure_target;
    return configure(target, width, height, parameter4, parameter5);
}

/* Origine : 0x00456E20 SoftwareRendererDispatch14. */
long ft_render_set_software_viewport(
    unsigned long a0, unsigned long a1, unsigned long a2, unsigned long a3)
{
    return g_software_renderer_set_viewport(a0, a1, a2, a3);
}

/* Origine : 0x00456E40 SoftwareRendererDispatch18. */
long ft_render_process_software_list(unsigned long a0)
{
    return g_software_renderer_slot18_by_offset(a0);
}

/* Origine : 0x00456E50 SoftwareRendererDispatch1C. */
long ft_render_draw_software_resource(
    unsigned long a0, unsigned long a1, unsigned long a2)
{
    return g_software_renderer_slot1c_by_offset(a0, a1, a2);
}

/* Origine : 0x00456E70 SoftwareRendererDispatch20. */
long ft_render_manage_software_resource_handle(unsigned long a0, unsigned long a1)
{
    return g_software_renderer_slot20_by_offset(a0, a1);
}

/* Origine : 0x00456E90 SoftwareRendererDispatch24. */
long ft_render_software_renderer_dispatch24(unsigned long a0, unsigned long a1)
{
    return g_software_renderer_slot24_by_offset(a0, a1);
}

/* Origine : 0x00456EB0 SoftwareRendererDispatch28. */
long ft_render_software_renderer_dispatch28(unsigned long a0)
{
    return g_software_renderer_slot28_by_offset(a0);
}

/* Origine : 0x00456EC0 SoftwareRendererDispatch2C. */
long ft_render_software_renderer_dispatch2c(unsigned long a0, unsigned long a1)
{
    return g_software_renderer_slot2c_by_offset(a0, a1);
}

/* Origine : 0x00456EE0 SoftwareRendererDispatch30. */
long ft_render_software_renderer_dispatch30(unsigned long a0)
{
    return g_software_renderer_slot30_by_offset(a0);
}

/* Origine : 0x00456EF0 SoftwareRendererDispatch38. */
long ft_render_manage_software_descriptor(unsigned long a0, unsigned long a1)
{
    return g_software_renderer_slot38_by_offset(a0, a1);
}

/* Origine : 0x00456F10 SoftwareRendererDispatch34. */
long ft_render_copy_software_descriptor_deep(unsigned long a0, unsigned long a1)
{
    return g_software_renderer_slot34_by_offset(a0, a1);
}

/* Origine : 0x00456F30 SoftwareRendererDispatch3C. */
long ft_render_release_software_descriptor_copy(unsigned long a0)
{
    return g_software_renderer_slot3c_by_offset(a0);
}

/* Origine : 0x00456F40 SoftwareRendererDispatch40. */
long ft_render_copy_software_descriptor(unsigned long a0, unsigned long a1)
{
    return g_software_renderer_slot40_by_offset(a0, a1);
}

/* Origine : 0x00456F60 SoftwareRendererDispatch44. */
long ft_render_call_software_resource_callback(unsigned long a0)
{
    return g_software_renderer_slot44_by_offset(a0);
}

/* Origine : 0x00456F70 SoftwareRendererGetConfigDispatch. */
long ft_render_software_renderer_get_config_dispatch(unsigned long a0)
{
    return g_software_renderer_get_config(a0);
}

/* Origine : 0x00456F80 SoftwareRendererApplyConfigDispatch. */
long ft_render_software_renderer_apply_config_dispatch(unsigned long a0)
{
    return g_software_renderer_apply_config(a0);
}


/* Display mode (0x004BA6D8-0x004BA6E7). The engine library's data follows
 * the order in which LINK pulled its members: this block sits between the
 * data of the LFT font object (pulled second) and the software renderer's
 * (pulled fourth), so it belongs to this object, pulled third. In
 * directdraw_backend.c it made LINK pull that object at the first game
 * reference, ten members too early. */
/** Chaîne de version en tête des données du module d'origine ; aucune routine ne la lit. */
/* Origine : 0x004BA6D0 g_FtString004BA6D0. */
char g_render_graphics_version_string[] = "1.01.0";
/* Origine : 0x004BA6D8 g_FtGraphicsWidth. */
int32_t g_graphics_width=640;
/* Origine : 0x004BA6DC g_FtGraphicsHeight. */
int32_t g_graphics_height=480;
/* Origine : 0x004BA6E0 g_FtGraphicsColorDepth. */
int32_t g_graphics_color_depth=8;
/* Origine : 0x004BA6E4 g_FtGraphicsOptionByOffset4BA6E4. */
int32_t g_graphics_back_buffer_count=1;

/* Defined by game_lifecycle_graphics.c (0x004949A4). */
extern long g_game_frame_presentation_mode;
/* Origine : 0x0050E688 g_FtGraphicsSurfaceStateByOffset50E688. */
FtGraphicsSurfaceRecords g_graphics_surface_records;

/** Deux mots jamais lus qui ferment les données du module d'origine (0, puis 1.0f). */
/* Origine : 0x004BA6E8 g_FtObservedAbsoluteData_004BA6E8. */
unsigned char g_graphics_dispatch_trailing_words[8] = { 0, 0, 0, 0, 0, 0, 0x80, 0x3F };
