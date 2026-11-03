/**
 * @file ft_render_primitives.h
 * @brief Commandes de tracé du jeu, telles que le rastériseur d'origine les lit.
 *
 * Origine : FUN_WIN.EXE, distributeur de commandes du rastériseur (`ft_raster_dispatch_commands`,
 * table de 23 types, bloc 0x0044F1A0-0x00450048) et ses noyaux : type 17 à 0x00452930, type 18 à
 * 0x00450090, types 15 (bloc 0x00450090-0x004510B1) et 2 (bloc 0x00452930-0x0045390C), types 0,
 * 7 et 19 (bloc 0x00454678-0x00455BDA), type 20 à 0x00451820 (préparation) et 0x0045390C
 * (balayage), copie des sprites à 0x00465CE5. Producteurs : world_scene.c (décor, voitures),
 * render_race_hud_status.c (interface de course).
 *
 * Tout se passe en couleurs de palette (un octet par pixel). Trois sortes de données servent :
 * - une page de texture : 256 × 256 octets, alignée sur 64 Ko ; le texel (u, v) est à
 *   page + v × 256 + u ;
 * - une table de 64 Ko, alignée sur 64 Ko, lue à table + ligne × 256 + colonne. La table
 *   d'ombrage de la liste (FtRenderCommandList::shade_table) donne une couleur à partir d'une
 *   couleur et d'un niveau ; une table de mélange donne la couleur écrite à partir de la couleur
 *   de la texture (ligne) et de la couleur déjà à l'écran (colonne), ce qui fait la translucidité
 *   et la transparence ; une ligne de table de teinte remplace la couleur à l'écran par une autre
 *   (ombres) ;
 * - des coordonnées d'écran en virgule fixe à 8 bits de fraction (pixel = valeur >> 8).
 *
 * Mesure sur le harnais (2026-10-25) : les types 0, 2, 7, 15, 17, 18, 19 et 20 sont émis partout ; le
 * type 13 l'est par la pluie de Moosejaw Falls (2026-11-03). Les types 1, 11, 12 et 16 existent dans la
 * table, tracés comme l'original, sans que le jeu ne les ait encore émis. Les enregistrements des
 * types 1, 11, 12, 13 et 16 sont faits de mots de 32 bits, en 32 comme en 64 bits.
 */
#ifndef FT_RENDER_PRIMITIVES_H
#define FT_RENDER_PRIMITIVES_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Type d'une commande : premier mot de chaque enregistrement. */
typedef enum FtRenderCommandType {
    FT_RENDER_COMMAND_FILL = 0,                 /**< Remplit le rectangle de découpe. */
    FT_RENDER_COMMAND_SHADE_PIXEL = 1,          /**< Un pixel d'une couleur de la table d'ombrage. */
    FT_RENDER_COMMAND_TINT_PIXEL = 2,           /**< Teinte un pixel. */
    FT_RENDER_COMMAND_SPRITE_QUAD = 7,          /**< Sprite tourné : deux triangles translucides. */
    FT_RENDER_COMMAND_FLAT_LINE = 11,           /**< Trait d'une couleur. */
    FT_RENDER_COMMAND_SHADED_LINE = 12,         /**< Trait dégradé dans une ligne de la table d'ombrage. */
    FT_RENDER_COMMAND_BLENDED_LINE = 13,        /**< Trait translucide dégradé (gouttes de pluie). */
    FT_RENDER_COMMAND_FLAT_TRIANGLE = 15,       /**< Triangle d'une couleur. */
    FT_RENDER_COMMAND_SHADED_TRIANGLE = 16,     /**< Triangle dégradé (ombrage de Gouraud). */
    FT_RENDER_COMMAND_TEXTURED_TRIANGLE = 17,   /**< Triangle texturé opaque, sans perspective. */
    FT_RENDER_COMMAND_BLENDED_TRIANGLE = 18,    /**< Triangle texturé translucide, sans perspective. */
    FT_RENDER_COMMAND_TINT_TRIANGLE = 19,       /**< Triangle qui teinte l'écran (ombre). */
    FT_RENDER_COMMAND_PERSPECTIVE_TRIANGLE = 20, /**< Triangle texturé avec perspective. */
    FT_RENDER_COMMAND_BLENDED_PERSPECTIVE_TRIANGLE = 21, /**< Le même, translucide. */
    FT_RENDER_COMMAND_MASKED_TEXTURED_TRIANGLE = 22 /**< Type 17, coordonnées de texture sur 14 bits. */
} FtRenderCommandType;

/** Sommet à l'écran, en virgule fixe 8 bits (pixel = valeur >> 8). */
typedef struct FtRenderScreenVertex {
    int32_t x_fixed8; /**< Abscisse. */
    int32_t y_fixed8; /**< Ordonnée. */
} FtRenderScreenVertex;

/**
 * Coordonnées de texture des trois sommets d'un triangle, dans l'ordre des sommets.
 * La partie entière (texel de 0 à 255) est lue par les noyaux de balayage ; la largeur de la
 * partie décimale reste à confirmer par mesure (sous-étape 7.3).
 */
typedef struct FtRenderTextureCoordinates {
    int32_t u0; /**< Colonne du sommet 0 dans la page. */
    int32_t v0; /**< Ligne du sommet 0 dans la page. */
    int32_t u1; /**< Colonne du sommet 1. */
    int32_t v1; /**< Ligne du sommet 1. */
    int32_t u2; /**< Colonne du sommet 2. */
    int32_t v2; /**< Ligne du sommet 2. */
} FtRenderTextureCoordinates;

/**
 * Type 0 : remplit tout le rectangle de découpe de la liste avec
 * shade_table[shade_row × 256 + (shade_column_fixed8 >> 8)].
 * Origine : `ft_raster_command_0`. Émis une fois par course (fond). Les octets 2 et 3 de
 * shade_column_fixed8 s'ajoutent aussi à l'adresse (nuls dans le jeu).
 */
typedef struct FtRenderCommandFill {
    uint32_t type;                /**< FT_RENDER_COMMAND_FILL. */
    uint32_t shade_row;           /**< Octet bas : ligne de la table d'ombrage. */
    uint32_t shade_column_fixed8; /**< Octet 1 (valeur >> 8) : colonne de la table d'ombrage. */
} FtRenderCommandFill;

/**
 * Type 2 : teinte un pixel ; l'écran prend tint_table[tint_row × 256 + couleur à l'écran].
 * Rien n'est tracé hors du rectangle de découpe. Origine : `ft_raster_command_2`.
 */
typedef struct FtRenderCommandTintPixel {
    uint32_t type;               /**< FT_RENDER_COMMAND_TINT_PIXEL. */
    FtRenderScreenVertex point;  /**< Pixel teinté. */
    uint32_t tint_row;           /**< Octet bas : ligne de la table de teinte. */
    const uint8_t *tint_table;   /**< Table de teinte (64 Ko, alignée sur 64 Ko). */
} FtRenderCommandTintPixel;

/**
 * Type 1 : un pixel de couleur shade_table[octet bas de shade_row × 256 + octet 1 de shade_column]
 * (table de la liste). Rien n'est tracé hors du rectangle de découpe. Origine : `ft_raster_command_1`.
 */
typedef struct FtRenderCommandShadePixel {
    uint32_t type;              /**< FT_RENDER_COMMAND_SHADE_PIXEL. */
    FtRenderScreenVertex point; /**< Pixel tracé. */
    uint32_t unused;            /**< Non lu par le noyau. */
    uint32_t shade_row;         /**< Octet bas : ligne de la table d'ombrage. */
    uint32_t shade_column;      /**< Octet 1 : colonne de la table d'ombrage (0 dans le jeu). */
} FtRenderCommandShadePixel;

/** Extrémité d'un trait (types 11, 12 et 13). */
typedef struct FtRenderLineEnd {
    FtRenderScreenVertex position; /**< Extrémité à l'écran. */
    uint32_t unused;               /**< Non lu par le noyau (profondeur laissée par l'émetteur). */
} FtRenderLineEnd;

/**
 * Types 11, 12 et 13 : trait d'une extrémité à l'autre, tracé par tranches (un pas sur l'axe court
 * pour plusieurs pixels sur l'axe long), découpé au rectangle de la liste. Le niveau d'ombre va
 * de shade_start à shade_end (octet 1 : niveau). Chaque pixel prend :
 * - type 11 : shade_table[octet bas de value × 256 + octet 1 de shade_start] (une couleur) ;
 * - type 12 : shade_table[octet bas de value × 256 + niveau] ;
 * - type 13 : table_de_mélange[niveau × 256 + couleur à l'écran], la table étant désignée par value
 *   (32 bits d'adresse, alignée sur 64 Ko : la table SHD du circuit pour la pluie).
 * Origine : `ft_raster_command_11`, `ft_raster_command_12`, `ft_raster_command_13`.
 */
typedef struct FtRenderCommandLine {
    uint32_t type;           /**< FT_RENDER_COMMAND_FLAT_LINE, _SHADED_LINE ou _BLENDED_LINE. */
    FtRenderLineEnd ends[2]; /**< Les deux extrémités, dans n'importe quel ordre. */
    uint32_t value;          /**< Ligne de la table d'ombrage (11, 12) ou table de mélange (13). */
    int32_t shade_start;     /**< Ombre à la première extrémité. */
    int32_t shade_end;       /**< Ombre à la seconde. */
} FtRenderCommandLine;

/** Sommet d'un triangle dégradé (type 16). */
typedef struct FtRenderShadedVertex {
    FtRenderScreenVertex position; /**< Sommet à l'écran. */
    uint32_t unused;               /**< Non lu par le noyau. */
    int32_t shade;                 /**< Ombre : octet 1, niveau ; octet bas, fraction. */
} FtRenderShadedVertex;

/**
 * Type 16 : triangle dégradé ; chaque pixel prend shade_table[octet bas de shade_row × 256 +
 * niveau interpolé]. Les sommets sont ramenés à ±16 000 pixels ; rien n'est tracé si le triangle
 * fait plus de 15 000 lignes. Origine : `ft_raster_command_16`. Le jeu le fait émettre avec des
 * ombres nulles (une couleur unie).
 */
typedef struct FtRenderCommandShadedTriangle {
    uint32_t type;                    /**< FT_RENDER_COMMAND_SHADED_TRIANGLE. */
    FtRenderShadedVertex vertices[3]; /**< Les trois sommets, dans n'importe quel ordre. */
    uint32_t shade_row;               /**< Octet bas : ligne de la table d'ombrage. */
} FtRenderCommandShadedTriangle;

/** Sommet d'un triangle d'une couleur (type 15). */
typedef struct FtRenderFlatVertex {
    FtRenderScreenVertex position; /**< Sommet à l'écran. */
    int32_t unused;                /**< Non lu par le noyau (0 dans le jeu). */
} FtRenderFlatVertex;

/**
 * Type 15 : triangle d'une couleur, shade_table[shade_row × 256 + octet 1 de shade_column].
 * Origine : `ft_raster_command_15`. Émis par la jauge de vitesse de l'interface (couleur 215).
 */
typedef struct FtRenderCommandFlatTriangle {
    uint32_t type;                 /**< FT_RENDER_COMMAND_FLAT_TRIANGLE. */
    FtRenderFlatVertex vertices[3]; /**< Les trois sommets, dans n'importe quel ordre. */
    uint32_t shade_row;            /**< Octet bas : ligne de la table d'ombrage (la couleur). */
    uint32_t shade_column;         /**< Octet 1 : colonne de la table d'ombrage (le niveau). */
} FtRenderCommandFlatTriangle;

/**
 * Type 17 : triangle texturé opaque ; texture appliquée linéairement à l'écran (sans
 * perspective), texel copié tel quel. Origine : 0x00452930. Le plus fréquent (décor en course).
 */
typedef struct FtRenderCommandTexturedTriangle {
    uint32_t type;                                /**< FT_RENDER_COMMAND_TEXTURED_TRIANGLE. */
    FtRenderScreenVertex vertices[3];             /**< Les trois sommets. */
    const FtRenderTextureCoordinates *texture_coordinates; /**< Coordonnées des sommets dans la page. */
    const uint8_t *texture_page;                  /**< Page de texture ; seuls les 16 bits hauts comptent. */
} FtRenderCommandTexturedTriangle;

/**
 * Type 18 : comme le type 17, mais l'écran prend
 * blend_table[texel × 256 + couleur à l'écran] (translucidité, transparence).
 * Origine : 0x00450090 (`ft_raster_draw_command_18`), balayage 0x004559F0.
 */
typedef struct FtRenderCommandBlendedTriangle {
    uint32_t type;                                /**< FT_RENDER_COMMAND_BLENDED_TRIANGLE. */
    FtRenderScreenVertex vertices[3];             /**< Les trois sommets. */
    const FtRenderTextureCoordinates *texture_coordinates; /**< Coordonnées des sommets dans la page. */
    const uint8_t *texture_page;                  /**< Page de texture. */
    const uint8_t *blend_table;                   /**< Table de mélange (64 Ko, alignée sur 64 Ko). */
} FtRenderCommandBlendedTriangle;

/**
 * Description d'un sprite posé dans le décor, lue par le type 7 (enregistrement pointé).
 * Les champs sont nommés d'après leur emploi par le noyau `ft_raster_draw_command_7`.
 */
typedef struct FtRenderSpriteQuadSource {
    int32_t half_delta_x;      /**< Demi-largeur, multipliée par la matrice de l'image. */
    int32_t half_delta_y;      /**< Demi-hauteur, multipliée par la matrice de l'image. */
    int32_t texture_left;      /**< Coordonnée u du bord gauche. */
    int32_t texture_top;       /**< Coordonnée v du bord haut. */
    int32_t texture_right;     /**< Coordonnée u du bord droit. */
    int32_t texture_bottom;    /**< Coordonnée v du bord bas. */
    const uint8_t *texture_page; /**< Page de texture des deux triangles. */
    const uint8_t *blend_table;  /**< Table de mélange des deux triangles. */
} FtRenderSpriteQuadSource;

/**
 * Type 7 : sprite tourné et mis à l'échelle ; le noyau en fait deux commandes de type 18.
 * Origine : `ft_raster_draw_command_7`.
 */
typedef struct FtRenderCommandSpriteQuad {
    uint32_t type;                          /**< FT_RENDER_COMMAND_SPRITE_QUAD. */
    const FtRenderSpriteQuadSource *source; /**< Taille, coordonnées de texture et tables. */
    const int32_t *matrix;                  /**< Matrice 2 × 2 en virgule fixe 16 bits (produit >> 16). */
    int32_t center_x_fixed8;                /**< Centre à l'écran, abscisse. */
    int32_t center_y_fixed8;                /**< Centre à l'écran, ordonnée. */
} FtRenderCommandSpriteQuad;

/**
 * Type 19 : triangle qui teinte l'écran (ombre portée) : chaque pixel prend
 * tint_table[tint_row × 256 + couleur à l'écran]. Origine : `ft_raster_draw_command_19`.
 */
typedef struct FtRenderCommandTintTriangle {
    uint32_t type;                    /**< FT_RENDER_COMMAND_TINT_TRIANGLE. */
    FtRenderScreenVertex vertices[3]; /**< Les trois sommets. */
    uint32_t tint_row;                /**< Octet bas : ligne de la table de teinte. */
    const uint8_t *tint_table;        /**< Table de teinte (64 Ko, alignée sur 64 Ko). */
} FtRenderCommandTintTriangle;

/** Sommet d'un triangle avec perspective (type 20). */
typedef struct FtRenderPerspectiveVertex {
    int32_t x_fixed8; /**< Abscisse à l'écran. */
    int32_t y_fixed8; /**< Ordonnée à l'écran. */
    int32_t depth;    /**< Profondeur, qui corrige la texture en perspective. */
} FtRenderPerspectiveVertex;

/**
 * Type 20 : triangle texturé avec correction de perspective (recalculée par le coprocesseur
 * toutes les quelques colonnes). Opaque, ou translucide par une table de mélange selon le mot
 * de mode. Origine : 0x00451820 (préparation), 0x0045390C (balayage). Émis par les menus.
 */
typedef struct FtRenderCommandPerspectiveTriangle {
    uint32_t type;                           /**< FT_RENDER_COMMAND_PERSPECTIVE_TRIANGLE. */
    const uint8_t *texture_page;             /**< Page de texture. */
    FtRenderPerspectiveVertex vertices[3];   /**< Les trois sommets. */
    FtRenderTextureCoordinates texture_coordinates; /**< Coordonnées des sommets dans la page. */
} FtRenderCommandPerspectiveTriangle;

/**
 * Type 21 : comme le type 20, mais l'écran prend blend_table[texel × 256 + couleur à l'écran].
 * Origine : 0x00451820 (mot de mode 1), lignes 0x00454234.
 */
typedef struct FtRenderCommandBlendedPerspectiveTriangle {
    FtRenderCommandPerspectiveTriangle triangle; /**< Type, page, sommets et coordonnées. */
    const uint8_t *blend_table;                  /**< Table de mélange (64 Ko). */
} FtRenderCommandBlendedPerspectiveTriangle;

/**
 * Liste de commandes passée au distributeur (registre ESI) : commandes à tracer dans l'ordre,
 * du plus loin au plus proche (pas de tampon de profondeur).
 */
typedef struct FtRenderCommandList {
    const uint32_t *const *commands; /**< Adresses des commandes, terminées par 0. */
    uint8_t *framebuffer;            /**< Image 8 bits où tracer. */
    uint32_t reserved;               /**< Non lu par le distributeur. */
    const uint8_t *shade_table;      /**< Table d'ombrage (types 0 et 15). */
    int32_t clip_min_x;              /**< Rectangle de découpe, en pixels, bornes comprises. */
    int32_t clip_min_y;              /**< Haut du rectangle. */
    int32_t clip_max_x;              /**< Droite du rectangle. */
    int32_t clip_max_y;              /**< Bas du rectangle. */
} FtRenderCommandList;

/**
 * Sprite d'interface (ft_render_draw_software_resource : polices, compteurs, cadres) : copie
 * ligne à ligne d'un rectangle d'une page de texture ; chaque pixel prend
 * blend_table[texel × 256 + couleur à l'écran], la table active du moteur (transparence).
 * Avec une transformation (échelle, angle), le rectangle passe par le tracé de triangles
 * échantillonnés. Origine : 0x00465CE5, 0x004574A0.
 */
typedef struct FtRenderSpriteBlit {
    int32_t destination_x;       /**< Coin haut gauche à l'écran, en pixels. */
    int32_t destination_y;       /**< Coin haut gauche à l'écran, en pixels. */
    int32_t width;               /**< Largeur en pixels. */
    int32_t height;              /**< Hauteur en pixels. */
    const uint8_t *source;       /**< Premier texel ; une ligne de source fait 256 octets. */
    const uint8_t *blend_table;  /**< Table de mélange active. */
} FtRenderSpriteBlit;

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_PRIMITIVES_H */
