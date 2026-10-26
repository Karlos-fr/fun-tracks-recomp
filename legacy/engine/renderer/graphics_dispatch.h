#ifndef FUNTRACKS_GRAPHICS_DISPATCH_H
#define FUNTRACKS_GRAPHICS_DISPATCH_H
/*
 * Graphics backend and software renderer dispatch wrappers.
 *
 * Probable original compilation unit: 0x00456B70-0x00456F8F
 * Compiler profile: MSVC 4.2 /O2
 */
#include "platform/graphics.h"
#include "renderer/software_renderer.h"
#include "renderer/sprite_descriptor.h"
#include "platform/graphics_backend.h"

/* Vide un enregistrement de surface et le range dans la réserve pool. */
static __inline void initialize_direct_draw_surface_record(
    FtGraphicsSurfaceRecord *record,
    uint32_t pool)
{
    record->active = 0;
    record->restore_pending = 0;
    record->locked = 0;
    record->lock_mode = 0;
    record->lock_address = 0;
    record->pixels = 0;
    record->pitch_bytes = 0;
    record->width = 0;
    record->height = 0;
    record->color_depth = 0;
    record->pool = pool;
    record->surface = 0;
}


int32_t ft_render_initialize_direct_draw_surface_record_pools(void);
/* Types nommés par leur étiquette : en-têtes qui s'incluent mutuellement. */
struct FtSoftwareRendererTransform;
struct FtRendererResourceDescriptor;
struct FtSoftwareRendererConfig;
int ft_render_configure_graphics_backend(int backend);
/** Copie des pixels 8 bits de la mémoire vers une surface (case 0x18). */
int32_t ft_render_copy_pixels_to_graphics_surface(
    unsigned char *source,
    int32_t source_pitch,
    int32_t source_x,
    int32_t source_y,
    int32_t width,
    int32_t height,
    FtGraphicsSurfaceRecord *surface,
    int32_t destination_x,
    int32_t destination_y);
/** Efface une surface (case 0x1C). */
int32_t ft_render_clear_graphics_surface(FtGraphicsSurfaceRecord *surface);
int ft_render_initialize_graphics_backend(void);
/** Recrée les surfaces et la palette du dorsal graphique (case 0x08 : ft_platform_reinitialize_graphics_display). */
int32_t ft_render_reinitialize_graphics_backend(void);
int ft_render_shutdown_graphics_backend(void);
/** Envoie une palette de 256 couleurs RGB au dorsal (case 0x30). */
int32_t ft_render_upload_graphics_palette(const uint8_t *palette_rgb);
int ft_render_restore_graphics_surfaces(void);
/** Affiche un tampon arrière (case 0x20). */
int32_t ft_render_flip_graphics_surface(FtGraphicsSurfaceRecord *surface);
/** Image où trace le rendu logiciel (case 0x10). */
int32_t ft_render_configure_software_render_target(
    FtAddress32 buffer,
    uint32_t pitch,
    uint32_t width,
    uint32_t height,
    uint32_t bits_per_pixel);
/** Fixe la fenêtre de tracé du rendu logiciel (case 0x14). */
int32_t ft_render_set_software_viewport(int32_t left, int32_t top, int32_t right, int32_t bottom);
/** Trace une liste de commandes du rendu logiciel (case 0x18). */
int32_t ft_render_process_software_list(FtAddress32 list);
/** Trace une image du rendu logiciel à une position (x, y en 256e de pixel), avec une
 *  transformation facultative (case 0x1C). */
int32_t ft_render_draw_software_resource(const FtSoftwareRendererResourceHandle *resource, const int32_t *position,
                                         const struct FtSoftwareRendererTransform *transform);
/** Crée, met à jour ou libère une poignée d'image du rendu logiciel (case 0x20) ; rend la poignée. */
FtSoftwareRendererResourceHandle *ft_render_manage_software_resource_handle(const FtSpriteDescriptor *descriptor,
                                                                            FtSoftwareRendererResourceHandle *handle);
/** Enregistre, remplace ou retire un descripteur de ressource (case 0x38). */
int32_t ft_render_manage_software_descriptor(const struct FtRendererResourceDescriptor *descriptor, int32_t index);
/** Copie complète d'un descripteur de ressource (case 0x34). */
int32_t ft_render_copy_software_descriptor_deep(void *destination, int32_t index);
/** Libère une copie de descripteur (case 0x3C). */
int32_t ft_render_release_software_descriptor_copy(void *descriptor);
/** Copie simple d'un descripteur de ressource (case 0x40). */
int32_t ft_render_copy_software_descriptor(uint32_t *destination, int32_t index);
/** Appelle le rappel de ressource du rendu logiciel, qui renvoie 0 (case 0x44). */
int32_t ft_render_call_software_resource_callback(uint32_t value);
int32_t ft_render_software_renderer_get_config_dispatch(struct FtSoftwareRendererConfig *out);
int32_t ft_render_software_renderer_apply_config_dispatch(const struct FtSoftwareRendererConfig *config);

extern int32_t g_graphics_width;
extern int32_t g_graphics_height;
extern int32_t g_graphics_color_depth;
/** Nombre de tampons arrière demandés à DirectDraw en plein écran (1 à 4). Origine : 0x004BA6E4. */
extern int32_t g_graphics_back_buffer_count;
extern int32_t g_game_frame_presentation_mode;
#endif
