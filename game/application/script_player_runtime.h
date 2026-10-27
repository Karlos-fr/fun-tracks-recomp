/**
 * @file script_player_runtime.h
 * @brief Lecteur de séquences des menus : lecture des blocs LI, commandes de rendu et état des menus.
 */
#ifndef FUNTRACKS_SCRIPT_PLAYER_RUNTIME_H
#define FUNTRACKS_SCRIPT_PLAYER_RUNTIME_H


#include "game/base_types.h"
#include "game/application/menu_object_records.h"
#include "render/software/resource_memory.h"
#include "game/application/multiplayer_sync.h"
#include "platform/engine/directinput_backend.h"
#include "game/renderer/configure_current_display_mode.h"
#include "platform/engine/directplay.h"
#include "game/audio/sound_runtime.h"
#include "platform/engine/memory_resource_management.h"
#include "render/software/lft_font.h"
#include "render/software/graphics_dispatch.h"
#include "render/software/sprite_descriptor.h"
#include "game/application/menu_network_session.h"
#include "game/renderer/software_render_command_stream.h"
#include <string.h>
#include <stdlib.h>

#undef FT_STDCALL
#define FT_STDCALL __stdcall

/* LI chunk tags ("li00".."li03", "lixx"). */
#define FT_LI_CHUNK_END 0x7878696Cu
#define FT_LI00_CHUNK 0x3030696Cu
#define FT_LI01_CHUNK 0x3130696Cu
#define FT_LI02_CHUNK 0x3230696Cu
#define FT_LI03_CHUNK 0x3330696Cu


/* Bloc LI du script (identifiant, taille, contenu) : lu par game/ui/li_chunk.h, jamais posé
 * comme une structure. */
typedef struct FtLiChunkHeader FtLiChunkHeader;

/* Enregistrement li00 : FtRenderCommandSourceRecord (renderer/software_render_command_stream.h). */
typedef FtRenderCommandSourceRecord FtLi00Record;

typedef struct FtLi00ChunkHeader {
    uint32_t tag;
    int32_t size;
} FtLi00ChunkHeader;

typedef struct FtChunkHeader {
    uint32_t tag;
    int32_t size;
} FtChunkHeader;

typedef struct FtLi02SourceRecord {
    uint16_t value_00;
    uint16_t value_02;
    uint16_t value_04;
    uint16_t value_06;
    uint16_t value_08;
    uint16_t value_0a;
    int32_t lookup_index_0c;
} FtLi02SourceRecord;

typedef struct FtLi02Record {
    uint32_t value_00;
    uint32_t value_04;
    uint32_t value_08;
    uint32_t value_0c;
    uint32_t value_10;
    uint32_t value_14;
    uint8_t *lookup_value_18;    /**< Page de texture (table des pages). */
} FtLi02Record;

typedef struct FtLi03SourceRecord {
    int16_t signed_value_00;
    int16_t signed_value_02;
    uint16_t value_04;
    uint16_t value_06;
    uint16_t value_08;
    uint16_t value_0a;
    uint16_t primary_lookup_index_0c;
    uint16_t secondary_lookup_index_0e;
} FtLi03SourceRecord;

typedef struct FtLi03Record {
    int32_t signed_value_00;
    int32_t signed_value_04;
    uint32_t value_08;
    uint32_t value_0c;
    uint32_t value_10;
    uint32_t value_14;
    uint8_t *primary_lookup_value_18;      /**< Page de texture. */
    uint8_t *secondary_lookup_value_1c;    /**< Table d'ombrage. */
} FtLi03Record;







/** Nom affiché de chaque code de touche. */
extern uint8_t *g_keyboard_scan_code_names[256];
/** Caractère de chaque code de touche du clavier (255 : aucun), pour la
 *  saisie des noms. */
extern unsigned char g_keyboard_scan_code_to_character[84];
/** Noms des touches affichés dans les menus de commandes, 8 octets chacun. */
extern uint8_t g_keyboard_key_name_storage[1720]; /* 0x00492AF0 */






/** Lit les blocs LI d'une séquence (commandes LI00, LI01,
 *  enregistrements LI02 et LI03) et prépare le lecteur de
 *  séquences ; les tables donnent les images et valeurs
 *  désignées par indice. */
int32_t ft_app_initialize_script_player_from_li_chunks(
    FtLiChunkHeader *first_chunk,
    uint8_t *const *primary_lookup_table,
    uint8_t *const *secondary_lookup_values);
/** Construit la table des commandes LI00, chacune avec le bloc LI01 qui la
 *  précède. */
void ft_app_build_li00_record_table(FtLiChunkHeader *chunk);
/** Retient la plus grande taille de bloc LI00 multipliée par 6
 *  (taille de la réserve des commandes décodées). */
void ft_app_update_maximum_sixfold_li00_chunk_size(const FtLiChunkHeader *chunk);
/** Retient la plus grande taille de bloc multipliée par 2. */
void ft_app_update_maximum_doubled_chunk_size(const FtLiChunkHeader *chunk);
/** Lit les enregistrements LI02 d'un bloc ; leurs indices d'image passent par
 *  lookup_table. */
int32_t ft_app_load_li02_record_table(
    const FtLiChunkHeader *chunk,
    uint8_t *const *lookup_table);
/** Lit les enregistrements LI03 d'un bloc ; leurs indices passent par les deux
 *  tables. */
int32_t ft_app_load_li03_record_table(
    const FtLiChunkHeader *chunk,
    uint8_t *const *primary_lookup_table,
    uint8_t *const *secondary_lookup_table);
/** Décode les octets de commande LI00 numéro
 *  command_index en liste de commandes de rendu
 *  logiciel et rend la liste de leurs adresses. */
void **ft_app_build_software_render_command_stream_by_index(int32_t command_index);
/** Libère l'arène mémoire du lecteur de séquences. */
int32_t ft_app_release_script_player_memory_arena(void);
/** Ouvre le menu sur sa page racine (g_menu_root_page), sans image d'entrée. */
int32_t ft_app_initialize_renderer_interaction_state(void);
/**
 * Avance le menu d'autant de pas que la partie entière du temps écoulé (un pas de plus pour la
 * fraction), traite les touches à chaque pas libre, puis appelle la mise à jour de la page active.
 * Retourne 1, ou -1 quand une sortie du menu a été demandée.
 */
int ft_app_advance_script_player_frame(void);
/**
 * Dessine chaque entrée de la page active : son libellé, celui de sa valeur choisie, puis son champ
 * modifiable (nom, ou touche affectée), avec le curseur clignotant de la saisie en cours.
 * Retourne 1.
 */
int32_t ft_app_submit_script_player_render_placements(void);
/** Libère les 50 paires de ressources de rendu des menus. */
int32_t ft_app_release_renderer_resource_pair_table(void);
/** Bloque les commandes des menus pendant value unités de temps. Rend 1. */
int32_t ft_app_set_menu_input_lock_time(int32_t value);
/**
 * Traite les touches enfoncées (256 codes) : saisie d'un nom ou d'une touche dans le champ de
 * l'entrée choisie, puis commande de la touche dans la page (g_menu_script_input_states) : choix
 * d'une entrée, d'une valeur, validation ou retour. Les images des entrées changées sont refaites.
 */
void ft_app_update_and_render_script_player(void);
/** Copie de l'état du menu lue par les routines des pages (g_menu_snapshot_*). */
void ft_app_snapshot_renderer_state(void);
/** Efface l'état de la touche state_index ; rend 1 si elle était
 *  enfoncée, sinon 0. */
uint8_t ft_app_clear_input_state_byte_if_set(int16_t state_index);
/** Temps écoulé depuis l'appel précédent, en unités de jeu
 *  (millisecondes × 0,036). */
double ft_app_read_renderer_frame_delta(void);
/** Traite la file des sons si elle est active. */
int32_t ft_app_process_sound_queue_if_enabled(void);
/**
 * Change de page : direction 1 suit la transition des choix faits (ou appelle son rappel, cible
 * négative), -1 revient à la page précédente (ou demande la sortie depuis la racine), 0 rafraîchit la
 * page active. Refait ensuite les images de ses entrées. Retourne 1, ou 0 sans changement.
 */
int32_t ft_app_move_renderer_selection(int16_t direction);
/** Dessine un libellé : son image (déjà préparée dans resource), puis son texte. */
void ft_app_submit_render_placement_record(const FtMenuTextElement *element,
                                           const FtSoftwareRendererResourceHandle *resource);
/** Dessine une ressource de rendu à la position (x, y) en pixels. */
int32_t ft_app_draw_page_resource_at_pixel_position(
    const FtSoftwareRendererResourceHandle *resource,
    int32_t x,
    int32_t y);
/**
 * Prépare l'image d'une entrée de la page active : son libellé (use_secondary_resource nul), ou celle
 * de sa valeur choisie, ou à défaut celle du libellé de saisie de son champ. Les libellés sans image
 * sont ignorés. Retourne 0 pour une entrée sans libellés ou hors de la page, 1 sinon.
 */
int32_t ft_app_build_renderer_entry_resource(
    int32_t entry_index,
    int32_t use_secondary_resource,
    int32_t is_current_entry);

/**
 * @brief Refait les images de toutes les entrées de la page active (libellés changés, par exemple
 *        au changement de langue). Ajout de la recomp.
 */
void ft_app_rebuild_active_page_entry_resources(void);
/** Recomp : si l'entrée choisie de la page active est grisée, choisit l'entrée active suivante ;
 *  rend non nul si le choix a changé. */
int ft_app_select_enabled_entry_of_active_page(void);

/** Commandes des touches d'une page sans table (0x004931A8) : Échap revient (0xFA), Entrée
 * valide (6), le pavé numérique entre aussi (6). */
extern uint8_t g_menu_fallback_key_commands[256];

#endif
