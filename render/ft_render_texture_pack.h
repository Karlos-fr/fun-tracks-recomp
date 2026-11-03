/**
 * @file ft_render_texture_pack.h
 * @brief Pack de textures HD : remplacement des pages de texture du jeu (docs/GRAPHICS_PLAN.md, étape 4).
 *
 * Un pack est un dossier à côté des données du jeu : textures_hd\x2 (pages de 512 × 512) ou
 * textures_hd\x4 (1024 × 1024). Il contient une image PNG (ou BMP) par page remplacée, nommée par
 * l'empreinte du contenu de la page d'origine (8 chiffres hexadécimaux : 1a2b3c4d.png). Une page
 * absente du pack, ou que le jeu a réécrite (eau animée : son contenu n'est plus celui du fichier),
 * garde son image d'origine. Les fichiers .TEX du jeu ne sont jamais modifiés ; l'outil
 * tools/dump_textures.py en extrait les pages, nommées par la même empreinte.
 *
 * Le jeu fabrique lui-même les deux packs au premier lancement (ft_render_texture_pack_build_start) :
 * toutes les pages agrandies par Scale2x, comme tools/upscale_textures.py. Une image déjà présente
 * (retouchée à la main) est gardée.
 *
 * Origine : aucune ; ajout de la recomp.
 */
#ifndef FT_RENDER_TEXTURE_PACK_H
#define FT_RENDER_TEXTURE_PACK_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Empreinte d'une page de texture : FNV-1a 32 bits sur ses mots de 32 bits petit-boutistes,
 *        la page complétée de zéros jusqu'à 64 Ko (même calcul que tools/dump_textures.py).
 * @param page Premier octet de la page.
 * @param available Octets lisibles de la page (au plus 65 536).
 * @return Empreinte.
 */
uint32_t ft_render_texture_pack_hash(const uint8_t *page, size_t available);

/**
 * @brief Dit si un pack est présent pour un agrandissement.
 * @param scale Agrandissement : 2 ou 4.
 * @return Non nul si le dossier du pack contient au moins une image.
 */
int ft_render_texture_pack_is_present(int scale);

/**
 * @brief Image du pack qui remplace une page. Les dernières images décodées sont gardées (128 Mio au
 *        plus, la moins récemment servie part la première) : le jeu libère puis recharge les mêmes pages
 *        d'un écran à l'autre (menus, course), et une image HD coûte une dizaine de millisecondes à lire
 *        et décoder.
 * @param hash Empreinte de la page d'origine (ft_render_texture_pack_hash).
 * @param scale Agrandissement du pack : 2 ou 4.
 * @return Pixels RGBA 8 bits sRGB, (256 × scale)² pixels ligne après ligne, gardés par le pack et valides
 *         jusqu'au prochain appel ; NULL si le pack n'a pas cette page (ou une image de mauvaise taille).
 */
const uint8_t *ft_render_texture_pack_load(uint32_t hash, int scale);

/** @brief Oublie les images décodées gardées par ft_render_texture_pack_load (moteur 3D arrêté). */
void ft_render_texture_pack_release_images(void);

/**
 * @brief Lance en arrière-plan la fabrication des packs ×2 et ×4 (pages du jeu agrandies par Scale2x,
 *        PNG indexés dans textures_hd), s'ils ne sont pas déjà complets ; pas sous le harnais. Les
 *        packs sont tenus pour absents jusqu'à la fin, puis la ligne TEXTURES devient disponible.
 */
void ft_render_texture_pack_build_start(void);


#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_TEXTURE_PACK_H */
