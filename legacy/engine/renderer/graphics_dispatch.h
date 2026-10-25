#ifndef FUNTRACKS_GRAPHICS_DISPATCH_H
#define FUNTRACKS_GRAPHICS_DISPATCH_H
/*
 * Graphics backend and software renderer dispatch wrappers.
 *
 * Probable original compilation unit: 0x00456B70-0x00456F8F
 * Compiler profile: MSVC 4.2 /O2
 */
#include "platform/graphics.h"

typedef long (*FtFn1)(unsigned long);
typedef long (*FtFn2)(unsigned long, unsigned long);
typedef long (*FtFn3)(unsigned long, unsigned long, unsigned long);
typedef long (*FtFn4)(unsigned long, unsigned long, unsigned long, unsigned long);
typedef long (*FtFn5)(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long);
typedef long (*FtFn8)(
    unsigned long, unsigned long, unsigned long, unsigned long,
    unsigned long, unsigned long, unsigned long, unsigned long);
typedef long (*FtFn9)(
    unsigned long, unsigned long, unsigned long, unsigned long, unsigned long,
    unsigned long, unsigned long, unsigned long, unsigned long);
typedef long (*FtNoArgInt32Fn)(void);
typedef int (*FtNoArgIntFn)(void);
typedef long (*FtConfigureTargetFn)(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long);


extern int ft_platform_register_direct_draw_backend_callbacks(void);
extern int ft_render_register_software_renderer_callbacks(void);
extern FtFn4 g_graphics_backend_slot00_by_offset;
extern FtNoArgInt32Fn g_graphics_backend_slot08_by_offset;
extern FtFn5 g_graphics_backend_slot10_by_offset;
extern FtFn8 g_graphics_backend_dispatch14;
extern FtFn9 g_graphics_backend_slot18_by_offset;
extern FtFn1 g_graphics_backend_slot1c_by_offset;
extern FtFn1 g_graphics_backend_slot20_by_offset;
extern FtFn2 g_graphics_backend_slot28_by_offset;
extern FtFn1 g_graphics_backend_slot2c_by_offset;
extern FtFn1 g_graphics_backend_palette_or_upload;
extern FtNoArgIntFn g_graphics_backend_initialize;
extern FtNoArgIntFn g_graphics_backend_slot0c_by_offset;
extern FtNoArgIntFn g_graphics_backend_restore_surfaces;
extern FtNoArgIntFn g_software_renderer_post_initialize;
extern FtNoArgIntFn g_software_renderer_slot04_by_offset;
extern FtNoArgInt32Fn g_software_renderer_slot08_by_offset;
extern FtFn1 g_software_renderer_slot0c_by_offset;
extern FtConfigureTargetFn g_software_renderer_configure_target;
extern FtFn4 g_software_renderer_set_viewport;
extern FtFn1 g_software_renderer_slot18_by_offset;
extern FtFn3 g_software_renderer_slot1c_by_offset;
extern FtFn2 g_software_renderer_slot20_by_offset;
extern FtFn2 g_software_renderer_slot24_by_offset;
extern FtFn1 g_software_renderer_slot28_by_offset;
extern FtFn2 g_software_renderer_slot2c_by_offset;
extern FtFn1 g_software_renderer_slot30_by_offset;
extern FtFn2 g_software_renderer_slot34_by_offset;
extern FtFn2 g_software_renderer_slot38_by_offset;
extern FtFn1 g_software_renderer_slot3c_by_offset;
extern FtFn2 g_software_renderer_slot40_by_offset;
extern FtFn1 g_software_renderer_slot44_by_offset;
extern FtFn1 g_software_renderer_apply_config;
extern FtFn1 g_software_renderer_get_config;

/* Vide un enregistrement de surface et le range dans la réserve pool. */
static __inline void initialize_direct_draw_surface_record(
    FtGraphicsSurfaceRecord *record,
    unsigned long pool)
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


long ft_render_initialize_direct_draw_surface_record_pools(void);
int ft_render_configure_graphics_backend(int backend);
long ft_render_graphics_backend_dispatch00(
    unsigned long a0, unsigned long a1, unsigned long a2, unsigned long a3);
/** Copie rapide d'un rectangle entre deux surfaces (case 0x14, BltFast). */
long ft_render_blit_graphics_surface(
    unsigned long a0,
    unsigned long a1,
    unsigned long a2,
    unsigned long a3,
    unsigned long a4,
    unsigned long a5,
    unsigned long a6,
    unsigned long a7);
/** Copie des pixels 8 bits de la mémoire vers une surface (case 0x18). */
long ft_render_copy_pixels_to_graphics_surface(
    unsigned long a0,
    unsigned long a1,
    unsigned long a2,
    unsigned long a3,
    unsigned long a4,
    unsigned long a5,
    unsigned long a6,
    unsigned long a7,
    unsigned long a8);
/** Efface une surface (case 0x1C). */
long ft_render_clear_graphics_surface(unsigned long a0);
int ft_render_initialize_graphics_backend(void);
/** Recrée les surfaces et la palette du dorsal graphique (case 0x08 ; DirectDraw : ft_platform_reinitialize_direct_draw_display_resources). */
long ft_render_reinitialize_graphics_backend(void);
int ft_render_shutdown_graphics_backend(void);
/** Verrouille une surface dans un mode (case 0x28). */
long ft_render_lock_graphics_surface(unsigned long a0, unsigned long a1);
/** Déverrouille une surface (case 0x2C). */
long ft_render_unlock_graphics_surface(unsigned long a0);
/** Envoie une palette de 256 couleurs RGB au dorsal (case 0x30). */
long ft_render_upload_graphics_palette(unsigned long a0);
int ft_render_restore_graphics_surfaces(void);
long ft_render_graphics_backend_dispatch10(
    unsigned long a0, unsigned long a1, unsigned long a2, unsigned long a3, unsigned long a4);
/** Bascule la surface primaire vers un tampon arrière (case 0x20). */
long ft_render_flip_graphics_surface(unsigned long a0);
long ft_render_software_renderer_dispatch08(void);
long ft_render_software_renderer_dispatch0c(unsigned long a0);
long ft_render_configure_software_render_target(
    unsigned long target,
    unsigned long width,
    unsigned long height,
    unsigned long parameter4,
    unsigned long parameter5);
/** Fixe la fenêtre de tracé du rendu logiciel (case 0x14). */
long ft_render_set_software_viewport(
    unsigned long a0, unsigned long a1, unsigned long a2, unsigned long a3);
/** Trace une liste de commandes du rendu logiciel (case 0x18). */
long ft_render_process_software_list(unsigned long a0);
/** Trace une image du rendu logiciel à une position, avec une transformation facultative (case 0x1C). */
long ft_render_draw_software_resource(
    unsigned long a0, unsigned long a1, unsigned long a2);
/** Crée, met à jour ou libère une poignée d'image du rendu logiciel (case 0x20). */
long ft_render_manage_software_resource_handle(unsigned long a0, unsigned long a1);
long ft_render_software_renderer_dispatch24(unsigned long a0, unsigned long a1);
long ft_render_software_renderer_dispatch28(unsigned long a0);
long ft_render_software_renderer_dispatch2c(unsigned long a0, unsigned long a1);
long ft_render_software_renderer_dispatch30(unsigned long a0);
/** Enregistre, remplace ou retire un descripteur de ressource (case 0x38). */
long ft_render_manage_software_descriptor(unsigned long a0, unsigned long a1);
/** Copie complète d'un descripteur de ressource (case 0x34). */
long ft_render_copy_software_descriptor_deep(unsigned long a0, unsigned long a1);
/** Libère une copie de descripteur (case 0x3C). */
long ft_render_release_software_descriptor_copy(unsigned long a0);
/** Copie simple d'un descripteur de ressource (case 0x40). */
long ft_render_copy_software_descriptor(unsigned long a0, unsigned long a1);
/** Appelle le rappel de ressource du rendu logiciel, qui renvoie 0 (case 0x44). */
long ft_render_call_software_resource_callback(unsigned long a0);
long ft_render_software_renderer_get_config_dispatch(unsigned long a0);
long ft_render_software_renderer_apply_config_dispatch(unsigned long a0);

extern int32_t g_graphics_width;
extern int32_t g_graphics_height;
extern int32_t g_graphics_color_depth;
/** Nombre de tampons arrière demandés à DirectDraw en plein écran (1 à 4). Origine : 0x004BA6E4. */
extern int32_t g_graphics_back_buffer_count;
extern long g_game_frame_presentation_mode;
#endif
