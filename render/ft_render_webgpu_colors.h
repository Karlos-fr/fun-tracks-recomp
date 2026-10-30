/**
 * @file ft_render_webgpu_colors.h
 * @brief Pages de texture en couleurs vraies et leurs niveaux réduits (mipmaps), pour le filtrage du
 * tracé 3D (docs/GRAPHICS_PLAN.md, étape 2).
 *
 * Les pages du jeu sont des numéros de couleur (R8) ; la carte graphique ne peut ni les réduire ni les
 * filtrer telles quelles. Pour chaque jeu de pages, une texture sRGB de même taille reçoit les pages
 * passées par la palette d'une vue, puis ses niveaux réduits, calculés en lumière linéaire (le format
 * sRGB décode et encode). Tout se fait sur la carte graphique, seulement pour les pages dont le contenu
 * ou la palette a changé (l'eau du jeu réécrit ses pages à chaque image). Avec un pack de textures HD
 * (étape 4), une seconde texture, deux ou quatre fois plus grande, prend les images du pack, et les
 * autres pages agrandies au plus proche.
 *
 * Origine : aucune ; ajout de la recomp.
 */
#ifndef FT_RENDER_WEBGPU_COLORS_H
#define FT_RENDER_WEBGPU_COLORS_H

#include <stddef.h>
#include <stdint.h>
#include <webgpu/webgpu.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Plus grand nombre de pages d'un jeu de textures. */
#define FT_WEBGPU_COLOR_MAX_PAGES 256

/** Pages en couleurs vraies d'un jeu de textures. */
typedef struct FtWebgpuColorPages {
    WGPUTexture texture;                              /**< Pages sRGB et leurs niveaux réduits ; NULL : aucune. */
    WGPUTexture hd_texture;                           /**< Pages HD et leurs niveaux réduits ; NULL : aucune. */
    int hd_scale;                                     /**< Agrandissement des pages HD (2 ou 4), 0 sans. */
    WGPUBindGroup source_group;                       /**< Pages du jeu (R8), lues par la conversion. */
    int page_count;                                   /**< Pages de la texture. */
    uint32_t page_hashes[FT_WEBGPU_COLOR_MAX_PAGES];  /**< Empreinte de chaque page convertie
                                                           (ft_render_texture_pack_hash). */
    uint8_t is_dirty[FT_WEBGPU_COLOR_MAX_PAGES];      /**< Non nul : page à reconvertir. */
    uint32_t pack_hashes[FT_WEBGPU_COLOR_MAX_PAGES];  /**< Empreinte de la page dont l'image du pack remplit
                                                           la page HD (elle ne dépend pas de la palette). */
    uint8_t has_pack_image[FT_WEBGPU_COLOR_MAX_PAGES]; /**< Non nul : la page HD tient l'image du pack de
                                                            pack_hashes. */
    uint32_t palette_hash;                            /**< Empreinte de la palette des pages converties. */
    int palette_view;                                 /**< Vue dont la palette convertit les pages. */
} FtWebgpuColorPages;

/**
 * @brief Prépare les pipelines de conversion, de réduction et d'agrandissement.
 * @param device Périphérique WebGPU.
 * @param queue File de commandes (envoi des images des packs).
 * @param frame_layout Disposition du groupe 0 du tracé 3D, dont la liaison 2 porte les palettes des vues.
 * @return 1 en cas de succès, 0 sinon.
 */
int ft_render_webgpu_colors_create(WGPUDevice device, WGPUQueue queue, WGPUBindGroupLayout frame_layout);

/** @brief Libère les pipelines de conversion et de réduction. */
void ft_render_webgpu_colors_destroy(void);

/**
 * @brief Crée la texture en couleurs vraies d'un jeu de pages (toutes les pages à convertir), et sa
 *        texture HD si demandé.
 * @param pages Pages en couleurs vraies à remplir ; libérées d'abord si besoin.
 * @param page_texture Texture des pages du jeu (R8Uint, page_count couches de 256 × 256).
 * @param page_count Nombre de pages.
 * @param hd_scale Agrandissement du pack de textures HD (2 ou 4), ou 0 sans pages HD.
 * @return 1 en cas de succès, 0 sinon (pages laissées vides).
 */
int ft_render_webgpu_colors_create_pages(FtWebgpuColorPages *pages, WGPUTexture page_texture, int page_count,
                                         int hd_scale);

/**
 * @brief Libère la texture en couleurs vraies d'un jeu de pages.
 * @param pages Pages à libérer (remises à vide).
 */
void ft_render_webgpu_colors_release_pages(FtWebgpuColorPages *pages);

/**
 * @brief Vue de la texture en couleurs vraies (tableau de pages, tous les niveaux), à lier au tracé.
 * @param pages Pages créées par ft_render_webgpu_colors_create_pages.
 * @return Vue à libérer par l'appelant, ou NULL sans texture.
 */
WGPUTextureView ft_render_webgpu_colors_create_view(const FtWebgpuColorPages *pages);

/**
 * @brief Vue de la texture HD (tableau de pages, tous les niveaux), à lier au tracé.
 * @param pages Pages créées par ft_render_webgpu_colors_create_pages.
 * @return Vue à libérer par l'appelant, ou NULL sans pages HD.
 */
WGPUTextureView ft_render_webgpu_colors_create_hd_view(const FtWebgpuColorPages *pages);

/**
 * @brief Note le contenu des pages envoyées pour l'image et la palette qui les convertit : une page
 *        dont l'empreinte change, ou toutes si la palette change, est à reconvertir.
 * @param pages Pages en couleurs vraies du jeu de textures.
 * @param base Première page du jeu de textures, en mémoire du jeu.
 * @param page_count Pages envoyées pour l'image.
 * @param available_bytes Octets lisibles depuis base (la dernière page peut être partielle).
 * @param palette_view Vue dont la palette convertit les pages.
 * @param palette Les 256 couleurs de cette vue (0xAARRGGBB).
 */
void ft_render_webgpu_colors_note_pages(FtWebgpuColorPages *pages, const uint8_t *base, int page_count,
                                        size_t available_bytes, int palette_view, const uint32_t *palette);

/**
 * @brief Convertit les pages à refaire et calcule leurs niveaux réduits ; avec des pages HD, y met
 *        l'image du pack de chaque page, ou la page agrandie, et leurs niveaux réduits.
 * @param encoder Encodeur de commandes de l'image (avant le tracé de la scène).
 * @param frame_group Groupe 0 du tracé 3D de l'image (palettes des vues).
 * @param pages Pages en couleurs vraies du jeu de textures.
 */
void ft_render_webgpu_colors_refresh(WGPUCommandEncoder encoder, WGPUBindGroup frame_group,
                                     FtWebgpuColorPages *pages);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_WEBGPU_COLORS_H */
