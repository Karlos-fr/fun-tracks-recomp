/**
 * @file ft_render_webgpu_colors.h
 * @brief Pages de texture en couleurs vraies et leurs niveaux réduits (mipmaps), pour le filtrage du
 * tracé 3D (docs/GRAPHICS_PLAN.md, étape 2).
 *
 * Les pages du jeu sont des numéros de couleur (R8) ; la carte graphique ne peut ni les réduire ni les
 * filtrer telles quelles. Pour chaque jeu de pages, une texture sRGB de même taille reçoit les pages
 * passées par la palette d'une vue, puis ses niveaux réduits, calculés en lumière linéaire (le format
 * sRGB décode et encode). Tout se fait sur la carte graphique, seulement pour les pages dont le contenu
 * ou la palette a changé (l'eau du jeu réécrit ses pages à chaque image).
 *
 * Pages d'un pack de textures (docs/TEXTURE_PACKS_PLAN.md) : une autre texture ne tient que les pages
 * que le pack remplace, une couche par page, toutes au côté des pages du pack (chaque image y est mise
 * par la carte graphique, en filtrage lissé), avec leurs niveaux réduits. Une table donne au tracé la
 * couche de chaque page (FtWebgpuPackPages.layers). Le même outil sert aux pages de l'interface.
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

/** Pages d'un jeu que remplace le pack de textures en service. */
typedef struct FtWebgpuPackPages {
    int kind;                                         /**< Sorte des pages (FtTexturePackKind). */
    WGPUTexture texture;                              /**< Images du pack, une couche par page remplacée, et
                                                           leurs niveaux réduits ; NULL : aucune. */
    int size;                                         /**< Côté des couches (ft_render_texture_pack_page_size). */
    int capacity;                                     /**< Couches de la texture. */
    uint32_t layers[FT_WEBGPU_COLOR_MAX_PAGES];       /**< Table du tracé : couche de chaque page plus un
                                                           (16 bits bas, 0 : page d'origine), bit 16 si
                                                           l'image a des pixels transparents. */
    int32_t images[FT_WEBGPU_COLOR_MAX_PAGES];        /**< Image du pack de chaque page notée, -1 : aucune. */
    int32_t filled[FT_WEBGPU_COLOR_MAX_PAGES];        /**< Image qui remplit la couche de la page. */
    uint8_t is_filled[FT_WEBGPU_COLOR_MAX_PAGES];     /**< 1 : la couche tient l'image de filled ; 2 : cette
                                                           image est illisible. */
    unsigned texture_serial;                          /**< Change quand la texture est refaite (vue à relier). */
    int are_layers_changed;                           /**< Non nul : la table layers est à renvoyer. */
} FtWebgpuPackPages;

/** Pages en couleurs vraies d'un jeu de textures. */
typedef struct FtWebgpuColorPages {
    WGPUTexture texture;                              /**< Pages sRGB et leurs niveaux réduits ; NULL : aucune. */
    FtWebgpuPackPages pack;                           /**< Pages que remplace le pack de textures. */
    WGPUBindGroup source_group;                       /**< Pages du jeu (R8), lues par la conversion. */
    int page_count;                                   /**< Pages de la texture. */
    uint32_t page_hashes[FT_WEBGPU_COLOR_MAX_PAGES];  /**< Empreinte de chaque page convertie
                                                           (ft_render_texture_pack_hash). */
    uint8_t is_dirty[FT_WEBGPU_COLOR_MAX_PAGES];      /**< Non nul : page à reconvertir. */
    uint32_t palette_hash;                            /**< Empreinte de la palette des pages converties. */
    int palette_view;                                 /**< Vue dont la palette convertit les pages. */
} FtWebgpuColorPages;

/**
 * @brief Prépare les pipelines de conversion, de réduction et de mise à taille des images des packs.
 * @param device Périphérique WebGPU.
 * @param queue File de commandes (envoi des images des packs).
 * @param frame_layout Disposition du groupe 0 du tracé 3D, dont la liaison 2 porte les palettes des vues.
 * @return 1 en cas de succès, 0 sinon.
 */
int ft_render_webgpu_colors_create(WGPUDevice device, WGPUQueue queue, WGPUBindGroupLayout frame_layout);

/** @brief Libère les pipelines de conversion et de réduction. */
void ft_render_webgpu_colors_destroy(void);

/**
 * @brief Crée la texture en couleurs vraies d'un jeu de pages (toutes les pages à convertir) ; ses
 *        pages du pack de textures sont prises au fil des images.
 * @param pages Pages en couleurs vraies à remplir ; libérées d'abord si besoin.
 * @param page_texture Texture des pages du jeu (R8Uint, page_count couches de 256 × 256).
 * @param page_count Nombre de pages.
 * @return 1 en cas de succès, 0 sinon (pages laissées vides).
 */
int ft_render_webgpu_colors_create_pages(FtWebgpuColorPages *pages, WGPUTexture page_texture, int page_count);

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
 * @brief Met une image RGBA (sRGB) dans un rectangle du niveau 0 d'une couche, à la taille du rectangle
 *        (filtrage lissé) ; le reste de la couche est gardé.
 * @param encoder Encodeur de commandes.
 * @param texture Texture de couches au format sRGB.
 * @param layer Couche écrite.
 * @param x Coin haut gauche du rectangle.
 * @param y Coin haut gauche du rectangle.
 * @param width Taille du rectangle.
 * @param height Taille du rectangle.
 * @param pixels Pixels de l'image.
 * @param image_width Largeur de l'image.
 * @param image_height Hauteur de l'image.
 */
void ft_render_webgpu_colors_draw_image(WGPUCommandEncoder encoder, WGPUTexture texture, int layer, int x, int y,
                                        int width, int height, const uint8_t *pixels, int image_width,
                                        int image_height);

/**
 * @brief Calcule les niveaux réduits d'une couche, du niveau 1 au dernier.
 * @param encoder Encodeur de commandes.
 * @param texture Texture de couches, niveau 0 rempli.
 * @param layer Rang de la couche.
 * @param levels Nombre de niveaux de la texture.
 */
void ft_render_webgpu_colors_reduce(WGPUCommandEncoder encoder, WGPUTexture texture, int layer, int levels);

/**
 * @brief Niveaux d'une couche d'un côté donné, chacun moitié du précédent, jusqu'à un texel.
 * @param size Côté en texels.
 * @return Nombre de niveaux.
 */
int ft_render_webgpu_colors_level_count(int size);

/**
 * @brief Prépare des pages d'un pack, vides : pages d'origine partout.
 * @param pack Pages à préparer ; libérées d'abord si besoin.
 * @param kind Sorte des pages (FtTexturePackKind).
 */
void ft_render_webgpu_pack_pages_init(FtWebgpuPackPages *pack, int kind);

/**
 * @brief Libère la texture des pages d'un pack (pages d'origine partout).
 * @param pack Pages à libérer.
 */
void ft_render_webgpu_pack_pages_release(FtWebgpuPackPages *pack);

/**
 * @brief Note l'image du pack d'une page : remplacée par cette image, ou d'origine.
 * @param pack Pages du pack.
 * @param page Rang de la page.
 * @param image Rang de l'image dans le pack (ft_render_texture_pack_page_image), ou -1.
 */
void ft_render_webgpu_pack_pages_note(FtWebgpuPackPages *pack, int page, int image);

/**
 * @brief Donne une couche à chaque page remplacée (texture refaite, plus grande, s'il en manque) et y met
 *        l'image du pack, puis ses niveaux réduits.
 * @param encoder Encodeur de commandes de l'image (avant le tracé).
 * @param pack Pages du pack.
 */
void ft_render_webgpu_pack_pages_refresh(WGPUCommandEncoder encoder, FtWebgpuPackPages *pack);

/**
 * @brief Vue des pages d'un pack (tableau de couches, tous les niveaux), à lier au tracé.
 * @param pack Pages du pack.
 * @return Vue à libérer par l'appelant, ou NULL sans texture.
 */
WGPUTextureView ft_render_webgpu_pack_pages_create_view(const FtWebgpuPackPages *pack);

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
 * @brief Convertit les pages à refaire et calcule leurs niveaux réduits, puis met à jour les pages du
 *        pack (ft_render_webgpu_pack_pages_refresh).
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
