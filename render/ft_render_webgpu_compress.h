/**
 * @file ft_render_webgpu_compress.h
 * @brief Compression des textures en BC3 par la carte graphique (docs/TEXTURE_PACKS_PLAN.md).
 *
 * Les pages d'un pack de textures sont grandes (une texture de 1024 × 1024 par case de 64 × 64 de
 * l'original : une page de 4096 × 4096) ; en BC3, format que lisent directement les cartes graphiques
 * des PC (comme dans les jeux du commerce), une page prend 16 Mio au lieu de 64. Chaque niveau d'une page
 * assemblée en couleurs (RGBA) est compressé par un petit programme de calcul : pour chaque bloc de 4 × 4
 * texels, les deux couleurs extrêmes (rentrées d'un seizième) et l'opacité la plus haute et la plus basse,
 * puis l'indice le plus proche de chaque texel. La qualité est celle d'un encodeur simple, sans recherche ;
 * elle suffit à des textures peintes vues en mouvement.
 *
 * Une carte sans BC (certaines consoles portables Android) garde des pages en couleurs, plus petites.
 *
 * Origine : aucune ; ajout de la recomp.
 */
#ifndef FT_RENDER_WEBGPU_COMPRESS_H
#define FT_RENDER_WEBGPU_COMPRESS_H

#include <stddef.h>
#include <webgpu/webgpu.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Format des textures compressées. */
#define FT_WEBGPU_COMPRESSED_FORMAT WGPUTextureFormat_BC3RGBAUnormSrgb

/**
 * @brief Prépare la compression, si la carte lit le BC (fonction TextureCompressionBC du périphérique).
 * @param device Périphérique WebGPU.
 */
void ft_render_webgpu_compress_create(WGPUDevice device);

/** @brief Libère la compression. */
void ft_render_webgpu_compress_destroy(void);

/**
 * @brief Dit si la compression est possible.
 * @return Non nul si la carte lit le BC et que le programme de calcul est prêt.
 */
int ft_render_webgpu_compress_is_available(void);

/**
 * @brief Compresse un niveau d'une texture en couleurs (RGBA8 sRGB, couche 0) dans un niveau d'une couche
 *        d'une texture BC3 de même taille.
 * @param encoder Encodeur de commandes.
 * @param source Texture en couleurs.
 * @param target Texture BC3 (FT_WEBGPU_COMPRESSED_FORMAT, usage CopyDst).
 * @param layer Couche écrite de la texture BC3.
 * @param level Niveau lu et écrit.
 * @param size Côté du niveau 0 des deux textures (multiple de 4).
 */
void ft_render_webgpu_compress_level(WGPUCommandEncoder encoder, WGPUTexture source, WGPUTexture target, int layer,
                                     int level, int size);

/**
 * @brief Octets d'une couche BC3 avec tous ses niveaux, lignes de blocs serrées.
 * @param size Côté du niveau 0.
 * @param levels Nombre de niveaux.
 * @return Les octets.
 */
size_t ft_render_webgpu_compress_layer_bytes(int size, int levels);

/**
 * @brief Relit une couche BC3 entière (tous ses niveaux), après les commandes déjà envoyées : la carte
 *        graphique termine son travail en cours (à n'appeler qu'au chargement).
 * @param queue File de commandes.
 * @param texture Texture BC3 (usage CopySrc).
 * @param layer Couche lue.
 * @param size Côté du niveau 0.
 * @param levels Nombre de niveaux.
 * @param data Reçoit les blocs (ft_render_webgpu_compress_layer_bytes octets).
 * @return Non nul si la couche est lue.
 */
int ft_render_webgpu_compress_read_layer(WGPUQueue queue, WGPUTexture texture, int layer, int size, int levels,
                                         void *data);

/**
 * @brief Écrit une couche BC3 entière (tous ses niveaux) depuis des blocs déjà compressés.
 * @param queue File de commandes.
 * @param texture Texture BC3 (usage CopyDst).
 * @param layer Couche écrite.
 * @param size Côté du niveau 0.
 * @param levels Nombre de niveaux.
 * @param data Blocs (ft_render_webgpu_compress_layer_bytes octets).
 */
void ft_render_webgpu_compress_write_layer(WGPUQueue queue, WGPUTexture texture, int layer, int size, int levels,
                                           const void *data);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_WEBGPU_COMPRESS_H */
