/**
 * @file ft_render.c
 * @brief Moteur logiciel : l'image 8 bits du jeu présentée par une texture de SDL3.
 *
 * Origine : FUN_WIN.EXE 0x0045B870 (InitializeDirectDrawDisplay : surfaces et palette initiale),
 * 0x0045C300 (CopyDirectDrawSurfacePixels), 0x0045C5E0 (FlipPrimaryDirectDrawSurfaceToBackBuffer)
 * et 0x0045C800 (UploadRgbPaletteToDirectDraw). En 1997, l'écran passait en 8 bits et la carte
 * graphique appliquait la palette ; ici, chaque présentation convertit l'image en couleurs vraies.
 */
#include "render/ft_render.h"

#include "platform/ft_window.h"
#include "tests/harness/ft_harness.h"

#include <SDL3/SDL.h>
#include <stddef.h>
#include <string.h>

/** Moteur de rendu de SDL attaché à la fenêtre, ou NULL. */
static SDL_Renderer *s_renderer;
/** Texture en couleurs vraies de la taille de l'image du jeu. */
static SDL_Texture *s_texture;
/** Image 8 bits du jeu (une couleur de palette par octet), ligne après ligne. */
static unsigned char *s_image;
/** Largeur de l'image en pixels. */
static int s_width;
/** Hauteur de l'image en pixels. */
static int s_height;
/** Palette en couleurs vraies (0xFFRRGGBB), prête pour la texture. */
static Uint32 s_palette[FT_RENDER_PALETTE_COLOR_COUNT];

/** @brief Palette de départ de DirectDraw en 1997 : couleur 0 noire, toutes les autres blanches. */
static void reset_palette(void)
{
    int index;

    s_palette[0] = 0xff000000u;
    for (index = 1; index < FT_RENDER_PALETTE_COLOR_COUNT; ++index) {
        s_palette[index] = 0xffffffffu;
    }
}

/** @brief Libère l'image et sa texture. */
static void release_image(void)
{
    if (s_texture != NULL) {
        SDL_DestroyTexture(s_texture);
        s_texture = NULL;
    }
    SDL_free(s_image);
    s_image = NULL;
    s_width = 0;
    s_height = 0;
}

int ft_render_create(int width, int height)
{
    SDL_Window *window;

    ft_render_destroy();
    window = ft_window_sdl_window();
    if (window == NULL) {
        return 0;
    }
    s_renderer = SDL_CreateRenderer(window, NULL);
    if (s_renderer == NULL) {
        return 0;
    }
    /* La bascule de DirectDraw attendait le balayage ; le harnais, lui, ne doit pas attendre. */
    SDL_SetRenderVSync(s_renderer, ft_harness_is_active() ? 0 : 1);
    /* Zone d'affichage 4:3 de 640 × 480, agrandie à la fenêtre avec des bandes noires. */
    if (!SDL_SetRenderLogicalPresentation(s_renderer, FT_RENDER_DISPLAY_WIDTH, FT_RENDER_DISPLAY_HEIGHT,
                                          SDL_LOGICAL_PRESENTATION_LETTERBOX)) {
        ft_render_destroy();
        return 0;
    }
    if (!ft_render_set_image_size(width, height)) {
        ft_render_destroy();
        return 0;
    }
    return 1;
}

void ft_render_destroy(void)
{
    release_image();
    if (s_renderer != NULL) {
        SDL_DestroyRenderer(s_renderer);
        s_renderer = NULL;
    }
}

int ft_render_set_image_size(int width, int height)
{
    if (s_renderer == NULL || width <= 0 || height <= 0) {
        return 0;
    }
    release_image();
    s_image = (unsigned char *)SDL_calloc((size_t)width * (size_t)height, 1);
    if (s_image == NULL) {
        return 0;
    }
    s_texture = SDL_CreateTexture(s_renderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_STREAMING,
                                  width, height);
    if (s_texture == NULL) {
        release_image();
        return 0;
    }
    /* Pixels francs : le mode 320 × 200 est agrandi sans flou, comme sur l'écran de 1997. */
    SDL_SetTextureScaleMode(s_texture, SDL_SCALEMODE_NEAREST);
    s_width = width;
    s_height = height;
    reset_palette();
    return 1;
}

void ft_render_set_palette(const unsigned char *rgb)
{
    int index;

    for (index = 0; index < FT_RENDER_PALETTE_COLOR_COUNT; ++index) {
        s_palette[index] = 0xff000000u | ((Uint32)rgb[3 * index] << 16) |
                           ((Uint32)rgb[3 * index + 1] << 8) | (Uint32)rgb[3 * index + 2];
    }
}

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

void ft_render_clear_image(void)
{
    if (s_image != NULL) {
        memset(s_image, 0, (size_t)s_width * (size_t)s_height);
    }
}

void ft_render_present(void)
{
    void *texture_pixels;
    int texture_pitch;
    int row;
    int column;

    if (s_renderer == NULL || s_texture == NULL) {
        return;
    }
    /* Conversion par la palette : ce que faisait la carte graphique en mode 8 bits. */
    if (SDL_LockTexture(s_texture, NULL, &texture_pixels, &texture_pitch)) {
        for (row = 0; row < s_height; ++row) {
            const unsigned char *source = s_image + (size_t)row * (size_t)s_width;
            Uint32 *destination = (Uint32 *)((unsigned char *)texture_pixels + (size_t)row * (size_t)texture_pitch);

            for (column = 0; column < s_width; ++column) {
                destination[column] = s_palette[source[column]];
            }
        }
        SDL_UnlockTexture(s_texture);
    }
    SDL_SetRenderDrawColor(s_renderer, 0, 0, 0, 255);
    SDL_RenderClear(s_renderer);
    /* L'image remplit la zone 4:3 : le mode 320 × 200 est étiré comme sur un écran de 1997. */
    SDL_RenderTexture(s_renderer, s_texture, NULL, NULL);
    SDL_RenderPresent(s_renderer);
}
