#ifndef FUNTRACKS_LFT_FONT_H
#define FUNTRACKS_LFT_FONT_H

#include "base_types.h"
/*
 * LFT font lifecycle, registration, loading, release, measuring, and text drawing.
 *
 * Probable original compilation unit: 0x004562B0-0x00456B62
 * Compiler profile: MSVC 4.2 /O2
 */

#define FT_LFT_FONT_SLOT_COUNT 30
#define FT_LFT_FONT_GLYPH_COUNT 224
#define FT_LFT_FONT_SLOT_SIZE 0x640u
#define FT_LFT_SPACE_CHARACTER 0x20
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
    FtAddress32 glyph_resources[FT_LFT_FONT_GLYPH_COUNT]; /**< +0x100 : images du rendu logiciel. */
    int16_t glyph_widths[FT_LFT_FONT_GLYPH_COUNT];      /**< +0x480 */
} FtLftFontSlot;

typedef char FtLftFontSlotSizeCheck[sizeof(FtLftFontSlot) == FT_LFT_FONT_SLOT_SIZE ? 1 : -1];

/** Image d'un glyphe remise au rendu logiciel (descripteur d'image de huit mots). */
typedef struct FtLftGlyphResourceDescriptor {
    int32_t ignored_word;           /**< Ignoré par le rendu ; laissé non initialisé. */
    int32_t width;
    int32_t height;
    int32_t reserved_0c;            /**< 0 */
    FtAddress32 pixels;
    int32_t pitch;                  /**< Octets d'une ligne : la largeur du glyphe. */
    int32_t handle_word_a;          /**< 0 ; recopié dans la poignée de ressource (mot +4). */
    int32_t handle_word_b;          /**< 0 ; recopié dans la poignée de ressource (mot +8). */
} FtLftGlyphResourceDescriptor;

/** En-tête d'un fichier de police LFT (« LFT », version 100). */
#define FT_LFT_FILE_VERSION 100u
#define FT_LFT_FILE_HEADER_METRIC_OFFSET 6
#define FT_LFT_FILE_DEFAULT_WIDTH_OFFSET 8
#define FT_LFT_FILE_HEIGHT_OFFSET 10
#define FT_LFT_FILE_GLYPH_OFFSETS_OFFSET 0x0C   /**< int32 par glyphe : décalage des pixels ou -1. */
#define FT_LFT_FILE_GLYPH_WIDTHS_OFFSET 0x68C   /**< uint16 par glyphe. */
#define FT_LFT_FILE_PIXELS_OFFSET 0x84C


/** 1 une fois ft_render_initialize_lft_font_system appelée. Origine : 0x004BA6BC. */
extern int32_t g_render_font_is_initialized;
extern int32_t g_FtLftFontRegistryHandle50E680;
extern int32_t g_FtLftFontSlotLoadedByOffset5C80B0;
extern FtAddress32 g_FtLftFontCleanupName5C5460;
extern FtCodePtr32 g_FtLftFontCleanupCallback5C5464;
extern int32_t g_FtLftFontCleanupContext5C5468;
extern int32_t g_diag_last_diagnostic_line;
extern const double g_lft_font_metric_scale;
extern const double g_lft_font_fixed_point_to_integer_scale;

extern int32_t ft_platform_acquire_registered_memory_resource_handle(void);
extern int32_t ft_platform_register_lft_font_cleanup_resource_flag10000(uint32_t owner);
extern int32_t ft_platform_deactivate_registered_memory_resources_by_owner(uint32_t owner);
extern int32_t ft_render_software_renderer_dispatch20(uint32_t a0, uint32_t a1);
extern FtAddress32 ft_file_load_file_into_tracked_allocation(const char *file_name);
extern int32_t ft_platform_release_tracked_allocation(uint32_t arena_index, FtAddress32 allocation);
extern int32_t ft_render_software_renderer_dispatch1c(uint32_t resource, int32_t *position, void *transform);

int32_t ft_render_shutdown_lft_font_system(void);
int32_t ft_render_register_lft_font_data(FtAddress32 font_data, int32_t option);
int32_t ft_render_release_lft_font(int32_t font_index);
int32_t ft_render_initialize_lft_font_system(void);
int32_t ft_render_load_lft_font(const char *file_name, int32_t option);
long ft_render_measure_lft_text_width(const char *text, long font_slot);
int32_t ft_render_lft_text(
    const char *text,
    int32_t font_slot,
    int32_t x,
    int32_t y);

#endif /* FUNTRACKS_LFT_FONT_H */
