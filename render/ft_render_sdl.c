/**
 * @file ft_render_sdl.c
 * @brief Moteur d'affichage SDL_Renderer : l'image du jeu par une texture de SDL3.
 *
 * Origine : la présentation de DirectDraw, FlipPrimaryDirectDrawSurfaceToBackBuffer (0x0045C5E0).
 * SDL choisit lui-même l'interface graphique (Direct3D 11 sous Windows).
 */
#include "render/ft_render_engine.h"
#include "render/ft_render.h"
#include "render/ft_render_sdl.h"

#include <SDL3/SDL.h>

/** Moteur de rendu de SDL attaché à la fenêtre, ou NULL. */
static SDL_Renderer *s_renderer;
/** Texture en couleurs vraies de la taille de l'image du jeu. */
static SDL_Texture *s_texture;
/** Largeur de l'image en pixels. */
static int s_width;
/** Hauteur de l'image en pixels. */
static int s_height;

/** @brief Libère la texture de l'image. */
static void release_texture(void)
{
    if (s_texture != NULL) {
        SDL_DestroyTexture(s_texture);
        s_texture = NULL;
    }
}

/** @brief Libère la texture puis le moteur de rendu. */
/** Image posée par-dessus l'image du jeu (ft_render_sdl_set_widget), et sa taille. */
static SDL_Texture *s_widget;
static int s_widget_width;
static int s_widget_height;

/** @brief Pose une image par-dessus celle du jeu (voir ft_render_sdl.h). */
void ft_render_sdl_set_widget(const uint32_t *pixels, int width, int height)
{
    if (pixels == NULL || s_renderer == NULL || width <= 0 || height <= 0) {
        if (s_widget != NULL) {
            SDL_DestroyTexture(s_widget);
            s_widget = NULL;
        }
        return;
    }
    if (s_widget == NULL || width != s_widget_width || height != s_widget_height) {
        if (s_widget != NULL) {
            SDL_DestroyTexture(s_widget);
        }
        s_widget = SDL_CreateTexture(s_renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, width, height);
        if (s_widget == NULL) {
            return;
        }
        SDL_SetTextureBlendMode(s_widget, SDL_BLENDMODE_BLEND);
        SDL_SetTextureScaleMode(s_widget, SDL_SCALEMODE_NEAREST);
        s_widget_width = width;
        s_widget_height = height;
    }
    SDL_UpdateTexture(s_widget, NULL, pixels, width * (int)sizeof(uint32_t));
}

/** @brief Libère l'image posée par-dessus, la texture de l'image et le moteur de rendu de SDL. */
static void destroy_engine(void)
{
    ft_render_sdl_set_widget(NULL, 0, 0);
    release_texture();
    if (s_renderer != NULL) {
        SDL_DestroyRenderer(s_renderer);
        s_renderer = NULL;
    }
}

/**
 * @brief Crée le moteur de rendu de SDL et sa zone d'affichage 4:3.
 * @param window Fenêtre.
 * @param is_vsync_enabled Non nul pour attendre le retour vertical de l'écran.
 * @return 1, ou 0 si le moteur ne se crée pas.
 */
static int create_engine(SDL_Window *window, int is_vsync_enabled)
{
    s_renderer = SDL_CreateRenderer(window, NULL);
    if (s_renderer == NULL) {
        return 0;
    }
    SDL_SetRenderVSync(s_renderer, is_vsync_enabled ? 1 : 0);
    /* Zone d'affichage 4:3 de 640 × 480, agrandie à la fenêtre avec des bandes noires. */
    if (!SDL_SetRenderLogicalPresentation(s_renderer, FT_RENDER_DISPLAY_WIDTH, FT_RENDER_DISPLAY_HEIGHT,
                                          SDL_LOGICAL_PRESENTATION_LETTERBOX)) {
        destroy_engine();
        return 0;
    }
    return 1;
}

/**
 * @brief Crée les textures de l'image et du calque d'interface.
 * @param width Largeur de l'image.
 * @param height Hauteur de l'image.
 * @return 1, ou 0 si une texture ne se crée pas.
 */
static int set_image_size(int width, int height)
{
    release_texture();
    s_texture = SDL_CreateTexture(s_renderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_STREAMING,
                                  width, height);
    if (s_texture == NULL) {
        return 0;
    }
    /* Pixels francs : le mode 320 × 200 est agrandi sans flou, comme sur l'écran de 1997. */
    SDL_SetTextureScaleMode(s_texture, SDL_SCALEMODE_NEAREST);
    s_width = width;
    s_height = height;
    return 1;
}

/**
 * @brief Envoie l'image à la texture et l'affiche ; ce moteur ne trace pas la scène 3D : calques
 *        d'interface et d'effet ignorés (il n'en reçoit jamais).
 * @param pixels Image du jeu en couleurs vraies (0xAARRGGBB), largeur × hauteur de l'image.
 * @param palette Les 256 couleurs courantes (0xAARRGGBB).
 * @param overlay Calque d'interface à poser sur la scène 3D, ou NULL.
 * @param overlay_width Largeur du calque d'interface (plus grande que l'image en écran large).
 * @param effect Calque d'effet posé en dernier sur toute la zone d'affichage, ou NULL.
 * @param effect_width Largeur du calque d'effet.
 * @param effect_height Hauteur du calque d'effet.
 */
static void present(const uint32_t *pixels, const uint32_t *palette, const uint32_t *overlay, int overlay_width,
                    const uint32_t *effect, int effect_width, int effect_height)
{
    (void)palette;
    (void)overlay;
    (void)overlay_width;
    (void)effect;
    (void)effect_width;
    (void)effect_height;
    if (s_renderer == NULL || s_texture == NULL) {
        return;
    }
    double scale_x;
    double scale_y;
    SDL_FRect destination;

    SDL_UpdateTexture(s_texture, NULL, pixels, s_width * (int)sizeof(uint32_t));
    SDL_SetRenderDrawColor(s_renderer, 0, 0, 0, 255);
    SDL_RenderClear(s_renderer);
    /* L'image remplit la zone 4:3 : le mode 320 × 200 est étiré comme sur un écran de 1997 ; les
     * menus prennent la place qu'ils auraient dans la résolution du jeu (ft_render_set_image_scale). */
    ft_render_get_image_scale(&scale_x, &scale_y);
    destination.w = (float)(FT_RENDER_DISPLAY_WIDTH * scale_x);
    destination.h = (float)(FT_RENDER_DISPLAY_HEIGHT * scale_y);
    destination.x = ((float)FT_RENDER_DISPLAY_WIDTH - destination.w) / 2.0f;
    destination.y = ((float)FT_RENDER_DISPLAY_HEIGHT - destination.h) * (float)ft_render_get_image_anchor();
    SDL_RenderTexture(s_renderer, s_texture, NULL, &destination);
    /* Image posée par-dessus : centrée, en bas de l'affichage. */
    if (s_widget != NULL) {
        destination.w = (float)s_widget_width;
        destination.h = (float)s_widget_height;
        destination.x = ((float)FT_RENDER_DISPLAY_WIDTH - destination.w) / 2.0f;
        destination.y = (float)FT_RENDER_DISPLAY_HEIGHT - destination.h - 24.0f;
        SDL_RenderTexture(s_renderer, s_widget, NULL, &destination);
    }
    SDL_RenderPresent(s_renderer);
}

const FtRenderEngine g_render_engine_sdl = {
    "sdl", create_engine, destroy_engine, set_image_size, present, NULL
};
