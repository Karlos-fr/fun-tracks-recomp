/**
 * @file lft_font.h
 * @brief Polices LFT : chargement, mesure et tracé du texte.
 */
#ifndef FUNTRACKS_LFT_FONT_H
#define FUNTRACKS_LFT_FONT_H

#include "game/base_types.h"
#include "platform/engine/memory_resource_management.h"
#include "platform/engine/file_utility.h"
#include "render/software/graphics_dispatch.h"
#include "game/ui/lft_file.h"

#define FT_LFT_FONT_SLOT_COUNT 30
#define FT_LFT_FONT_GLYPH_COUNT 224
#define FT_LFT_FONT_SLOT_SIZE 1600u
#define FT_LFT_SPACE_CHARACTER ' '
#define FT_LFT_FONT_ALREADY_INITIALIZED 1010
#define FT_LFT_FONT_NOT_INITIALIZED 1020

/**
 * Une police LFT chargée, enregistrement d'origine de 0x640 octets (30 emplacements à partir de
 * 0x005C80B0, tableau défini côté jeu). Les glyphes couvrent les caractères 0x20 à 0xFF.
 */
typedef struct FtLftFontSlot {
    int32_t is_loaded;
    int32_t horizontal_alignment;   /**< 0 à gauche de x, 1 centré sur x, 2 à droite de x. */
    int32_t is_drawing_disabled;    /**< Non nul : mesure et tracé renvoient 2 sans rien faire. */
    int32_t use_variable_widths;    /**< 1 : chaque glyphe avance de sa largeur, sinon de la largeur par défaut. */
    int32_t glyph_spacing;          /**< Espace ajouté après chaque glyphe (1 par défaut). */
    int32_t unread_flag;            /**< Mis à 1 à l'initialisation ; aucune routine ne le lit. */
    uint16_t header_metric;         /**< Mot +6 de l'en-tête du fichier ; jamais relu ici. */
    int16_t default_glyph_width;    /**< Mot +8 de l'en-tête : largeur fixe et largeur de l'espace. */
    uint16_t glyph_height;          /**< Mot +10 de l'en-tête. */
    uint8_t glyph_active[FT_LFT_FONT_GLYPH_COUNT];      /**< +0x1E : 1 si le glyphe existe. */
    uint8_t padding[2];
    FtSoftwareRendererResourceHandle *glyph_resources[FT_LFT_FONT_GLYPH_COUNT]; /**< +0x100 : images du rendu logiciel. */
    int16_t glyph_widths[FT_LFT_FONT_GLYPH_COUNT];      /**< +0x480 */
} FtLftFontSlot;

FT_LAYOUT32_CHECK(FtLftFontSlotSizeCheck, sizeof(FtLftFontSlot) == FT_LFT_FONT_SLOT_SIZE);





/**
 * @brief Libère les polices LFT.
 * @return 1, ou 1020 si rien n'était démarré.
 */
int32_t ft_render_shutdown_lft_font_system(void);
/**
 * @brief Enregistre une police LFT en mémoire et crée les images de ses caractères.
 * @param font_data Contenu du fichier LFT.
 * @param font_size Taille du contenu, en octets.
 * @param option Option de l'original, ignorée.
 * @return La place de la police, ou -1.
 */
int32_t ft_render_register_lft_font_data(const uint8_t *font_data, size_t font_size, int32_t option);
/**
 * @brief Libère les images des caractères d'une police.
 * @param font_index Place de la police.
 * @return 1.
 */
int32_t ft_render_release_lft_font(int32_t font_index);
/**
 * @brief Démarre les polices LFT et vide les 30 places.
 * @return 1, ou 1010 si elles étaient déjà démarrées.
 */
int32_t ft_render_initialize_lft_font_system(void);
/**
 * @brief Charge un fichier LFT et l'enregistre.
 * @param file_name Chemin du jeu du fichier.
 * @param option Option transmise à ft_render_register_lft_font_data (ignorée).
 * @return La place de la police, ou -1.
 */
int32_t ft_render_load_lft_font(const char *file_name, int32_t option);
/**
 * @brief Largeur affichée d'un texte dans une police.
 * @param text Texte (codage des polices du jeu).
 * @param font_slot Place de la police.
 * @return La largeur, en pixels.
 */
int32_t ft_render_measure_lft_text_width(const char *text, int32_t font_slot);
/**
 * @brief Trace un texte dans une police.
 * @param text Texte (codage des polices du jeu).
 * @param font_slot Place de la police.
 * @param x Abscisse, en pixels.
 * @param y Ordonnée, en pixels.
 * @return 1, 2 pour un champ désactivé, 1040 pour une place invalide.
 */
int32_t ft_render_lft_text(
    const char *text,
    int32_t font_slot,
    int32_t x,
    int32_t y);

#endif /* FUNTRACKS_LFT_FONT_H */
