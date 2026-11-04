/**
 * @file ft_render_webgpu_atlas.h
 * @brief Atlas des images d'interface du pack de textures sur la carte graphique
 * (docs/TEXTURE_PACKS_PLAN.md) : planches .pic et lettres des polices, de tailles variées, rangées à la
 * demande dans des couches de FT_WEBGPU_ATLAS_SIZE pixels, par rangées.
 *
 * Origine : aucune ; ajout de la recomp.
 */
#ifndef FT_RENDER_WEBGPU_ATLAS_H
#define FT_RENDER_WEBGPU_ATLAS_H

#include <webgpu/webgpu.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Côté d'une couche de l'atlas, en pixels. */
#define FT_WEBGPU_ATLAS_SIZE 2048

/** Place d'une image dans l'atlas. */
typedef struct FtWebgpuAtlasPlace {
    int layer;       /**< Couche. */
    float x;         /**< Coin haut gauche, en pixels de la couche. */
    float y;
    float width;     /**< Taille, en pixels de la couche. */
    float height;
    int has_alpha;   /**< Non nul si l'image a des pixels transparents. */
} FtWebgpuAtlasPlace;

/**
 * @brief Prépare l'atlas (sa texture est faite à la première image).
 * @param device Périphérique WebGPU.
 * @param queue File de commandes.
 * @return 1 en cas de succès, 0 sinon.
 */
int ft_render_webgpu_atlas_create(WGPUDevice device, WGPUQueue queue);

/** @brief Libère l'atlas et ses images. */
void ft_render_webgpu_atlas_destroy(void);

/**
 * @brief Note l'agrandissement de l'interface à l'écran (pixels de la fenêtre par pixel de l'image du jeu) :
 *        chaque image est rangée à l'original fois cet agrandissement (arrondi au-dessus), au plus ; s'il
 *        grandit, les images sont rangées de nouveau.
 * @param scale L'agrandissement.
 */
void ft_render_webgpu_atlas_set_screen_scale(float scale);

/**
 * @brief Place d'une image du pack dans l'atlas, rangée à sa première demande (lue, mise à taille).
 *        Une image qui n'a pas les proportions de l'original est refusée, avec une ligne dans le journal.
 * @param encoder Encodeur de commandes de l'image (avant le tracé).
 * @param image Rang de l'image dans le pack.
 * @param original_width Taille de l'image d'origine qu'elle remplace.
 * @param original_height Taille de l'image d'origine.
 * @param place Reçoit sa place.
 * @return Non nul si l'image est dans l'atlas.
 */
int ft_render_webgpu_atlas_place(WGPUCommandEncoder encoder, int image, int original_width, int original_height,
                                 FtWebgpuAtlasPlace *place);

/**
 * @brief Calcule les niveaux réduits des couches où des images ont été rangées depuis l'appel précédent.
 * @param encoder Encodeur de commandes de l'image (avant le tracé).
 */
void ft_render_webgpu_atlas_finish(WGPUCommandEncoder encoder);

/**
 * @brief Vue de l'atlas (tableau de couches, tous les niveaux), à lier au tracé.
 * @return Vue à libérer par l'appelant, ou NULL tant que l'atlas n'a pas de texture.
 */
WGPUTextureView ft_render_webgpu_atlas_create_view(void);

/**
 * @brief Numéro de la texture de l'atlas : il change quand elle est faite ou refaite (vue à relier).
 * @return Le numéro.
 */
unsigned ft_render_webgpu_atlas_serial(void);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_WEBGPU_ATLAS_H */
