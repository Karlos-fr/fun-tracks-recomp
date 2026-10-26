/* Audit 2026-10-17: reconstructed bodies 0x00456B70-0x00456F8E inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
#include "renderer/graphics_dispatch.h"

/* Origine : 0x00456B70 InitializeDirectDrawSurfaceRecordPools. */
int32_t ft_render_initialize_direct_draw_surface_record_pools(void)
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
/* Recomp (étape 8.3) : le jeu remplissait ici deux tables d'appels (dorsal graphique, rendu
 * logiciel) que les routines suivantes appelaient avec des mots de 32 bits. Il n'y a qu'un dorsal
 * depuis l'étape 6 : elles appellent directement leur routine, avec ses vrais types. */
int ft_render_configure_graphics_backend(int backend)
{
    if (backend == 0) {
        ft_render_register_software_renderer_callbacks();
        return 1;
    }
    return 2;
}

/* Origine : 0x00456CA0 GraphicsBackendDispatch18. */
int32_t ft_render_copy_pixels_to_graphics_surface(
    unsigned char *source,
    int32_t source_pitch,
    int32_t source_x,
    int32_t source_y,
    int32_t width,
    int32_t height,
    FtGraphicsSurfaceRecord *surface,
    int32_t destination_x,
    int32_t destination_y)
{
    return ft_platform_copy_pixels_to_surface(source, source_pitch, source_x, source_y, width, height,
                                              surface, destination_x, destination_y);
}

/* Origine : 0x00456CE0 GraphicsBackendDispatch1C. */
int32_t ft_render_clear_graphics_surface(FtGraphicsSurfaceRecord *surface)
{
    return ft_platform_clear_surface(surface);
}

/* Origine : 0x00456CF0 InitializeGraphicsBackend. */
int ft_render_initialize_graphics_backend(void)
{
    if (!ft_platform_initialize_graphics_display()) {
        return 0;
    }
    return ft_render_software_renderer_callback00();
}

/* Origine : 0x00456D10 GraphicsBackendDispatch08. */
int32_t ft_render_reinitialize_graphics_backend(void)
{
    return ft_platform_reinitialize_graphics_display();
}

/* Origine : 0x00456D20 ShutdownGraphicsBackend. */
int ft_render_shutdown_graphics_backend(void)
{
    if (!ft_platform_shutdown_graphics_display()) {
        return 0;
    }
    return ft_render_software_renderer_callback04();
}

/* Origine : 0x00456D70 GraphicsBackendDispatch30. */
int32_t ft_render_upload_graphics_palette(const uint8_t *palette_rgb)
{
    return ft_platform_upload_rgb_palette(palette_rgb);
}

/* Origine : 0x00456D80 RestoreGraphicsSurfaces. */
int ft_render_restore_graphics_surfaces(void)
{
    return ft_platform_restore_surfaces();
}

/* Origine : 0x00456DC0 GraphicsBackendDispatch20. */
int32_t ft_render_flip_graphics_surface(FtGraphicsSurfaceRecord *surface)
{
    return ft_platform_flip_surface(surface);
}

/* Origine : 0x00456DF0 ConfigureSoftwareRenderTarget. */
int32_t ft_render_configure_software_render_target(
    FtAddress32 buffer,
    uint32_t pitch,
    uint32_t width,
    uint32_t height,
    uint32_t bits_per_pixel)
{
    return ft_render_configure_software_renderer_state(buffer, pitch, width, height, bits_per_pixel);
}

/* Origine : 0x00456E20 SoftwareRendererDispatch14. */
int32_t ft_render_set_software_viewport(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
    return ft_render_set_software_renderer_viewport(left, top, right, bottom);
}

/* Origine : 0x00456E50 SoftwareRendererDispatch1C. */
int32_t ft_render_draw_software_resource(const FtSoftwareRendererResourceHandle *resource, const int32_t *position,
                                         const FtSoftwareRendererTransform *transform)
{
    return ft_render_submit_software_renderer_resource((FtAddress32)resource, (FtAddress32)position, transform);
}

/* Origine : 0x00456E70 SoftwareRendererDispatch20. */
FtSoftwareRendererResourceHandle *ft_render_manage_software_resource_handle(const FtSpriteDescriptor *descriptor,
                                                                            FtSoftwareRendererResourceHandle *handle)
{
    return ft_render_manage_software_renderer_resource_handle(descriptor, handle);
}

/* Origine : 0x004BA6D8 g_FtGraphicsWidth. */
int32_t g_graphics_width=640;
/* Origine : 0x004BA6DC g_FtGraphicsHeight. */
int32_t g_graphics_height=480;
/* Origine : 0x004BA6E0 g_FtGraphicsColorDepth. */
int32_t g_graphics_color_depth=8;
/* Origine : 0x004BA6E4 g_FtGraphicsOptionByOffset4BA6E4. */
int32_t g_graphics_back_buffer_count=1;

/* Defined by game_lifecycle_graphics.c (0x004949A4). */
extern int32_t g_game_frame_presentation_mode;
/* Origine : 0x0050E688 g_FtGraphicsSurfaceStateByOffset50E688. */
FtGraphicsSurfaceRecords g_graphics_surface_records;
