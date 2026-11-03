/**
 * @file graphics_backend.c
 * @brief Dorsal graphique du moteur, sur ft_render (remplace DirectDraw, 0x0045B7C0-0x0045C912).
 */
#include "platform/engine/graphics_backend.h"
#include "game/application/application_main_window.h"

#include "platform/ft_window.h"
#include "render/ft_render.h"

/**
 * @brief Marque une surface créée, à la taille du mode graphique courant.
 * @param record Surface.
 */
static void mark_surface_created(FtGraphicsSurfaceRecord *record)
{
    record->active = 1;
    record->restore_pending = 1;
    record->width = g_graphics_width;
    record->height = g_graphics_height;
    record->color_depth = g_graphics_color_depth;
}

/**
 * @brief Crée la surface primaire et les tampons arrière demandés (g_graphics_back_buffer_count).
 * @return 1, ou 0 si une surface manque.
 */
static int32_t create_display_surfaces(void)
{
    int32_t index;

    ft_render_initialize_direct_draw_surface_record_pools();
    if (g_graphics_back_buffer_count >= FT_GRAPHICS_MAX_BACK_BUFFERS) {
        return 0;
    }
    mark_surface_created(&g_graphics_surface_records.primary);
    for (index = 0; index < g_graphics_back_buffer_count; ++index) {
        mark_surface_created(&g_graphics_surface_records.back_buffers[index]);
    }
    return 1;
}

/* Origine : 0x0045B870 InitializeDirectDrawDisplay. */
/* Fenêtre, rendu et surfaces ; la palette part noire pour la couleur 0, blanche ailleurs. */
/** @brief Fenêtre, rendu et surfaces (voir graphics_backend.h). */
int32_t ft_platform_initialize_graphics_display(void)
{
    ft_render_initialize_direct_draw_surface_record_pools();
    if (!ft_window_create(g_application_window_title, g_app_fullscreen_graphics_mode_enabled,
                          FT_RENDER_DISPLAY_WIDTH, FT_RENDER_DISPLAY_HEIGHT)) {
        return 0;
    }
    if (!ft_render_create(g_graphics_width, g_graphics_height)) {
        return 0;
    }
    if (!create_display_surfaces()) {
        return 0;
    }
    ft_window_show();
    return 1;
}

/* Origine : 0x0045BEA0 ReinitializeDirectDrawDisplayResources. */
/* Changement de mode graphique : l'image prend la taille g_graphics_width × g_graphics_height. */
/**
 * @brief Changement de mode graphique : l'image prend la taille g_graphics_width × g_graphics_height
 *        (voir graphics_backend.h).
 */
int32_t ft_platform_reinitialize_graphics_display(void)
{
    if (!ft_render_set_image_size(g_graphics_width, g_graphics_height)) {
        return 0;
    }
    if (!create_display_surfaces()) {
        return 0;
    }
    ft_window_show();
    return 1;
}

/* Origine : 0x0045C190 ShutdownDirectDrawInterfaces. */
/** @brief Ferme l'affichage (ft_render) (voir graphics_backend.h). */
int32_t ft_platform_shutdown_graphics_display(void)
{
    ft_render_destroy();
    ft_render_initialize_direct_draw_surface_record_pools();
    return 1;
}

/** Observateur des images copiées vers l'écran (harnais), ou NULL. */
static void (*s_frame_observer)(const unsigned char *pixels, int pitch, int width, int height);
/** Observateur des palettes envoyées à l'écran (harnais), ou NULL. */
static void (*s_palette_observer)(const unsigned char *rgb);

/** @brief Observateurs des images et des palettes (voir graphics_backend.h). */
void ft_platform_set_frame_observers(void (*on_frame)(const unsigned char *pixels, int pitch, int width, int height),
                                     void (*on_palette)(const unsigned char *rgb))
{
    s_frame_observer = on_frame;
    s_palette_observer = on_palette;
}

/* Origine : 0x0045C300 CopyDirectDrawSurfacePixels. */
/* Copie un rectangle de pixels 8 bits vers une surface ; la surface primaire s'affiche aussitôt,
 * un tampon arrière à la bascule suivante. Renvoie 1, ou 0 si la surface n'existe pas. */
/** @brief Copie un rectangle de pixels 8 bits vers une surface (voir graphics_backend.h). */
int32_t ft_platform_copy_pixels_to_surface(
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
    const unsigned char *source_row;

    source_row = source + source_y * source_pitch + source_x;
    /* Observateur (harnais : chaque image copiée vers l'écran entre dans la trace). */
    if (s_frame_observer != NULL) {
        s_frame_observer(source_row, source_pitch, width, height);
    }

    if (surface->active == 0) {
        return 0;
    }
    ft_render_write_image(source_row, source_pitch, width, height, destination_x, destination_y);
    if (surface->pool == FT_GRAPHICS_SURFACE_POOL_PRIMARY) {
        ft_render_present();
    }
    return 1;
}

/* Origine : 0x0045C500 ClearDirectDrawSurfaceRecord. */
/* Bizarrerie d'origine : la boucle de 1997 indexait des mots de 32 bits avec lPitch (en octets) :
 * elle effaçait toute la surface, puis écrivait au-delà. Ici, l'image est seulement effacée. */
/** @brief Efface une surface (voir graphics_backend.h). */
int32_t ft_platform_clear_surface(FtGraphicsSurfaceRecord *record)
{
    if (record->active == 0) {
        return 0;
    }
    ft_render_clear_image();
    return 1;
}

/* Origine : 0x0045C5E0 FlipPrimaryDirectDrawSurfaceToBackBuffer. */
/* Affiche le tampon arrière record. Renvoie 1, ou 0 si ce n'est pas un tampon arrière créé. */
/** @brief Affiche un tampon arrière (voir graphics_backend.h). */
int32_t ft_platform_flip_surface(FtGraphicsSurfaceRecord *record)
{
    if (record->pool != FT_GRAPHICS_SURFACE_POOL_BACK_BUFFER) {
        return 0;
    }
    if (record->active == 0) {
        return 0;
    }
    ft_render_present();
    return 1;
}

/* Origine : 0x0045C800 UploadRgbPaletteToDirectDraw. */
/* Palette de 256 couleurs RGB (768 octets). */
/**
 * @brief Envoie une palette de 256 couleurs RGB (768 octets) à l'affichage, et à l'observateur du harnais
 *        s'il y en a un (voir graphics_backend.h).
 */
int32_t ft_platform_upload_rgb_palette(const uint8_t *source_rgb)
{
    /* Observateur (harnais : palette retenue pour la trace et les images). */
    if (s_palette_observer != NULL) {
        s_palette_observer(source_rgb);
    }

    ft_render_set_palette(source_rgb);
    return 1;
}

/* Origine : 0x0045C860 RestoreLostDirectDrawSurfaces. */
/* Les surfaces de DirectDraw pouvaient être perdues (changement d'application) ; l'image de
 * ft_render ne l'est jamais : renvoie 1 (aucune surface restaurée). */
/**
 * @brief Les surfaces de DirectDraw pouvaient être perdues (changement d'application)
 *        (voir graphics_backend.h).
 */
int32_t ft_platform_restore_surfaces(void)
{
    return 1;
}
