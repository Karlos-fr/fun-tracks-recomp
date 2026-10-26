#ifndef FUNTRACKS_RENDERER_UPDATE_FRONTEND_SEQUENCE_FRAME_H
#define FUNTRACKS_RENDERER_UPDATE_FRONTEND_SEQUENCE_FRAME_H

#include "game/renderer/display_menu_runtime.h"
#include "game/application/menu_canada_resources.h"
#include "render/software/sprite_descriptor.h"
#include "game/world/world.h"

extern char g_menu_table_path[23];
/** Chemin du fichier des couleurs des menus (palette au décalage 8). */
extern char g_menu_color_file_path[23];

/**
 * Allocates menu scene buffers, loads menu color/table resources, initializes
 * the software framebuffer, draws the initial menu label, then starts menu
 * input/sound/resource state.
 *
 * Parameters: none.
 * Returns: le résultat de ft_gfx_initialize_menu_resources_and_state (1) : l'appelant
 * (RunGameLifecycle) teste EAX, laissé par ce dernier appel dans l'original.
 */
int32_t ft_gfx_initialize_menu_scene_resources(void);
int ft_gfx_initialize_software_rasterizer(
    uint32_t width,
    uint32_t height,
    uint8_t *context);
int32_t ft_gfx_update_frontend_sequence_frame(void);
int ft_gfx_shutdown_game_runtime_resources(void);
void ft_gfx_no_op_after_direct_input_poll(void);

extern FtAnimatedObjectTransform *g_menu_world_object_records;

#endif /* FUNTRACKS_RENDERER_UPDATE_FRONTEND_SEQUENCE_FRAME_H */
