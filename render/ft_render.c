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
#include "render/ft_render_options.h"
#include "render/ft_render_sdl.h"
#include "render/ft_render_webgpu.h"

#include "platform/ft_settings.h"
#include "platform/ft_window.h"
#include "render/ft_render_engine.h"
#include "render/ft_render_resources.h"
#include "render/ft_render_scene.h"
#include "render/ft_render_texture_pack.h"
#include "render/ft_render_webgpu_scene.h"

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
/** Non nul : la présentation attend le retour de balayage (sauf harnais, qui avance à son rythme). */
static int s_waits_for_vblank = 1;
/** Lancement rapide (docs/FAST_START_PLAN.md) : moteur 3D préparé sur un autre fil pendant que le
 *  moteur logiciel montre l'image (FtRenderEngineKind, -1 : aucun), et premier rendu déjà créé. */
static int s_pending_3d_kind = -1;
static int s_has_launched;
/** Barre et libellé composés pour le moteur logiciel (ft_render_sdl_set_widget). */
static uint32_t *s_progress_widget;
static int s_progress_widget_width;
static int s_progress_widget_height;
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

/** Valeurs du réglage « engine », dans l'ordre de FtRenderEngineKind. */
static const char *const s_engine_setting_values[] = { "software", "direct3d", "vulkan", "metal" };
/** Image 8 bits du jeu (une couleur de palette par octet), ligne après ligne. */
static unsigned char *s_image;
/** Image en couleurs vraies (0xAARRGGBB), refaite à chaque présentation. */
static uint32_t *s_color_image;
/** Largeur de l'image en pixels. */
static int s_width;
/** Hauteur de l'image en pixels. */
static int s_height;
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
 * Couverture : pixels de l'image du jeu écrits par l'interface depuis le tracé du décor d'une vue
 * (ft_render_mark_interface_*), seuls opaques dans le calque d'une image de course. Un pixel couvert
 * vaut COVERED | son accroche (0 : aucune, sinon accroche | vue << 2).
 */
static unsigned char *s_coverage;
/** Non nul si s_coverage a au moins un pixel couvert. */
static int s_has_coverage;
/** Marque d'un pixel couvert dans s_coverage. */
#define COVERED 0x80u
/** Pour chaque ligne de l'image, la bande de l'effet d'assombrissement (ft_render_effect_shade_row) ;
 *  NULL : aucune. */
static const unsigned char **s_side_bands;
static int *s_side_band_first_columns;
static int s_side_band_width;
static const unsigned char *s_side_band_table;
static int s_has_side_bands;
/** Table de s_side_band_table dont les lignes sont ajustées dans s_shade_colors. */
static const unsigned char *s_shade_fit_table;
/** Par valeur de la bande : couleur et alpha qui, posés sur la scène, imitent la ligne de la table. */
static uint32_t s_shade_colors[256];
/** Non nul pour une valeur de la bande dont la couleur est ajustée. */
static unsigned char s_shade_is_fitted[256];
/** Calque d'effet en couleurs vraies, de s_effect_width × s_effect_height pixels. */
static uint32_t *s_effect;
static int s_effect_width;
static int s_effect_height;
/** Accroche de l'interface dessinée en ce moment (comme dans s_coverage). */
static int s_anchor_tag;

/** Une zone déclarée vient d'être libérée (défini plus bas). */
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
    SDL_free(s_overlay);
    s_overlay = NULL;
    SDL_free(s_wide_overlay);
    s_wide_overlay = NULL;
    s_wide_overlay_width = 0;
    SDL_free(s_effect);
    s_effect = NULL;
    s_effect_width = 0;
    s_effect_height = 0;
    SDL_free(s_coverage);
    s_coverage = NULL;
    s_has_coverage = 0;
    SDL_free((void *)s_side_bands);
    s_side_bands = NULL;
    SDL_free(s_side_band_first_columns);
    s_side_band_first_columns = NULL;
    s_has_side_bands = 0;
    s_world_rect_count = 0;
    s_width = 0;
    s_height = 0;
}

/** @brief Attente du retour de balayage à la présentation (voir ft_render.h). */
void ft_render_set_waits_for_vblank(int waits)
{
    s_waits_for_vblank = waits != 0;
}

/** @brief Nombre de moteurs proposés sur cette plateforme (le logiciel en premier) (voir ft_render.h). */
int ft_render_engine_count(void)
{
    return (int)SDL_arraysize(s_engines);
}

/** @brief Moteur proposé de rang index (0 : logiciel) (voir ft_render.h). */
int ft_render_engine_at(int index)
{
    return index >= 0 && index < ft_render_engine_count() ? s_engines[index] : FT_RENDER_ENGINE_SOFTWARE;
}

/** @brief Rang d'un moteur parmi ceux proposés (inverse de ft_render_engine_at) (voir ft_render.h). */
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

/**
 * @brief Dit si un moteur est proposé sur cette plateforme.
 * @param kind Moteur (FtRenderEngineKind).
 * @return Non nul s'il est proposé.
 */
static int is_engine_offered(int kind)
{
    return kind == FT_RENDER_ENGINE_SOFTWARE || ft_render_engine_index(kind) != 0;
}

/**
 * @brief Moteur du réglage « engine » : software, direct3d, vulkan ou metal ; « 3d » donne le premier dorsal
 *        3D de la plateforme, « original » le logiciel. Un moteur que la plateforme ne propose pas donne son
 *        premier dorsal 3D. Réglages détachés (harnais) : le logiciel.
 * @return Un FtRenderEngineKind.
 */
static int read_engine_setting(void)
{
    const char *value = ft_settings_get("engine", "software");
    int kind;

    if (SDL_strcasecmp(value, "original") == 0) {
        return FT_RENDER_ENGINE_SOFTWARE;
    }
    for (kind = 0; kind < (int)SDL_arraysize(s_engine_setting_values); ++kind) {
        if (SDL_strcasecmp(value, s_engine_setting_values[kind]) == 0) {
            return is_engine_offered(kind) ? kind : ft_render_engine_at(1);
        }
    }
    return SDL_strcasecmp(value, "3d") == 0 ? ft_render_engine_at(1) : FT_RENDER_ENGINE_SOFTWARE;
}

/** @brief Moteur demandé (réglage « engine » lu au premier appel, ou dernier choix) (voir ft_render.h). */
int ft_render_get_engine(void)
{
    if (s_engine_kind < 0) {
        s_engine_kind = read_engine_setting();
    }
    return s_engine_kind;
}

/** @brief Change le moteur demandé et l'écrit dans le fichier de réglages (voir ft_render.h). */
void ft_render_set_engine(int kind)
{
    if (!is_engine_offered(kind)) {
        kind = FT_RENDER_ENGINE_SOFTWARE;
    }
    s_engine_kind = kind;
    ft_settings_set("engine", s_engine_setting_values[kind]);
}

/** @brief Moteur en service : celui demandé, ou le logiciel après un repli (voir ft_render.h). */
int ft_render_active_engine(void)
{
    return s_active_engine_kind;
}

/**
 * @brief Format demandé pour l'image 3D (réglage « aspect_ratio » lu au premier appel)
 *        (voir ft_render.h).
 */
int ft_render_get_wide_format(void)
{
    if (s_wide_format < 0) {
        s_wide_format = SDL_strcasecmp(ft_settings_get("aspect_ratio", "wide"), "4:3") != 0;
    }
    return s_wide_format;
}

/**
 * @brief Largeur de l'image élargie où l'interface de course est recomposée en écran large (l'image du
 *        jeu au milieu, une marge de chaque côté) : la largeur de l'image du jeu fois
 *        ft_render_wide_view_factor dans une image de course, sa largeur sinon (voir ft_render.h).
 */
int ft_render_wide_image_width(void)
{
    double factor = ft_render_scene_is_race_frame() ? ft_render_wide_view_factor() : 1.0;

    return factor > 1.0 ? (int)((double)s_width * factor + 0.5) : s_width;
}

/**
 * @brief Élargissement des vues de course par l'écran large : largeur de la fenêtre sur sa largeur en 4:3
 *        (voir ft_render.h).
 */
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

/** @brief Change le format de l'image 3D et l'écrit dans le fichier de réglages (voir ft_render.h). */
void ft_render_set_wide_format(int is_wide)
{
    s_wide_format = is_wide != 0;
    ft_settings_set("aspect_ratio", s_wide_format ? "wide" : "4:3");
}

/**
 * @brief Dorsal 3D imposé par FT_RENDER_BACKEND (direct3d, vulkan, metal), s'il est offert par la
 *        plateforme ; sinon le premier dorsal 3D de la plateforme.
 * @return Un FtRenderEngineKind 3D.
 */
static int forced_backend(void)
{
    const char *name = SDL_getenv("FT_RENDER_BACKEND");
    int kind;

    for (kind = 1; name != NULL && kind < (int)SDL_arraysize(s_engine_setting_values); ++kind) {
        if (SDL_strcasecmp(name, s_engine_setting_values[kind]) == 0 && is_engine_offered(kind)) {
            return kind;
        }
    }
    return ft_render_engine_at(1);
}

/**
 * @brief Moteur à créer : FT_RENDER_ENGINE (webgpu ; FT_RENDER_3D=1 y active la scène 3D, FT_RENDER_BACKEND
 *        choisit le dorsal), sinon le moteur demandé (ft_render_get_engine) : WebGPU avec la scène 3D, ou SDL
 *        pour le logiciel.
 * @return Le moteur.
 */
static const FtRenderEngine *select_engine(void)
{
    const char *name = SDL_getenv("FT_RENDER_ENGINE");
    int kind = ft_render_get_engine();

    s_is_scene_3d = SDL_getenv("FT_RENDER_3D") != NULL;
    if (name != NULL) {
        if (SDL_strcasecmp(name, g_render_engine_webgpu.name) == 0) {
            ft_render_webgpu_set_backend(forced_backend());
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
    /* Lancement rapide (docs/FAST_START_PLAN.md, Windows) : au premier rendu, le moteur 3D choisi se
     * prépare sur un autre fil ; le moteur logiciel montre le logo et l'intro en attendant, puis
     * ft_render_present passe en 3D (finish_pending_3d). Pas sous le harnais ni avec
     * FT_RENDER_ENGINE : leurs images doivent être les mêmes d'un essai à l'autre. */
#ifdef _WIN32
    if (!s_has_launched && engine == &g_render_engine_webgpu && s_is_scene_3d &&
        SDL_getenv("FT_RENDER_ENGINE") == NULL && SDL_getenv("FT_HARNESS_SCRIPT") == NULL &&
        ft_render_webgpu_begin_prepare(window, s_waits_for_vblank)) {
        s_pending_3d_kind = ft_render_get_engine();
        engine = &g_render_engine_sdl;
        s_is_scene_3d = 0;
    }
#endif
    s_has_launched = 1;
    /* Moteur en service : le dorsal de la scène 3D, ou le logiciel (aussi l'image d'origine par
     * WebGPU, FT_RENDER_ENGINE=webgpu sans FT_RENDER_3D). */
    if (engine == &g_render_engine_webgpu && s_is_scene_3d) {
        s_active_engine_kind = SDL_getenv("FT_RENDER_ENGINE") != NULL ? forced_backend() : ft_render_get_engine();
    } else {
        s_active_engine_kind = FT_RENDER_ENGINE_SOFTWARE;
    }
    /* La bascule de DirectDraw attendait le balayage ; le harnais, lui, ne doit pas attendre. */
    if (!engine->create(window, s_waits_for_vblank)) {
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
        if (!engine->create(window, s_waits_for_vblank)) {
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
    /* Moteur 3D en préparation : la préparation est attendue, puis libérée. */
    if (s_pending_3d_kind >= 0) {
        s_pending_3d_kind = -1;
        g_render_engine_webgpu.destroy();
    }
    ft_render_set_progress_label(NULL, 0, 0);
    SDL_free(s_progress_widget);
    s_progress_widget = NULL;
    s_progress_widget_width = 0;
    s_progress_widget_height = 0;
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
    s_overlay = (uint32_t *)SDL_calloc((size_t)width * (size_t)height, sizeof(uint32_t));
    s_coverage = (unsigned char *)SDL_calloc((size_t)width * (size_t)height, 1);
    s_side_bands = (const unsigned char **)SDL_calloc((size_t)height, sizeof(*s_side_bands));
    s_side_band_first_columns = (int *)SDL_calloc((size_t)height, sizeof(int));
    if (s_image == NULL || s_color_image == NULL || s_overlay == NULL || s_coverage == NULL ||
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
    SDL_zeroa(s_shade_is_fitted);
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
 * @brief Note le tracé du décor d'une vue, avant son interface.
 * @param pixels Image 8 bits du jeu (même taille que celle de ft_render).
 * @param pitch Octets d'une ligne de pixels.
 * @param left Colonne de gauche de la vue.
 * @param top Ligne du haut de la vue.
 * @param right Colonne de droite de la vue (comprise).
 * @param bottom Ligne du bas de la vue (comprise).
 * @note Ce que le jeu marque ensuite comme interface (ft_render_mark_interface_*) forme le calque
 * que le moteur 3D pose sur sa scène.
 */
void ft_render_mark_world_image(const unsigned char *pixels, int pitch, int left, int top, int right,
                                int bottom)
{
    FtRenderViewport *rect;
    const FtRenderSceneView *views;
    int view_count;

    if (s_image == NULL || s_world_rect_count == FT_RENDER_SCENE_MAX_VIEWS) {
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
    /* Seule une vue de course rend le calque transparent : l'aperçu des menus est posé dessus. */
    s_world_rect_is_race[s_world_rect_count] = view_count > 0 && views[view_count - 1].is_race_view;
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
}

/** Plus grande taille de l'image du jeu à l'écran (part de la zone d'affichage). */
#define MAX_IMAGE_SCALE 4.0

/** Taille de l'image du jeu à l'écran pour l'image en cours (ft_render_set_image_scale). */
static double s_image_scale_x = 1.0;
static double s_image_scale_y = 1.0;
/** Hauteur du point fixe de l'image (ft_render_set_image_anchor). */
static double s_image_anchor_y = 0.5;

/** @brief Taille de l'image du jeu à l'écran pour l'image en cours (voir ft_render.h). */
void ft_render_set_image_scale(double scale_x, double scale_y)
{
    s_image_scale_x = scale_x > 0.0 && scale_x < MAX_IMAGE_SCALE ? scale_x : 1.0;
    s_image_scale_y = scale_y > 0.0 && scale_y < MAX_IMAGE_SCALE ? scale_y : 1.0;
}

/** @brief Point fixe de l'image du jeu pour l'image en cours (voir ft_render.h). */
void ft_render_set_image_anchor(double anchor_y)
{
    s_image_anchor_y = anchor_y >= 0.0 && anchor_y <= 1.0 ? anchor_y : 0.5;
}

/** @brief Point fixe de l'image du jeu pour l'image en cours (voir ft_render.h). */
double ft_render_get_image_anchor(void)
{
    return s_image_anchor_y;
}

/** @brief Graine du hasard des effets ajoutés (voir ft_render.h). */
uint32_t ft_render_random_seed(void)
{
    static uint32_t s_seed;
    static int s_has_seed;

    if (!s_has_seed) {
        Uint64 counter = SDL_GetPerformanceCounter();

        s_has_seed = 1;
        s_seed = SDL_getenv("FT_HARNESS_SCRIPT") != NULL ? 0x2545f491u : (uint32_t)(counter ^ (counter >> 32));
    }
    return s_seed;
}

/** @brief Taille de l'image du jeu à l'écran pour l'image en cours (voir ft_render.h). */
void ft_render_get_image_scale(double *scale_x, double *scale_y)
{
    *scale_x = s_image_scale_x;
    *scale_y = s_image_scale_y;
}

/** @brief Accroche de l'interface dessinée ensuite (voir ft_render.h). */
void ft_render_set_interface_anchor(int anchor)
{
    int view_count = 0;

    ft_render_scene_get_views(&view_count);
    s_anchor_tag = anchor != FT_RENDER_ANCHOR_NONE && view_count > 0 ? anchor | (ft_render_scene_anchor_view() << 2) : 0;
    ft_render_scene_set_interface_anchor(anchor);
}

/**
 * @brief Place dans le masque de couverture d'un rectangle écrit dans l'image du jeu.
 * @param destination Premier pixel écrit.
 * @param pitch Octets d'une ligne de l'image où le jeu écrit.
 * @param width Largeur écrite ; rognée au bord droit de l'image.
 * @param height Hauteur écrite ; rognée au bas de l'image.
 * @return Rang du premier pixel dans s_coverage, ou -1 hors du mode 3D ou si destination n'est pas
 *         dans l'image du jeu d'une vue tracée pour l'image en cours.
 */
static ptrdiff_t coverage_start(const unsigned char *destination, int pitch, int *width, int *height)
{
    ptrdiff_t offset;
    int top;
    int left;

    if (!s_is_scene_3d || s_world_source == NULL || s_coverage == NULL || pitch != s_world_pitch ||
        destination < s_world_source) {
        return -1;
    }
    offset = destination - s_world_source;
    top = (int)(offset / s_world_pitch);
    left = (int)(offset % s_world_pitch);
    if (top >= s_height || left >= s_width) {
        return -1;
    }
    if (*width > s_width - left) *width = s_width - left;
    if (*height > s_height - top) *height = s_height - top;
    return (ptrdiff_t)top * s_width + left;
}

/** @brief Marque comme interface les pixels composés dans l'image du jeu (voir ft_render.h). */
void ft_render_mark_interface_pixels(const unsigned char *destination, int destination_pitch,
                                     const unsigned char *source, int source_pitch, int width,
                                     int height)
{
    ptrdiff_t start = coverage_start(destination, destination_pitch, &width, &height);
    int row;
    int column;

    if (start < 0) {
        return;
    }
    for (row = 0; row < height; ++row) {
        unsigned char *coverage = s_coverage + start + (ptrdiff_t)row * s_width;

        for (column = 0; column < width; ++column) {
            if (source[(ptrdiff_t)row * source_pitch + column] != 0) {
                coverage[column] = (unsigned char)(COVERED | (unsigned)s_anchor_tag);
                s_has_coverage = 1;
            }
        }
    }
}

/** @brief Marque comme interface un rectangle écrit dans l'image du jeu (voir ft_render.h). */
void ft_render_mark_interface_rect(const unsigned char *destination, int destination_pitch, int width, int height)
{
    ptrdiff_t start = coverage_start(destination, destination_pitch, &width, &height);
    int row;

    if (start < 0 || width <= 0) {
        return;
    }
    for (row = 0; row < height; ++row) {
        memset(s_coverage + start + (ptrdiff_t)row * s_width, (int)(COVERED | (unsigned)s_anchor_tag), (size_t)width);
        s_has_coverage = 1;
    }
}

/** @brief Masque de couverture du calque d'interface (voir ft_render.h). */
unsigned char *ft_render_interface_coverage(const unsigned char *pixels, int pitch, unsigned char *value)
{
    if (!s_is_scene_3d || s_coverage == NULL || pixels == NULL || pixels != s_world_source || pitch != s_width) {
        return NULL;
    }
    *value = (unsigned char)(COVERED | (unsigned)s_anchor_tag);
    s_has_coverage = 1;
    return s_coverage;
}

/** @brief Effet d'assombrissement d'une ligne de l'image (voir ft_render.h). */
int ft_render_effect_shade_row(int y, const unsigned char *band_row, int first_column, int band_width,
                               const unsigned char *blend_table)
{
    if (!ft_render_is_scene_3d() || s_side_bands == NULL || y < 0 || y >= s_height) {
        return 0;
    }
    s_side_bands[y] = band_row;
    s_side_band_first_columns[y] = first_column;
    s_side_band_width = band_width;
    s_side_band_table = blend_table;
    s_has_side_bands = 1;
    return 1;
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
    int column;
    int row;

    return ft_render_interface_sprite_origin(pixels, &column, &row) && ft_render_is_scene_3d();
}

/** Sprites des menus en attente, au plus, et images des menus suivies. */
#define MAX_MENU_SPRITES 1024
#define MAX_MENU_IMAGES 8

/** Un sprite des menus en attente : le sprite et le pixel d'où partent ses coordonnées. */
typedef struct MenuSprite {
    FtRenderSceneSprite sprite;  /**< Coins et découpe en pixels depuis anchor. */
    const unsigned char *anchor; /**< Pixel d'une image des menus, ou de l'image du monde. */
    int pitch;                   /**< Octets d'une ligne de cette image. */
    int is_copy;                 /**< Non nul s'il a été recopié d'une autre image (ft_render_copy_menu_sprites). */
} MenuSprite;

/** Une image des menus suivie. */
typedef struct MenuImage {
    const unsigned char *pixels; /**< Premier pixel (NULL : place libre). */
    int pitch;                   /**< Octets d'une ligne. */
    int height;                  /**< Nombre de lignes. */
} MenuImage;

static MenuSprite s_menu_sprites[MAX_MENU_SPRITES];
static int s_menu_sprite_count;
static MenuImage s_menu_images[MAX_MENU_IMAGES];
/** Image d'écran (ft_render_show_screen_image) ; pixels NULL sans elle. */
static MenuImage s_screen_image;
/** Lignes au-dessus d'une image où le point de départ d'un sprite peut être (capsule recopiée à partir de
 *  sa deuxième ligne de pixels : son coin est au-dessus du rectangle recopié). */
#define MAX_ANCHOR_ROWS_ABOVE 64

/** @brief Dit si les menus sont tracés par la carte graphique (voir ft_render.h). */
int ft_render_is_menu_hd(void)
{
    return ft_render_is_scene_3d() && ft_render_texture_pack_page_size(FT_TEXTURE_PACK_INTERFACE) > 0;
}

/** @brief Fait suivre une image des menus (voir ft_render.h). */
void ft_render_track_menu_image(const unsigned char *pixels, int pitch, int height)
{
    int free_slot = -1;
    int index;

    for (index = 0; index < MAX_MENU_IMAGES; ++index) {
        if (s_menu_images[index].pixels == pixels) {
            free_slot = index;
            break;
        }
        if (s_menu_images[index].pixels == NULL && free_slot < 0) {
            free_slot = index;
        }
    }
    if (free_slot >= 0) {
        s_menu_images[free_slot].pixels = pixels;
        s_menu_images[free_slot].pitch = pitch;
        s_menu_images[free_slot].height = height;
    }
}

/** @brief Dit si un sprite attend la carte graphique (voir ft_render.h). */
int ft_render_takes_menu_sprite(const unsigned char *pixels, int pitch)
{
    int index;

    if (!ft_render_is_menu_hd()) {
        return 0;
    }
    for (index = 0; index < MAX_MENU_IMAGES; ++index) {
        const MenuImage *image = &s_menu_images[index];

        if (image->pixels != NULL && image->pitch == pitch && pixels >= image->pixels &&
            pixels < image->pixels + (size_t)image->pitch * (size_t)image->height) {
            return 1;
        }
    }
    return 0;
}

/**
 * @brief Met en attente un sprite dans une image des menus, tracé ou recopié.
 * @param sprite Sprite, coins et découpe en pixels depuis anchor.
 * @param anchor Pixel de l'image d'où ses coordonnées partent.
 * @param pitch Octets d'une ligne de cette image.
 * @param is_copy Non nul s'il est recopié d'une autre image.
 */
static void add_menu_sprite(const FtRenderSceneSprite *sprite, const unsigned char *anchor, int pitch, int is_copy)
{
    int index;

    /* Le même sprite tracé de nouveau à la même place (image redessinée sans être effacée) le remplace. */
    for (index = 0; index < s_menu_sprite_count; ++index) {
        MenuSprite *kept = &s_menu_sprites[index];

        if (kept->anchor == anchor && kept->pitch == pitch && kept->sprite.page == sprite->page &&
            kept->sprite.image == sprite->image && memcmp(kept->sprite.u, sprite->u, sizeof(sprite->u)) == 0 &&
            memcmp(kept->sprite.v, sprite->v, sizeof(sprite->v)) == 0 &&
            memcmp(kept->sprite.x, sprite->x, sizeof(sprite->x)) == 0) {
            /* Recopié par morceaux (bandes d'une page) : sa découpe couvre tous les morceaux. */
            kept->sprite.clip.left = SDL_min(kept->sprite.clip.left, sprite->clip.left);
            kept->sprite.clip.top = SDL_min(kept->sprite.clip.top, sprite->clip.top);
            kept->sprite.clip.right = SDL_max(kept->sprite.clip.right, sprite->clip.right);
            kept->sprite.clip.bottom = SDL_max(kept->sprite.clip.bottom, sprite->clip.bottom);
            kept->is_copy &= is_copy;
            return;
        }
    }
    if (s_menu_sprite_count < MAX_MENU_SPRITES) {
        s_menu_sprites[s_menu_sprite_count].sprite = *sprite;
        s_menu_sprites[s_menu_sprite_count].anchor = anchor;
        s_menu_sprites[s_menu_sprite_count].pitch = pitch;
        s_menu_sprites[s_menu_sprite_count].is_copy = is_copy;
        ++s_menu_sprite_count;
    }
}

/** @brief Met en attente un sprite tracé dans une image des menus (voir ft_render.h). */
void ft_render_add_menu_sprite(const FtRenderSceneSprite *sprite, const unsigned char *anchor, int pitch)
{
    add_menu_sprite(sprite, anchor, pitch, 0);
}

/**
 * @brief Place d'un sprite en attente dans un rectangle d'une image.
 * @param sprite Sprite en attente.
 * @param pixels Premier pixel du rectangle.
 * @param pitch Octets d'une ligne de l'image.
 * @param width Largeur.
 * @param height Hauteur.
 * @param column Reçoit la colonne de son point de départ dans le rectangle.
 * @param row Reçoit la ligne.
 * @return Non nul si son point de départ est dans le rectangle.
 */
static int menu_sprite_place(const MenuSprite *sprite, const unsigned char *pixels, int pitch, int width, int height,
                             int *column, int *row)
{
    ptrdiff_t offset;

    if (sprite->pitch != pitch || sprite->anchor < pixels) {
        return 0;
    }
    offset = sprite->anchor - pixels;
    *row = (int)(offset / pitch);
    *column = (int)(offset % pitch);
    return *row < height && *column < width;
}

/** @brief Les sprites en attente sont recopiés avec leur image (voir ft_render.h). */
void ft_render_copy_menu_sprites(const unsigned char *source, int source_pitch, int width, int height,
                                 const unsigned char *destination, int destination_pitch)
{
    int count = s_menu_sprite_count;
    int index;

    for (index = 0; index < count; ++index) {
        MenuSprite sprite = s_menu_sprites[index];
        const float *x = sprite.sprite.x;
        const float *y = sprite.sprite.y;
        FtRenderViewport *clip = &sprite.sprite.clip;
        ptrdiff_t offset = sprite.anchor - source;
        int row;
        int column;

        if (sprite.pitch != source_pitch) {
            continue;
        }
        /* Place de son point de départ par rapport au rectangle (au-dessus ou à gauche : négative). */
        row = (int)(offset / source_pitch);
        column = (int)(offset % source_pitch);
        if (column < 0) {
            column += source_pitch;
            --row;
        }
        /* Une colonne lue loin à droite du rectangle est un point de départ à sa gauche, sur la ligne
         * suivante (capsule dont le coin déborde à gauche d'une bande recopiée) : la plus proche des deux
         * lectures. */
        if (column >= width + (source_pitch - width) / 2) {
            column -= source_pitch;
            ++row;
        }
        /* Découpe du sprite au rectangle copié, en coordonnées depuis son point de départ ; un sprite qui
         * n'en touche aucun pixel ne passe pas. */
        clip->left = SDL_max(clip->left, -column);
        clip->top = SDL_max(clip->top, -row);
        clip->right = SDL_min(clip->right, width - 1 - column);
        clip->bottom = SDL_min(clip->bottom, height - 1 - row);
        if (clip->right < clip->left || clip->bottom < clip->top ||
            SDL_max(SDL_max(x[0], x[1]), SDL_max(x[2], x[3])) <= (float)clip->left ||
            SDL_min(SDL_min(x[0], x[1]), SDL_min(x[2], x[3])) > (float)clip->right ||
            SDL_max(SDL_max(y[0], y[1]), SDL_max(y[2], y[3])) <= (float)clip->top ||
            SDL_min(SDL_min(y[0], y[1]), SDL_min(y[2], y[3])) > (float)clip->bottom) {
            continue;
        }
        add_menu_sprite(&sprite.sprite, destination + (ptrdiff_t)row * destination_pitch + column,
                        destination_pitch, 1);
    }
}

/** @brief Oublie les sprites en attente d'un rectangle effacé (voir ft_render.h). */
void ft_render_drop_menu_sprites(const unsigned char *pixels, int pitch, int width, int height)
{
    int kept = 0;
    int index;

    for (index = 0; index < s_menu_sprite_count; ++index) {
        int column;
        int row;

        if (!menu_sprite_place(&s_menu_sprites[index], pixels, pitch, width, height, &column, &row)) {
            s_menu_sprites[kept++] = s_menu_sprites[index];
        }
    }
    s_menu_sprite_count = kept;
}

/**
 * @brief Place du point de départ d'un sprite dans une image, au-dessus d'elle compris
 *        (MAX_ANCHOR_ROWS_ABOVE lignes).
 * @param anchor Point de départ.
 * @param pixels Premier pixel de l'image.
 * @param pitch Octets d'une ligne.
 * @param height Nombre de lignes.
 * @param column Reçoit la colonne.
 * @param row Reçoit la ligne (négative au-dessus de l'image).
 * @return Non nul si le point est dans l'image ou juste au-dessus.
 */
static int anchor_place(const unsigned char *anchor, const unsigned char *pixels, int pitch, int height, int *column,
                        int *row)
{
    intptr_t offset = (intptr_t)anchor - (intptr_t)pixels;

    if (pixels == NULL || pitch <= 0 || offset < -(intptr_t)pitch * MAX_ANCHOR_ROWS_ABOVE ||
        offset >= (intptr_t)pitch * height) {
        return 0;
    }
    *row = (int)((offset + (intptr_t)pitch * MAX_ANCHOR_ROWS_ABOVE) / pitch) - MAX_ANCHOR_ROWS_ABOVE;
    *column = (int)(offset - (intptr_t)*row * pitch);
    return 1;
}

/** @brief Oublie les copies recouvertes par un rectangle repeint (voir ft_render.h). */
void ft_render_drop_menu_copies(const unsigned char *pixels, int pitch, int width, int height)
{
    int kept = 0;
    int index;

    for (index = 0; index < s_menu_sprite_count; ++index) {
        const MenuSprite *pending = &s_menu_sprites[index];
        const float *x = pending->sprite.x;
        const float *y = pending->sprite.y;
        int column;
        int row;
        int is_covered = 0;

        if (pending->is_copy && pending->pitch == pitch &&
            anchor_place(pending->anchor, pixels, pitch, height, &column, &row)) {
            /* Partie visible : le tour du sprite dans sa découpe, depuis le coin du rectangle. */
            float left = SDL_max(SDL_min(SDL_min(x[0], x[1]), SDL_min(x[2], x[3])), (float)pending->sprite.clip.left);
            float top = SDL_max(SDL_min(SDL_min(y[0], y[1]), SDL_min(y[2], y[3])), (float)pending->sprite.clip.top);
            float right = SDL_min(SDL_max(SDL_max(x[0], x[1]), SDL_max(x[2], x[3])),
                                  (float)(pending->sprite.clip.right + 1));
            float bottom = SDL_min(SDL_max(SDL_max(y[0], y[1]), SDL_max(y[2], y[3])),
                                   (float)(pending->sprite.clip.bottom + 1));

            is_covered = left + (float)column >= 0.0f && top + (float)row >= 0.0f &&
                         right + (float)column <= (float)width && bottom + (float)row <= (float)height;
        }
        if (!is_covered) {
            s_menu_sprites[kept++] = *pending;
        }
    }
    s_menu_sprite_count = kept;
}

/** @brief Montre une image d'écran (voir ft_render.h). */
void ft_render_show_screen_image(const unsigned char *pixels, int pitch, int height)
{
    int kept = 0;
    int index;

    /* Sprites de l'image d'avant oubliés, comme ses pixels. */
    for (index = 0; index < s_menu_sprite_count; ++index) {
        int column;
        int row;

        if (s_screen_image.pixels == NULL || s_menu_sprites[index].pitch != s_screen_image.pitch ||
            !anchor_place(s_menu_sprites[index].anchor, s_screen_image.pixels, s_screen_image.pitch,
                          s_screen_image.height, &column, &row)) {
            s_menu_sprites[kept++] = s_menu_sprites[index];
        }
    }
    s_menu_sprite_count = kept;
    for (index = 0; index < MAX_MENU_IMAGES; ++index) {
        if (s_screen_image.pixels != NULL && s_menu_images[index].pixels == s_screen_image.pixels) {
            SDL_zero(s_menu_images[index]);
        }
    }
    s_screen_image.pixels = pixels;
    s_screen_image.pitch = pitch;
    s_screen_image.height = height;
    if (pixels != NULL) {
        ft_render_track_menu_image(pixels, pitch, height);
    }
}

/** @brief Met en attente l'image du pack d'un rectangle d'une planche (voir ft_render.h). */
int ft_render_add_menu_picture(const unsigned char *anchor, int pitch, const void *picture, int width, int height)
{
    FtRenderSceneSprite sprite;
    FtTexturePackRegion region;
    int corner;

    if (!ft_render_takes_menu_sprite(anchor, pitch) ||
        !ft_render_texture_pack_picture_region(picture, width, height, &region)) {
        return 0;
    }
    memset(&sprite, 0, sizeof(sprite));
    sprite.image = region.image;
    sprite.color = -1;
    sprite.image_width = (float)region.image_width;
    sprite.image_height = (float)region.image_height;
    for (corner = 0; corner < 4; ++corner) {
        int right = corner & 1;
        int bottom = corner >> 1;

        sprite.x[corner] = (float)(right ? width : 0);
        sprite.y[corner] = (float)(bottom ? height : 0);
        sprite.u[corner] = (float)(region.image_x + (right ? width : 0));
        sprite.v[corner] = (float)(region.image_y + (bottom ? height : 0));
    }
    sprite.clip.right = width - 1;
    sprite.clip.bottom = height - 1;
    ft_render_add_menu_sprite(&sprite, anchor, pitch);
    return 1;
}

/**
 * @brief Les sprites des menus arrivés dans l'image du monde (l'image affichée des menus, recomposée à
 *        chaque image) rejoignent les sprites d'interface de l'image et la quittent ; ceux des images des
 *        menus y restent, comme leurs pixels, jusqu'à leur effacement.
 */
static void flush_menu_sprites(void)
{
    int kept = 0;
    int index;

    for (index = 0; index < s_menu_sprite_count; ++index) {
        MenuSprite *pending = &s_menu_sprites[index];
        FtRenderSceneSprite sprite = pending->sprite;
        int column;
        int row;
        int corner;

        if (pending->pitch != s_world_pitch || s_world_rect_count <= 0 ||
            !anchor_place(pending->anchor, s_world_source, s_world_pitch, s_height, &column, &row)) {
            s_menu_sprites[kept++] = *pending;
            continue;
        }
        /* Image d'écran : présentée telle quelle d'une mise à jour à l'autre, ses sprites y restent. */
        if (s_screen_image.pixels == s_world_source) {
            s_menu_sprites[kept++] = *pending;
        }
        for (corner = 0; corner < 4; ++corner) {
            sprite.x[corner] += (float)column;
            sprite.y[corner] += (float)row;
        }
        sprite.clip.left += column;
        sprite.clip.right += column;
        sprite.clip.top += row;
        sprite.clip.bottom += row;
        ft_render_scene_add_sprite(&sprite);
    }
    s_menu_sprite_count = kept;
}

/** @brief Place dans l'image du monde de l'image visée par un sprite (voir ft_render.h). */
int ft_render_interface_sprite_origin(const unsigned char *pixels, int *column, int *row)
{
    ptrdiff_t offset;

    if (s_world_rect_count <= 0 || s_world_source == NULL || pixels == NULL || pixels < s_world_source ||
        s_world_pitch <= 0) {
        return 0;
    }
    offset = pixels - s_world_source;
    if (offset / s_world_pitch >= s_height) {
        return 0;
    }
    *row = (int)(offset / s_world_pitch);
    *column = (int)(offset % s_world_pitch);
    return 1;
}

/**
 * @brief Couleur du calque d'effet qui imite l'assombrissement d'un pixel : la ligne de la table est
 *        ajustée en c + k × scène (ft_render_webgpu_fit_blend_row), posée en couleur c / a d'alpha
 *        a = 1 - k ; chaque valeur de la bande est ajustée une fois par table et par palette.
 * @param row Ligne de l'image du jeu, qui a une bande (s_side_bands[row] non nul).
 * @param column Colonne de l'image, éventuellement hors de l'image (côtés élargis) : la bande est
 *        bornée à ses extrémités.
 * @return Couleur 0xAARRGGBB, ou 0 (transparent) là où la bande vaut 0.
 */
static uint32_t shade_color(int row, int column)
{
    int band_column = s_side_band_first_columns[row] + column;
    unsigned char value;

    if (band_column < 0) band_column = 0;
    if (band_column >= s_side_band_width) band_column = s_side_band_width - 1;
    value = s_side_bands[row][band_column];
    if (value == 0) {
        return 0;
    }
    if (s_shade_fit_table != s_side_band_table) {
        SDL_zeroa(s_shade_is_fitted);
        s_shade_fit_table = s_side_band_table;
    }
    if (!s_shade_is_fitted[value]) {
        float fit[4];
        uint32_t color = 0;
        int channel;

        ft_render_webgpu_fit_blend_row(s_side_band_table + ((size_t)value << 8), s_palette, fit);
        if (fit[3] > 0.0f) {
            for (channel = 0; channel < 3; ++channel) {
                float level = fit[channel] / fit[3];

                color |= (uint32_t)(SDL_clamp(level, 0.0f, 1.0f) * 255.0f + 0.5f) << (16 - 8 * channel);
            }
            color |= (uint32_t)(SDL_clamp(fit[3], 0.0f, 1.0f) * 255.0f + 0.5f) << 24;
        }
        s_shade_colors[value] = color;
        s_shade_is_fitted[value] = 1;
    }
    return s_shade_colors[value];
}

/**
 * @brief Écran large : recopie le calque d'interface dans une image élargie
 *        (ft_render_wide_image_width), chaque pixel décalé selon l'accroche de la partie qui l'a
 *        dessiné (s_coverage), comme les sprites d'interface. Rien si la mémoire manque.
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
            size_t index = (size_t)row * (size_t)s_width + (size_t)column;
            int tag = s_coverage[index] & ~COVERED;
            float shift;
            int x;

            if (s_coverage[index] == 0) {
                continue;
            }
            shift = ft_render_scene_anchor_shift(tag != 0 ? tag >> 2 : -1, tag & 3, s_width, wide_width);
            x = column + (int)SDL_floorf(shift + 0.5f);
            if (x >= 0 && x < wide_width) {
                s_wide_overlay[(size_t)row * (size_t)wide_width + (size_t)x] = s_overlay[index];
            }
        }
    }
}

/**
 * @brief Calque d'effet à poser sur toute la zone d'affichage (élargie ou non) : les bandes des lignes
 *        de l'image du jeu y sont étirées à toute la zone. En écran large, le cercle s'ouvre et se
 *        ferme sur les côtés en même temps qu'au centre, au lieu d'y garder la couleur du bord de
 *        l'image jusqu'à sa dernière ligne.
 * @param width Largeur du calque en pixels de l'image du jeu.
 * @param height Hauteur du calque en pixels de l'image du jeu.
 * @return Le calque (width × height mots 0xAARRGGBB), ou NULL si la mémoire manque.
 */
static const uint32_t *build_effect(int width, int height)
{
    int row;
    int x;

    if (width != s_effect_width || height != s_effect_height) {
        SDL_free(s_effect);
        s_effect = (uint32_t *)SDL_malloc((size_t)width * (size_t)height * sizeof(uint32_t));
        s_effect_width = s_effect != NULL ? width : 0;
        s_effect_height = s_effect != NULL ? height : 0;
    }
    if (s_effect == NULL) {
        return NULL;
    }
    for (row = 0; row < height; ++row) {
        uint32_t *line = s_effect + (size_t)row * (size_t)width;
        int image_row = SDL_clamp((int)(((double)row + 0.5) * (double)s_height / (double)height), 0, s_height - 1);

        for (x = 0; x < width; ++x) {
            int column = (int)(((double)x + 0.5) * (double)s_width / (double)width);

            line[x] = s_side_bands[image_row] != NULL ? shade_color(image_row, column) : 0u;
        }
    }
    return s_effect;
}

/**
 * @brief Calque d'interface. Dans une image où une vue de course est tracée, seuls les pixels
 * couverts par l'interface (ft_render_mark_interface_*) sont opaques : le reste laisse voir la scène
 * 3D, ou le fond que le moteur prolonge. Sinon (menus, aperçu des voitures posé par-dessus), toute
 * l'image est opaque.
 * @return 1 si le calque est prêt (au moins une vue), 0 sinon.
 */
static int build_overlay(void)
{
    int rect_index;
    int has_race_view = 0;
    size_t index;
    size_t count = (size_t)s_width * (size_t)s_height;

    if (s_world_rect_count == 0) {
        return 0;
    }
    for (rect_index = 0; rect_index < s_world_rect_count; ++rect_index) {
        has_race_view |= s_world_rect_is_race[rect_index];
    }
    for (index = 0; index < count; ++index) {
        s_overlay[index] = !has_race_view || s_coverage[index] != 0 ? s_color_image[index] : 0u;
    }
    if (has_race_view && ft_render_scene_is_race_frame() && ft_render_wide_view_factor() > 1.0) {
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

/**
 * @brief Une zone déclarée vient d'être libérée : le moteur actif oublie ce qu'il en avait tiré.
 * @param resource Numéro de la zone (ft_render_resources.h).
 */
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

/** Mesure des images (FT_RENDER_STATS) : images et secondes cumulées selon le nombre de vues de
 *  course tracées, et instant de la présentation précédente. */
static unsigned s_stats_frames[FT_RENDER_SCENE_MAX_VIEWS + 1];
static double s_stats_seconds[FT_RENDER_SCENE_MAX_VIEWS + 1];
static Uint64 s_stats_last;
/** Compteurs de travaux (FtRenderCounter), cumulés depuis le lancement. */
static double s_stats_counters[FT_RENDER_COUNTER_COUNT];
/** 1 : mesure active (FT_RENDER_STATS) ; 0 : inactive ; -1 : variable pas encore lue. */
static int s_stats_state = -1;

/**
 * @brief Lit FT_RENDER_STATS une fois.
 * @return Non nul si la mesure est active.
 */
static int stats_enabled(void)
{
    if (s_stats_state < 0) {
        s_stats_state = SDL_getenv("FT_RENDER_STATS") != NULL;
    }
    return s_stats_state;
}

/** @brief Ajoute à un compteur de la mesure (voir ft_render.h). */
void ft_render_count(int counter, double amount)
{
    if (counter >= 0 && counter < FT_RENDER_COUNTER_COUNT && stats_enabled()) {
        s_stats_counters[counter] += amount;
    }
}

/** @brief Instant de départ d'une durée mesurée (voir ft_render.h). */
uint64_t ft_render_count_start(void)
{
    return stats_enabled() ? SDL_GetPerformanceCounter() : 0;
}

/** @brief Ajoute une durée à un compteur de la mesure (voir ft_render.h). */
void ft_render_count_since(int counter, uint64_t start)
{
    if (start != 0) {
        ft_render_count(counter, (double)(SDL_GetPerformanceCounter() - start) * 1000.0 /
                                     (double)SDL_GetPerformanceFrequency());
    }
}

/**
 * @brief Mesure des images (variable FT_RENDER_STATS = fichier) : range le temps écoulé depuis la
 *        présentation précédente selon le nombre de vues de course de l'image, et réécrit le fichier
 *        toutes les 120 images (une ligne par nombre de vues : images, millisecondes par image, images
 *        par seconde). Sous le harnais, la présentation n'attend pas l'écran : c'est le débit du rendu.
 * @param views Nombre de vues de course de l'image.
 */
static void record_frame_stats(int views)
{
    const char *path = SDL_getenv("FT_RENDER_STATS");
    Uint64 now;
    unsigned total = 0;
    int index;

    if (path == NULL) {
        return;
    }
    now = SDL_GetPerformanceCounter();
    if (s_stats_last != 0) {
        s_stats_frames[views] += 1;
        s_stats_seconds[views] += (double)(now - s_stats_last) / (double)SDL_GetPerformanceFrequency();
    }
    s_stats_last = now;
    for (index = 0; index <= FT_RENDER_SCENE_MAX_VIEWS; ++index) {
        total += s_stats_frames[index];
    }
    if (total % 120 == 0 && total != 0) {
        SDL_IOStream *file = SDL_IOFromFile(path, "w");

        if (file == NULL) {
            return;
        }
        for (index = 0; index <= FT_RENDER_SCENE_MAX_VIEWS; ++index) {
            if (s_stats_frames[index] != 0) {
                double milliseconds = s_stats_seconds[index] * 1000.0 / s_stats_frames[index];

                SDL_IOprintf(file, "views=%d frames=%u ms=%.2f fps=%.0f\n", index, s_stats_frames[index], milliseconds,
                             1000.0 / milliseconds);
            }
        }
        /* Travaux par image, en moyenne sur toutes les images mesurées. */
        SDL_IOprintf(file,
                     "per_frame: prepare_ms=%.3f page_kib=%.1f page_ms=%.3f page_hash_ms=%.3f\n"
                     "total: hd_loads=%.0f hd_ms=%.1f\n",
                     s_stats_counters[FT_RENDER_COUNTER_PREPARE_MS] / total,
                     s_stats_counters[FT_RENDER_COUNTER_PAGE_BYTES] / 1024.0 / total,
                     s_stats_counters[FT_RENDER_COUNTER_PAGE_MS] / total,
                     s_stats_counters[FT_RENDER_COUNTER_PAGE_HASH_MS] / total,
                     s_stats_counters[FT_RENDER_COUNTER_HD_LOADS], s_stats_counters[FT_RENDER_COUNTER_HD_MS]);
        SDL_CloseIO(file);
    }
}

/** Chiffres du compteur d'images par seconde : 3 × 5 pixels, une ligne par octet (bits 2 à 0). */
static const unsigned char k_fps_digits[10][5] = {
    { 7, 5, 5, 5, 7 }, { 2, 6, 2, 2, 7 }, { 7, 1, 7, 4, 7 }, { 7, 1, 7, 1, 7 }, { 5, 5, 7, 1, 1 },
    { 7, 4, 7, 1, 7 }, { 7, 4, 7, 5, 7 }, { 7, 1, 1, 1, 1 }, { 7, 5, 7, 5, 7 }, { 7, 5, 7, 1, 7 },
};
/** Retrait du compteur d'images par seconde depuis le coin de l'image : hors des coins arrondis. */
#define FPS_MARGIN 12
/** Images par seconde affichées, et décompte en cours (mis à jour deux fois par seconde). */
static int s_fps_shown;
static int s_fps_frames;
static Uint64 s_fps_start;

/**
 * @brief Compteur d'images par seconde (ligne COMPTEUR FPS) : compte les images présentées et inscrit
 *        leur nombre, en petits chiffres gris clair sur une ombre, dans le coin en haut à droite de
 *        l'image et de son calque d'interface (opaque à cet endroit ; bord droit de l'écran large).
 * @param overlay Calque d'interface posé sur la scène 3D, ou NULL.
 * @param overlay_width Largeur du calque.
 */
static void draw_fps_counter(uint32_t *overlay, int overlay_width)
{
    Uint64 now = SDL_GetTicks();
    char digits[8];
    int length;
    int index;

    ++s_fps_frames;
    if (s_fps_start == 0) {
        s_fps_start = now;
    } else if (now - s_fps_start >= 500) {
        s_fps_shown = (int)((Uint64)s_fps_frames * 1000u / (now - s_fps_start));
        s_fps_frames = 0;
        s_fps_start = now;
    }
    if (!ft_render_option_get(FT_RENDER_OPTION_FPS_COUNTER)) {
        return;
    }
    length = SDL_snprintf(digits, sizeof(digits), "%d", SDL_min(s_fps_shown, 9999));
    for (index = 0; index < length; ++index) {
        int left = s_width - FPS_MARGIN - (length - index) * 4;
        int row;
        int column;

        for (row = -1; row <= 5; ++row) {
            for (column = -1; column <= 3; ++column) {
                int is_lit = row >= 0 && row < 5 && column >= 0 && column < 3 &&
                             (k_fps_digits[digits[index] - '0'][row] >> (2 - column)) & 1;
                int x = left + column;
                int y = FPS_MARGIN + row;
                uint32_t color = is_lit ? 0xFFD0D0D0u : 0xFF202020u;

                if (x < 0 || x >= s_width || y < 0 || y >= s_height) {
                    continue;
                }
                s_color_image[(size_t)y * (size_t)s_width + (size_t)x] = color;
                if (overlay != NULL) {
                    overlay[(size_t)y * (size_t)overlay_width + (size_t)(x + overlay_width - s_width)] = color;
                }
            }
        }
    }
}

/**
 * @brief Lancement rapide (docs/FAST_START_PLAN.md) : la préparation du moteur 3D finie, le moteur
 *        logiciel rend la fenêtre (gardée, sans clignotement) et le moteur 3D la prend, l'image du
 *        jeu et sa palette gardées. Préparation manquée : le jeu reste en logiciel, choisi désormais,
 *        comme le repli de ft_render_create.
 */
static void finish_pending_3d(void)
{
    SDL_Window *window = ft_window_sdl_window();
    int kind = s_pending_3d_kind;
    FtRenderWebgpuPrepare state;

    if (kind < 0) {
        return;
    }
    state = ft_render_webgpu_prepare_state(NULL);
    if (state == FT_RENDER_WEBGPU_PREPARE_RUNNING) {
        return;
    }
    s_pending_3d_kind = -1;
    if (state == FT_RENDER_WEBGPU_PREPARE_READY && window != NULL) {
        s_engine->destroy();
        if (g_render_engine_webgpu.create(window, s_waits_for_vblank) &&
            g_render_engine_webgpu.set_image_size(s_width, s_height)) {
            s_engine = &g_render_engine_webgpu;
            s_is_scene_3d = 1;
            s_active_engine_kind = kind;
            return;
        }
        g_render_engine_webgpu.destroy();
        if (!g_render_engine_sdl.create(window, s_waits_for_vblank) ||
            !g_render_engine_sdl.set_image_size(s_width, s_height)) {
            s_engine = NULL;
        }
    } else {
        g_render_engine_webgpu.destroy();
    }
    SDL_Log("ft_render : moteur %s indisponible, repli sur le moteur logiciel", s_engine_setting_values[kind]);
    ft_render_set_engine(FT_RENDER_ENGINE_SOFTWARE);
}

/**
 * @brief Mélange deux couleurs 0xRRGGBB.
 * @param a Première couleur.
 * @param b Seconde couleur.
 * @param t Part de la seconde, de 0 à 1.
 * @return La couleur, opaque.
 */
static uint32_t mix_color(uint32_t a, uint32_t b, float t)
{
    uint32_t color = 0xff000000u;
    int shift;

    for (shift = 0; shift <= 16; shift += 8) {
        float x = (float)((a >> shift) & 255u) * (1.0f - t) + (float)((b >> shift) & 255u) * t;

        color |= (uint32_t)(x + 0.5f) << shift;
    }
    return color;
}

/** Libellé de la barre de préparation (ft_render_set_progress_label), ou NULL. */
static uint32_t *s_progress_label;
static int s_progress_label_width;
static int s_progress_label_height;

/** @brief Libellé de la barre de préparation (voir ft_render.h). */
void ft_render_set_progress_label(const uint32_t *pixels, int width, int height)
{
    SDL_free(s_progress_label);
    s_progress_label = NULL;
    if (pixels == NULL || width <= 0 || height <= 0) {
        return;
    }
    s_progress_label = (uint32_t *)SDL_malloc((size_t)width * (size_t)height * sizeof(uint32_t));
    if (s_progress_label != NULL) {
        SDL_memcpy(s_progress_label, pixels, (size_t)width * (size_t)height * sizeof(uint32_t));
        s_progress_label_width = width;
        s_progress_label_height = height;
    }
}

/** Barre de préparation : taille dans l'affichage 4:3 de 640 × 480, et écart sous le libellé. */
#define PROGRESS_BAR_WIDTH 240
#define PROGRESS_BAR_HEIGHT 12
#define PROGRESS_GAP 4

/**
 * @brief Lancement rapide (docs/FAST_START_PLAN.md, étape 4) : compose la barre de progression de la
 *        préparation du moteur 3D et son libellé, à la taille de l'affichage 4:3 de 640 × 480, et les
 *        donne au moteur logiciel, qui les pose par-dessus l'image du jeu (l'intro est en 320 × 200 :
 *        posés dans l'image, ils étaient agrandis deux fois et pixélisés). La barre est une capsule
 *        comme celles des menus : contour sombre, piste bleue, remplissage jaune éclairé par le haut,
 *        bords arrondis et adoucis.
 * @param percent Avancement, de 0 à 100.
 */
static void draw_progress_widget(int percent)
{
    int label_height = s_progress_label != NULL ? s_progress_label_height : 0;
    int width = SDL_max(s_progress_label != NULL ? s_progress_label_width : 0, PROGRESS_BAR_WIDTH);
    int height = label_height + PROGRESS_GAP + PROGRESS_BAR_HEIGHT;
    int bar_left = (width - PROGRESS_BAR_WIDTH) / 2;
    int bar_top = label_height + PROGRESS_GAP;
    float radius = (float)PROGRESS_BAR_HEIGHT * 0.5f;
    float filled = (float)(PROGRESS_BAR_WIDTH - 4) * (float)SDL_clamp(percent, 0, 100) / 100.0f;
    int x;
    int y;

    if (width != s_progress_widget_width || height != s_progress_widget_height) {
        SDL_free(s_progress_widget);
        s_progress_widget = (uint32_t *)SDL_malloc((size_t)width * (size_t)height * sizeof(uint32_t));
        s_progress_widget_width = s_progress_widget != NULL ? width : 0;
        s_progress_widget_height = s_progress_widget != NULL ? height : 0;
    }
    if (s_progress_widget == NULL) {
        return;
    }
    SDL_memset(s_progress_widget, 0, (size_t)width * (size_t)height * sizeof(uint32_t));
    for (y = 0; y < label_height; ++y) {
        SDL_memcpy(s_progress_widget + (size_t)y * (size_t)width + (size_t)((width - s_progress_label_width) / 2),
                   s_progress_label + (size_t)y * (size_t)s_progress_label_width,
                   (size_t)s_progress_label_width * sizeof(uint32_t));
    }
    for (y = 0; y < PROGRESS_BAR_HEIGHT; ++y) {
        float v = ((float)y + 0.5f) / (float)PROGRESS_BAR_HEIGHT;

        for (x = 0; x < PROGRESS_BAR_WIDTH; ++x) {
            /* Distance au bord de la capsule (négative dedans), pour l'arrondi et le contour. */
            float cx = SDL_clamp((float)x + 0.5f, radius, (float)PROGRESS_BAR_WIDTH - radius);
            float dx = (float)x + 0.5f - cx;
            float dy = (float)y + 0.5f - radius;
            float edge = SDL_sqrtf(dx * dx + dy * dy) - radius;
            uint32_t color;

            if (edge > 0.5f) {
                continue;
            }
            if (edge > -1.5f) {
                color = 0x080820u;
            } else if ((float)x - 2.0f < filled) {
                color = mix_color(0xfff4a0u, 0xe8a800u, v);
            } else {
                color = mix_color(0x1838c0u, 0x081868u, v);
            }
            s_progress_widget[(size_t)(bar_top + y) * (size_t)width + (size_t)(bar_left + x)] =
                (color & 0xffffffu) | ((uint32_t)(SDL_clamp(0.5f - edge, 0.0f, 1.0f) * 255.0f + 0.5f) << 24);
        }
    }
    ft_render_sdl_set_widget(s_progress_widget, width, height);
}

/** @brief Avancement de la préparation du moteur 3D (voir ft_render.h). */
int ft_render_pending_3d_progress(void)
{
    int percent = 0;

    if (s_pending_3d_kind < 0) {
        return -1;
    }
    ft_render_webgpu_prepare_state(&percent);
    return percent;
}

/* Images fluides (docs/SMOOTH_FRAMES_PLAN.md) : entre deux pas du jeu, le moteur 3D retrace la
 * dernière image présentée, scène avancée vers la suivante (ft_render_scene_begin_between) ; l'image
 * du jeu et son interface restent celles de l'image présentée. */

/** Ce que la dernière image présentée a donné au moteur, repris par les images entre deux pas. */
typedef struct PresentedImage {
    int is_kept;                /**< Non nul : image de course en 3D gardée (scène comprise). */
    uint32_t *overlay;          /**< Calque d'interface, ou NULL. */
    int overlay_width;          /**< Sa largeur. */
    const uint32_t *effect;     /**< Effet sur toute la zone d'affichage, ou NULL. */
    int effect_width;           /**< Sa largeur. */
    int effect_height;          /**< Sa hauteur. */
    double scale_x;             /**< Échelle de l'image (ft_render_set_image_scale). */
    double scale_y;             /**< Échelle verticale. */
    double anchor_y;            /**< Point fixe de l'image (ft_render_set_image_anchor). */
    int race_views;             /**< Vues de course (mesure FT_RENDER_STATS). */
} PresentedImage;

static PresentedImage s_presented;
/** Avancée, de 0 à 1, de la dernière image tracée depuis l'image présentée. */
static double s_between_t;
/** Pas du jeu que couvre l'image en cours de tracé (ft_render_frame_steps). */
static double s_frame_steps = 1.0;
/** Moment de la dernière présentation (cadence sans synchronisation verticale). */
static Uint64 s_last_present_ns;
/** Non nul pendant le tracé de l'image d'un pas du jeu, nul pendant une image entre deux pas. */
static int s_is_step_frame = 1;
/** Temps de jeu de la prochaine image, donné par le jeu (ft_render_set_frame_time), et s'il l'est. */
static double s_given_frame_steps;
static int s_given_is_step;
static int s_has_given_frame_time;

/**
 * @brief Dit si les images entre deux pas sont demandées : moteur 3D, ligne IMAGES/SECONDE au-delà de
 *        36, hors harnais (images fixes d'un essai à l'autre).
 * @return Non nul si oui.
 */
static int is_frame_blending_on(void)
{
    return s_is_scene_3d && s_engine == &g_render_engine_webgpu &&
           ft_render_option_effective(FT_RENDER_OPTION_FRAME_RATE) != 0 && SDL_getenv("FT_HARNESS_SCRIPT") == NULL;
}

/**
 * @brief Dit si l'image en cours peut être suivie d'images entre deux pas : images entre deux pas
 *        demandées, image de course.
 * @return Non nul si oui.
 */
static int is_smooth_frame_possible(void)
{
    return is_frame_blending_on() && ft_render_scene_is_race_frame();
}

/**
 * @brief Écart minimal entre deux images, d'après la ligne IMAGES/SECONDE (60, 120, 144) ; avec MAX,
 *        le rythme de l'écran, qu'impose déjà la synchronisation verticale quand elle est active.
 *        Avec la synchronisation verticale, une image se termine au rafraîchissement de l'écran : un
 *        écart exact ferait rater à l'image suivante le rafraîchissement visé (sur un écran à 60 Hz réglé
 *        à 60, elle passerait juste après lui et attendrait le suivant : environ 45 images par seconde,
 *        saccadées), et une image tracée tard dans la période montrerait une scène plus avancée que son
 *        heure d'affichage. L'écart s'y compte donc en rafraîchissements entiers : une image tous les n
 *        rafraîchissements (n, l'écran divisé par le réglage, arrondi ; au moins 1 : 60 sur un écran à
 *        144 Hz, une image sur deux), tracée dès le rafraîchissement venu (un quart de période d'avance).
 * @return L'écart en nanosecondes, ou 0 sans limite.
 */
static Uint64 minimal_frame_interval_ns(void)
{
    static const double k_rates[] = { 36.0, 60.0, 120.0, 144.0 };
    int value = ft_render_option_get(FT_RENDER_OPTION_FRAME_RATE);
    SDL_Window *window = ft_window_sdl_window();
    const SDL_DisplayMode *mode = window != NULL ? SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(window)) : NULL;
    double refresh_ns = 1e9 / (mode != NULL && mode->refresh_rate > 0.0f ? (double)mode->refresh_rate : 60.0);

    if (value > 0 && value < (int)SDL_arraysize(k_rates)) {
        double interval_ns = 1e9 / k_rates[value];

        if (s_waits_for_vblank) {
            double periods = SDL_max(1.0, SDL_round(interval_ns / refresh_ns));

            interval_ns = (periods - 1.0) * refresh_ns - refresh_ns * 0.25;
        }
        return interval_ns > 0.0 ? (Uint64)interval_ns : 0;
    }
    return s_waits_for_vblank ? 0 : (Uint64)refresh_ns;
}

/** @brief Temps de jeu de la prochaine image (voir ft_render.h). */
void ft_render_set_frame_time(double steps, int is_step)
{
    s_given_frame_steps = SDL_clamp(steps, 0.0, 10.8);
    s_given_is_step = is_step != 0;
    s_has_given_frame_time = 1;
}

/** Durée moyenne des derniers pas, en pas du jeu (step_fraction). */
static double s_step_length = 1.0;
/** Non nul quand le pas en cours a déjà été compté dans s_step_length (images de course). */
static int s_has_step_length_sample;

/**
 * @brief Part de l'intervalle entre deux pas écoulée, pour placer une image entre deux pas. Le jeu ne
 *        fait un pas qu'à une image de l'écran, au moins 1/36 s après le précédent : sur un écran à
 *        60 Hz, toutes les deux images (1,2 pas). Rapporté à 1/36 s, le temps placerait l'image du milieu
 *        à 60 % du trajet, puis l'image du pas les 40 % restants : une saccade. Il est donc rapporté à
 *        la durée moyenne des derniers pas.
 * @param since_step Temps écoulé depuis le dernier pas, en pas du jeu.
 * @param step_delta Durée du dernier pas, en pas du jeu.
 * @param is_new_step Non nul pour la première image après un pas : la moyenne prend ce pas.
 * @return La part, de 0 à 1.
 */
static double step_fraction(double since_step, double step_delta, int is_new_step)
{
    if (is_new_step) {
        /* Après une pause ou un chargement, un pas très long ne compte que pour 3. */
        s_step_length += (SDL_clamp(step_delta, 1.0, 3.0) - s_step_length) * 0.3;
    }
    return SDL_clamp(since_step / s_step_length, 0.0, 1.0);
}

/** @brief Course de démo des menus fluide (voir ft_render.h). */
void ft_render_smooth_race_views(int is_new_step, double since_step, double step_delta)
{
    if (is_frame_blending_on()) {
        ft_render_scene_smooth_race_views(is_new_step, step_fraction(since_step, step_delta, is_new_step));
    }
}

/** @brief Pas du jeu couverts par l'image en cours de tracé (voir ft_render.h). */
double ft_render_frame_steps(void)
{
    return s_frame_steps;
}

/** @brief Dit si l'image en cours de tracé est celle d'un pas du jeu (voir ft_render.h). */
int ft_render_is_step_frame(void)
{
    return s_is_step_frame;
}

/** @brief Trace une image entre deux pas du jeu (voir ft_render.h). */
int ft_render_present_between(double since_step, double step_delta)
{
    Uint64 now = SDL_GetTicksNS();
    double t;

    if (!s_presented.is_kept || !is_smooth_frame_possible()) {
        return 0;
    }
    /* Première image tracée depuis le pas : la moyenne de la durée des pas prend ce pas. */
    t = step_fraction(since_step, step_delta, s_between_t == 0.0 && !s_has_step_length_sample);
    s_has_step_length_sample = 1;
    if (t <= s_between_t + 0.01) {
        return 0;
    }
    /* Pas plus d'images que la ligne IMAGES/SECONDE, ou que l'écran n'en montre. */
    if (now - s_last_present_ns < minimal_frame_interval_ns()) {
        return 0;
    }
    t = SDL_min(t, 1.0);
    if (!ft_render_scene_begin_between(t)) {
        return 0;
    }
    s_frame_steps = t - s_between_t;
    s_between_t = t;
    s_image_scale_x = s_presented.scale_x;
    s_image_scale_y = s_presented.scale_y;
    s_image_anchor_y = s_presented.anchor_y;
    draw_fps_counter(s_presented.overlay, s_presented.overlay_width);
    s_is_step_frame = 0;
    s_engine->present(s_color_image, s_palette, s_presented.overlay, s_presented.overlay_width, s_presented.effect,
                      s_presented.effect_width, s_presented.effect_height);
    s_is_step_frame = 1;
    s_image_scale_x = 1.0;
    s_image_scale_y = 1.0;
    s_image_anchor_y = 0.5;
    ft_render_scene_end_between();
    s_last_present_ns = SDL_GetTicksNS();
    record_frame_stats(s_presented.race_views);
    return 1;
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
    int race_views = 0;

    finish_pending_3d();
    if (s_engine == NULL || s_image == NULL) {
        return;
    }
    /* Images fluides : l'image du pas couvre ce qui reste du pas après les images tracées avant ; dans
     * les menus, le jeu donne lui-même le temps de jeu de chaque image (ft_render_set_frame_time). */
    if (s_has_given_frame_time) {
        s_frame_steps = s_given_frame_steps;
        s_is_step_frame = s_given_is_step;
        s_has_given_frame_time = 0;
    } else {
        s_frame_steps = 1.0 - s_between_t;
    }
    s_between_t = 0.0;
    s_has_step_length_sample = 0;
    /* Image d'écran (écran de chargement) : elle est l'image du jeu, et ses sprites passent par la carte. */
    if (s_screen_image.pixels != NULL && s_world_rect_count == 0 && ft_render_is_menu_hd()) {
        ft_render_mark_world_image(s_screen_image.pixels, s_screen_image.pitch, 0, 0, s_width - 1,
                                   SDL_min(s_height, s_screen_image.height) - 1);
    }
    /* Menus tracés par la carte graphique : les sprites arrivés dans l'image affichée. */
    flush_menu_sprites();
    /* Conversion par la palette : ce que faisait la carte graphique en mode 8 bits. */
    count = (size_t)s_width * (size_t)s_height;
    for (index = 0; index < count; ++index) {
        s_color_image[index] = s_palette[s_image[index]];
    }
    /* Lancement rapide : la barre de la préparation du moteur 3D, tant qu'elle tourne. */
    if (s_pending_3d_kind >= 0 && s_engine == &g_render_engine_sdl) {
        draw_progress_widget(ft_render_pending_3d_progress());
    }
    {
        const uint32_t *overlay = NULL;
        int overlay_width = s_width;
        int effect_width;
        int effect_height;

        if (s_is_scene_3d && s_engine == &g_render_engine_webgpu && build_overlay()) {
            overlay = s_overlay;
            if (s_wide_overlay != NULL && s_wide_overlay_width == ft_render_wide_image_width() &&
                s_wide_overlay_width > s_width) {
                overlay = s_wide_overlay;
                overlay_width = s_wide_overlay_width;
            }
        }
        /* Effet : toute la zone d'affichage, l'image du jeu à sa taille à l'écran au milieu. */
        draw_fps_counter((uint32_t *)overlay, overlay_width);
        effect_width = (int)((double)overlay_width / s_image_scale_x + 0.5);
        effect_height = (int)((double)s_height / s_image_scale_y + 0.5);

        {
            const uint32_t *effect = s_has_side_bands ? build_effect(effect_width, effect_height) : NULL;

            s_engine->present(s_color_image, s_palette, overlay, overlay_width, effect, effect_width, effect_height);
            for (index = 0; index < (size_t)s_world_rect_count; ++index) {
                race_views += s_world_rect_is_race[index];
            }
            s_presented.is_kept = is_smooth_frame_possible();
            s_presented.overlay = (uint32_t *)overlay;
            s_presented.overlay_width = overlay_width;
            s_presented.effect = effect;
            s_presented.effect_width = effect_width;
            s_presented.effect_height = effect_height;
            s_presented.scale_x = s_image_scale_x;
            s_presented.scale_y = s_image_scale_y;
            s_presented.anchor_y = s_image_anchor_y;
            s_presented.race_views = race_views;
            if (s_presented.is_kept) {
                ft_render_scene_keep_shown();
            }
        }
    }
    s_last_present_ns = SDL_GetTicksNS();
    s_is_step_frame = 1;
    record_frame_stats(race_views);
    s_world_rect_count = 0;
    s_world_source = NULL;
    if (s_has_coverage) {
        memset(s_coverage, 0, (size_t)s_width * (size_t)s_height);
        s_has_coverage = 0;
    }
    if (s_has_side_bands) {
        memset((void *)s_side_bands, 0, (size_t)s_height * sizeof(*s_side_bands));
        s_has_side_bands = 0;
    }
    s_image_scale_x = 1.0;
    s_image_scale_y = 1.0;
    s_image_anchor_y = 0.5;
    ft_render_scene_clear();
}
