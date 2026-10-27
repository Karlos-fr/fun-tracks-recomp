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
/** Non nul : les vues ajoutées sont des vues de course (ft_render_scene_begin_race_views). */
static int s_is_race_frame;
/** Accroche des sprites ajoutés ensuite (ft_render_scene_set_interface_anchor). */
static int s_anchor;

/** Rectangle couvert par les sprites d'une accroche d'une vue, pour le calque d'interface. */
typedef struct AnchorRegion {
    int view;
    int anchor;
    FtRenderViewport rect;
} AnchorRegion;

/** Nombre maximal de régions accrochées par image (trois accroches par vue). */
#define MAX_ANCHOR_REGIONS (FT_RENDER_SCENE_MAX_VIEWS * 3)
static AnchorRegion s_regions[MAX_ANCHOR_REGIONS];
static int s_region_count;

/**
 * @brief Ajoute une vue à l'image en cours (appelé par le jeu avant sa projection).
 * @param viewport Rectangle de l'écran de la vue.
 * @param camera Caméra de la vue.
 * @param tables Tables de couleurs du jeu (FtRenderSceneTables).
 * @return Tableau où le jeu range les objets de la vue (FT_RENDER_SCENE_MAX_OBJECTS places), ou
 *         NULL si l'image a déjà FT_RENDER_SCENE_MAX_VIEWS vues ; ft_render_scene_set_object_count
 *         en donne ensuite le nombre.
 */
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
    view->is_race_view = s_is_race_frame;
    view->background = -1;
    view->tables = *tables;
    view->objects = s_objects[s_view_count];
    ++s_view_count;
    return s_objects[s_view_count - 1];
}

/**
 * @brief Donne le nombre d'objets rangés dans la dernière vue ajoutée.
 * @param object_count Nombre d'objets (borné à FT_RENDER_SCENE_MAX_OBJECTS).
 */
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

/**
 * @brief Vues de l'image en cours (usage des moteurs).
 * @param view_count Reçoit le nombre de vues.
 * @return Les vues, dans l'ordre où le jeu les a tracées.
 */
const FtRenderSceneView *ft_render_scene_get_views(int *view_count)
{
    *view_count = s_view_count;
    return s_views;
}

/**
 * @brief Marque les vues ajoutées depuis le dernier appel : leur décor est tracé (usage de ft_render).
 * @param background Couleur de palette qui remplit leur fond, ou -1.
 */
void ft_render_scene_mark_world_drawn(int background)
{
    int index;

    for (index = 0; index < s_view_count; ++index) {
        if (!s_views[index].is_world_drawn) {
            s_views[index].is_world_drawn = 1;
            s_views[index].background = background;
        }
    }
}

void ft_render_scene_begin_race_views(void)
{
    s_is_race_frame = 1;
}

int ft_render_scene_is_race_frame(void)
{
    return s_is_race_frame;
}

/**
 * @brief Décale les vues ajoutées ensuite (rectangle et centre de projection) : le jeu trace
 * l'aperçu des menus avec une origine déplacée dans l'image.
 * @param x Décalage horizontal en pixels (0 pour revenir à l'origine de l'image).
 * @param y Décalage vertical en pixels.
 */
void ft_render_scene_set_image_offset(int x, int y)
{
    s_offset_x = x;
    s_offset_y = y;
}

/** Sprites d'interface de l'image en cours. */
static FtRenderSceneSprite s_sprites[FT_RENDER_SCENE_MAX_SPRITES];
static int s_sprite_count;

/**
 * @brief Ajoute un sprite d'interface à l'image en cours (ignoré au-delà de
 *        FT_RENDER_SCENE_MAX_SPRITES).
 * @param sprite Sprite, copié.
 */
void ft_render_scene_add_sprite(const FtRenderSceneSprite *sprite)
{
    FtRenderSceneSprite *added;
    AnchorRegion *region = NULL;
    int left;
    int top;
    int right;
    int bottom;
    int index;

    if (s_sprite_count >= FT_RENDER_SCENE_MAX_SPRITES) {
        return;
    }
    added = &s_sprites[s_sprite_count++];
    *added = *sprite;
    added->anchor = s_view_count > 0 ? s_anchor : FT_RENDER_ANCHOR_NONE;
    added->view = added->anchor != FT_RENDER_ANCHOR_NONE ? s_view_count - 1 : -1;
    if (added->view < 0) {
        return;
    }
    /* Rectangle des sprites de cette accroche, rogné à la découpe. */
    left = (int)SDL_floorf(SDL_min(SDL_min(sprite->x[0], sprite->x[1]), SDL_min(sprite->x[2], sprite->x[3])));
    right = (int)SDL_ceilf(SDL_max(SDL_max(sprite->x[0], sprite->x[1]), SDL_max(sprite->x[2], sprite->x[3])));
    top = (int)SDL_floorf(SDL_min(SDL_min(sprite->y[0], sprite->y[1]), SDL_min(sprite->y[2], sprite->y[3])));
    bottom = (int)SDL_ceilf(SDL_max(SDL_max(sprite->y[0], sprite->y[1]), SDL_max(sprite->y[2], sprite->y[3])));
    left = SDL_max(left, sprite->clip.left);
    top = SDL_max(top, sprite->clip.top);
    right = SDL_min(right, sprite->clip.right);
    bottom = SDL_min(bottom, sprite->clip.bottom);
    if (right < left || bottom < top) {
        return;
    }
    for (index = 0; index < s_region_count; ++index) {
        if (s_regions[index].view == added->view && s_regions[index].anchor == added->anchor) {
            region = &s_regions[index];
            break;
        }
    }
    if (region == NULL) {
        if (s_region_count >= MAX_ANCHOR_REGIONS) {
            return;
        }
        region = &s_regions[s_region_count++];
        region->view = added->view;
        region->anchor = added->anchor;
        region->rect.left = left;
        region->rect.top = top;
        region->rect.right = right;
        region->rect.bottom = bottom;
        return;
    }
    region->rect.left = SDL_min(region->rect.left, left);
    region->rect.top = SDL_min(region->rect.top, top);
    region->rect.right = SDL_max(region->rect.right, right);
    region->rect.bottom = SDL_max(region->rect.bottom, bottom);
}

void ft_render_scene_set_interface_anchor(int anchor)
{
    s_anchor = anchor;
}

float ft_render_scene_anchor_shift(int view, int anchor, int image_width, int wide_width)
{
    float margin = (float)(wide_width - image_width) * 0.5f;
    float factor = (float)wide_width / (float)image_width;
    float left;
    float right;
    float left_shift;
    float right_shift;

    if (view < 0 || view >= s_view_count || anchor == FT_RENDER_ANCHOR_NONE || !s_views[view].is_race_view ||
        wide_width <= image_width) {
        return margin;
    }
    /* La vue élargie prend la même part de l'image élargie que de l'image 4:3 (view_rect du
     * moteur 3D) : son bord gauche passe de margin + left à left × factor. */
    left = (float)s_views[view].viewport.left;
    right = (float)(s_views[view].viewport.right + 1);
    left_shift = left * factor - left;
    right_shift = right * factor - right;
    if (anchor == FT_RENDER_ANCHOR_LEFT) {
        return left_shift;
    }
    if (anchor == FT_RENDER_ANCHOR_RIGHT) {
        return right_shift;
    }
    return (left_shift + right_shift) * 0.5f;
}

float ft_render_scene_overlay_shift(int x, int y, int image_width, int wide_width)
{
    int pass;
    int index;

    /* Les bords d'abord : la région du milieu (feux, messages) peut couvrir un coin des autres. */
    for (pass = 0; pass < 2; ++pass) {
        for (index = 0; index < s_region_count; ++index) {
            const AnchorRegion *region = &s_regions[index];

            if ((region->anchor == FT_RENDER_ANCHOR_CENTER) != (pass == 1)) {
                continue;
            }
            if (x >= region->rect.left && x <= region->rect.right && y >= region->rect.top &&
                y <= region->rect.bottom) {
                return ft_render_scene_anchor_shift(region->view, region->anchor, image_width, wide_width);
            }
        }
    }
    return (float)(wide_width - image_width) * 0.5f;
}

/**
 * @brief Sprites d'interface de l'image en cours (usage des moteurs).
 * @param sprite_count Reçoit leur nombre.
 * @return Les sprites, dans l'ordre où le jeu les a copiés.
 */
const FtRenderSceneSprite *ft_render_scene_get_sprites(int *sprite_count)
{
    *sprite_count = s_sprite_count;
    return s_sprites;
}

/** @brief Vide la scène : appelé après chaque présentation d'une image. */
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
    s_sprite_count = 0;
    s_is_race_frame = 0;
    s_anchor = FT_RENDER_ANCHOR_NONE;
    s_region_count = 0;
    ++s_frame_number;
}
