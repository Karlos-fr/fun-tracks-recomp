/**
 * @file ft_render_scene.c
 * @brief Scène 3D de l'image en cours : vues, caméras et objets donnés par le jeu.
 *
 * Origine : la liste des objets visibles et l'état de la caméra que lit
 * ft_scene_build_world_renderer_polygon_commands (FUN_WIN.EXE 0x00449FA0). Avec
 * FT_RENDER_SCENE_LOG, le nombre de vues et d'objets de chaque image va au journal.
 */
#include "render/ft_render_scene.h"

#include <SDL3/SDL.h>

/** Vues de l'image en cours. */
static FtRenderSceneView s_views[FT_RENDER_SCENE_MAX_VIEWS];
/** Objets de chaque vue. */
static FtRenderObject s_objects[FT_RENDER_SCENE_MAX_VIEWS][FT_RENDER_SCENE_MAX_OBJECTS];
/** Nombre de vues de l'image en cours. */
static int s_view_count;
/** Numéro de l'image en cours, pour le journal. */
static unsigned long s_frame_number;
/** Décalage des vues ajoutées ensuite (ft_render_scene_set_image_offset). */
static int s_offset_x;
static int s_offset_y;

FtRenderObject *ft_render_scene_add_view(const FtRenderViewport *viewport, const FtRenderCamera *camera,
                                         const FtRenderSceneTables *tables)
{
    FtRenderSceneView *view;

    if (s_view_count >= FT_RENDER_SCENE_MAX_VIEWS) {
        return NULL;
    }
    view = &s_views[s_view_count];
    view->viewport = *viewport;
    view->camera = *camera;
    view->viewport.left += s_offset_x;
    view->viewport.right += s_offset_x;
    view->viewport.top += s_offset_y;
    view->viewport.bottom += s_offset_y;
    view->camera.center_x += s_offset_x;
    view->camera.center_y += s_offset_y;
    view->object_count = 0;
    view->is_world_drawn = 0;
    view->tables = *tables;
    view->objects = s_objects[s_view_count];
    ++s_view_count;
    return s_objects[s_view_count - 1];
}

void ft_render_scene_set_object_count(int object_count)
{
    if (s_view_count == 0) {
        return;
    }
    if (object_count > FT_RENDER_SCENE_MAX_OBJECTS) {
        object_count = FT_RENDER_SCENE_MAX_OBJECTS;
    }
    s_views[s_view_count - 1].object_count = object_count < 0 ? 0 : object_count;
}

const FtRenderSceneView *ft_render_scene_get_views(int *view_count)
{
    *view_count = s_view_count;
    return s_views;
}

void ft_render_scene_mark_world_drawn(void)
{
    int index;

    for (index = 0; index < s_view_count; ++index) {
        s_views[index].is_world_drawn = 1;
    }
}

void ft_render_scene_set_image_offset(int x, int y)
{
    s_offset_x = x;
    s_offset_y = y;
}

void ft_render_scene_clear(void)
{
    int index;

    if (SDL_getenv("FT_RENDER_SCENE_LOG") != NULL && s_view_count > 0) {
        for (index = 0; index < s_view_count; ++index) {
            const FtRenderSceneView *view = &s_views[index];

            SDL_Log("scène %lu vue %d : %d objets, caméra (%.1f %.1f %.1f) angles (%.0f %.0f %.0f), "
                    "écran %d,%d-%d,%d", s_frame_number, index, view->object_count,
                    view->camera.position[0], view->camera.position[1], view->camera.position[2],
                    view->camera.angles_tenth_degree[0], view->camera.angles_tenth_degree[1],
                    view->camera.angles_tenth_degree[2], view->viewport.left, view->viewport.top,
                    view->viewport.right, view->viewport.bottom);
        }
    }
    s_view_count = 0;
    ++s_frame_number;
}
