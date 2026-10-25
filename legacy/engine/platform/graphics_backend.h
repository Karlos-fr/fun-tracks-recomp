#ifndef FUNTRACKS_GRAPHICS_BACKEND_H
#define FUNTRACKS_GRAPHICS_BACKEND_H

/*
 * Dorsal graphique du moteur (cases de ConfigureGraphicsBackend), sur ft_render.
 * Recomp (étape 6) : remplace celui de DirectDraw (0x0045B7C0-0x0045C912) ; le jeu garde ses
 * enregistrements de surfaces, ft_render reçoit l'image et la palette.
 */
#include "base_types.h"
#include "platform/graphics.h"

extern int32_t g_app_fullscreen_graphics_mode_enabled;
extern char g_application_window_title[11];
extern int32_t g_graphics_width;
extern int32_t g_graphics_height;
extern int32_t g_graphics_color_depth;
extern int32_t g_graphics_back_buffer_count;
extern FtCodePtr32 g_graphics_backend_initialize;
extern FtCodePtr32 g_graphics_backend_slot08_by_offset;
extern FtCodePtr32 g_graphics_backend_slot0c_by_offset;
extern FtCodePtr32 g_graphics_backend_slot18_by_offset;
extern FtCodePtr32 g_graphics_backend_slot1c_by_offset;
extern FtCodePtr32 g_graphics_backend_slot20_by_offset;
extern FtCodePtr32 g_graphics_backend_palette_or_upload;
extern FtCodePtr32 g_graphics_backend_restore_surfaces;

int32_t ft_platform_register_graphics_backend_callbacks(void);

int32_t ft_platform_initialize_graphics_display(void);

int32_t ft_platform_reinitialize_graphics_display(void);

int32_t ft_platform_shutdown_graphics_display(void);

int32_t ft_platform_copy_pixels_to_surface(
    unsigned char *source,
    int32_t source_pitch,
    int32_t source_x,
    int32_t source_y,
    int32_t width,
    int32_t height,
    FtGraphicsSurfaceRecord *surface,
    int32_t destination_x,
    int32_t destination_y);

int32_t ft_platform_clear_surface(FtGraphicsSurfaceRecord *record);

int32_t ft_platform_flip_surface(FtGraphicsSurfaceRecord *record);

int32_t ft_platform_upload_rgb_palette(const uint8_t *source_rgb);

int32_t ft_platform_restore_surfaces(void);

extern long ft_render_initialize_direct_draw_surface_record_pools(void);

#endif /* FUNTRACKS_GRAPHICS_BACKEND_H */
