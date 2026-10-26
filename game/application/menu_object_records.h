#ifndef FUNTRACKS_MENU_OBJECT_RECORDS_H
#define FUNTRACKS_MENU_OBJECT_RECORDS_H
#include "game/base_types.h"
#include "render/software/sprite_descriptor.h"

/* Main menu objects (six language banks, built by 0x00404A40).
 *
 * Every bank is laid out as: caption elements, the menu item arrays with
 * their caption elements and value fields, 24 menu object records, the
 * 128-entry object pointer table (25 entries named by the existing bank
 * storage, then the rest of the table), as in the original .data.
 * The structures below follow the original base relocations (pointer
 * positions) and the readers 0x0040B6F0 (ft_app_render_main_menu_screen),
 * 0x004095F0 (ft_app_process_main_menu_input_and_state) and 0x00409F90:
 * - text element (24 bytes): text at +0x0E, x/y at +0x12/+0x14 and the
 *   system font index at +0x16; the item caption and option captions use it;
 * - value field (24 bytes): pointer at +0x04 into the serialized input
 *   configuration (text, or a key scan code byte when kind == 3), x/y at
 *   +0x08/+0x0A, font index at +0x0C, kind at +0x14;
 * - menu item (28 bytes): selected-index pointer at +0x00, minimum and
 *   maximum at +0x04/+0x08, captions at +0x0C, value field at +0x16.
 * Pointers at +0x0E and +0x16 are 2-byte aligned: the original packing
 * is 2. Item arrays with an odd item count are followed in the original
 * by 4 zero bytes (8-byte alignment of the next object). */
#pragma pack(push, 2)
/* Libellé d'une entrée : une image facultative (pixels nuls : aucune) puis un texte. Une entrée a
 * plusieurs libellés : [0] entrée choisie, [1] entrée non choisie, puis les mêmes paires pour
 * l'entrée désactivée et pour chaque valeur (ft_app_build_renderer_entry_resource). */
typedef struct FtMenuTextElement {
    const uint8_t *image_pixels;                        /* +0x00 premier pixel de l'image source (aucune dans le jeu) */
    int16_t image_x;                                    /* +0x04 */
    int16_t image_y;                                    /* +0x06 */
    int16_t image_width;                                /* +0x08 négatif : largeur de l'écran */
    int16_t image_height;                               /* +0x0A négatif : hauteur de l'écran */
    int16_t image_pitch;                                /* +0x0C octets d'une ligne de l'image source */
    const char *text;                                   /* +0x0E */
    int16_t x;                                          /* +0x12 */
    int16_t y;                                          /* +0x14 */
    int16_t font_index;                                 /* +0x16 */
} FtMenuTextElement;

/* Valeur modifiable d'une entrée (nom saisi ou touche affectée), dessinée après ses libellés. */
typedef struct FtMenuValueField {
    const FtMenuTextElement *editing_caption;           /* +0x00 dessiné pendant la saisie (aucun dans le jeu) */
    unsigned char *value;                               /* +0x04 texte, ou code de touche si kind vaut 3 */
    int16_t x;                                          /* +0x08 */
    int16_t y;                                          /* +0x0A */
    int16_t selected_font_index;                        /* +0x0C police quand l'entrée est choisie */
    int16_t font_index;                                 /* +0x0E police sinon */
    uint8_t max_length;                                 /* +0x10 taille du texte, zéro final compris (1 : touche, 4 : nom de 3 lettres) */
    char cursor_character;                              /* +0x11 ajouté au texte en saisie ('|') */
    int16_t cursor_blink_period;                        /* +0x12 en millisecondes ; 0 : curseur fixe */
    int16_t kind;                                       /* +0x14 1 : texte, 3 : touche */
    int16_t reserved_16;                                /* +0x16 0 dans toutes les pages */
} FtMenuValueField;

typedef struct FtMenuItem {
    int32_t *value;                                     /* +0x00 selected index */
    int32_t minimum;                                    /* +0x04 */
    int32_t maximum;                                    /* +0x08 */
    FtMenuTextElement *captions;                        /* +0x0C */
    /* +0x10 action à la validation : n > 0 appelle g_menu_transition_callbacks[n - 1] avec
     * action_argument ; -1 déplace le choix vers l'entrée précédente au lieu de la suivante. */
    int16_t action;
    int32_t action_argument;                            /* +0x12 (0 dans toutes les pages) */
    FtMenuValueField *value_field;                      /* +0x16 */
    uint16_t is_enabled;                                /* +0x1A 0 : entrée désactivée (libellés grisés), écrit par les bascules du menu */
} FtMenuItem;
#pragma pack(pop)

#if UINTPTR_MAX == 0xFFFFFFFFu
typedef char FtMenuTextElement_size_must_be_24[(sizeof(FtMenuTextElement) == 24) ? 1 : -1];
typedef char FtMenuValueField_size_must_be_24[(sizeof(FtMenuValueField) == 24) ? 1 : -1];
typedef char FtMenuItem_size_must_be_28[(sizeof(FtMenuItem) == 28) ? 1 : -1];
#endif

/* 24-byte menu object record: update routine (0x00409F90), input routine
 * (0x004095F0), byte lookup 0x0047DD68, item count, items, a word. */
typedef struct FtMenuObjectRecord {
    void (__cdecl *update)(void);                      /* +0x00 */
    int (__cdecl *process_input)(unsigned char input_code, signed char command); /* +0x04 */
    uint8_t *key_commands;                              /* +0x08 commande de chaque code de touche */
    int32_t item_count;                                 /* +0x0C */
    FtMenuItem *items;                                  /* +0x10 */
    int32_t selected_item;                              /* +0x14 */
} FtMenuObjectRecord;

/* Rappel d'une entrée validée (FtMenuItem.action) ou d'une transition à cible négative : code 6 à
 * la validation, 0xFA (-6) au retour. */
typedef void (__cdecl *FtMenuTransitionCallback)(int32_t argument, unsigned char code);

/* Transition entre pages : pour chaque profondeur de navigation, le choix requis plus un (0 : tout
 * choix convient) et la page atteinte (rang dans g_menu_screens ; négative : rappel -target - 1). */
typedef struct FtMenuTransitionStep {
    int16_t required_selection_plus_one;
    int16_t target;
} FtMenuTransitionStep;

typedef struct FtMenuTransition {
    FtMenuTransitionStep slot[16];
} FtMenuTransition;

/* Images préparées des libellés d'une entrée (ressources du moteur de rendu) : libellé de l'entrée,
 * puis valeur choisie ou libellé de saisie. */
typedef struct FtRendererResourcePair {
    FtSoftwareRendererResourceHandle *first;
    FtSoftwareRendererResourceHandle *second;
} FtRendererResourcePair;

/* État du moteur des pages (application/script_player_runtime.cpp). */
#ifdef __cplusplus
extern "C" {
#endif
extern FtRendererResourcePair g_menu_resource_pairs[50];  /* par entrée de la page active */
extern FtMenuObjectRecord *g_menu_root_page;            /* page d'ouverture */
extern FtMenuObjectRecord *g_menu_active_page;
extern FtMenuObjectRecord *g_menu_previous_page;        /* page quittée au dernier changement */
extern int32_t g_menu_previous_entry_index;              /* entrée choisie avant la dernière touche */
extern FtMenuObjectRecord *g_menu_entry_by_slot[16];    /* page de chaque profondeur */
extern FtMenuObjectRecord *g_menu_snapshot_entry_by_slot[16];
extern FtMenuObjectRecord *g_menu_snapshot_page;
extern FtMenuObjectRecord *g_menu_snapshot_previous_page;
extern FtMenuTransitionCallback *g_menu_transition_callbacks;
extern uint8_t *g_menu_assignable_keys;                  /* touches permises (non nul), ou aucune limite */
extern FtMenuObjectRecord **g_menu_screens;             /* pages de la langue courante, par rang */
extern FtMenuObjectRecord **g_menu_screens_by_language[6];
extern FtMenuTransition *g_menu_transitions;
extern int32_t *g_menu_font_table;                       /* polices, par rang de police des pages */
extern uint8_t *g_input_state_byte_table_base;           /* touche enfoncée, par code de touche */
extern uint8_t *g_menu_script_input_states;              /* commande de chaque touche, page active */
extern uint8_t g_menu_fallback_key_commands[256];        /* commandes d'une page qui n'en a pas */
extern void *g_menu_resource_pair_allocation;
extern FtMenuTransition g_render_default_transitions[25];
#ifdef __cplusplus
}
#endif

#endif
