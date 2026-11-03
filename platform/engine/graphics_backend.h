/**
 * @file graphics_backend.h
 * @brief Dorsal graphique du moteur, sur ft_render.
 */
#ifndef FUNTRACKS_GRAPHICS_BACKEND_H
#define FUNTRACKS_GRAPHICS_BACKEND_H

/*
 * Dorsal graphique du moteur (cases de ConfigureGraphicsBackend), sur ft_render.
 * Recomp (étape 6) : remplace celui de DirectDraw (0x0045B7C0-0x0045C912) ; le jeu garde ses
 * enregistrements de surfaces, ft_render reçoit l'image et la palette.
 */
#include "game/base_types.h"
#include "render/software/graphics_dispatch.h"
#include "platform/engine/graphics.h"


/**
 * @brief Fenêtre, rendu et surfaces ; la palette part noire pour la couleur 0, blanche ailleurs.
 * @return 1, ou 0 en cas d'échec.
 */
int32_t ft_platform_initialize_graphics_display(void);

/**
 * @brief Changement de mode graphique : l'image prend la taille g_graphics_width × g_graphics_height.
 * @return 1, ou 0 en cas d'échec.
 */
int32_t ft_platform_reinitialize_graphics_display(void);

/**
 * @brief Ferme l'affichage (ft_render).
 * @return 1.
 */
int32_t ft_platform_shutdown_graphics_display(void);

/**
 * @brief Copie un rectangle de pixels 8 bits vers une surface ; la surface primaire s'affiche aussitôt, un
 *        tampon arrière à la bascule suivante.
 * @param source Pixels d'origine.
 * @param source_pitch Longueur d'une ligne d'origine, en octets.
 * @param source_x Abscisse de départ dans l'origine.
 * @param source_y Ordonnée de départ dans l'origine.
 * @param width Largeur copiée.
 * @param height Hauteur copiée.
 * @param surface Surface de destination.
 * @param destination_x Abscisse dans la surface.
 * @param destination_y Ordonnée dans la surface.
 * @return 1, ou 0 si la surface n'existe pas.
 */
int32_t ft_platform_copy_pixels_to_surface(
    unsigned char *source,
    int32_t source_pitch,
    int32_t source_x,
    int32_t source_y,
    int32_t width,
    int32_t height,
    FtGraphicsSurfaceRecord *surface,
    int32_t destination_x,
    int32_t destination_y);

/**
 * @brief Efface une surface. Bizarrerie d'origine : la boucle de 1997 indexait des mots de 32 bits avec
 *        lPitch (en octets) : elle effaçait toute la surface, puis écrivait au-delà. Ici, l'image est
 *        seulement effacée.
 * @param record Surface effacée.
 * @return 1, ou 0 si la surface n'existe pas.
 */
int32_t ft_platform_clear_surface(FtGraphicsSurfaceRecord *record);

/**
 * @brief Affiche un tampon arrière.
 * @param record Tampon arrière.
 * @return 1, ou 0 si ce n'est pas un tampon arrière créé.
 */
int32_t ft_platform_flip_surface(FtGraphicsSurfaceRecord *record);

/**
 * @brief Envoie une palette de 256 couleurs RGB (768 octets) à l'affichage, et à l'observateur du harnais
 *        s'il y en a un.
 * @param source_rgb Palette.
 * @return 1.
 */
int32_t ft_platform_upload_rgb_palette(const uint8_t *source_rgb);

/**
 * @brief Observateurs (harnais) : chaque image copiée vers l'écran, chaque palette envoyée.
 * @param on_frame Reçoit l'image (indices de palette), ou NULL.
 * @param on_palette Reçoit les 256 couleurs RGB, ou NULL.
 */
void ft_platform_set_frame_observers(void (*on_frame)(const unsigned char *pixels, int pitch, int width, int height),
                                     void (*on_palette)(const unsigned char *rgb));

/**
 * @brief Les surfaces de DirectDraw pouvaient être perdues (changement d'application) ; l'image de ft_render
 *        ne l'est jamais.
 * @return 1 (aucune surface restaurée).
 */
int32_t ft_platform_restore_surfaces(void);


#endif /* FUNTRACKS_GRAPHICS_BACKEND_H */
