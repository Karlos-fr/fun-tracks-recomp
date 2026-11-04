/**
 * @file ft_render_texture_pack.h
 * @brief Packs de textures : images qui remplacent celles des fichiers du jeu (docs/TEXTURE_PACKS_PLAN.md).
 *
 * Un pack est un sous-dossier de packs\ dans les données du jeu ; son nom est celui du dossier. Il reprend
 * les chemins des fichiers du jeu : une page d'un fichier de textures y est <chemin du fichier>\<rang de
 * la page sur deux chiffres>.png, par exemple CARS\Cars.tex\00.png pour la première page de CARS\Cars.tex
 * (PNG ou BMP ; majuscules indifférentes). Une page est acceptée à toute taille pourvu qu'elle soit
 * carrée, comme la page de 256 × 256 qu'elle remplace. Une page peut aussi être donnée texture par
 * texture : <chemin du fichier>\<rang de la page>\<x>_<y>_<largeur>_<hauteur>.png pour le rectangle de la
 * page qu'occupe la texture (LEVELS\Canada\CANADA.TEX\05\0_128_64_64.png), à toute taille aux proportions
 * du rectangle. Une page ou une texture absente du pack, ou que le jeu a réécrite depuis sa lecture (eau
 * animée), garde son image d'origine. Une texture que le jeu recopie d'un autre fichier (case du décor 3dfx,
 * lue dans le .TFX du circuit) prend le nom de son rectangle dans ce fichier, lu comme une suite de pages
 * de 256 pixels de large (LEVELS\Canada\CANADA.TFX\00\64_0_64_64.png). Les fichiers du jeu ne sont jamais modifiés ;
 * tools/dump_textures.py extrait les pages d'origine sous les mêmes noms.
 *
 * Le lien entre une page en mémoire et son fichier est donné par le chargeur, au moment où il lit le
 * fichier (ft_render_texture_pack_note_file).
 *
 * Interface : un bloc d'une planche d'un fichier .pic (un rectangle que le jeu y découpe) est
 * <chemin du fichier>\<x>_<y>_<largeur>_<hauteur>.png (h_pan1.pic\0_72_157_130.png : le cadran
 * du compteur) ; la planche entière, <chemin du fichier>.png (h_pan1.pic.png), sert aux blocs qui n'ont
 * pas leur image. Une lettre
 * d'une police .LFT est <chemin de la police>\<code du caractère en 4 chiffres hexadécimaux>.png
 * (fonts\small.LFT\0041.png pour « A ») ; toute taille aux proportions de l'original. Le chargeur
 * annonce chaque image lue (ft_render_texture_pack_note_picture, ft_render_texture_pack_note_image) ;
 * quand le registre d'images du jeu en copie un rectangle dans ses pages, il note d'où il vient
 * (ft_render_texture_pack_note_copy) ; le tracé de l'interface retrouve ainsi l'image du pack de chaque
 * sprite (ft_render_texture_pack_region).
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
 *        une copie du contenu à cet instant est gardée pour reconnaître une page ou une texture que le jeu
 *        réécrit ensuite.
 * @param game_path Chemin du jeu du fichier (CARS\Cars.tex).
 * @param data Premier octet lu, aligné sur 64 Ko.
 * @param size Octets lus.
 */
void ft_render_texture_pack_note_file(const char *game_path, const void *data, size_t size);

/**
 * @brief Note qu'un rectangle d'une page de textures vient d'être recopié d'un autre fichier du jeu (case du
 *        décor 3dfx lue dans le .TFX du circuit) : il prend l'image de son rectangle dans ce fichier, tant que
 *        son contenu ne change pas.
 * @param destination Coin haut gauche du rectangle dans la page (lignes de 256 octets).
 * @param width Largeur.
 * @param height Hauteur.
 * @param game_path Chemin du jeu du fichier d'où il vient.
 * @param source_offset Place de son coin haut gauche dans ce fichier (lignes de 256 octets).
 */
void ft_render_texture_pack_note_page_rect(const uint8_t *destination, int width, int height, const char *game_path,
                                           size_t source_offset);

/** Textures d'une page, au plus (ft_render_texture_pack_page_blocks). */
#define FT_TEXTURE_PACK_MAX_PAGE_BLOCKS 64

/** Image du pack d'un rectangle d'une page de textures. */
typedef struct FtTexturePackBlock {
    int image;  /**< Rang de l'image dans le pack. */
    int x;      /**< Rectangle dans la page de 256 × 256. */
    int y;
    int width;
    int height;
} FtTexturePackBlock;

/**
 * @brief Images du pack en service pour une page en mémoire : celle de la page entière (un rectangle de
 *        256 × 256), ou celles de ses textures, si leur contenu n'a pas changé depuis la lecture du fichier.
 * @param page Premier octet de la page.
 * @param blocks Reçoit les images et leurs rectangles.
 * @param max Places de blocks.
 * @return Nombre d'images (0 : page d'origine).
 */
int ft_render_texture_pack_page_blocks(const uint8_t *page, FtTexturePackBlock *blocks, int max);

/**
 * @brief Annonce une planche d'un fichier .pic, lue en mémoire : sa largeur et sa hauteur sont lues dans
 *        l'en-tête du fichier (octets 6 et 8), ses pixels sont ceux qui suivent l'en-tête de 846 octets.
 * @param game_path Chemin du jeu du fichier.
 * @param pixels Premier pixel de la planche en mémoire (lignes de sa largeur).
 */
void ft_render_texture_pack_note_picture(const char *game_path, const void *pixels);

/**
 * @brief Annonce une image lue en mémoire et le nom qu'elle a dans un pack (sans .png).
 * @param pack_path Chemin de l'image dans un pack (fonts\small.LFT\0041).
 * @param pixels Premier pixel.
 * @param pitch Octets d'une ligne.
 * @param width Largeur.
 * @param height Hauteur.
 */
void ft_render_texture_pack_note_image(const char *pack_path, const void *pixels, int pitch, int width, int height);

/**
 * @brief Oublie une image annoncée (sa mémoire va être libérée).
 * @param pixels Premier pixel de l'image, tel qu'annoncé.
 */
void ft_render_texture_pack_forget_image(const void *pixels);

/**
 * @brief Note une copie d'un rectangle dans une page d'images du registre : si le rectangle vient d'une
 *        image annoncée (et inchangée), la place de la page prend son nom et sa position dans l'image.
 * @param source Premier pixel copié.
 * @param source_pitch Octets d'une ligne de la source.
 * @param width Largeur.
 * @param height Hauteur.
 * @param destination Place dans la page (lignes de 256 octets).
 */
void ft_render_texture_pack_note_copy(const uint8_t *source, int source_pitch, int width, int height,
                                      const uint8_t *destination);

/**
 * @brief Oublie la copie notée à une place d'une page (place libérée par le registre).
 * @param destination Place dans la page, telle que notée.
 */
void ft_render_texture_pack_forget_copy(const uint8_t *destination);

/** Origine d'un pixel d'une page d'images du registre (ft_render_texture_pack_region). */
typedef struct FtTexturePackRegion {
    int image;         /**< Rang de l'image du pack. */
    int column;        /**< Colonne de la page du coin haut gauche de la copie. */
    int row;           /**< Ligne de la page de ce coin. */
    int width;         /**< Taille de la copie. */
    int height;
    int image_x;       /**< Place de ce coin dans l'image d'origine. */
    int image_y;
    int image_width;   /**< Taille de l'image d'origine. */
    int image_height;
} FtTexturePackRegion;

/**
 * @brief Image du pack d'un pixel d'une page d'images du registre.
 * @param page Premier octet de la page (aligné sur 64 Ko).
 * @param column Colonne du pixel.
 * @param row Ligne du pixel.
 * @param region Reçoit la copie qui le contient et son image.
 * @return Non nul si le pixel vient d'une image annoncée que le pack remplace.
 */
int ft_render_texture_pack_region(const uint8_t *page, int column, int row, FtTexturePackRegion *region);

/**
 * @brief Image du pack d'un rectangle d'une image annoncée (planche .pic lue en mémoire, inchangée) : celle
 *        du bloc, sinon la planche entière.
 * @param pixels Premier pixel du rectangle, dans l'image annoncée.
 * @param width Largeur.
 * @param height Hauteur.
 * @param region Reçoit l'image et la place du rectangle dans l'image d'origine (column et row nuls).
 * @return Non nul si le pack a une image pour ce rectangle.
 */
int ft_render_texture_pack_picture_region(const void *pixels, int width, int height, FtTexturePackRegion *region);

/**
 * @brief Rang de l'image du pack en service qui a un chemin.
 * @param pack_path Chemin dans un pack, sans .png (MenuBkg.dat\capsule), majuscules indifférentes.
 * @return Son rang, ou -1 (aucune, ou sans pack).
 */
int ft_render_texture_pack_image(const char *pack_path);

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
 * @brief Côté des pages d'une sorte dans le pack en service : celui de sa plus grande image (pour une
 *        texture d'une page, celui de la page à l'échelle de cette image), borné par
 *        FT_TEXTURE_PACK_MAX_SIZE.
 * @param kind Un FtTexturePackKind.
 * @return Le côté en pixels, 0 si le pack n'a aucune image de cette sorte (ou sans pack).
 */
int ft_render_texture_pack_page_size(int kind);

/**
 * @brief Lit une image du pack. Les dernières images décodées sont gardées (128 Mio au plus, la moins
 *        récemment servie part la première) : le jeu libère puis recharge les mêmes pages d'un écran à
 *        l'autre (menus, course), et une grande image coûte une dizaine de millisecondes à lire et décoder.
 * @param image Rang de l'image (ft_render_texture_pack_page_blocks, ft_render_texture_pack_region).
 * @param width Reçoit la largeur de l'image en pixels.
 * @param height Reçoit sa hauteur.
 * @param has_alpha Reçoit 1 si l'image a des pixels transparents, 0 sinon.
 * @return Pixels RGBA 8 bits sRGB ligne après ligne, gardés par le pack et valides jusqu'au prochain
 *         appel ; NULL si l'image est illisible.
 */
const uint8_t *ft_render_texture_pack_load(int image, int *width, int *height, int *has_alpha);

/**
 * @brief Décode d'un coup des images du pack, en parallèle sur les cœurs du processeur, et les garde pour
 *        ft_render_texture_pack_load (les textures d'une page : une image PNG de 1024 × 1024 coûte une
 *        trentaine de millisecondes à décoder). Les images déjà gardées ne sont pas relues.
 * @param images Rangs des images (64 au plus sont décodées).
 * @param count Nombre de rangs.
 */
void ft_render_texture_pack_preload(const int *images, int count);

/**
 * @brief Empreinte d'une image du pack : son chemin, la taille et la date de son fichier ; elle change quand
 *        l'image est remplacée (nom des pages du cache).
 * @param image Rang de l'image.
 * @return L'empreinte (0 sans image).
 */
uint64_t ft_render_texture_pack_image_stamp(int image);

/**
 * @brief Lit un fichier du cache du pack en service (packs\<nom>\.cache\<name>) : pages déjà
 *        assemblées et compressées, que le moteur relit au lieu de décoder leurs images.
 * @param name Nom du fichier.
 * @param size Reçoit sa taille.
 * @return Son contenu (ft_render_texture_pack_free_cache), ou NULL s'il n'existe pas.
 */
void *ft_render_texture_pack_read_cache(const char *name, size_t *size);

/**
 * @brief Libère un contenu lu par ft_render_texture_pack_read_cache.
 * @param data Contenu, ou NULL.
 */
void ft_render_texture_pack_free_cache(void *data);

/**
 * @brief Écrit un fichier du cache du pack en service (dossier .cache créé au besoin ; ignoré par la
 *        liste des images du pack). Le supprimer ne perd rien : il est refait au besoin.
 * @param name Nom du fichier.
 * @param data Contenu.
 * @param size Taille.
 */
void ft_render_texture_pack_write_cache(const char *name, const void *data, size_t size);

/** @brief Oublie les images décodées gardées par ft_render_texture_pack_load (moteur 3D arrêté). */
void ft_render_texture_pack_release_images(void);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_TEXTURE_PACK_H */
