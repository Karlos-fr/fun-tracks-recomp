/**
 * @file ft_render_engine.h
 * @brief Moteurs d'affichage de ft_render (usage interne de render/).
 *
 * ft_render garde l'image 8 bits du jeu et sa palette, et la convertit en couleurs vraies ; un
 * moteur l'affiche dans la fenêtre. Deux moteurs : SDL (SDL_Renderer, celui de l'étape 6) et
 * WebGPU (wgpu-native : Direct3D 12 sous Windows), choisi par la variable d'environnement
 * FT_RENDER_ENGINE=webgpu en attendant l'option du menu (étape 7.5 du plan).
 */
#ifndef FT_RENDER_ENGINE_H
#define FT_RENDER_ENGINE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

struct SDL_Window;

/** Fonctions d'un moteur d'affichage. */
typedef struct FtRenderEngine {
    /** Nom du moteur, pour les messages. */
    const char *name;
    /**
     * Prépare l'affichage dans la fenêtre.
     * @return 1 en cas de succès, 0 sinon.
     */
    int (*create)(struct SDL_Window *window, int is_vsync_enabled);
    /** Libère l'affichage (sans effet s'il n'existe pas). */
    void (*destroy)(void);
    /**
     * Prépare une image en couleurs vraies de width × height pixels.
     * @return 1 en cas de succès, 0 sinon.
     */
    int (*set_image_size)(int width, int height);
    /**
     * Affiche l'image en 4:3 sur toute la hauteur de la fenêtre, pixels francs, bandes noires.
     * pixels : width × height mots 0xAARRGGBB, ligne après ligne ; palette : les 256 couleurs
     * courantes (0xAARRGGBB), pour les moteurs qui tracent la scène 3D eux-mêmes ; overlay :
     * calque d'interface (alpha nul hors interface) à poser sur la scène 3D, ou NULL ;
     * overlay_width : sa largeur, plus grande que width en écran large (image élargie,
     * ft_render_wide_image_width, posée sur toute la largeur de l'écran) ; effect : calque d'effet
     * (assombrissement, ft_render_effect_shade_row) posé en dernier sur toute la zone 4:3, élargie si
     * le calque est plus large que 4:3, ou NULL ; effect_width × effect_height : sa taille. Un moteur
     * qui ne trace pas la scène 3D n'en reçoit jamais : le jeu applique alors l'effet lui-même.
     */
    void (*present)(const uint32_t *pixels, const uint32_t *palette, const uint32_t *overlay, int overlay_width,
                    const uint32_t *effect, int effect_width, int effect_height);
    /**
     * Oublie ce que le moteur a tiré d'une zone déclarée (ft_render_resources) que le jeu vient de
     * libérer. NULL pour un moteur qui ne garde rien.
     */
    void (*forget_resource)(int resource);
} FtRenderEngine;


#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_ENGINE_H */
