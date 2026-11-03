/**
 * @file ft_render_texture_pack.h
 * @brief Packs de textures : images qui remplacent celles des fichiers du jeu (docs/TEXTURE_PACKS_PLAN.md).
 *
 * Un pack est un sous-dossier de packs\ dans les données du jeu ; son nom est celui du dossier. Il reprend
 * les chemins des fichiers du jeu : une page d'un fichier de textures y est <chemin du fichier>\<rang de
 * la page sur deux chiffres>.png, par exemple CARS\Cars.tex\00.png pour la première page de CARS\Cars.tex
 * (PNG ou BMP ; majuscules indifférentes). Une page est acceptée à toute taille pourvu qu'elle soit
 * carrée, comme la page de 256 × 256 qu'elle remplace. Une page absente du pack, ou que le jeu a
 * réécrite depuis sa lecture (eau animée, cases du décor 3dfx), garde son image d'origine. Les fichiers
 * du jeu ne sont jamais modifiés ; tools/dump_textures.py extrait les pages d'origine sous les mêmes noms.
 *
 * Le lien entre une page en mémoire et son fichier est donné par le chargeur, au moment où il lit le
 * fichier (ft_render_texture_pack_note_file).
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

/** Sortes d'images d'un pack. */
typedef enum FtTexturePackKind {
    FT_TEXTURE_PACK_TEXTURES = 0,  /**< Pages des fichiers de textures 3D (.TEX). */
    FT_TEXTURE_PACK_INTERFACE = 1, /**< Images de l'interface (les autres fichiers). */
    FT_TEXTURE_PACK_KIND_COUNT
} FtTexturePackKind;

/** Plus grand côté retenu pour les pages d'un pack : une image plus grande y est réduite. */
#define FT_TEXTURE_PACK_MAX_SIZE 4096

/**
 * @brief Empreinte d'une page de texture : FNV-1a 32 bits sur ses mots de 32 bits petit-boutistes,
 *        la page complétée de zéros jusqu'à 64 Ko.
 * @param page Premier octet de la page.
 * @param available Octets lisibles de la page (au plus 65 536).
 * @return Empreinte.
 */
uint32_t ft_render_texture_pack_hash(const uint8_t *page, size_t available);

/**
 * @brief Note qu'une zone de mémoire vient d'un fichier du jeu, lu en entier depuis son début : ses pages
 *        de 64 Ko prennent le nom du fichier et leur rang. Le chargeur l'appelle juste après la lecture ;
 *        le contenu de chaque page à cet instant est gardé (son empreinte) pour reconnaître une page que le
 *        jeu réécrit ensuite.
 * @param game_path Chemin du jeu du fichier (CARS\Cars.tex).
 * @param data Premier octet lu, aligné sur 64 Ko.
 * @param size Octets lus.
 */
void ft_render_texture_pack_note_file(const char *game_path, const void *data, size_t size);

/**
 * @brief Image du pack en service pour une page en mémoire : celle de son fichier et de son rang, si la
 *        page n'a pas changé depuis la lecture du fichier.
 * @param page Premier octet de la page.
 * @return Rang de l'image dans le pack, ou -1 (page d'origine).
 */
int ft_render_texture_pack_page_image(const uint8_t *page);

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
 * @return Le côté en pixels, 0 si le pack n'a aucune image de cette sorte (ou sans pack).
 */
int ft_render_texture_pack_page_size(int kind);

/**
 * @brief Lit une image du pack. Les dernières images décodées sont gardées (128 Mio au plus, la moins
 *        récemment servie part la première) : le jeu libère puis recharge les mêmes pages d'un écran à
 *        l'autre (menus, course), et une grande image coûte une dizaine de millisecondes à lire et décoder.
 * @param image Rang de l'image (ft_render_texture_pack_page_image).
 * @param size Reçoit le côté de l'image en pixels.
 * @param has_alpha Reçoit 1 si l'image a des pixels transparents, 0 sinon.
 * @return Pixels RGBA 8 bits sRGB ligne après ligne, gardés par le pack et valides jusqu'au prochain
 *         appel ; NULL si l'image est illisible.
 */
const uint8_t *ft_render_texture_pack_load(int image, int *size, int *has_alpha);

/** @brief Oublie les images décodées gardées par ft_render_texture_pack_load (moteur 3D arrêté). */
void ft_render_texture_pack_release_images(void);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_TEXTURE_PACK_H */
