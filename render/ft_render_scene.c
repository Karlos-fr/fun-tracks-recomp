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

/**
 * @brief Dit si l'image en cours est une image de course (après ft_render_scene_begin_race_views, jusqu'à
 *        la fin de l'image) (voir ft_render_scene.h).
 */
int ft_render_scene_is_race_frame(void)
{
    return s_is_race_frame;
}

/** Circuit chargé (ft_render_scene_set_track), ou -1. */
static int s_track = -1;

/** Phares basculés par les joueurs (ft_render_scene_toggle_car_headlights), par voiture. */
static unsigned char s_car_headlights_flipped[FT_RENDER_SCENE_MAX_CARS];

/** @brief Circuit chargé, déclaré par le jeu ; les phares reviennent à l'heure (voir ft_render_scene.h). */
void ft_render_scene_set_track(int track_index)
{
    s_track = track_index;
    SDL_zeroa(s_car_headlights_flipped);
}

/** @brief Bascule les phares d'une voiture (voir ft_render_scene.h). */
void ft_render_scene_toggle_car_headlights(int car)
{
    if (car >= 0 && car < FT_RENDER_SCENE_MAX_CARS) {
        s_car_headlights_flipped[car] ^= 1;
    }
}

/** @brief Phares d'une voiture inversés par rapport à l'heure (voir ft_render_scene.h). */
int ft_render_scene_car_headlights_flipped(int car)
{
    return car >= 0 && car < FT_RENDER_SCENE_MAX_CARS ? s_car_headlights_flipped[car] : 0;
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
/** Voitures des joueurs du poste : les premières (ft_render_scene_set_player_car_count). */
static int s_player_car_count;

/** Feux déclarés des voitures (ft_render_scene_set_car_lamps) : maillage, table et nombre de feux. */
static const void *s_car_lamp_meshes[FT_RENDER_SCENE_MAX_CAR_MODELS];
static const FtRenderCarLamp *s_car_lamp_tables[FT_RENDER_SCENE_MAX_CAR_MODELS];
static int s_car_lamp_counts[FT_RENDER_SCENE_MAX_CAR_MODELS];
static int s_car_lamp_model_count;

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

/** Tronçons du circuit déclarés (ft_render_scene_set_track_objects) et numéro de leur déclaration. */
static FtRenderObject s_track_objects[FT_RENDER_SCENE_MAX_TRACK_OBJECTS];
static int s_track_object_count;
static unsigned int s_track_generation;

/** @brief Tronçons du circuit, déclarés par le jeu (voir ft_render_scene.h). */
void ft_render_scene_set_track_objects(const FtRenderObject *objects, int count)
{
    ++s_track_generation;
    s_track_object_count = SDL_clamp(count, 0, FT_RENDER_SCENE_MAX_TRACK_OBJECTS);
    if (s_track_object_count > 0) {
        SDL_memcpy(s_track_objects, objects, sizeof(s_track_objects[0]) * (size_t)s_track_object_count);
    }
}

/** @brief Tronçons du circuit déclarés (voir ft_render_scene.h). */
const FtRenderObject *ft_render_scene_track_objects(int *count, unsigned int *generation)
{
    *count = s_track_object_count;
    *generation = s_track_generation;
    return s_track_objects;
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

/** @brief Oublie les feux déclarés des voitures (voir ft_render_scene.h). */
void ft_render_scene_clear_car_lamps(void)
{
    s_car_lamp_model_count = 0;
}

/** @brief Feux d'un maillage de voiture, déclarés par le jeu (voir ft_render_scene.h). */
void ft_render_scene_set_car_lamps(const void *mesh, const FtRenderCarLamp *lamps, int count)
{
    int model;

    if (mesh == NULL || lamps == NULL || count <= 0) {
        return;
    }
    for (model = 0; model < s_car_lamp_model_count && s_car_lamp_meshes[model] != mesh; ++model) {
    }
    if (model == FT_RENDER_SCENE_MAX_CAR_MODELS) {
        return;
    }
    s_car_lamp_meshes[model] = mesh;
    s_car_lamp_tables[model] = lamps;
    s_car_lamp_counts[model] = count;
    s_car_lamp_model_count = SDL_max(s_car_lamp_model_count, model + 1);
}

/** @brief Feux déclarés d'un maillage de voiture (voir ft_render_scene.h). */
const FtRenderCarLamp *ft_render_scene_car_lamps(const void *mesh, int *count)
{
    int model;

    for (model = 0; model < s_car_lamp_model_count; ++model) {
        if (s_car_lamp_meshes[model] == mesh) {
            *count = s_car_lamp_counts[model];
            return s_car_lamp_tables[model];
        }
    }
    *count = 0;
    return NULL;
}

/** Durée d'affichage d'un modèle par le visualiseur automatique, en images (8 s à 36 images par
 *  seconde). */
#define CAR_VIEWER_MODEL_FRAMES 288ul
/** Images pendant lesquelles les feux stop restent allumés, puis éteints. */
#define CAR_VIEWER_BRAKE_FRAMES 36ul

/** Numéro de l'image où le visualiseur a commencé (images comptées depuis : captures reproductibles). */
static unsigned long s_car_viewer_first_frame;
static int s_car_viewer_started;

/**
 * @brief Réglage du visualiseur de voitures (FT_CAR_VIEWER, voir ft_render_scene.h) pour l'image en
 *        cours.
 * @param model Reçoit le rang du modèle parmi les maillages dont les feux sont déclarés.
 * @param yaw Reçoit l'angle de la caméra autour de la voiture, en degrés (0 : de face, 180 : de dos).
 * @param pitch Reçoit la hauteur de la caméra, en degrés au-dessus de l'horizon.
 * @param distance Reçoit la distance de la caméra au centre de la voiture, en longueurs de caisse.
 * @param is_braking Reçoit 1 si les feux stop sont allumés.
 * @return 1 si le visualiseur est demandé, 0 sinon.
 */
static int car_viewer_setting(int *model, double *yaw, double *pitch, double *distance, int *is_braking)
{
    const char *setting = SDL_getenv("FT_CAR_VIEWER");
    unsigned long frame;

    if (setting == NULL || setting[0] == '\0' || s_car_lamp_model_count == 0) {
        return 0;
    }
    if (!s_car_viewer_started) {
        s_car_viewer_started = 1;
        s_car_viewer_first_frame = s_frame_number;
    }
    /* Automatique : chaque modèle à son tour, un tour complet par modèle en partant de face, feux stop
     * une seconde sur deux. */
    frame = s_frame_number - s_car_viewer_first_frame;
    *model = (int)((frame / CAR_VIEWER_MODEL_FRAMES) % (unsigned long)s_car_lamp_model_count);
    *yaw = (double)(frame % CAR_VIEWER_MODEL_FRAMES) * 360.0 / (double)CAR_VIEWER_MODEL_FRAMES;
    *pitch = 15.0;
    *distance = 1.6;
    *is_braking = (int)((frame / CAR_VIEWER_BRAKE_FRAMES) % 2ul);
    if (SDL_strcmp(setting, "auto") != 0) {
        /* Vue fixe : « modèle,angle,hauteur,distance,freinage ». */
        double values[5] = { 0.0, 0.0, 15.0, 1.6, 0.0 };
        const char *cursor = setting;
        int index;

        for (index = 0; index < 5 && *cursor != '\0'; ++index) {
            char *end;

            values[index] = SDL_strtod(cursor, &end);
            cursor = *end == ',' ? end + 1 : end;
        }
        *model = SDL_clamp((int)values[0], 0, s_car_lamp_model_count - 1);
        *yaw = values[1];
        *pitch = values[2];
        *distance = values[3];
        *is_braking = values[4] != 0.0;
    }
    return 1;
}

/** @brief Visualiseur de voitures, s'il est demandé (voir ft_render_scene.h). */
void ft_render_scene_apply_car_viewer(void)
{
    const double degree = 0.017453292519943295;
    const int *mesh;
    FtRenderSceneView *view = NULL;
    FtRenderObject *objects;
    FtRenderObject body;
    double cp, sp, cy, sy, cr, sr;
    double forward[3];
    double side[3];
    double up[3];
    double target[3];
    double look[3];
    double length;
    double yaw;
    double pitch;
    double distance;
    double low = 1e9;
    double high = -1e9;
    int model;
    int is_braking;
    int kept = 0;
    int index;
    int axis;

    if (!car_viewer_setting(&model, &yaw, &pitch, &distance, &is_braking) || s_car_count == 0 ||
        !s_car_declared[0]) {
        return;
    }
    for (index = 0; index < s_view_count && view == NULL; ++index) {
        if (s_views[index].is_race_view) {
            view = &s_views[index];
        }
    }
    if (view == NULL) {
        return;
    }
    /* La voiture du modèle prend la place de la voiture 0 sur la route (même position, mêmes angles,
     * même jeu de textures : celui de toutes les voitures) ; les autres voitures et leurs roues
     * disparaissent. */
    mesh = (const int *)s_car_lamp_meshes[model];
    body = s_cars[0];
    body.mesh = mesh;
    objects = s_objects[view - s_views];
    for (index = 0; index < view->object_count; ++index) {
        if (objects[index].tag >= 100 && objects[index].tag < 100 + FT_RENDER_SCENE_MAX_CARS) {
            if (objects[index].texture_set != NULL) {
                body.texture_set = objects[index].texture_set;
            }
            continue;
        }
        objects[kept++] = objects[index];
    }
    if (body.texture_set == NULL || kept == FT_RENDER_SCENE_MAX_OBJECTS) {
        return;
    }
    objects[kept++] = body;
    view->object_count = kept;
    s_cars[0] = body;
    s_car_braking[0] = (unsigned char)is_braking;
    s_car_turbo[0] = 0;
    s_car_count = 1;
    /* Axes de la caisse dans le monde, comme au tracé (y du maillage vers le bas, y du monde vers le
     * haut). */
    cp = SDL_cos(body.angles[0] * degree / 10.0);
    sp = -SDL_sin(body.angles[0] * degree / 10.0);
    cy = SDL_cos(body.angles[1] * degree / 10.0);
    sy = -SDL_sin(body.angles[1] * degree / 10.0);
    cr = SDL_cos(body.angles[2] * degree / 10.0);
    sr = SDL_sin(body.angles[2] * degree / 10.0);
    forward[0] = cy * cr + sr * sp * sy;
    forward[1] = -(sr * cp);
    forward[2] = sp * cy * sr - sy * cr;
    up[0] = -(sp * sy * cr - sr * cy);
    up[1] = cp * cr;
    up[2] = -(sy * sr + sp * cy * cr);
    side[0] = cp * sy;
    side[1] = sp;
    side[2] = cp * cy;
    for (index = 0; index < mesh[0]; ++index) {
        low = SDL_min(low, (double)mesh[2 + index * 3]);
        high = SDL_max(high, (double)mesh[2 + index * 3]);
    }
    /* Caméra autour du centre de la caisse : de face à 0°, de dos à 180°. */
    for (axis = 0; axis < 3; ++axis) {
        double center = (double)body.position[axis] + forward[axis] * (low + high) * 0.5;
        double toward = SDL_cos(pitch * degree) * (SDL_cos(yaw * degree) * forward[axis] +
                                                   SDL_sin(yaw * degree) * side[axis]) +
                        SDL_sin(pitch * degree) * up[axis];

        target[axis] = center;
        view->camera.position[axis] = center + toward * distance * (high - low);
        look[axis] = target[axis] - view->camera.position[axis];
    }
    length = SDL_sqrt(look[0] * look[0] + look[1] * look[1] + look[2] * look[2]);
    if (length <= 0.0) {
        return;
    }
    /* Axe de visée de la caméra (troisième ligne de sa rotation) : (-sin lacet cos tangage, sin
     * tangage, cos lacet cos tangage), ses angles comptés négativement en dixièmes de degré. */
    view->camera.angles_tenth_degree[0] = -SDL_asin(look[1] / length) / degree * 10.0;
    view->camera.angles_tenth_degree[1] = -SDL_atan2(-look[0], look[2]) / degree * 10.0;
    view->camera.angles_tenth_degree[2] = 0.0;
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

/** @brief Voitures des joueurs du poste (voir ft_render_scene.h). */
void ft_render_scene_set_player_car_count(int count)
{
    s_player_car_count = count;
}

/** @brief Voiture d'un joueur du poste (voir ft_render_scene.h). */
int ft_render_scene_is_player_car(int car)
{
    return car >= 0 && car < s_player_car_count;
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

/** Atlas d'effets et leur mélange 3dfx (ft_render_scene_set_sprite_atlas). */
static const uint8_t *s_sprite_atlases[FT_RENDER_SCENE_MAX_SPRITE_ATLASES];
static size_t s_sprite_atlas_bytes[FT_RENDER_SCENE_MAX_SPRITE_ATLASES];
static int s_sprite_atlas_blends[FT_RENDER_SCENE_MAX_SPRITE_ATLASES];

/** @brief Déclare le mélange des sprites d'un atlas d'effets (voir ft_render_scene.h). */
void ft_render_scene_set_sprite_atlas(int slot, const void *pixels, size_t bytes, int blend)
{
    if (slot < 0 || slot >= FT_RENDER_SCENE_MAX_SPRITE_ATLASES) {
        return;
    }
    s_sprite_atlases[slot] = blend != FT_RENDER_SPRITE_BLEND_GAME ? (const uint8_t *)pixels : NULL;
    s_sprite_atlas_bytes[slot] = bytes;
    s_sprite_atlas_blends[slot] = blend;
}

/** @brief Mélange d'un sprite d'après l'adresse de son image (voir ft_render_scene.h). */
int ft_render_scene_sprite_blend(const void *pixels)
{
    const uint8_t *address = (const uint8_t *)pixels;
    int slot;

    for (slot = 0; slot < FT_RENDER_SCENE_MAX_SPRITE_ATLASES; ++slot) {
        if (s_sprite_atlases[slot] != NULL && address >= s_sprite_atlases[slot] &&
            address < s_sprite_atlases[slot] + s_sprite_atlas_bytes[slot]) {
            return s_sprite_atlas_blends[slot];
        }
    }
    return FT_RENDER_SPRITE_BLEND_GAME;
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

/**
 * @brief Vue à laquelle l'interface s'accroche : la dernière vue de course, sinon la dernière vue
 *        (voir ft_render_scene.h).
 */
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

/** @brief Accroche des sprites ajoutés ensuite (voir ft_render_scene.h). */
void ft_render_scene_set_interface_anchor(int anchor)
{
    s_anchor = anchor;
}

/**
 * @brief Décalage d'une partie accrochée dans l'image élargie, en pixels de l'image du jeu
 *        (voir ft_render_scene.h).
 */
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

/* Images fluides (docs/SMOOTH_FRAMES_PLAN.md) : le jeu calcule 36 pas par seconde ; entre deux pas,
 * le moteur 3D retrace la scène déjà présentée, caméras et objets mobiles avancés vers la scène que le
 * jeu a finie pour son image suivante. */

/** Une scène entière, telle que les moteurs la lisent. */
typedef struct SceneFrame {
    int view_count;                                                           /**< Vues. */
    FtRenderSceneView views[FT_RENDER_SCENE_MAX_VIEWS];                       /**< Vues (objets à part). */
    FtRenderObject objects[FT_RENDER_SCENE_MAX_VIEWS][FT_RENDER_SCENE_MAX_OBJECTS]; /**< Objets des vues. */
    int car_count;                                                            /**< Voitures déclarées. */
    FtRenderObject cars[FT_RENDER_SCENE_MAX_CARS];                            /**< Carrosseries. */
    unsigned char car_braking[FT_RENDER_SCENE_MAX_CARS];                      /**< Freinage. */
    unsigned char car_turbo[FT_RENDER_SCENE_MAX_CARS];                        /**< Turbo. */
    unsigned char car_declared[FT_RENDER_SCENE_MAX_CARS];                     /**< Déclarée. */
    int beacon_count;                                                         /**< Gyrophares. */
    int beacons[FT_RENDER_SCENE_MAX_BEACONS][3];                              /**< Leurs positions. */
    float beacon_flashes[FT_RENDER_SCENE_MAX_BEACONS];                        /**< Leurs éclats. */
    int sprite_count;                                                         /**< Sprites. */
    FtRenderSceneSprite sprites[FT_RENDER_SCENE_MAX_SPRITES];                 /**< Sprites d'interface. */
    int is_race_frame;                                                        /**< Image de course. */
} SceneFrame;

/** Scène de la dernière image présentée (ft_render_scene_keep_shown). */
static SceneFrame s_shown;
/** Scène en cours, mise de côté pendant le tracé d'une scène mélangée. */
static SceneFrame s_held;
/** Non nul : s_shown tient une scène. */
static int s_has_shown;

/** Déplacement entre deux pas au-delà duquel un objet ou une caméra a sauté (voiture replacée,
 *  autre caméra) : pas de mélange, en unités du monde (une voiture mesure environ 70 unités). */
#define BETWEEN_JUMP 400.0
/** Rotation entre deux pas au-delà de laquelle la caméra a sauté (vue arrière), en dixièmes de degré. */
#define BETWEEN_TURN 900.0

/**
 * @brief Copie la scène en cours dans une scène gardée.
 * @param frame Scène qui la reçoit.
 */
static void save_frame(SceneFrame *frame)
{
    int view;

    frame->view_count = s_view_count;
    for (view = 0; view < s_view_count; ++view) {
        frame->views[view] = s_views[view];
        SDL_memcpy(frame->objects[view], s_objects[view], (size_t)s_views[view].object_count * sizeof(FtRenderObject));
    }
    frame->car_count = s_car_count;
    SDL_memcpy(frame->cars, s_cars, sizeof(s_cars));
    SDL_memcpy(frame->car_braking, s_car_braking, sizeof(s_car_braking));
    SDL_memcpy(frame->car_turbo, s_car_turbo, sizeof(s_car_turbo));
    SDL_memcpy(frame->car_declared, s_car_declared, sizeof(s_car_declared));
    frame->beacon_count = s_beacon_count;
    SDL_memcpy(frame->beacons, s_beacons, (size_t)s_beacon_count * sizeof(s_beacons[0]));
    SDL_memcpy(frame->beacon_flashes, s_beacon_flashes, (size_t)s_beacon_count * sizeof(s_beacon_flashes[0]));
    frame->sprite_count = s_sprite_count;
    SDL_memcpy(frame->sprites, s_sprites, (size_t)s_sprite_count * sizeof(s_sprites[0]));
    frame->is_race_frame = s_is_race_frame;
}

/**
 * @brief Met une scène gardée à la place de la scène en cours.
 * @param frame Scène gardée.
 */
static void load_frame(const SceneFrame *frame)
{
    int view;

    s_view_count = frame->view_count;
    for (view = 0; view < frame->view_count; ++view) {
        s_views[view] = frame->views[view];
        s_views[view].objects = s_objects[view];
        SDL_memcpy(s_objects[view], frame->objects[view],
                   (size_t)frame->views[view].object_count * sizeof(FtRenderObject));
    }
    s_car_count = frame->car_count;
    SDL_memcpy(s_cars, frame->cars, sizeof(s_cars));
    SDL_memcpy(s_car_braking, frame->car_braking, sizeof(s_car_braking));
    SDL_memcpy(s_car_turbo, frame->car_turbo, sizeof(s_car_turbo));
    SDL_memcpy(s_car_declared, frame->car_declared, sizeof(s_car_declared));
    s_beacon_count = frame->beacon_count;
    SDL_memcpy(s_beacons, frame->beacons, (size_t)frame->beacon_count * sizeof(s_beacons[0]));
    SDL_memcpy(s_beacon_flashes, frame->beacon_flashes, (size_t)frame->beacon_count * sizeof(s_beacon_flashes[0]));
    s_sprite_count = frame->sprite_count;
    SDL_memcpy(s_sprites, frame->sprites, (size_t)frame->sprite_count * sizeof(s_sprites[0]));
    s_is_race_frame = frame->is_race_frame;
}

/**
 * @brief Angle entre deux angles, par le plus court chemin.
 * @param from Angle de départ, en dixièmes de degré.
 * @param to Angle d'arrivée.
 * @return Écart signé, entre -1800 et 1800.
 */
static double angle_gap(double from, double to)
{
    double gap = SDL_fmod(to - from, 3600.0);

    if (gap > 1800.0) {
        gap -= 3600.0;
    } else if (gap < -1800.0) {
        gap += 3600.0;
    }
    return gap;
}

/**
 * @brief Place un objet entre ses positions de deux pas, sauf s'il a sauté.
 * @param object Objet du premier pas, avancé sur place.
 * @param target Le même objet au pas suivant.
 * @param t Avancée de 0 à 1.
 */
static void blend_object(FtRenderObject *object, const FtRenderObject *target, double t)
{
    double distance = 0.0;
    int axis;

    for (axis = 0; axis < 3; ++axis) {
        distance += SDL_fabs((double)(target->position[axis] - object->position[axis]));
    }
    if (distance > BETWEEN_JUMP) {
        return;
    }
    for (axis = 0; axis < 3; ++axis) {
        object->position[axis] += (int)SDL_lround((double)(target->position[axis] - object->position[axis]) * t);
        object->angles[axis] = (short)SDL_lround(
            SDL_fmod((double)object->angles[axis] + angle_gap(object->angles[axis], target->angles[axis]) * t + 3600.0,
                     3600.0));
    }
}

/**
 * @brief Place la caméra d'une vue entre ses positions de deux pas, sauf si elle a sauté.
 * @param camera Caméra du premier pas, avancée sur place.
 * @param target Caméra du pas suivant.
 * @param t Avancée de 0 à 1.
 */
static void blend_camera(FtRenderCamera *camera, const FtRenderCamera *target, double t)
{
    double distance = 0.0;
    int axis;

    for (axis = 0; axis < 3; ++axis) {
        distance += SDL_fabs(target->position[axis] - camera->position[axis]);
        if (SDL_fabs(angle_gap(camera->angles_tenth_degree[axis], target->angles_tenth_degree[axis])) > BETWEEN_TURN) {
            return;
        }
    }
    if (distance > BETWEEN_JUMP || camera->projection_scale != target->projection_scale) {
        return;
    }
    for (axis = 0; axis < 3; ++axis) {
        camera->position[axis] += (target->position[axis] - camera->position[axis]) * t;
        camera->angles_tenth_degree[axis] +=
            angle_gap(camera->angles_tenth_degree[axis], target->angles_tenth_degree[axis]) * t;
    }
}

/**
 * @brief Retrouve au pas suivant un objet mobile d'une vue : même étiquette et même maillage, et le
 *        même rang parmi ceux qui les partagent (une voiture a son étiquette, ses roues leur maillage).
 * @param target Vue du pas suivant.
 * @param object Objet cherché.
 * @param rank Rang de l'objet parmi ceux de même étiquette et de même maillage de sa vue.
 * @return L'objet au pas suivant, ou NULL.
 */
static const FtRenderObject *find_moving_object(const FtRenderSceneView *target, const FtRenderObject *object,
                                                int rank)
{
    int index;

    for (index = 0; index < target->object_count; ++index) {
        const FtRenderObject *candidate = &target->objects[index];

        if (candidate->tag == object->tag && candidate->mesh == object->mesh && rank-- == 0) {
            return candidate;
        }
    }
    return NULL;
}

/** @brief Garde la scène de l'image présentée (voir ft_render_scene.h). */
void ft_render_scene_keep_shown(void)
{
    save_frame(&s_shown);
    s_has_shown = 1;
}

/** @brief Scène mélangée à la place de la scène en cours (voir ft_render_scene.h). */
int ft_render_scene_begin_between(double t)
{
    int view;
    int car;

    if (!s_has_shown || !s_shown.is_race_frame || !s_is_race_frame || s_view_count != s_shown.view_count) {
        return 0;
    }
    for (view = 0; view < s_view_count; ++view) {
        if (SDL_memcmp(&s_views[view].viewport, &s_shown.views[view].viewport, sizeof(FtRenderViewport)) != 0) {
            return 0;
        }
    }
    save_frame(&s_held);
    load_frame(&s_shown);
    t = SDL_clamp(t, 0.0, 1.0);
    for (view = 0; view < s_view_count; ++view) {
        FtRenderSceneView *shown = &s_views[view];
        const FtRenderSceneView *target = &s_held.views[view];
        FtRenderSceneView target_view = *target;
        int index;

        target_view.objects = s_held.objects[view];
        blend_camera(&shown->camera, &target->camera, t);
        for (index = 0; index < shown->object_count; ++index) {
            FtRenderObject *object = &s_objects[view][index];
            const FtRenderObject *match;
            int rank = 0;
            int before;

            if (object->tag < 100) {
                continue;
            }
            for (before = 0; before < index; ++before) {
                rank += s_objects[view][before].tag == object->tag && s_objects[view][before].mesh == object->mesh;
            }
            match = find_moving_object(&target_view, object, rank);
            if (match != NULL) {
                blend_object(object, match, t);
            }
        }
    }
    for (car = 0; car < s_car_count && car < s_held.car_count; ++car) {
        if (s_car_declared[car] && s_held.car_declared[car]) {
            blend_object(&s_cars[car], &s_held.cars[car], t);
        }
    }
    return 1;
}

/** @brief Remet la scène en cours (voir ft_render_scene.h). */
void ft_render_scene_end_between(void)
{
    load_frame(&s_held);
}

/** Scènes des deux derniers pas de la course de démo des menus (ft_render_scene_smooth_race_views). */
static SceneFrame s_step_previous;
static SceneFrame s_step_current;
/** Non nul : s_step_previous et s_step_current tiennent des scènes. */
static int s_has_steps;

/** @brief Course de démo des menus fluide (voir ft_render_scene.h). */
void ft_render_scene_smooth_race_views(int is_new_step, double t)
{
    int view;
    int car;

    if (is_new_step || !s_has_steps) {
        save_frame(&s_step_previous);
        if (s_has_steps) {
            s_step_previous = s_step_current;
        }
        save_frame(&s_step_current);
        s_has_steps = 1;
    }
    t = SDL_clamp(t, 0.0, 1.0);
    for (view = 0; view < s_view_count && view < s_step_previous.view_count; ++view) {
        FtRenderSceneView *live = &s_views[view];
        const FtRenderSceneView *previous = &s_step_previous.views[view];
        FtRenderSceneView previous_view = *previous;
        FtRenderCamera camera = previous->camera;
        int index;

        if (!live->is_race_view || !previous->is_race_view ||
            SDL_memcmp(&live->viewport, &previous->viewport, sizeof(FtRenderViewport)) != 0) {
            continue;
        }
        previous_view.objects = s_step_previous.objects[view];
        blend_camera(&camera, &live->camera, t);
        SDL_memcpy(live->camera.position, camera.position, sizeof(camera.position));
        SDL_memcpy(live->camera.angles_tenth_degree, camera.angles_tenth_degree, sizeof(camera.angles_tenth_degree));
        for (index = 0; index < live->object_count; ++index) {
            FtRenderObject *object = &s_objects[view][index];
            const FtRenderObject *match;
            FtRenderObject blended;
            int rank = 0;
            int before;

            if (object->tag < 100) {
                continue;
            }
            for (before = 0; before < index; ++before) {
                rank += s_objects[view][before].tag == object->tag && s_objects[view][before].mesh == object->mesh;
            }
            match = find_moving_object(&previous_view, object, rank);
            if (match == NULL) {
                continue;
            }
            blended = *match;
            blend_object(&blended, object, t);
            SDL_memcpy(object->position, blended.position, sizeof(object->position));
            SDL_memcpy(object->angles, blended.angles, sizeof(object->angles));
        }
    }
    for (car = 0; car < s_car_count && car < s_step_previous.car_count; ++car) {
        if (s_car_declared[car] && s_step_previous.car_declared[car]) {
            FtRenderObject blended = s_step_previous.cars[car];

            blend_object(&blended, &s_cars[car], t);
            SDL_memcpy(s_cars[car].position, blended.position, sizeof(blended.position));
            SDL_memcpy(s_cars[car].angles, blended.angles, sizeof(blended.angles));
        }
    }
}
