/**
 * @file ft_render_texture_pack.h
 * @brief Packs de textures : images qui remplacent les pages du jeu (docs/TEXTURE_PACKS_PLAN.md).
 *
 * Un pack est un sous-dossier de packs\ dans les données du jeu ; son nom est celui du dossier. Il
 * contient textures\ (pages de texture 3D : décor, voitures, effets) et interface\ (pages d'images de
 * l'interface), une image PNG ou BMP par page remplacée, nommée par l'empreinte du contenu de la page
 * d'origine (8 chiffres hexadécimaux : 677c1b26.png). Une image est acceptée à toute taille pourvu
 * qu'elle soit carrée, comme la page de 256 × 256 qu'elle remplace. Une page absente du pack, ou que le
 * jeu a réécrite (eau animée : son contenu n'est plus celui du fichier), garde son image d'origine. Les
 * fichiers du jeu ne sont jamais modifiés ; tools/dump_textures.py extrait les pages d'origine, nommées
 * par la même empreinte.
 *
 * Le pack choisi est gardé dans fun_tracks_recomp.ini (texture_pack).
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

/** Sortes de pages d'un pack, chacune dans son dossier. */
typedef enum FtTexturePackKind {
    FT_TEXTURE_PACK_TEXTURES = 0,  /**< Pages de texture 3D (dossier textures). */
    FT_TEXTURE_PACK_INTERFACE = 1, /**< Pages d'images de l'interface (dossier interface). */
    FT_TEXTURE_PACK_KIND_COUNT
} FtTexturePackKind;

/** Plus grand côté retenu pour les pages d'un pack : une image plus grande y est réduite. */
#define FT_TEXTURE_PACK_MAX_SIZE 4096

/**
 * @brief Empreinte d'une page de texture : FNV-1a 32 bits sur ses mots de 32 bits petit-boutistes,
 *        la page complétée de zéros jusqu'à 64 Ko (même calcul que tools/dump_textures.py).
 * @param page Premier octet de la page.
 * @param available Octets lisibles de la page (au plus 65 536).
 * @return Empreinte.
 */
uint32_t ft_render_texture_pack_hash(const uint8_t *page, size_t available);

/**
 * @brief Nombre de packs : les sous-dossiers de packs\, lus au premier appel et triés par nom.
 * @return Le nombre.
 */
int ft_render_texture_pack_count(void);

/**
 * @brief Nom d'un pack (celui de son dossier).
 * @param index Rang du pack, de 0 à ft_render_texture_pack_count() - 1.
 * @return Le nom, ou "" hors des bornes.
 */
const char *ft_render_texture_pack_name(int index);

/**
 * @brief Rang d'un pack d'après son nom (sans tenir compte des majuscules).
 * @param name Nom du dossier du pack.
 * @return Son rang, ou -1 s'il n'existe pas.
 */
int ft_render_texture_pack_find(const char *name);

/**
 * @brief Pack en service : celui de fun_tracks_recomp.ini au premier appel (aucun s'il n'existe plus ;
 *        aucun sous le harnais, dont les réglages sont détachés du fichier, sauf commande « option »).
 * @return Son rang, ou -1 sans pack.
 */
int ft_render_texture_pack_selected(void);

/**
 * @brief Change de pack et l'écrit dans fun_tracks_recomp.ini ; les images gardées sont oubliées.
 * @param index Rang du pack, ou -1 pour aucun.
 */
void ft_render_texture_pack_select(int index);

/**
 * @brief Numéro du choix : il change à chaque changement de pack, pour que les moteurs refassent leurs
 *        pages.
 * @return Le numéro.
 */
unsigned ft_render_texture_pack_serial(void);

/**
 * @brief Côté des pages d'une sorte dans le pack en service : celui de sa plus grande image, borné par
 *        FT_TEXTURE_PACK_MAX_SIZE.
 * @param kind Un FtTexturePackKind.
 * @return Le côté en pixels, 0 si le pack n'a aucune page de cette sorte (ou sans pack).
 */
int ft_render_texture_pack_page_size(int kind);

/**
 * @brief Dit si le pack en service a une image pour une page.
 * @param kind Un FtTexturePackKind.
 * @param hash Empreinte de la page d'origine (ft_render_texture_pack_hash).
 * @return Non nul si l'image est là.
 */
int ft_render_texture_pack_has(int kind, uint32_t hash);

/**
 * @brief Image du pack qui remplace une page. Les dernières images décodées sont gardées (128 Mio au
 *        plus, la moins récemment servie part la première) : le jeu libère puis recharge les mêmes pages
 *        d'un écran à l'autre (menus, course), et une grande image coûte une dizaine de millisecondes à
 *        lire et décoder.
 * @param kind Un FtTexturePackKind.
 * @param hash Empreinte de la page d'origine.
 * @param size Reçoit le côté de l'image en pixels.
 * @param has_alpha Reçoit 1 si l'image a des pixels transparents (sa transparence remplace alors celle de
 *        la page d'origine), 0 sinon.
 * @return Pixels RGBA 8 bits sRGB ligne après ligne, gardés par le pack et valides jusqu'au prochain
 *         appel ; NULL si le pack n'a pas cette page ou que son image est illisible.
 */
const uint8_t *ft_render_texture_pack_load(int kind, uint32_t hash, int *size, int *has_alpha);

/** @brief Oublie les images décodées gardées par ft_render_texture_pack_load (moteur 3D arrêté). */
void ft_render_texture_pack_release_images(void);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_TEXTURE_PACK_H */
