/**
 * @file ft_render.c
 * @brief Image 8 bits du jeu et palette, converties en couleurs vraies pour le moteur d'affichage.
 *
 * Origine : FUN_WIN.EXE 0x0045B870 (InitializeDirectDrawDisplay : surfaces et palette initiale),
 * 0x0045C300 (CopyDirectDrawSurfacePixels), 0x0045C5E0 (FlipPrimaryDirectDrawSurfaceToBackBuffer)
 * et 0x0045C800 (UploadRgbPaletteToDirectDraw). En 1997, l'écran passait en 8 bits et la carte
 * graphique appliquait la palette ; ici, chaque présentation convertit l'image en couleurs vraies,
 * puis le moteur choisi (ft_render_engine.h) l'affiche.
 */
#include "render/ft_render.h"
#include "render/ft_render_sdl.h"
#include "render/ft_render_webgpu.h"

#include "platform/ft_settings.h"
#include "platform/ft_window.h"
#include "render/ft_render_engine.h"
#include "render/ft_render_resources.h"
#include "render/ft_render_scene.h"
#include "tests/harness/ft_harness.h"

#include <SDL3/SDL.h>
#include <stddef.h>
#include <string.h>

/** Moteur d'affichage en service, ou NULL. */
static const FtRenderEngine *s_engine;
/** Non nul : le moteur trace la scène 3D (moteur WebGPU). */
static int s_is_scene_3d;
/** Moteur demandé (FtRenderEngineKind) ; -1 : réglage pas encore lu. */
static int s_engine_kind = -1;
/** Moteur en service (FtRenderEngineKind). */
static int s_active_engine_kind = FT_RENDER_ENGINE_SOFTWARE;
/** Format de l'image 3D : 1 écran large, 0 4:3, -1 réglage pas encore lu. */
static int s_wide_format = -1;

/** Moteurs proposés sur cette plateforme, le logiciel en premier. Windows 32 bits : pas de
 * Direct3D 12 (wgpu-native 29 n'y crée pas de pipeline, voir ft_render_webgpu.c). */
static const int s_engines[] = {
    FT_RENDER_ENGINE_SOFTWARE,
#if defined(_WIN32) && defined(_WIN64)
    FT_RENDER_ENGINE_DIRECT3D,
    FT_RENDER_ENGINE_VULKAN,
#elif defined(SDL_PLATFORM_APPLE)
    FT_RENDER_ENGINE_METAL,
#else
    FT_RENDER_ENGINE_VULKAN,
#endif
};

/** Valeurs du réglage « moteur », dans l'ordre de FtRenderEngineKind. */
static const char *const s_engine_setting_values[] = { "logiciel", "direct3d", "vulkan", "metal" };
/** Image 8 bits du jeu (une couleur de palette par octet), ligne après ligne. */
static unsigned char *s_image;
/** Image en couleurs vraies (0xAARRGGBB), refaite à chaque présentation. */
static uint32_t *s_color_image;
/** Largeur de l'image en pixels. */
static int s_width;
/** Hauteur de l'image en pixels. */
static int s_height;
/** Image du jeu gardée après le tracé du décor de chaque vue (ft_render_mark_world_image). */
static unsigned char *s_world_image;
/** Calque d'interface en couleurs vraies, alpha nul là où l'image est celle du décor. */
static uint32_t *s_overlay;
/** Calque d'interface élargi (écran large : interface accrochée aux bords des vues élargies). */
static uint32_t *s_wide_overlay;
/** Largeur de s_wide_overlay, en pixels. */
static int s_wide_overlay_width;
/** Rectangles des vues dont le décor est gardé, pour l'image en cours. */
static FtRenderViewport s_world_rects[FT_RENDER_SCENE_MAX_VIEWS];
/** Nombre de rectangles dans s_world_rects. */
static int s_world_rect_count;
/** Non nul pour un rectangle de vue de course : la scène 3D y est sous l'interface, que le décor
 *  gardé rend transparente ; les autres vues (aperçu des menus) sont posées sur l'interface. */
static int s_world_rect_is_race[FT_RENDER_SCENE_MAX_VIEWS];
/** Palette en couleurs vraies (0xFFRRGGBB). */
static uint32_t s_palette[FT_RENDER_PALETTE_COLOR_COUNT];
/** Image du jeu dont le décor d'une vue est tracé pour l'image en cours (NULL : aucune). */
static const unsigned char *s_world_source;
/** Octets d'une ligne de s_world_source. */
static int s_world_pitch;
/*
 * Écran large : accroche de chaque pixel de l'interface (calque d'interface). À chaque changement
 * d'accroche, l'image du jeu est comparée à sa copie du changement précédent : les pixels changés
 * entre-temps prennent l'accroche de cette période (0 : aucune, sinon accroche | vue << 2).
 */
static unsigned char *s_anchor_copy;
static unsigned char *s_anchor_tags;
/** Pixels de l'image du jeu posés par une composition d'interface (menu pause, question) depuis
 *  le tracé du décor : toujours opaques dans le calque, même de la couleur du fond de la vue. */
static unsigned char *s_interface_mask;
/** Non nul si s_interface_mask a au moins un pixel marqué. */
static int s_has_interface_mask;
/** Écran large : pour chaque ligne de l'image, la bande d'assombrissement du cercle d'ouverture de
 *  la course (ft_render_set_row_side_band) qui couvre aussi les côtés élargis ; NULL : aucune. */
static const unsigned char **s_side_bands;
static int *s_side_band_first_columns;
static int s_side_band_width;
static const unsigned char *s_side_band_table;
static int s_has_side_bands;
static int s_anchor_tag;
static int s_is_anchor_tracking;

static void close_anchor_period(const unsigned char *frame, int pitch);
static void forget_resource(int resource);

/** @brief Palette de départ de DirectDraw en 1997 : couleur 0 noire, toutes les autres blanches. */
static void reset_palette(void)
{
    int index;

    s_palette[0] = 0xff000000u;
    for (index = 1; index < FT_RENDER_PALETTE_COLOR_COUNT; ++index) {
        s_palette[index] = 0xffffffffu;
    }
}

/** @brief Libère les deux images. */
static void release_image(void)
{
    SDL_free(s_image);
    s_image = NULL;
    SDL_free(s_color_image);
    s_color_image = NULL;
    SDL_free(s_world_image);
    s_world_image = NULL;
    SDL_free(s_overlay);
    s_overlay = NULL;
    SDL_free(s_wide_overlay);
    s_wide_overlay = NULL;
    s_wide_overlay_width = 0;
    SDL_free(s_anchor_copy);
    s_anchor_copy = NULL;
    SDL_free(s_anchor_tags);
    s_anchor_tags = NULL;
    SDL_free(s_interface_mask);
    s_interface_mask = NULL;
    s_has_interface_mask = 0;
    SDL_free((void *)s_side_bands);
    s_side_bands = NULL;
    SDL_free(s_side_band_first_columns);
    s_side_band_first_columns = NULL;
    s_has_side_bands = 0;
    s_is_anchor_tracking = 0;
    s_world_rect_count = 0;
    s_width = 0;
    s_height = 0;
}

/** @brief Nombre de moteurs proposés sur cette plateforme. */
int ft_render_engine_count(void)
{
    return (int)SDL_arraysize(s_engines);
}

/** @brief Moteur proposé de rang index (le logiciel hors de la liste). */
int ft_render_engine_at(int index)
{
    return index >= 0 && index < ft_render_engine_count() ? s_engines[index] : FT_RENDER_ENGINE_SOFTWARE;
}

/** @brief Rang d'un moteur parmi ceux proposés (0 s'il ne l'est pas). */
int ft_render_engine_index(int kind)
{
    int index;

    for (index = 0; index < ft_render_engine_count(); ++index) {
        if (s_engines[index] == kind) {
            return index;
        }
    }
    return 0;
}

/** @brief Non nul si le moteur kind est proposé sur cette plateforme. */
static int is_engine_offered(int kind)
{
    return kind == FT_RENDER_ENGINE_SOFTWARE || ft_render_engine_index(kind) != 0;
}

/**
 * @brief Moteur du réglage « moteur » : logiciel, direct3d, vulkan ou metal ; « 3d » donne le
 * premier dorsal 3D de la plateforme, « origine » le logiciel. Un moteur que la plateforme ne
 * propose pas donne son premier dorsal 3D. Le harnais garde le logiciel.
 */
static int read_engine_setting(void)
{
    const char *value = ft_settings_get("moteur", "logiciel");
    int kind;

    if (ft_harness_is_active()) {
        return FT_RENDER_ENGINE_SOFTWARE;
    }
    if (SDL_strcasecmp(value, "origine") == 0) {
        return FT_RENDER_ENGINE_SOFTWARE;
    }
    for (kind = 0; kind < (int)SDL_arraysize(s_engine_setting_values); ++kind) {
        if (SDL_strcasecmp(value, s_engine_setting_values[kind]) == 0) {
            return is_engine_offered(kind) ? kind : ft_render_engine_at(1);
        }
    }
    return SDL_strcasecmp(value, "3d") == 0 ? ft_render_engine_at(1) : FT_RENDER_ENGINE_SOFTWARE;
}

/** @brief Moteur demandé (réglage « moteur » lu au premier appel). */
int ft_render_get_engine(void)
{
    if (s_engine_kind < 0) {
        s_engine_kind = read_engine_setting();
    }
    return s_engine_kind;
}

/** @brief Change le moteur demandé et l'écrit dans le fichier de réglages (hors harnais). */
void ft_render_set_engine(int kind)
{
    if (!is_engine_offered(kind)) {
        kind = FT_RENDER_ENGINE_SOFTWARE;
    }
    s_engine_kind = kind;
    if (!ft_harness_is_active()) {
        ft_settings_set("moteur", s_engine_setting_values[kind]);
    }
}

/** @brief Moteur en service. */
int ft_render_active_engine(void)
{
    return s_active_engine_kind;
}

/** @brief Format demandé pour l'image 3D (réglage « format » lu au premier appel). */
int ft_render_get_wide_format(void)
{
    if (s_wide_format < 0) {
        s_wide_format = SDL_strcasecmp(ft_settings_get("format", "large"), "4:3") != 0;
    }
    return s_wide_format;
}

/** @brief Largeur de l'image élargie de l'interface de course. */
int ft_render_wide_image_width(void)
{
    double factor = ft_render_scene_is_race_frame() ? ft_render_wide_view_factor() : 1.0;

    return factor > 1.0 ? (int)((double)s_width * factor + 0.5) : s_width;
}

/** @brief Élargissement des vues de course : largeur de la fenêtre sur sa largeur en 4:3. */
double ft_render_wide_view_factor(void)
{
    SDL_Window *window = ft_window_sdl_window();
    int width = 0;
    int height = 0;

    if (window == NULL || !ft_render_is_scene_3d() || !ft_render_get_wide_format() ||
        !SDL_GetWindowSizeInPixels(window, &width, &height) || width <= 0 || height <= 0 ||
        width * FT_RENDER_DISPLAY_HEIGHT <= height * FT_RENDER_DISPLAY_WIDTH) {
        return 1.0;
    }
    return (double)width * FT_RENDER_DISPLAY_HEIGHT / ((double)height * FT_RENDER_DISPLAY_WIDTH);
}

/** @brief Change le format de l'image 3D et l'écrit dans le fichier de réglages (hors harnais). */
void ft_render_set_wide_format(int is_wide)
{
    s_wide_format = is_wide != 0;
    if (!ft_harness_is_active()) {
        ft_settings_set("format", s_wide_format ? "large" : "4:3");
    }
}

/**
 * @brief Moteur à créer : FT_RENDER_ENGINE (webgpu ; FT_RENDER_3D=1 y active la scène 3D), sinon
 * le moteur demandé (ft_render_get_engine) : WebGPU avec la scène 3D, ou SDL pour le logiciel.
 */
static const FtRenderEngine *select_engine(void)
{
    const char *name = SDL_getenv("FT_RENDER_ENGINE");
    int kind = ft_render_get_engine();

    s_is_scene_3d = SDL_getenv("FT_RENDER_3D") != NULL;
    if (name != NULL) {
        if (SDL_strcasecmp(name, g_render_engine_webgpu.name) == 0) {
            ft_render_webgpu_set_backend(ft_render_engine_at(1));
            return &g_render_engine_webgpu;
        }
        return &g_render_engine_sdl;
    }
    if (kind != FT_RENDER_ENGINE_SOFTWARE) {
        s_is_scene_3d = 1;
        ft_render_webgpu_set_backend(kind);
        return &g_render_engine_webgpu;
    }
    return &g_render_engine_sdl;
}

/**
 * @brief Prépare le rendu dans la fenêtre du jeu (ft_window_create doit précéder).
 * @param width Largeur de l'image du jeu en pixels (640 ou 320).
 * @param height Hauteur de l'image du jeu en pixels (480 ou 200).
 * @return 1 en cas de succès, 0 sinon.
 * @note L'image commence noire, la palette noire pour la couleur 0 et blanche pour les autres,
 * comme la palette créée par DirectDraw en 1997.
 */
int ft_render_create(int width, int height)
{
    SDL_Window *window;
    const FtRenderEngine *engine;

    ft_render_destroy();
    ft_render_resource_set_release_listener(forget_resource);
    window = ft_window_sdl_window();
    if (window == NULL) {
        return 0;
    }
    engine = select_engine();
    /* Moteur en service : le dorsal de la scène 3D, ou le logiciel (aussi l'image d'origine par
     * WebGPU, FT_RENDER_ENGINE=webgpu sans FT_RENDER_3D). */
    if (engine == &g_render_engine_webgpu && s_is_scene_3d) {
        s_active_engine_kind = SDL_getenv("FT_RENDER_ENGINE") != NULL ? ft_render_engine_at(1) : ft_render_get_engine();
    } else {
        s_active_engine_kind = FT_RENDER_ENGINE_SOFTWARE;
    }
    /* La bascule de DirectDraw attendait le balayage ; le harnais, lui, ne doit pas attendre. */
    if (!engine->create(window, ft_harness_is_active() ? 0 : 1)) {
        SDL_Log("ft_render : moteur %s (%s) indisponible, repli sur le moteur logiciel", engine->name,
                s_engine_setting_values[ft_render_get_engine()]);
        if (engine == &g_render_engine_sdl) {
            return 0;
        }
        /* Repli : l'image d'origine par SDL, gardée comme choix (pas de nouvel essai au lancement
         * suivant). */
        engine = &g_render_engine_sdl;
        s_is_scene_3d = 0;
        s_active_engine_kind = FT_RENDER_ENGINE_SOFTWARE;
        if (SDL_getenv("FT_RENDER_ENGINE") == NULL) {
            ft_render_set_engine(FT_RENDER_ENGINE_SOFTWARE);
        }
        if (!engine->create(window, ft_harness_is_active() ? 0 : 1)) {
            return 0;
        }
    }
    s_engine = engine;
    if (!ft_render_set_image_size(width, height)) {
        ft_render_destroy();
        return 0;
    }
    return 1;
}

/** @brief Libère le rendu (avant ft_window_destroy ; sans effet s'il n'existe pas). */
void ft_render_destroy(void)
{
    release_image();
    if (s_engine != NULL) {
        s_engine->destroy();
        s_engine = NULL;
    }
}

/**
 * @brief Change la taille de l'image du jeu (changement de mode graphique).
 * @param width Nouvelle largeur en pixels.
 * @param height Nouvelle hauteur en pixels.
 * @return 1 en cas de succès, 0 sinon.
 * @note L'image redevient noire et la palette revient à celle de ft_render_create().
 */
int ft_render_set_image_size(int width, int height)
{
    if (s_engine == NULL || width <= 0 || height <= 0) {
        return 0;
    }
    release_image();
    s_image = (unsigned char *)SDL_calloc((size_t)width * (size_t)height, 1);
    s_color_image = (uint32_t *)SDL_calloc((size_t)width * (size_t)height, sizeof(uint32_t));
    s_world_image = (unsigned char *)SDL_calloc((size_t)width * (size_t)height, 1);
    s_overlay = (uint32_t *)SDL_calloc((size_t)width * (size_t)height, sizeof(uint32_t));
    s_anchor_copy = (unsigned char *)SDL_calloc((size_t)width * (size_t)height, 1);
    s_anchor_tags = (unsigned char *)SDL_calloc((size_t)width * (size_t)height, 1);
    s_interface_mask = (unsigned char *)SDL_calloc((size_t)width * (size_t)height, 1);
    s_side_bands = (const unsigned char **)SDL_calloc((size_t)height, sizeof(*s_side_bands));
    s_side_band_first_columns = (int *)SDL_calloc((size_t)height, sizeof(int));
    if (s_image == NULL || s_color_image == NULL || s_world_image == NULL || s_overlay == NULL ||
        s_anchor_copy == NULL || s_anchor_tags == NULL || s_interface_mask == NULL ||
        s_side_bands == NULL || s_side_band_first_columns == NULL ||
        !s_engine->set_image_size(width, height)) {
        release_image();
        return 0;
    }
    s_width = width;
    s_height = height;
    reset_palette();
    return 1;
}

/**
 * @brief Remplace la palette.
 * @param rgb 256 couleurs de trois octets (rouge, vert, bleu, de 0 à 255).
 */
void ft_render_set_palette(const unsigned char *rgb)
{
    int index;

    for (index = 0; index < FT_RENDER_PALETTE_COLOR_COUNT; ++index) {
        s_palette[index] = 0xff000000u | ((uint32_t)rgb[3 * index] << 16) |
                           ((uint32_t)rgb[3 * index + 1] << 8) | (uint32_t)rgb[3 * index + 2];
    }
}

/**
 * @brief Copie la palette courante.
 * @param rgb Reçoit 256 couleurs de trois octets (rouge, vert, bleu).
 */
void ft_render_get_palette(unsigned char *rgb)
{
    int index;

    for (index = 0; index < FT_RENDER_PALETTE_COLOR_COUNT; ++index) {
        rgb[3 * index] = (unsigned char)(s_palette[index] >> 16);
        rgb[3 * index + 1] = (unsigned char)(s_palette[index] >> 8);
        rgb[3 * index + 2] = (unsigned char)s_palette[index];
    }
}

/**
 * @brief Copie un rectangle de pixels 8 bits dans l'image du jeu.
 * @param source Premier pixel du rectangle.
 * @param source_pitch Octets d'une ligne de source.
 * @param width Largeur du rectangle.
 * @param height Hauteur du rectangle.
 * @param destination_x Colonne de l'image où va le coin haut gauche.
 * @param destination_y Ligne de l'image où va le coin haut gauche.
 * @note Le rectangle est rogné aux bords de l'image.
 */
void ft_render_write_image(const unsigned char *source, int source_pitch, int width, int height,
                           int destination_x, int destination_y)
{
    int row;

    if (s_image == NULL) {
        return;
    }
    /* Rognage aux bords de l'image. */
    if (destination_x < 0) {
        source -= destination_x;
        width += destination_x;
        destination_x = 0;
    }
    if (destination_y < 0) {
        source -= (ptrdiff_t)destination_y * source_pitch;
        height += destination_y;
        destination_y = 0;
    }
    if (width > s_width - destination_x) {
        width = s_width - destination_x;
    }
    if (height > s_height - destination_y) {
        height = s_height - destination_y;
    }
    for (row = 0; row < height; ++row) {
        memcpy(s_image + (size_t)(destination_y + row) * (size_t)s_width + (size_t)destination_x,
               source + (ptrdiff_t)row * source_pitch, (size_t)(width > 0 ? width : 0));
    }
}

/**
 * @brief Garde l'image du jeu juste après le tracé du décor d'une vue, avant l'interface.
 * @param pixels Image 8 bits du jeu (même taille que celle de ft_render).
 * @param pitch Octets d'une ligne de pixels.
 * @param left Colonne de gauche de la vue.
 * @param top Ligne du haut de la vue.
 * @param right Colonne de droite de la vue (comprise).
 * @param bottom Ligne du bas de la vue (comprise).
 * @note Ce que le jeu dessine ensuite dans la vue (compteurs, textes) forme le calque
 * d'interface que le moteur 3D pose sur sa scène ; hors des vues, tout est interface.
 */
void ft_render_mark_world_image(const unsigned char *pixels, int pitch, int left, int top, int right,
                                int bottom)
{
    int row;
    FtRenderViewport *rect;
    const FtRenderSceneView *views;
    int view_count;
    int is_race;

    if (s_world_image == NULL || s_world_rect_count == FT_RENDER_SCENE_MAX_VIEWS) {
        return;
    }
    if (left < 0) left = 0;
    if (top < 0) top = 0;
    if (right >= s_width) right = s_width - 1;
    if (bottom >= s_height) bottom = s_height - 1;
    if (right < left || bottom < top) {
        return;
    }
    views = ft_render_scene_get_views(&view_count);
    is_race = view_count > 0 && views[view_count - 1].is_race_view;
    /* Le décor n'est gardé que pour une vue de course : l'aperçu des menus, posé sur l'interface, ne
     * la rend pas transparente (et ne recouvre pas le décor gardé de la course de démo). */
    if (is_race) {
        for (row = top; row <= bottom; ++row) {
            memcpy(s_world_image + (size_t)row * (size_t)s_width + (size_t)left,
                   pixels + (ptrdiff_t)row * pitch + left, (size_t)(right - left + 1));
        }
    }
    s_world_rect_is_race[s_world_rect_count] = is_race;
    rect = &s_world_rects[s_world_rect_count++];
    s_world_source = pixels;
    s_world_pitch = pitch;
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
    /* En mode 3D, le jeu n'a tracé de la vue que son fond, d'une seule couleur (commande de
     * remplissage) : le moteur 3D la prolonge sur les côtés en écran large. */
    ft_render_scene_mark_world_drawn(pixels[(ptrdiff_t)top * pitch + left]);
    /* Écran large : suivi des pixels de l'interface à partir du décor de la première vue. */
    if (!s_is_anchor_tracking && ft_render_scene_is_race_frame() && ft_render_wide_view_factor() > 1.0) {
        memset(s_anchor_tags, 0, (size_t)s_width * (size_t)s_height);
        for (row = 0; row < s_height; ++row) {
            memcpy(s_anchor_copy + (size_t)row * (size_t)s_width, pixels + (ptrdiff_t)row * pitch, (size_t)s_width);
        }
        s_anchor_tag = 0;
        s_is_anchor_tracking = 1;
    } else {
        close_anchor_period(pixels, pitch);
    }
}

/** Taille de l'image du jeu à l'écran pour l'image en cours (ft_render_set_image_scale). */
static double s_image_scale_x = 1.0;
static double s_image_scale_y = 1.0;

/** @brief Taille de l'image du jeu à l'écran pour l'image en cours (voir ft_render.h). */
void ft_render_set_image_scale(double scale_x, double scale_y)
{
    s_image_scale_x = scale_x > 0.0 && scale_x < 1.0 ? scale_x : 1.0;
    s_image_scale_y = scale_y > 0.0 && scale_y < 1.0 ? scale_y : 1.0;
}

/** @brief Taille de l'image du jeu à l'écran pour l'image en cours (voir ft_render.h). */
void ft_render_get_image_scale(double *scale_x, double *scale_y)
{
    *scale_x = s_image_scale_x;
    *scale_y = s_image_scale_y;
}

/** @brief Accroche de l'interface dessinée ensuite ; termine la période d'accroche en cours. */
void ft_render_set_interface_anchor(int anchor)
{
    int view_count = 0;

    if (s_is_anchor_tracking && s_world_source != NULL) {
        close_anchor_period(s_world_source, s_world_pitch);
    }
    ft_render_scene_get_views(&view_count);
    s_anchor_tag = anchor != FT_RENDER_ANCHOR_NONE && view_count > 0 ? anchor | (ft_render_scene_anchor_view() << 2) : 0;
    ft_render_scene_set_interface_anchor(anchor);
}

/**
 * @brief Termine une période d'accroche : les pixels de l'image du jeu (frame, pitch octets par
 *        ligne) changés depuis la copie prennent l'accroche de la période, puis la copie est refaite.
 */
static void close_anchor_period(const unsigned char *frame, int pitch)
{
    int row;
    int column;

    if (!s_is_anchor_tracking) {
        return;
    }
    for (row = 0; row < s_height; ++row) {
        const unsigned char *source = frame + (ptrdiff_t)row * pitch;
        unsigned char *copy = s_anchor_copy + (size_t)row * (size_t)s_width;
        unsigned char *tags = s_anchor_tags + (size_t)row * (size_t)s_width;

        for (column = 0; column < s_width; ++column) {
            if (source[column] != copy[column]) {
                copy[column] = source[column];
                tags[column] = (unsigned char)s_anchor_tag;
            }
        }
    }
}

/** @brief Marque comme interface les pixels composés dans l'image du jeu (voir ft_render.h). */
void ft_render_mark_interface_pixels(const unsigned char *destination, int destination_pitch,
                                     const unsigned char *source, int source_pitch, int width,
                                     int height)
{
    ptrdiff_t offset;
    int top;
    int left;
    int row;
    int column;

    if (s_world_source == NULL || s_interface_mask == NULL || destination_pitch != s_world_pitch ||
        destination < s_world_source) {
        return;
    }
    offset = destination - s_world_source;
    top = (int)(offset / s_world_pitch);
    left = (int)(offset % s_world_pitch);
    for (row = 0; row < height && top + row < s_height; ++row) {
        for (column = 0; column < width && left + column < s_width; ++column) {
            if (source[(ptrdiff_t)row * source_pitch + column] != 0) {
                s_interface_mask[(size_t)(top + row) * (size_t)s_width + (size_t)(left + column)] = 1;
                s_has_interface_mask = 1;
            }
        }
    }
}

/** @brief Bande d'assombrissement d'une ligne, prolongée sur les côtés élargis (voir ft_render.h). */
void ft_render_set_row_side_band(int y, const unsigned char *band_row, int first_column, int band_width,
                                 const unsigned char *blend_table)
{
    if (s_side_bands == NULL || y < 0 || y >= s_height) {
        return;
    }
    s_side_bands[y] = band_row;
    s_side_band_first_columns[y] = first_column;
    s_side_band_width = band_width;
    s_side_band_table = blend_table;
    s_has_side_bands = 1;
}

/**
 * @brief Dit si un sprite copié dans cette image est tracé par le moteur GPU plutôt qu'en
 *        logiciel : en mode 3D, dans l'image du jeu, une fois le décor d'une vue tracé
 *        (l'interface de la course, posée sur la scène 3D).
 * @param pixels Premier pixel de l'image où le jeu copie le sprite.
 * @return Non nul si le sprite va au moteur GPU (ft_render_scene_add_sprite).
 */
int ft_render_takes_interface_sprite(const unsigned char *pixels)
{
    return s_world_rect_count > 0 && pixels == s_world_source && ft_render_is_scene_3d();
}

/**
 * @brief Écran large : recopie le calque d'interface dans une image élargie
 *        (ft_render_wide_image_width), chaque pixel décalé selon l'accroche de la partie qui l'a
 *        dessiné (s_anchor_tags), comme les sprites d'interface. Rien si la mémoire manque.
 */
static void build_wide_overlay(void)
{
    int wide_width = ft_render_wide_image_width();
    int row;
    int column;

    if (wide_width != s_wide_overlay_width) {
        SDL_free(s_wide_overlay);
        s_wide_overlay = (uint32_t *)SDL_malloc((size_t)wide_width * (size_t)s_height * sizeof(uint32_t));
        s_wide_overlay_width = s_wide_overlay != NULL ? wide_width : 0;
    }
    if (s_wide_overlay == NULL) {
        return;
    }
    SDL_memset(s_wide_overlay, 0, (size_t)wide_width * (size_t)s_height * sizeof(uint32_t));
    for (row = 0; row < s_height; ++row) {
        for (column = 0; column < s_width; ++column) {
            uint32_t pixel = s_overlay[(size_t)row * (size_t)s_width + (size_t)column];
            int x;

            if (pixel == 0) {
                continue;
            }
            int tag = s_anchor_tags[(size_t)row * (size_t)s_width + (size_t)column];
            float shift = ft_render_scene_anchor_shift(tag != 0 ? tag >> 2 : -1, tag & 3, s_width, wide_width);

            x = column + (int)SDL_floorf(shift + 0.5f);
            if (x >= 0 && x < wide_width) {
                s_wide_overlay[(size_t)row * (size_t)wide_width + (size_t)x] = pixel;
            }
        }
    }
    /* Cercle d'ouverture ou de fermeture de la course : les côtés élargis suivent la bande
     * d'assombrissement de leur ligne, prolongée au-delà de l'image (bornée à ses extrémités). Le jeu
     * mélange la table de couleurs sur l'écran ; la scène 3D n'étant pas lue, le mélange est fait sur
     * du noir, ce que donnent les lignes d'assombrissement hors du cercle. */
    if (s_has_side_bands) {
        int margin = (int)SDL_floorf(ft_render_scene_anchor_shift(-1, 0, s_width, wide_width) + 0.5f);

        for (row = 0; row < s_height; ++row) {
            const unsigned char *band = s_side_bands[row];
            int x;

            if (band == NULL) {
                continue;
            }
            for (x = 0; x < wide_width; ++x) {
                int band_column = s_side_band_first_columns[row] + (x - margin);
                unsigned char source;

                if (x >= margin && x < margin + s_width) {
                    continue;
                }
                if (band_column < 0) band_column = 0;
                if (band_column >= s_side_band_width) band_column = s_side_band_width - 1;
                source = band[band_column];
                if (source != 0) {
                    s_wide_overlay[(size_t)row * (size_t)wide_width + (size_t)x] =
                        s_palette[s_side_band_table[(size_t)source << 8]];
                }
            }
        }
    }
}

/**
 * @brief Calque d'interface : chaque pixel de l'image, sauf, dans les vues de course dont le décor
 * est gardé, ceux restés égaux au décor (rendus transparents pour laisser voir la scène 3D) ; les
 * autres vues (aperçu des voitures des menus) sont tracées par-dessus le calque. En écran
 * large, la vue de course déborde de l'image 4:3 et de son bord : le noir (couleur 0) de
 * l'interface de course devient transparent aussi (bord laissé hors des vues en taille d'écran
 * réduite, restes du HUD) ; pas celui d'un menu posé sur la course de démo, qui est du vrai noir.
 * Les pixels d'une composition d'interface (ft_render_mark_interface_pixels) restent opaques.
 * @return 1 si le calque est prêt (au moins une vue), 0 sinon.
 */
static int build_overlay(void)
{
    int rect_index;
    int row;
    int column;
    size_t index;
    size_t count = (size_t)s_width * (size_t)s_height;
    int is_wide = ft_render_scene_is_race_frame() && ft_render_wide_view_factor() > 1.0;
    int is_black_transparent = is_wide && !ft_render_scene_is_menu_frame();

    if (s_world_rect_count == 0) {
        return 0;
    }
    for (index = 0; index < count; ++index) {
        s_overlay[index] = is_black_transparent && s_image[index] == 0 && s_interface_mask[index] == 0 ?
            0u : s_color_image[index];
    }
    for (rect_index = 0; rect_index < s_world_rect_count; ++rect_index) {
        const FtRenderViewport *rect = &s_world_rects[rect_index];

        if (!s_world_rect_is_race[rect_index]) {
            continue;
        }
        for (row = rect->top; row <= rect->bottom; ++row) {
            index = (size_t)row * (size_t)s_width;
            for (column = rect->left; column <= rect->right; ++column) {
                if (s_image[index + (size_t)column] == s_world_image[index + (size_t)column] &&
                    s_interface_mask[index + (size_t)column] == 0) {
                    s_overlay[index + (size_t)column] = 0;
                }
            }
        }
    }
    if (is_wide) {
        build_wide_overlay();
    }
    return 1;
}

/**
 * @brief Indique si la scène 3D moderne est tracée (moteur WebGPU et mode 3D actif) : le jeu ne
 * trace alors plus le décor en logiciel, seulement le fond et l'interface.
 * @return Non nul en mode 3D.
 */
int ft_render_is_scene_3d(void)
{
    /* La mesure de l'écart (FT_RENDER_COMPARE) compare à l'image logicielle complète : le décor y
     * reste tracé, sauf avec FT_RENDER_SCENE_ONLY (pour voir l'image telle qu'en mode 3D). */
    if (SDL_getenv("FT_RENDER_COMPARE") != NULL && SDL_getenv("FT_RENDER_SCENE_ONLY") == NULL) {
        return 0;
    }
    return s_is_scene_3d && s_engine == &g_render_engine_webgpu;
}

/** @brief Une zone déclarée vient d'être libérée : le moteur actif oublie ce qu'il en avait tiré. */
static void forget_resource(int resource)
{
    if (s_engine != NULL && s_engine->forget_resource != NULL) {
        s_engine->forget_resource(resource);
    }
}

/** @brief Remet toute l'image à la couleur 0. */
void ft_render_clear_image(void)
{
    if (s_image != NULL) {
        memset(s_image, 0, (size_t)s_width * (size_t)s_height);
    }
}

/**
 * @brief Affiche l'image du jeu avec la palette courante.
 * @note Attend le retour de balayage de l'écran, comme la bascule de DirectDraw, sauf sous le
 * harnais de comparaison, qui avance à son propre rythme.
 */
void ft_render_present(void)
{
    size_t index;
    size_t count;

    if (s_engine == NULL || s_image == NULL) {
        return;
    }
    /* Conversion par la palette : ce que faisait la carte graphique en mode 8 bits. */
    count = (size_t)s_width * (size_t)s_height;
    for (index = 0; index < count; ++index) {
        s_color_image[index] = s_palette[s_image[index]];
    }
    close_anchor_period(s_image, s_width);
    if (s_is_scene_3d && s_engine == &g_render_engine_webgpu && build_overlay()) {
        if (s_wide_overlay != NULL && s_wide_overlay_width == ft_render_wide_image_width() &&
            s_wide_overlay_width > s_width) {
            s_engine->present(s_color_image, s_palette, s_wide_overlay, s_wide_overlay_width);
        } else {
            s_engine->present(s_color_image, s_palette, s_overlay, s_width);
        }
    } else {
        s_engine->present(s_color_image, s_palette, NULL, s_width);
    }
    s_world_rect_count = 0;
    s_world_source = NULL;
    s_is_anchor_tracking = 0;
    if (s_has_interface_mask) {
        memset(s_interface_mask, 0, (size_t)s_width * (size_t)s_height);
        s_has_interface_mask = 0;
    }
    if (s_has_side_bands) {
        memset((void *)s_side_bands, 0, (size_t)s_height * sizeof(*s_side_bands));
        s_has_side_bands = 0;
    }
    s_image_scale_x = 1.0;
    s_image_scale_y = 1.0;
    ft_render_scene_clear();
}
