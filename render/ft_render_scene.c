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
/** Non nul : l'image est une image de course (ft_render_scene_begin_race_views). */
static int s_is_race_frame;
/** Non nul : les vues ajoutées ensuite sont des vues de course (jusqu'à
 *  ft_render_scene_end_race_views). */
static int s_is_adding_race_views;
/** Accroche des sprites ajoutés ensuite (ft_render_scene_set_interface_anchor). */
static int s_anchor;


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
    view->is_race_view = s_is_adding_race_views;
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

/** @brief Les vues ajoutées ensuite sont des vues de course. */
void ft_render_scene_begin_race_views(void)
{
    s_is_race_frame = 1;
    s_is_adding_race_views = 1;
}

/** @brief Les vues ajoutées ensuite ne sont plus des vues de course ; l'image le reste. */
void ft_render_scene_end_race_views(void)
{
    s_is_adding_race_views = 0;
}

/** @brief Non nul dans une image de course. */
int ft_render_scene_is_race_frame(void)
{
    return s_is_race_frame;
}

/** Circuit chargé (ft_render_scene_set_track), ou -1. */
static int s_track = -1;

/** @brief Circuit chargé, déclaré par le jeu (voir ft_render_scene.h). */
void ft_render_scene_set_track(int track_index)
{
    s_track = track_index;
}

/** @brief Circuit chargé (voir ft_render_scene.h). */
int ft_render_scene_track(void)
{
    return s_track;
}

/** Maillage des lampadaires et éclats (ft_render_scene_set_lamp_mesh), ou NULL. */
static const void *s_lamp_mesh;
/** Voitures déclarées pour l'image (ft_render_scene_set_car) : caisse, freinage, déclaration. */
static FtRenderObject s_cars[FT_RENDER_SCENE_MAX_CARS];
static unsigned char s_car_braking[FT_RENDER_SCENE_MAX_CARS];
static unsigned char s_car_turbo[FT_RENDER_SCENE_MAX_CARS];
static unsigned char s_car_declared[FT_RENDER_SCENE_MAX_CARS];
/** Plus grand rang déclaré plus un. */
static int s_car_count;

/** Faces d'eau déclarées (ft_render_scene_set_water_faces), rangées par adresse. */
static const void *s_water_faces[FT_RENDER_SCENE_MAX_WATER_FACES];
static int s_water_face_count;
/** Numéro de la dernière déclaration des faces d'eau. */
static unsigned int s_water_generation;

/**
 * @brief Ordre de deux adresses de faces, pour le tri et la recherche.
 * @param left Première adresse (pointeur vers l'adresse).
 * @param right Seconde adresse (pointeur vers l'adresse).
 * @return Négatif, nul ou positif.
 */
static int compare_faces(const void *left, const void *right)
{
    uintptr_t a = (uintptr_t)*(const void *const *)left;
    uintptr_t b = (uintptr_t)*(const void *const *)right;

    return a < b ? -1 : a > b ? 1 : 0;
}

/** @brief Faces d'eau du circuit, déclarées par le jeu (voir ft_render_scene.h). */
void ft_render_scene_set_water_faces(const void *const *faces, int count)
{
    ++s_water_generation;
    s_water_face_count = SDL_clamp(count, 0, FT_RENDER_SCENE_MAX_WATER_FACES);
    if (s_water_face_count > 0) {
        SDL_memcpy((void *)s_water_faces, (const void *)faces, sizeof(s_water_faces[0]) * (size_t)s_water_face_count);
        SDL_qsort((void *)s_water_faces, (size_t)s_water_face_count, sizeof(s_water_faces[0]), compare_faces);
    }
}

/** @brief Numéro de la déclaration des faces d'eau (voir ft_render_scene.h). */
unsigned int ft_render_scene_water_generation(void)
{
    return s_water_generation;
}

/** @brief Dit si une face est de l'eau (voir ft_render_scene.h). */
int ft_render_scene_is_water_face(const void *face)
{
    return s_water_face_count > 0 &&
           SDL_bsearch(&face, s_water_faces, (size_t)s_water_face_count, sizeof(s_water_faces[0]),
                       compare_faces) != NULL;
}

/** @brief Maillage des lampadaires et éclats, déclaré par le jeu (voir ft_render_scene.h). */
void ft_render_scene_set_lamp_mesh(const void *mesh)
{
    s_lamp_mesh = mesh;
}

/** @brief Maillage des lampadaires et éclats (voir ft_render_scene.h). */
const void *ft_render_scene_lamp_mesh(void)
{
    return s_lamp_mesh;
}

/** @brief Voiture de l'image en cours, déclarée par le jeu (voir ft_render_scene.h). */
void ft_render_scene_set_car(int car, const FtRenderObject *body, int is_braking, int is_turbo)
{
    if (car < 0 || car >= FT_RENDER_SCENE_MAX_CARS || body == NULL) {
        return;
    }
    s_cars[car] = *body;
    s_car_braking[car] = (unsigned char)(is_braking != 0);
    s_car_turbo[car] = (unsigned char)(is_turbo != 0);
    s_car_declared[car] = 1;
    s_car_count = SDL_max(s_car_count, car + 1);
}

/** @brief Nombre de voitures déclarées (voir ft_render_scene.h). */
int ft_render_scene_car_count(void)
{
    return s_car_count;
}

/** @brief Voiture déclarée pour l'image en cours (voir ft_render_scene.h). */
const FtRenderObject *ft_render_scene_car(int car, int *is_braking, int *is_turbo)
{
    if (car < 0 || car >= s_car_count || !s_car_declared[car]) {
        return NULL;
    }
    if (is_braking != NULL) {
        *is_braking = s_car_braking[car];
    }
    if (is_turbo != NULL) {
        *is_turbo = s_car_turbo[car];
    }
    return &s_cars[car];
}

/** Maillages de sprites lumineux (ft_render_scene_set_glowing_mesh). */
static const void *s_glowing_meshes[FT_RENDER_SCENE_MAX_GLOWING_MESHES];
static int s_glowing_mesh_count;

/** @brief Marque un maillage de sprite comme lumineux, ou non (voir ft_render_scene.h). */
void ft_render_scene_set_glowing_mesh(const void *mesh, int is_glowing)
{
    int index;

    for (index = 0; index < s_glowing_mesh_count; ++index) {
        if (s_glowing_meshes[index] == mesh) {
            if (!is_glowing) {
                s_glowing_meshes[index] = s_glowing_meshes[--s_glowing_mesh_count];
            }
            return;
        }
    }
    if (is_glowing && s_glowing_mesh_count < FT_RENDER_SCENE_MAX_GLOWING_MESHES) {
        s_glowing_meshes[s_glowing_mesh_count++] = mesh;
    }
}

/** @brief Dit si un maillage de sprite est lumineux (voir ft_render_scene.h). */
int ft_render_scene_is_glowing_mesh(const void *mesh)
{
    int index;

    for (index = 0; index < s_glowing_mesh_count; ++index) {
        if (s_glowing_meshes[index] == mesh) {
            return 1;
        }
    }
    return 0;
}

/** Plots lumineux déclarés pour l'image (ft_render_scene_add_beacon) : lampe et force de l'éclat. */
static int s_beacons[FT_RENDER_SCENE_MAX_BEACONS][3];
static float s_beacon_flashes[FT_RENDER_SCENE_MAX_BEACONS];
static int s_beacon_count;

/** @brief Plot lumineux de l'image en cours, déclaré par le jeu (voir ft_render_scene.h). */
void ft_render_scene_add_beacon(const int position[3], float flash)
{
    if (s_beacon_count >= FT_RENDER_SCENE_MAX_BEACONS) {
        return;
    }
    SDL_memcpy(s_beacons[s_beacon_count], position, sizeof(s_beacons[0]));
    s_beacon_flashes[s_beacon_count] = SDL_clamp(flash, 0.0f, 1.0f);
    ++s_beacon_count;
}

/** @brief Nombre de plots lumineux déclarés (voir ft_render_scene.h). */
int ft_render_scene_beacon_count(void)
{
    return s_beacon_count;
}

/** @brief Plot lumineux déclaré pour l'image en cours (voir ft_render_scene.h). */
const int *ft_render_scene_beacon(int index, float *flash)
{
    if (index < 0 || index >= s_beacon_count) {
        return NULL;
    }
    if (flash != NULL) {
        *flash = s_beacon_flashes[index];
    }
    return s_beacons[index];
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

    if (s_sprite_count >= FT_RENDER_SCENE_MAX_SPRITES) {
        return;
    }
    added = &s_sprites[s_sprite_count++];
    *added = *sprite;
    added->anchor = s_view_count > 0 ? s_anchor : FT_RENDER_ANCHOR_NONE;
    added->view = added->anchor != FT_RENDER_ANCHOR_NONE ? ft_render_scene_anchor_view() : -1;
}

/** @brief Vue à laquelle l'interface s'accroche : la dernière vue de course, sinon la dernière vue. */
int ft_render_scene_anchor_view(void)
{
    int index;

    for (index = s_view_count - 1; index >= 0; --index) {
        if (s_views[index].is_race_view) {
            return index;
        }
    }
    return s_view_count - 1;
}

/** @brief Accroche des sprites ajoutés ensuite. */
void ft_render_scene_set_interface_anchor(int anchor)
{
    s_anchor = anchor;
}

/** @brief Décalage d'une partie accrochée dans l'image élargie, en pixels de l'image du jeu. */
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
    SDL_zeroa(s_car_declared);
    s_car_count = 0;
    s_beacon_count = 0;
    s_is_race_frame = 0;
    s_is_adding_race_views = 0;
    s_anchor = FT_RENDER_ANCHOR_NONE;
    ++s_frame_number;
}
