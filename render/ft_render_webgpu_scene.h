/**
 * @file ft_render_webgpu_scene.h
 * @brief Tracé 3D de la scène du jeu par WebGPU (usage interne du moteur WebGPU).
 *
 * Origine : la chaîne de rendu du monde de FUN_WIN.EXE (0x00449FA0 projection,
 * 0x0044C320 parcours des faces) refaite sur la carte graphique : les maillages et les pages de
 * texture du jeu sont convertis à leur première rencontre, puis tracés avec la caméra du jeu et
 * un tampon de profondeur, à la résolution de la fenêtre.
 */
#ifndef FT_RENDER_WEBGPU_SCENE_H
#define FT_RENDER_WEBGPU_SCENE_H

#include <stdint.h>
#include <webgpu/webgpu.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Zone de la fenêtre où l'image du jeu est affichée (4:3), en pixels de la surface. */
typedef struct FtRenderDisplayArea {
    float x;            /**< Bord gauche. */
    float y;            /**< Bord haut. */
    float width;        /**< Largeur. */
    float height;       /**< Hauteur. */
    int image_width;    /**< Largeur de l'image du jeu (640 ou 320). */
    int image_height;   /**< Hauteur de l'image du jeu (480 ou 200). */
    float wide_x;       /**< Bord gauche de la place offerte aux vues de course (écran large ; x sinon). */
    float wide_width;   /**< Largeur de cette place (width sans écran large). */
} FtRenderDisplayArea;

/**
 * @brief Prépare le tracé 3D (pipeline, tampons).
 * @param device Périphérique WebGPU.
 * @param queue File de commandes.
 * @param color_format Format de la surface de la fenêtre.
 * @return 1 en cas de succès, 0 sinon.
 */
int ft_render_webgpu_scene_create(WGPUDevice device, WGPUQueue queue, WGPUTextureFormat color_format);

/** @brief Libère maillages, textures et pipeline du tracé 3D. */
void ft_render_webgpu_scene_destroy(void);

/**
 * @brief Oublie ce qui a été lu dans une zone libérée (maillages convertis, jeux de pages, lignes de
 *        mélange des vues) ; leurs places resservent.
 * @param resource Numéro de la zone (ft_render_resources.h), ou -1 pour tout oublier.
 */
void ft_render_webgpu_scene_forget_resource(int resource);

/**
 * @brief Ajuste une ligne d'une table du jeu : sortie ≈ c + k × écran (k commun aux trois
 * composantes, borné à [0, 1]) par moindres carrés sur les 256 couleurs ; rend c et a = 1 - k.
 * @param row Ligne de 256 octets (couleur à l'écran → couleur écrite).
 * @param palette Palette, 256 mots 0xAARRGGBB.
 * @param out Reçoit c (rouge, vert, bleu, de 0 à 1) puis a.
 */
void ft_render_webgpu_fit_blend_row(const uint8_t *row, const uint32_t *palette, float *out);

/**
 * @brief Comme ft_render_webgpu_fit_blend_row, chaque couleur de la palette comptant selon son poids (sa part
 *        dans les textures du décor : les couleurs que la face translucide recouvre).
 * @param row Ligne de la table de mélange (256 octets).
 * @param palette Palette, 256 mots 0xAARRGGBB.
 * @param weights 256 poids positifs, ou NULL pour des poids égaux.
 * @param out Reçoit la couleur et l'opacité ajustées.
 */
void ft_render_webgpu_fit_blend_row_weighted(const uint8_t *row, const uint32_t *palette,
                                             const double *weights, float *out);

/**
 * @brief Prépare les vues de la scène de l'image (ft_render_scene) : caméras, objets, maillages
 * convertis, pages de texture et palettes envoyées à la carte graphique.
 * @param surface_width Largeur de la surface en pixels.
 * @param surface_height Hauteur de la surface en pixels.
 * @param area Zone d'affichage de l'image du jeu, pour les vues de course.
 * @param image_area Place de l'image du jeu à l'écran (réduite pour les menus,
 *        ft_render_set_image_scale), pour les autres vues.
 * @param palette Palette courante, 256 mots 0xAARRGGBB.
 */
void ft_render_webgpu_scene_prepare(int surface_width, int surface_height, const FtRenderDisplayArea *area,
                                    const FtRenderDisplayArea *image_area, const uint32_t *palette);

/**
 * @brief Trace par-dessus la surface les vues préparées d'un calque : les vues de course, sous
 * l'interface, ou les autres vues (aperçu des voitures des menus), posées sur l'interface.
 * @param encoder Encodeur de commandes de l'image.
 * @param color_view Image de la surface (son contenu est gardé), ou texture à quatre échantillons
 *        par pixel (MSAA) quand resolve_view est donnée.
 * @param resolve_view Image où ramener la texture à quatre échantillons après chaque vue, ou NULL
 *        pour un tracé direct.
 * @param is_race_layer Non nul pour les vues de course, nul pour les autres.
 * @param has_positions Non nul pour écrire aussi la cible des positions (reflets en espace écran,
 *        docs/SSR_PLAN.md ; vues de course, REFLETS sur COMPLETS).
 */
void ft_render_webgpu_scene_draw(WGPUCommandEncoder encoder, WGPUTextureView color_view,
                                 WGPUTextureView resolve_view, int is_race_layer, int has_positions);

/**
 * @brief Cible des positions de l'image (docs/SSR_PLAN.md) : position de chaque pixel de la scène par
 *        rapport à la caméra (xyz) et rang de sa vue plus un (w ; 0 hors de la scène), à la taille de
 *        la surface, au format rgba16float.
 * @return Sa vue, ou NULL tant que REFLETS n'est pas sur COMPLETS.
 */
WGPUTextureView ft_render_webgpu_scene_positions(void);

/**
 * @brief Tampon des vues de l'image (struct View des shaders du tracé 3D).
 * @return Le tampon.
 */
WGPUBuffer ft_render_webgpu_scene_views(void);

/**
 * @brief Fenêtre de tracé de chaque vue sur la surface (gauche, haut, largeur, hauteur), une vec4f par
 *        vue.
 * @return Le tampon.
 */
WGPUBuffer ft_render_webgpu_scene_viewports(void);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_WEBGPU_SCENE_H */
