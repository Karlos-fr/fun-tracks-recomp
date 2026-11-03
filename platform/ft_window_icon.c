/**
 * @file ft_window_icon.c
 * @brief Icône de la fenêtre : l'icône du jeu d'origine (fichier .ico), intégrée au programme à la
 * compilation (FT_ICON_FILE, voir platform/platform.cmake) et décodée ici.
 *
 * Recomp (étape 10) : la même icône sur toutes les plateformes. Sans FT_ICON_FILE, la fenêtre garde
 * l'icône par défaut du système.
 */
#include "platform/ft_window_icon.h"

#include <SDL3/SDL_surface.h>
#include <SDL3/SDL_video.h>

#ifdef FT_HAS_ICON
/** Octets du fichier .ico (fichier produit par CMake). */
extern const unsigned char g_ft_icon_data[];
/** Taille du fichier .ico. */
extern const unsigned int g_ft_icon_size;

/* Lecture de l'icône : seulement quand elle est fournie (sinon ces fonctions ne servent pas). */

/**
 * @brief Entier petit-boutiste de 16 bits.
 * @param bytes Octets.
 * @return L'entier.
 */
static unsigned int read_u16(const unsigned char *bytes)
{
    return (unsigned int)bytes[0] | ((unsigned int)bytes[1] << 8);
}

/**
 * @brief Entier petit-boutiste de 32 bits.
 * @param bytes Octets.
 * @return L'entier.
 */
static unsigned int read_u32(const unsigned char *bytes)
{
    return read_u16(bytes) | (read_u16(bytes + 2) << 16);
}

/**
 * @brief Décode l'image d'icône (bitmap Windows sans en-tête de fichier) en surface ARGB.
 * @param image Image.
 * @param size Taille de l'image.
 * @return La surface, ou NULL si son format n'est pas pris en charge (PNG, ou plus de 32 bits par point).
 */
static SDL_Surface *decode_icon_image(const unsigned char *image, unsigned int size)
{
    unsigned int header_size, width, height, bits, palette_count;
    unsigned int stride, mask_stride, x, y;
    const unsigned char *palette, *pixels, *mask;
    SDL_Surface *surface;

    if (size < 40) {
        return NULL;
    }
    header_size = read_u32(image);
    width = read_u32(image + 4);
    height = read_u32(image + 8) / 2; /* Hauteur de l'image et de son masque. */
    bits = read_u16(image + 14);
    palette_count = read_u32(image + 32);
    if (palette_count == 0 && bits <= 8) {
        palette_count = 1u << bits;
    }
    if (bits <= 8 ? palette_count > 256 : palette_count != 0) {
        return NULL;
    }
    if (width == 0 || height == 0 || width > 256 || height > 256 ||
        (bits != 4 && bits != 8 && bits != 24 && bits != 32)) {
        return NULL;
    }
    palette = image + header_size;
    pixels = palette + palette_count * 4;
    stride = ((width * bits + 31) / 32) * 4;
    mask = pixels + stride * height;
    mask_stride = ((width + 31) / 32) * 4;
    if ((unsigned int)(mask - image) + mask_stride * height > size) {
        return NULL;
    }

    surface = SDL_CreateSurface((int)width, (int)height, SDL_PIXELFORMAT_ARGB8888);
    if (surface == NULL) {
        return NULL;
    }
    for (y = 0; y < height; ++y) {
        /* Lignes rangées de bas en haut. */
        const unsigned char *row = pixels + (height - 1 - y) * stride;
        const unsigned char *mask_row = mask + (height - 1 - y) * mask_stride;
        Uint32 *out = (Uint32 *)(void *)((Uint8 *)surface->pixels + y * (unsigned int)surface->pitch);

        for (x = 0; x < width; ++x) {
            unsigned int blue, green, red, alpha = 255;

            if (bits == 32) {
                blue = row[x * 4];
                green = row[x * 4 + 1];
                red = row[x * 4 + 2];
                alpha = row[x * 4 + 3];
            } else if (bits == 24) {
                blue = row[x * 3];
                green = row[x * 3 + 1];
                red = row[x * 3 + 2];
            } else {
                unsigned int index = bits == 8 ? row[x] : (row[x / 2] >> ((x & 1) ? 0 : 4)) & 15;

                blue = palette[index * 4];
                green = palette[index * 4 + 1];
                red = palette[index * 4 + 2];
            }
            /* Masque : un bit à 1 rend le point transparent (images sans canal alpha). */
            if (bits != 32 && (mask_row[x / 8] >> (7 - (x & 7)) & 1) != 0) {
                alpha = 0;
            }
            out[x] = (alpha << 24) | (red << 16) | (green << 8) | blue;
        }
    }
    return surface;
}
#endif /* FT_HAS_ICON */

/**
 * @brief Donne à la fenêtre l'icône du jeu, sa plus grande image (sans effet sans FT_ICON_FILE).
 * @param window Fenêtre de SDL.
 */
void ft_window_icon_apply(SDL_Window *window)
{
#ifdef FT_HAS_ICON
    unsigned int count, index, best_offset = 0, best_size = 0, best_width = 0;
    SDL_Surface *surface;

    if (window == NULL || g_ft_icon_size < 6 || read_u16(g_ft_icon_data + 2) != 1) {
        return;
    }
    count = read_u16(g_ft_icon_data + 4);
    for (index = 0; index < count && 6 + index * 16 + 16 <= g_ft_icon_size; ++index) {
        const unsigned char *entry = g_ft_icon_data + 6 + index * 16;
        unsigned int width = entry[0] != 0 ? entry[0] : 256;
        unsigned int size = read_u32(entry + 8);
        unsigned int offset = read_u32(entry + 12);

        if (offset + size <= g_ft_icon_size && width > best_width) {
            best_width = width;
            best_offset = offset;
            best_size = size;
        }
    }
    if (best_size == 0) {
        return;
    }
    surface = decode_icon_image(g_ft_icon_data + best_offset, best_size);
    if (surface != NULL) {
        SDL_SetWindowIcon(window, surface);
        SDL_DestroySurface(surface);
    }
#else
    (void)window;
#endif
}
