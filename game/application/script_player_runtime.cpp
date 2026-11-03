/**
 * @file script_player_runtime.cpp
 * @brief Lecteur de séquences des menus : blocs LI, commandes de rendu, état des menus et
 * placements (0x0040FF20-0x00411CF2).
 */
/* Compilé en C++ pour les opérateurs new et delete (0x004695E0, 0x004695F0, appelés par les
 * routines d'origine) ; tous les noms gardent l'édition de liens C. */
extern "C" {
#include "game/application/menu_canvas.h"
#include "platform/engine/memory_resource_management.h"
#include "game/audio/sound_runtime.h"
#include "render/software/graphics_dispatch.h"
#include "game/application/application_main_window.h"
#include "game/application/chunk_capacity.h"
#include "game/application/chunk_capacity_li00.h"
#include "game/application/li00_record_table.h"
#include "game/application/li03_record_table.h"
#include "game/application/race_session_loading.h"
#include "game/application/script_player_initialization.h"
#include "platform/ft_input.h"
#include "platform/engine/directinput_backend.h"
#include "render/ft_render_primitives.h"
#include "game/application/script_player_memory.h"
#include "game/application/script_player_runtime.h"
#include "game/application/update_script_player_object_transforms.h"
#include "game/data/global_data_links.h"
#include "game/renderer/renderer_frame_delta.h"
#include "game/renderer/renderer_resource_pair_cleanup.h"
#include "game/renderer/renderer_state_initialization.h"
#include "game/renderer/renderer_state_snapshot.h"

#include "game/application/script_player_runtime.h"
#include "game/ui/li_chunk.h"
#include "game/application/menu_object_records.h"
#include "game/application/menu_scroll.h"
#include "render/software/sprite_descriptor.h"


/* Recomp (étape 8.4) : le script est lu octet par octet (game/ui/li_chunk.h). */
/**
 * @brief Mot de 16 bits suivant d'un contenu de bloc (recomp, étape 8.4 : le script est lu octet par octet,
 *        game/ui/li_chunk.h).
 * @param cursor Position de lecture, avancée de deux octets.
 * @return Le mot lu.
 */
static uint16_t take_u16(const uint8_t **cursor)
{
    uint16_t value = ft_le_u16_at(*cursor, 0);

    *cursor += 2;
    return value;
}

/* Origine : 0x0040FF20 InitializeScriptPlayerFromLiChunks. */
/**
 * @brief Lit les blocs LI d'une séquence (commandes LI00, LI01, enregistrements LI02 et LI03) et prépare
 *        le lecteur de séquences (voir script_player_runtime.h).
 */
int32_t ft_app_initialize_script_player_from_li_chunks(
    FtLiChunkHeader *first_chunk,
    uint8_t *const *primary_lookup_table,
    uint8_t *const *secondary_lookup_values)
{
    FtLiChunkHeader *chunk;
    uint8_t **destination;
    uint8_t *const *source;
    int32_t li00_count;

    li00_count = 0;
    g_script_player_memory_arena_index =
        ft_platform_create_named_memory_arena(g_script_player_arena_name);
    if (g_script_player_memory_arena_index == -1) {
        return -1;
    }

    source = secondary_lookup_values;
    if (*source != 0) {
        destination = g_app_li03_secondary_lookup_table;
        do {
            if (destination >= g_app_li03_secondary_lookup_table + 16) {
                break;
            }
            *destination++ = *source++;
        } while (*source != 0);
    }

    chunk = first_chunk;
    if (ft_li_chunk_tag(chunk) != FT_LI_CHUNK_END) {
        do {
            /* Tags are compared as signed longs. */
            switch ((int32_t)ft_li_chunk_tag(chunk)) {
            case FT_LI00_CHUNK:
                ++li00_count;
                ft_app_update_maximum_sixfold_li00_chunk_size(chunk);
                break;
            case FT_LI01_CHUNK:
                ft_app_update_maximum_doubled_chunk_size(chunk);
                break;
            case FT_LI02_CHUNK:
                ft_app_load_li02_record_table(chunk, primary_lookup_table);
                break;
            case FT_LI03_CHUNK:
                ft_app_load_li03_record_table(
                    chunk,
                    primary_lookup_table,
                    g_app_li03_secondary_lookup_table);
                break;
            default:
                return -1;
            }
            chunk = (FtLiChunkHeader *)(
                (uint8_t *)chunk + ft_li_chunk_payload_size(chunk) + 8);
        } while (ft_li_chunk_tag(chunk) != FT_LI_CHUNK_END);
    }

    /* Recomp (étape 8.6) : adresses et commandes portent des pointeurs, deux fois plus longs en
     * 64 bits ; les tailles d'origine sont multipliées d'autant. */
    g_app_li00_quarter_scratch_buffer = (void **)ft_platform_allocate_named_memory_arena_block(
        g_script_player_memory_arena_index,
        (uint32_t)(g_app_max_sixfold_li00_chunk_size / 4 * (sizeof(void *) / 4)));
    if (g_app_li00_quarter_scratch_buffer == 0) {
        return -1;
    }
    g_app_li00_scratch_buffer = (uint32_t *)ft_platform_allocate_named_memory_arena_block(
        g_script_player_memory_arena_index,
        (uint32_t)(g_app_max_sixfold_li00_chunk_size * (sizeof(void *) / 4)));
    if (g_app_li00_scratch_buffer == 0) {
        return -1;
    }
    g_app_li01_scratch_buffer = (int32_t *)ft_platform_allocate_named_memory_arena_block(
        g_script_player_memory_arena_index,
        (uint32_t)g_app_max_doubled_chunk_size);
    if (g_app_li01_scratch_buffer == 0) {
        return -1;
    }
    g_app_li00_record_table = (FtLi00Record *)ft_platform_allocate_named_memory_arena_block(
        g_script_player_memory_arena_index,
        (uint32_t)li00_count * (uint32_t)sizeof(FtLi00Record));
    if (g_app_li00_record_table == 0) {
        return -1;
    }

    ft_app_build_li00_record_table(first_chunk);
    return li00_count;
}


/**
 * @brief Construit la table des commandes LI00, chacune avec le bloc LI01 qui la précède
 *        (voir script_player_runtime.h).
 */
void ft_app_build_li00_record_table(FtLiChunkHeader *chunk)
{
    FtLiChunkHeader *current;
    int32_t li01_word_count;
    const uint8_t *li01_payload;
    int32_t record_count;

    current = chunk;
    if (ft_li_chunk_tag(current) == FT_LI_CHUNK_END) {
        return;
    }

    /* Chaque bloc LI00 prend le bloc LI01 qui le précède. L'adresse de la table est relue pour
     * chaque champ, comme dans l'original. */
    record_count = 0;
    do {
        switch (ft_li_chunk_tag(current)) {
        case FT_LI00_CHUNK:
            g_app_li00_record_table[record_count].command_bytes = ft_li_chunk_payload(current);
            g_app_li00_record_table[record_count].pair_words = li01_payload;
            g_app_li00_record_table[record_count].pair_count = li01_word_count;
            ++record_count;
            break;
        case FT_LI01_CHUNK:
            li01_word_count = ft_li_chunk_payload_size(current) / 4;
            li01_payload = ft_li_chunk_payload(current);
            break;
        }
        current = (FtLiChunkHeader *)(
            (uint8_t *)current + ft_li_chunk_payload_size(current) + 8);
    } while (ft_li_chunk_tag(current) != FT_LI_CHUNK_END);
}



/* Origine : 0x00410130 UpdateMaximumSixfoldLi00ChunkSize. */
/**
 * @brief Retient la plus grande taille de bloc LI00 multipliée par 6 (taille de la réserve des commandes
 *        décodées) (voir script_player_runtime.h).
 */
void ft_app_update_maximum_sixfold_li00_chunk_size(const FtLiChunkHeader *chunk)
{
    int32_t maximum;
    int32_t required;

    maximum = g_app_max_sixfold_li00_chunk_size;
    required = ft_li_chunk_payload_size(chunk) * 6;
    if (maximum < required) {
        g_app_max_sixfold_li00_chunk_size = required;
    }
}



/* Origine : 0x00410150 UpdateMaximumDoubledChunkSize. */
/** @brief Retient la plus grande taille de bloc multipliée par 2 (voir script_player_runtime.h). */
void ft_app_update_maximum_doubled_chunk_size(const FtLiChunkHeader *chunk)
{
    int32_t maximum;
    int32_t required;

    maximum = g_app_max_doubled_chunk_size;
    required = ft_li_chunk_payload_size(chunk) * 2;
    if (maximum < required) {
        g_app_max_doubled_chunk_size = required;
    }
}



/* Origine : 0x00410170 LoadLi02RecordTable. */
/** @brief Lit les enregistrements LI02 d'un bloc (voir script_player_runtime.h). */
int32_t ft_app_load_li02_record_table(
    const FtLiChunkHeader *chunk,
    uint8_t *const *lookup_table)
{
    const uint8_t *source;
    int32_t count;
    FtLi02Record *record;
    int32_t lookup_index;

    source = ft_li_chunk_payload(chunk);
    count = ft_li_chunk_payload_size(chunk) / (int32_t)sizeof(FtLi02SourceRecord);
    g_app_li02_record_table = (FtLi02Record *)ft_platform_allocate_named_memory_arena_block(
        g_script_player_memory_arena_index,
        (uint32_t)count * sizeof(FtLi02Record));
    if (g_app_li02_record_table == 0) {
        return -1;
    }

    if (count > 0) {
        record = g_app_li02_record_table;
        do {
            record->value_00 = take_u16(&source);
            record->value_04 = take_u16(&source);
            record->value_08 = take_u16(&source);
            record->value_0c = take_u16(&source);
            record->value_10 = take_u16(&source);
            record->value_14 = take_u16(&source);

            lookup_index = (int32_t)ft_le_u32_at(source, 0);
            source += 4;
            if (lookup_index > 30) {
                lookup_index = 0;
            } else if (lookup_index < 0) {
                lookup_index = 0;
            }
            record->lookup_value_18 = lookup_table[lookup_index];
            ++record;
            --count;
        } while (count != 0);
    }
    return 0;
}



/* Origine : 0x00410270 LoadLi03RecordTable. */
/** @brief Lit les enregistrements LI03 d'un bloc (voir script_player_runtime.h). */
int32_t ft_app_load_li03_record_table(
    const FtLiChunkHeader *chunk,
    uint8_t *const *primary_lookup_table,
    uint8_t *const *secondary_lookup_table)
{
    const uint8_t *source;
    int32_t count;
    FtLi03Record *record;

    source = ft_li_chunk_payload(chunk);
    count = ft_li_chunk_payload_size(chunk) / (int32_t)sizeof(FtLi03SourceRecord);
    g_app_li03_record_table = (FtLi03Record *)ft_platform_allocate_named_memory_arena_block(
        g_script_player_memory_arena_index,
        (uint32_t)count * sizeof(FtLi03Record));
    if (g_app_li03_record_table == 0) {
        return -1;
    }

    if (count > 0) {
        record = g_app_li03_record_table;
        do {
            record->signed_value_00 = (int32_t)(int16_t)take_u16(&source) << 8;
            record->signed_value_04 = (int32_t)(int16_t)take_u16(&source) << 8;
            record->value_08 = (uint32_t)take_u16(&source) << 8;
            record->value_0c = (uint32_t)take_u16(&source) << 8;
            record->value_10 = (uint32_t)take_u16(&source) << 8;
            record->value_14 = (uint32_t)take_u16(&source) << 8;
            record->primary_lookup_value_18 = primary_lookup_table[take_u16(&source)];
            record->secondary_lookup_value_1c = secondary_lookup_table[take_u16(&source)];
            ++record;
            --count;
        } while (count != 0);
    }
    return 0;
}


/** Sprite d'une page de menu : commande de type 7 suivie de sa matrice (échelle a, 0, 0, b). */
struct FtMenuSpriteCommand {
    FtRenderCommandSpriteQuad command;
    int32_t matrix[4];
};

/**
 * @brief Prochaine commande, alignée pour ses pointeurs (sans effet en 32 bits).
 * @param output Position après la commande précédente.
 * @return La position alignée.
 */
static uint32_t *align_command(uint32_t *output)
{
    uintptr_t misalignment = (uintptr_t)output % sizeof(void *);

    return misalignment == 0 ? output : (uint32_t *)(void *)((uint8_t *)output + (sizeof(void *) - misalignment));
}

/**
 * @brief Point de la page, déjà multiplié par 16 (g_app_li01_scratch_buffer).
 * @param vertex Sommet à remplir.
 * @param index Rang du point.
 */
static void set_point(FtRenderScreenVertex *vertex, int32_t index)
{
    vertex->x_fixed8 = g_app_li01_scratch_buffer[index * 2];
    vertex->y_fixed8 = g_app_li01_scratch_buffer[index * 2 + 1];
}

/* Origine : 0x00410380 BuildSoftwareRenderCommandStreamByIndex. */
/**
 * @brief Décode les octets d'une commande LI00 en liste de commandes de rendu logiciel
 *        (voir script_player_runtime.h).
 */
void **ft_app_build_software_render_command_stream_by_index(int32_t command_index)
{
    FtRenderCommandSourceRecord *record;
    uint32_t *output;
    const unsigned char *pair_words;
    int32_t *pair_output;
    void **addresses;
    const unsigned char *input;
    int32_t pair_count;
    int32_t count;
    int32_t opcode;
    int32_t index;
    uint32_t value;

    record = &g_app_li00_record_table[command_index];
    input = record->command_bytes;
    pair_count = record->pair_count;
    pair_words = record->pair_words;
    /* Coordinate pairs, scaled by 16. */
    pair_output = g_app_li01_scratch_buffer;
    for (count = pair_count * 2; count > 0; --count) {
        *pair_output++ = (int32_t)ft_li_i16_at(pair_words) * 16;
        pair_words += 2;
    }
    addresses = g_app_li00_quarter_scratch_buffer;
    output = g_app_li00_scratch_buffer;
    while (*input != 255) {
        opcode = *input++;
        count = *input++;
        switch (opcode) {
        case 7:
            if (count > 0) {
                do {
                    FtMenuSpriteCommand *sprite = (FtMenuSpriteCommand *)(void *)align_command(output);

                    *addresses++ = sprite;
                    sprite->command.type = (uint32_t)opcode;
                    /* FtLi03Record a la disposition de FtRenderSpriteQuadSource. */
                    sprite->command.source =
                        (const FtRenderSpriteQuadSource *)(const void *)&g_app_li03_record_table[ft_li_i16_at(input)];
                    input += 2;
                    sprite->command.matrix = sprite->matrix;
                    value = (uint32_t)ft_le_u16_at(input, 0) * 256;
                    sprite->matrix[0] = (int32_t)value;
                    input += 2;
                    sprite->matrix[1] = 0;
                    sprite->matrix[2] = 0;
                    sprite->matrix[3] = (int32_t)((uint32_t)ft_le_u16_at(input, 0) * 256);
                    input += 2;
                    index = ft_li_i16_at(input);
                    input += 2;
                    sprite->command.center_x_fixed8 = g_app_li01_scratch_buffer[index * 2];
                    sprite->command.center_y_fixed8 = g_app_li01_scratch_buffer[index * 2 + 1];
                    output = (uint32_t *)(void *)(sprite + 1);
                } while (--count != 0);
            }
            break;
        case 11:
            if (count > 0) {
                do {
                    *addresses++ = output;
                    *output++ = opcode;
                    index = ft_li_i16_at(input);
                    input += 2;
                    *output++ = (uint32_t)g_app_li01_scratch_buffer[index * 2];
                    *output++ = (uint32_t)g_app_li01_scratch_buffer[index * 2 + 1];
                    ++output;
                    index = ft_li_i16_at(input);
                    input += 2;
                    *output++ = (uint32_t)g_app_li01_scratch_buffer[index * 2];
                    *output++ = (uint32_t)g_app_li01_scratch_buffer[index * 2 + 1];
                    ++output;
                    *output++ = *input++;
                    *output++ = 0;
                } while (--count != 0);
            }
            break;
        case 13:
            if (count > 0) input += count * 7;
            break;
        case 15:
            if (count > 0) {
                do {
                    *addresses++ = output;
                    *output++ = opcode;
                    index = ft_li_i16_at(input);
                    input += 2;
                    *output++ = (uint32_t)g_app_li01_scratch_buffer[index * 2];
                    *output++ = (uint32_t)g_app_li01_scratch_buffer[index * 2 + 1];
                    ++output;
                    index = ft_li_i16_at(input);
                    input += 2;
                    *output++ = (uint32_t)g_app_li01_scratch_buffer[index * 2];
                    *output++ = (uint32_t)g_app_li01_scratch_buffer[index * 2 + 1];
                    ++output;
                    index = ft_li_i16_at(input);
                    input += 2;
                    *output++ = (uint32_t)g_app_li01_scratch_buffer[index * 2];
                    *output++ = (uint32_t)g_app_li01_scratch_buffer[index * 2 + 1];
                    ++output;
                    *output++ = *input++;
                    *output++ = 0;
                } while (--count != 0);
            }
            break;
        case 17:
            if (count > 0) {
                do {
                    FtRenderCommandTexturedTriangle *triangle =
                        (FtRenderCommandTexturedTriangle *)(void *)align_command(output);

                    *addresses++ = triangle;
                    triangle->type = (uint32_t)opcode;
                    set_point(&triangle->vertices[0], ft_li_i16_at(input));
                    input += 2;
                    set_point(&triangle->vertices[1], ft_li_i16_at(input));
                    input += 2;
                    set_point(&triangle->vertices[2], ft_li_i16_at(input));
                    input += 2;
                    index = ft_li_i16_at(input);
                    input += 2;
                    /* FtLi02Record commence par les six coordonnées de texture. */
                    triangle->texture_coordinates =
                        (const FtRenderTextureCoordinates *)(const void *)&g_app_li02_record_table[index];
                    triangle->texture_page = g_app_li02_record_table[index].lookup_value_18;
                    output = (uint32_t *)(void *)(triangle + 1);
                } while (--count != 0);
            }
            break;
        case 18:
            if (count > 0) {
                do {
                    FtRenderCommandBlendedTriangle *triangle =
                        (FtRenderCommandBlendedTriangle *)(void *)align_command(output);

                    *addresses++ = triangle;
                    triangle->type = (uint32_t)opcode;
                    set_point(&triangle->vertices[0], ft_li_i16_at(input));
                    input += 2;
                    set_point(&triangle->vertices[1], ft_li_i16_at(input));
                    input += 2;
                    set_point(&triangle->vertices[2], ft_li_i16_at(input));
                    input += 2;
                    index = ft_li_i16_at(input);
                    input += 2;
                    triangle->texture_coordinates =
                        (const FtRenderTextureCoordinates *)(const void *)&g_app_li02_record_table[index];
                    triangle->texture_page = g_app_li02_record_table[index].lookup_value_18;
                    triangle->blend_table = g_app_li03_secondary_lookup_table[*input++];
                    output = (uint32_t *)(void *)(triangle + 1);
                } while (--count != 0);
            }
            break;
        case 19:
            if (count > 0) {
                do {
                    FtRenderCommandTintTriangle *triangle =
                        (FtRenderCommandTintTriangle *)(void *)align_command(output);

                    *addresses++ = triangle;
                    triangle->type = (uint32_t)opcode;
                    set_point(&triangle->vertices[0], ft_li_i16_at(input));
                    input += 2;
                    set_point(&triangle->vertices[1], ft_li_i16_at(input));
                    input += 2;
                    set_point(&triangle->vertices[2], ft_li_i16_at(input));
                    input += 2;
                    triangle->tint_row = *input++;
                    triangle->tint_table = g_app_li03_secondary_lookup_table[*input++];
                    output = (uint32_t *)(void *)(triangle + 1);
                } while (--count != 0);
            }
            break;
        default:
            return 0;
        }
    }
    *addresses = 0;
    return g_app_li00_quarter_scratch_buffer;
}



/* Origine : 0x00410860 ReleaseScriptPlayerMemoryArena. */
/** @brief Libère l'arène mémoire du lecteur de séquences (voir script_player_runtime.h). */
int32_t ft_app_release_script_player_memory_arena(void)
{
    return ft_platform_release_named_memory_arena(g_script_player_memory_arena_index);
}



/**
 * @brief Entrée choisie de la page active.
 * @return L'entrée.
 */
static FtMenuItem *active_item(void)
{
    return &g_menu_active_page->items[g_menu_active_entry_index];
}

/**
 * @brief Refait les images de toutes les entrées de la page active (libellés changés, par exemple
 *        au changement de langue). Ajout de la recomp.
 */
void ft_app_rebuild_active_page_entry_resources(void)
{
    int32_t entry_index;

    if (g_menu_active_page == 0) {
        return;
    }
    for (entry_index = 0; entry_index < g_menu_active_page->item_count; ++entry_index) {
        int32_t is_current = entry_index == g_menu_active_entry_index;

        ft_app_build_renderer_entry_resource(entry_index, 0, is_current);
        ft_app_build_renderer_entry_resource(entry_index, 1, is_current);
    }
}

/* Origine : 0x00410870 InitializeRendererInteractionState. */
/* Ouvre le menu sur sa page racine (g_menu_root_page), sans image d'entrée. */
/**
 * @brief Ouvre le menu sur sa page racine (g_menu_root_page), sans image d'entrée
 *        (voir script_player_runtime.h).
 */
int32_t ft_app_initialize_renderer_interaction_state(void)
{
    FtRendererResourcePair *resource_pair;
    FtMenuObjectRecord *root_page;

    /* Bloc de 0x300 octets alloué et libéré par le menu, jamais lu. */
    g_menu_resource_pair_allocation = operator new(768u);
    g_menu_player_mode = 0;
    root_page = g_menu_root_page;
    g_menu_is_exit_requested = 0;
    g_menu_entry_by_slot[0] = root_page;
    g_menu_text_input_length = 0;
    g_menu_active_slot = 0;
    g_menu_selection_by_slot[0] = 0;
    g_menu_active_page = root_page;
    g_menu_previous_page = root_page;
    g_menu_active_entry_index = root_page->selected_item;

    for (resource_pair = g_menu_resource_pairs; resource_pair < g_menu_resource_pairs + 50; ++resource_pair) {
        resource_pair->first = 0;
        resource_pair->second = 0;
    }

    g_menu_input_lock_time = 0;
    (void)ft_app_read_renderer_frame_delta();
    (void)ft_app_move_renderer_selection(0);
    ft_app_snapshot_renderer_state();
    g_menu_is_first_navigation_frame = 1;
    return 1;
}



/** Répétition des flèches tenues dans les menus (recomp) : premier appui répété après 15 pas (0,4 s),
 *  puis tous les 4 pas (9 par seconde). */
#define MENU_REPEAT_DELAY_STEPS 15
#define MENU_REPEAT_INTERVAL_STEPS 4

/**
 * @brief Recomp : une flèche tenue se répète, comme un nouvel appui. Le jeu de 1997 ne prenait que
 *        l'appui (octet de la touche posé par le clavier, effacé par le menu) ; ici l'octet est reposé
 *        à intervalles tant que la flèche reste enfoncée. Compté en pas du menu : le harnais rejoue
 *        les mêmes répétitions.
 */
static void repeat_held_arrows(void)
{
    static const unsigned char k_arrows[4] = { FT_KEY_UP, FT_KEY_DOWN, FT_KEY_LEFT, FT_KEY_RIGHT };
    static int32_t s_held_steps[4];
    int arrow;

    for (arrow = 0; arrow < 4; ++arrow) {
        int32_t steps;

        if (ft_platform_get_keyboard_key_state(k_arrows[arrow]) == 0) {
            s_held_steps[arrow] = 0;
            continue;
        }
        steps = ++s_held_steps[arrow];
        if (steps >= MENU_REPEAT_DELAY_STEPS && (steps - MENU_REPEAT_DELAY_STEPS) % MENU_REPEAT_INTERVAL_STEPS == 0) {
            g_input_state_byte_table_base[k_arrows[arrow]] = 1;
        }
    }
}

/* Origine : 0x00410910 AdvanceScriptPlayerFrame. */
/*
 * Avance le menu d'autant de pas que la partie entière du temps écoulé (un pas de plus pour la
 * fraction), traite les touches à chaque pas libre, puis appelle la mise à jour de la page active.
 * Retourne 1, ou -1 quand une sortie du menu a été demandée.
 */
/**
 * @brief Avance le menu d'autant de pas que la partie entière du temps écoulé (un pas de plus pour la
 *        fraction), traite les touches à chaque pas libre, puis appelle la mise à jour de la page active
 *        (voir script_player_runtime.h).
 */
int ft_app_advance_script_player_frame(void)
{
    void (*update)(void);

    g_menu_active_entry_index = g_menu_active_page->selected_item;
    g_menu_script_frame_delta = ft_app_read_renderer_frame_delta();
    if (g_menu_is_first_navigation_frame == 0) {
        g_menu_is_page_changed = 0;
    }

    for (g_menu_script_step_index = 0; (int32_t)g_menu_script_frame_delta >= g_menu_script_step_index;
         ++g_menu_script_step_index) {
        if ((int32_t)g_menu_script_frame_delta == g_menu_script_step_index) {
            g_menu_script_step_fraction = g_menu_script_frame_delta - (double)g_menu_script_step_index;
        } else {
            g_menu_script_step_fraction = 1.0;
        }

        /* Verrou des touches, en millisecondes : 27 par pas. */
        if (g_menu_input_lock_time > 0) {
            g_menu_input_lock_time -= 27;
        } else {
            repeat_held_arrows();
            ft_app_update_and_render_script_player();
        }
        if (g_menu_input_lock_time < 0) {
            g_menu_input_lock_time = 0;
        }
    }

    if (g_menu_is_exit_requested != 0) {
        g_menu_is_exit_requested = 0;
        return -1;
    }

    ft_app_process_sound_queue_if_enabled();
    update = g_menu_active_page->update;
    if (update != 0) {
        ft_app_snapshot_renderer_state();
        update();
    }
    ft_app_snapshot_renderer_state();
    g_menu_is_first_navigation_frame = 0;
    return 1;
}



/**
 * @brief Rang du libellé d'une entrée : choisie ou non, puis décalé après les libellés actifs quand l'entrée
 *        est désactivée (une paire par valeur pour une entrée à valeurs).
 * @param item Entrée.
 * @param is_selected Non nul pour l'entrée choisie.
 * @return Le rang du libellé.
 */
static int32_t item_caption_index(const FtMenuItem *item, int32_t is_selected)
{
    int32_t caption_index = is_selected ^ 1;

    if (item->is_enabled == 0) {
        caption_index += 2;
        if (item->value != 0) {
            caption_index += (item->maximum - item->minimum) * 2 + 2;
        }
    }
    return caption_index;
}

/**
 * @brief Recomp (menu_scroll.h) : dessine un libellé décalé verticalement (page qui défile).
 * @param element Libellé.
 * @param resource Son image.
 * @param scroll_y Décalage vertical, en pixels.
 */
static void submit_scrolled_placement(const FtMenuTextElement *element,
                                      const FtSoftwareRendererResourceHandle *resource, int32_t scroll_y)
{
    FtMenuTextElement scrolled;

    if (element == 0 || scroll_y == 0) {
        ft_app_submit_render_placement_record(element, resource);
        return;
    }
    scrolled = *element;
    scrolled.y = (int16_t)(scrolled.y + scroll_y);
    scrolled.image_y = (int16_t)(scrolled.image_y + scroll_y);
    ft_app_submit_render_placement_record(&scrolled, resource);
}

/* Origine : 0x00410A30 SubmitScriptPlayerRenderPlacements. */
/*
 * Dessine chaque entrée de la page active : son libellé, celui de sa valeur choisie, puis son champ
 * modifiable (nom, ou touche affectée), avec le curseur clignotant de la saisie en cours.
 * Retourne 1.
 */
/**
 * @brief Dessine chaque entrée de la page active : son libellé, celui de sa valeur choisie, puis son
 *        champ modifiable (nom, ou touche affectée), avec le curseur clignotant de la saisie en cours
 *        (voir script_player_runtime.h).
 */
int32_t ft_app_submit_script_player_render_placements(void)
{
    FtRendererResourcePair *resource_pair = g_menu_resource_pairs;
    int32_t scroll_y = ft_menu_scroll_offset(g_menu_active_page);
    int32_t entry_index;

    for (entry_index = 0; entry_index < g_menu_active_page->item_count; ++entry_index, ++resource_pair) {
        const FtMenuItem *item = &g_menu_active_page->items[entry_index];
        const FtMenuValueField *field = item->value_field;
        int32_t is_selected = g_menu_active_entry_index == entry_index;
        int32_t caption_index = item_caption_index(item, is_selected);

        /* Recomp : entrée cachée d'une page qui défile (menu_scroll.h). */
        if (!ft_menu_scroll_is_visible(g_menu_active_page, entry_index)) {
            continue;
        }
        if (item->captions != 0) {
            submit_scrolled_placement(&item->captions[caption_index], resource_pair->first, scroll_y);
        }
        if (item->value != 0 && item->captions != 0) {
            caption_index += (*item->value - item->minimum) * 2;
            submit_scrolled_placement(&item->captions[caption_index + 2], resource_pair->first, scroll_y);
        }

        if (field != 0) {
            FtMenuTextElement text_element;

            text_element.image_pixels = 0;
            if (field->kind == 3 && !(g_menu_player_mode != 0 && is_selected)) {
                text_element.text = (const char *)g_keyboard_scan_code_names[field->value[0]];
            } else {
                text_element.text = (const char *)field->value;
            }

            if (is_selected) {
                if (g_menu_player_mode != 0) {
                    ft_app_submit_render_placement_record(field->editing_caption, resource_pair->second);
                    text_element.text = g_menu_text_input;
                }
                /* Curseur fixe, ou visible la première moitié de chaque période. */
                if (field->cursor_blink_period == 0 ||
                    g_application_clock_milliseconds % field->cursor_blink_period <
                        (int16_t)(field->cursor_blink_period / 2)) {
                    g_menu_text_input[g_menu_text_input_length] = field->cursor_character;
                    g_menu_text_input[g_menu_text_input_length + 1] = 0;
                } else {
                    g_menu_text_input[g_menu_text_input_length] = 0;
                }
            }

            text_element.x = field->x;
            text_element.y = (int16_t)(field->y + scroll_y);
            text_element.font_index = is_selected ? field->selected_font_index : field->font_index;
            ft_app_submit_render_placement_record(&text_element, 0);
        }
    }
    return 1;
}



/* Origine : 0x00410C60 ReleaseRendererResourcePairTable. */
/** @brief Libère les 50 paires de ressources de rendu des menus (voir script_player_runtime.h). */
int32_t ft_app_release_renderer_resource_pair_table(void)
{
    FtRendererResourcePair *pair;

    operator delete(g_menu_resource_pair_allocation);
    for (pair = g_menu_resource_pairs; pair < g_menu_resource_pairs + 50; ++pair) {
        if (pair->first != 0) {
            (void)ft_render_manage_software_resource_handle(0, pair->first);
        }
        if (pair->second != 0) {
            (void)ft_render_manage_software_resource_handle(0, pair->second);
        }
    }
    return 1;
}



/* Origine : 0x00410CB0 SetInputCounterByOffset4C4E5C. */
/** @brief Bloque les commandes des menus pendant un temps (voir script_player_runtime.h). */
int32_t ft_app_set_menu_input_lock_time(int32_t value)
{
    g_menu_input_lock_time = value;
    return 1;
}



/**
 * @brief Choix suivant ou précédent parmi les entrées actives.
 * @param step 1 ou -1.
 * @param wrap Non nul : une entrée qui dépasse le bord revient à l'autre bord ; sinon elle y reste.
 * @param keep_if_none Non nul : sans entrée active trouvée, le choix initial est gardé.
 */
static void move_to_enabled_entry(int32_t step, int32_t wrap, int32_t keep_if_none)
{
    int32_t original_index = g_menu_active_entry_index;
    int32_t count = g_menu_active_page->item_count;
    int32_t skipped;

    for (skipped = 0; skipped < count; ++skipped) {
        g_menu_active_entry_index += step;
        if (step < 0 && g_menu_active_entry_index < 0) {
            g_menu_active_entry_index = wrap ? count - 1 : 0;
        } else if (step > 0 && g_menu_active_entry_index > count - 1) {
            g_menu_active_entry_index = wrap ? 0 : count - 1;
        }
        if (active_item()->is_enabled != 0) {
            break;
        }
    }
    if (keep_if_none && skipped == count) {
        g_menu_active_entry_index = original_index;
    }
}

/**
 * @brief Recomp : si l'entrée choisie de la page active est grisée (ligne devenue sans effet avec le
 *        moteur d'affichage), choisit l'entrée active suivante et refait les images des entrées.
 * @return Non nul si le choix a changé.
 */
int ft_app_select_enabled_entry_of_active_page(void)
{
    if (g_menu_active_page == 0 || g_menu_active_page->items[g_menu_active_entry_index].is_enabled != 0) {
        return 0;
    }
    move_to_enabled_entry(1, 1, 1);
    g_menu_active_page->selected_item = g_menu_active_entry_index;
    g_menu_previous_entry_index = g_menu_active_entry_index;
    ft_app_rebuild_active_page_entry_resources();
    return 1;
}

/* Valide l'entrée choisie : ouvre ou ferme la saisie de son champ, ou passe à la page suivante. */
static void validate_active_entry(void)
{
    FtMenuItem *item = active_item();
    FtMenuValueField *field = item->value_field;

    if (field == 0) {
        ft_app_move_renderer_selection(item->action == -1 ? -1 : 1);
        return;
    }
    if (g_menu_player_mode == 0) {
        if (item->is_enabled != 0) {
            if (field->kind == 1) {
                g_menu_player_mode = 1;
                strcpy(g_menu_text_input, (const char *)field->value);
                g_menu_text_input_length = (int32_t)strlen(g_menu_text_input);
            } else if (field->kind == 3) {
                g_menu_text_input[0] = 0;
                g_menu_text_input_length = 0;
                g_menu_player_mode = 3;
            }
        }
    } else if (g_menu_player_mode == 1 || g_menu_player_mode == 2) {
        int16_t mode = g_menu_player_mode;

        g_menu_player_mode = 0;
        g_menu_text_input[g_menu_text_input_length] = 0;
        strcpy((char *)field->value, g_menu_text_input);
        if (mode == 2) {
            ft_app_move_renderer_selection(active_item()->action == -1 ? -1 : 1);
        }
    }
}

/* Origine : 0x00410CC0 UpdateAndRenderScriptPlayer. */
/*
 * Traite les touches enfoncées (256 codes) : saisie d'un nom ou d'une touche dans le champ de
 * l'entrée choisie, puis commande de la touche dans la page (g_menu_script_input_states) : choix
 * d'une entrée, d'une valeur, validation ou retour. Les images des entrées changées sont refaites.
 */
void ft_app_update_and_render_script_player(void)
{
    /* La valeur d'avant la commande ; gardée d'une touche à l'autre comme dans l'original. */
    int32_t previous_value = 0;
    int32_t input_index;

    for (input_index = 0; input_index < 256; ++input_index) {
        FtMenuItem *item;
        FtMenuValueField *field;
        signed char command;

        if (ft_app_clear_input_state_byte_if_set((int16_t)input_index) == 0) {
            continue;
        }
        if (g_menu_active_page->process_input != 0) {
            ft_app_snapshot_renderer_state();
            if (g_menu_active_page->process_input((unsigned char)input_index,
                                                  (signed char)g_menu_script_input_states[input_index]) == FT_MENU_INPUT_HANDLED) {
                continue;
            }
        }

        field = active_item()->value_field;
        if (field != 0 && (g_menu_player_mode == 1 || g_menu_player_mode == 2) && input_index < 84) {
            /* Saisie d'un nom : caractère de la touche, ou effacement (code 14). */
            unsigned char character = g_keyboard_scan_code_to_character[input_index];

            if (character != 255) {
                if (field->max_length - 1 <= g_menu_text_input_length) {
                    g_menu_text_input_length = field->max_length - 2;
                }
                g_menu_text_input[g_menu_text_input_length++] = (char)character;
                g_menu_text_input[g_menu_text_input_length] = 0;
            } else if (input_index == 14 && g_menu_text_input_length > 0) {
                g_menu_text_input[--g_menu_text_input_length] = 0;
            }
        } else if (field != 0 && g_menu_player_mode == 3) {
            /* Affectation d'une touche : seules les touches permises sont prises. */
            if (g_menu_assignable_keys == 0 || g_menu_assignable_keys[input_index] != 0) {
                active_item()->value_field->value[0] = (unsigned char)input_index;
                g_menu_player_mode = 0;
            }
            return;
        }

        if (g_menu_script_input_states[input_index] == 0) {
            continue;
        }

        g_menu_previous_entry_index = g_menu_active_entry_index;
        item = active_item();
        if (item->value != 0) {
            previous_value = *item->value;
        }
        if (item->action > 0) {
            FtMenuTransitionCallback callback = g_menu_transition_callbacks[item->action - 1];

            if (callback != 0) {
                ft_app_snapshot_renderer_state();
                callback(active_item()->action_argument, (unsigned char)g_menu_script_input_states[input_index]);
            }
        }

        /* Le rappel a pu changer de page. */
        item = active_item();
        command = (signed char)g_menu_script_input_states[input_index];
        if (item->value == 0 && abs(command) >= 3 && abs(command) <= 5) {
            goto after_command;
        }
        if (g_menu_player_mode != 0 && abs(command) != 6) {
            goto after_command;
        }
        switch (command) {
        case -6: /* retour */
            if (g_menu_player_mode == 0) {
                ft_app_move_renderer_selection(-1);
            } else if (g_menu_player_mode == 1) {
                g_menu_player_mode = 0;
            } else if (g_menu_player_mode == 2) {
                g_menu_player_mode = 0;
                ft_app_move_renderer_selection(-1);
            }
            break;
        case -5: /* valeur minimale */
            *item->value = item->minimum;
            break;
        case -4: /* valeur précédente, arrêtée au minimum */
            if (item->is_enabled != 0 && --*item->value < item->minimum) {
                *item->value = item->minimum;
            }
            break;
        case -3: /* valeur précédente, en boucle */
            if (item->is_enabled != 0 && --*item->value < item->minimum) {
                *item->value = item->maximum;
            }
            break;
        case -2: /* entrée précédente, arrêtée à la première */
            move_to_enabled_entry(-1, 0, 1);
            break;
        case -1: /* entrée précédente, en boucle dans l'original */
            /* Recomp (docs/MENU_PLAN.md) : plus de retour en boucle, on s'y perdait ; arrêtée à la
             * première entrée, comme -2. */
            move_to_enabled_entry(-1, 0, 1);
            break;
        case 1: /* entrée suivante, en boucle dans l'original */
            /* Recomp (docs/MENU_PLAN.md) : arrêtée à la dernière entrée, comme 2. */
            move_to_enabled_entry(1, 0, 1);
            break;
        case 2: /* entrée suivante, arrêtée à la dernière */
            move_to_enabled_entry(1, 0, 1);
            break;
        case 3: /* valeur suivante, en boucle */
            if (item->is_enabled != 0 && ++*item->value > item->maximum) {
                *item->value = item->minimum;
            }
            break;
        case 4: /* valeur suivante, arrêtée au maximum */
            if (item->is_enabled != 0 && ++*item->value > item->maximum) {
                *item->value = item->maximum;
            }
            break;
        case 5: /* valeur maximale */
            *item->value = item->maximum;
            break;
        case 6: /* validation */
            validate_active_entry();
            break;
        default:
            break;
        }

after_command:
        if (g_menu_previous_entry_index != g_menu_active_entry_index) {
            g_menu_active_page->selected_item = g_menu_active_entry_index;
            ft_app_build_renderer_entry_resource(g_menu_previous_entry_index, 0, 0);
            ft_app_build_renderer_entry_resource(g_menu_previous_entry_index, 1, 0);
            ft_app_build_renderer_entry_resource(g_menu_active_entry_index, 0, 1);
            ft_app_build_renderer_entry_resource(g_menu_active_entry_index, 1, 1);
        }
        item = active_item();
        if (item->value != 0 && *item->value != previous_value) {
            ft_app_build_renderer_entry_resource(g_menu_active_entry_index, 1, 1);
        }
    }
}



/* Origine : 0x00411460 SnapshotRendererState. */
/* Copie de l'état du menu lue par les routines des pages (g_menu_snapshot_*). */
void ft_app_snapshot_renderer_state(void)
{
    int32_t slot;

    for (slot = 0; slot < 16; ++slot) {
        g_menu_snapshot_entry_by_slot[slot] = g_menu_entry_by_slot[slot];
        g_menu_snapshot_selection_by_slot[slot] = g_menu_selection_by_slot[slot];
    }
    g_menu_snapshot_page = g_menu_active_page;
    g_menu_snapshot_previous_page = g_menu_previous_page;
    g_menu_snapshot_slot = g_menu_active_slot;
    g_menu_snapshot_entry_index = g_menu_active_entry_index;
    g_menu_snapshot_selection_index = g_menu_previous_entry_index;
    g_menu_snapshot_player_mode = g_menu_player_mode;
}



/* Origine : 0x004114D0 ClearInputStateByteIfSet. */
/** @brief Efface l'état d'une touche (voir script_player_runtime.h). */
uint8_t ft_app_clear_input_state_byte_if_set(int16_t state_index)
{
    uint8_t *state = &g_input_state_byte_table_base[state_index];

    if (*state != 0) {
        *state = 0;
        return 1;
    }
    return 0;
}



/* Origine : 0x004114F0 ReadRendererFrameDelta. */
/**
 * @brief Temps écoulé depuis l'appel précédent, en unités de jeu (millisecondes × 0,036)
 *        (voir script_player_runtime.h).
 */
double ft_app_read_renderer_frame_delta(void)
{
    double scaled_clock;
    double delta;

    /* Same body as ft_gfx_update_and_read_clamped_application_time_delta (0x00403DC0). */
    scaled_clock = (double)g_application_clock_milliseconds * 0.036;
    delta = scaled_clock - g_gfx_previous_scaled_renderer_clock;
    g_gfx_previous_scaled_renderer_clock = scaled_clock;

    if (delta == 0.0) {
        delta = 0.01;
    } else if (delta > 10.799999999999999) {
        delta = 10.799999999999999;
    }
    return delta;
}



/* Origine : 0x00411570 ProcessSoundQueueIfEnabled. */
/** @brief Traite la file des sons si elle est active (voir script_player_runtime.h). */
int32_t ft_app_process_sound_queue_if_enabled(void)
{
    int32_t enabled;

    enabled = g_menu_sound_queue_flag_address;
    if (enabled != 0) {
        return ft_audio_process_sound_queue();
    }
    return enabled;
}



/**
 * @brief Dit si les choix des pages précédentes (jusqu'au rang slot compris) correspondent à ceux d'une
 *        transition.
 * @param transition Transition examinée.
 * @param slot Dernier rang comparé.
 * @return Non nul si la transition correspond.
 */
static int transition_matches(const FtMenuTransition *transition, int32_t slot)
{
    int32_t compare_slot;

    for (compare_slot = 0; compare_slot <= slot; ++compare_slot) {
        int16_t required = transition->slot[compare_slot].required_selection_plus_one;

        if (required != 0 && required - g_menu_selection_by_slot[compare_slot] != 1) {
            return 0;
        }
    }
    return 1;
}

/* Origine : 0x00411580 MoveRendererSelection. */
/*
 * Change de page : direction 1 suit la transition des choix faits (ou appelle son rappel, cible
 * négative), -1 revient à la page précédente (ou demande la sortie depuis la racine), 0 rafraîchit la
 * page active. Refait ensuite les images de ses entrées. Retourne 1, ou 0 sans changement.
 */
/**
 * @brief Change de page : direction 1 suit la transition des choix faits (ou appelle son rappel, cible
 *        négative), -1 revient à la page précédente (ou demande la sortie depuis la racine), 0 rafraîchit
 *        la page active (voir script_player_runtime.h).
 */
int32_t ft_app_move_renderer_selection(int16_t direction)
{
    int32_t transition_index;
    int32_t entry_index;
    FtMenuValueField *field;

    if (direction < 0 && g_menu_active_slot == 0) {
        g_menu_is_exit_requested = 1;
        return 0;
    }
    if (direction > 0 && active_item()->is_enabled == 0) {
        return 0;
    }

    g_menu_active_page->selected_item = g_menu_active_entry_index;
    g_menu_selection_by_slot[g_menu_active_slot] = g_menu_active_entry_index;

    for (transition_index = 0; transition_index < (int32_t)g_menu_transition_count; ++transition_index) {
        int16_t target = g_menu_transitions[transition_index].slot[g_menu_active_slot].target;

        if (!transition_matches(&g_menu_transitions[transition_index], g_menu_active_slot)) {
            continue;
        }
        g_menu_transition_index = transition_index;
        if (target < 0) {
            FtMenuTransitionCallback callback = g_menu_transition_callbacks[-target - 1];

            if (callback != 0) {
                ft_app_snapshot_renderer_state();
                callback(0, (unsigned char)(direction < 0 ? -6 : 6));
            }
            break;
        }
        if (direction > 0) {
            g_menu_previous_page = g_menu_active_page;
            g_menu_active_page = g_menu_screens[target];
            g_menu_entry_by_slot[g_menu_active_slot + 1] = g_menu_active_page;
            if (g_menu_is_entry_selection_kept == 0) {
                g_menu_active_page->selected_item = 0;
            }
            goto update_current_selection;
        }
    }

    if (direction > 0) {
        return 0;
    }
    if (direction < 0) {
        g_menu_previous_page = g_menu_active_page;
        g_menu_active_page = g_menu_entry_by_slot[g_menu_active_slot - 1];
        if (g_menu_is_entry_selection_kept != 0) {
            g_menu_active_page->selected_item = g_menu_selection_by_slot[g_menu_active_slot - 1];
        } else {
            g_menu_active_page->selected_item = 0;
        }
        goto update_current_selection;
    }
    goto page_changed;

update_current_selection:
    g_menu_active_entry_index = g_menu_active_page->selected_item;
    g_menu_previous_entry_index = g_menu_active_entry_index;

page_changed:
    g_menu_is_page_changed = 1;
    g_menu_active_slot += direction;

    /* Page sans table de commandes : table par défaut (aucune commande sauf Échap et Entrée). */
    g_menu_script_input_states = g_menu_active_page->key_commands != 0 ? g_menu_active_page->key_commands
                                                                       : g_menu_fallback_key_commands;

    /* Une entrée dont le champ est de genre 2 s'ouvre en saisie. */
    field = active_item()->value_field;
    if (field != 0 && field->kind == 2) {
        g_menu_player_mode = 2;
        strcpy(g_menu_text_input, (const char *)field->value);
        g_menu_text_input_length = (int32_t)strlen(g_menu_text_input);
    }

    for (entry_index = 0; entry_index < g_menu_active_page->item_count; ++entry_index) {
        int32_t is_current = entry_index == g_menu_active_entry_index;

        ft_app_build_renderer_entry_resource(entry_index, 0, is_current);
        ft_app_build_renderer_entry_resource(entry_index, 1, is_current);
    }
    return 1;
}


/**
 * @brief Abscisse d'un élément de page (relative au centre de la vue) en pixels de l'écran :
 *        g_menu_view_scale fois la moitié de l'écran, plus la coordonnée, ou la coordonnée en 1/3200 de
 *        largeur quand g_menu_is_coordinate_scaling est mis.
 * @param x Abscisse de la page.
 * @return L'abscisse à l'écran.
 */
static int32_t page_pixel_x(int16_t x)
{
    int32_t width = (int32_t)g_menu_display_width;
    int32_t center = ((int32_t)g_menu_view_scale * width) / 2;

    /* Recomp (docs/MENU_PLAN.md) : les pages sont dessinées depuis le bord gauche de la grande image des
     * menus (marge de gauche en 3D). */
    center += ft_menu_canvas_margin_x();
    return g_menu_is_coordinate_scaling != 0 ? ((int32_t)x * width) / 3200 + center : (int32_t)x + center;
}

/**
 * @brief Ordonnée d'un élément de page en pixels (mise à l'échelle en 1/2400 de hauteur, et centrée selon
 *        l'affichage).
 * @param y Ordonnée de la page.
 * @return L'ordonnée à l'écran.
 */
static int32_t page_pixel_y(int16_t y)
{
    int32_t height = (int32_t)g_menu_display_height;
    int32_t center = (height * (int32_t)g_menu_view_scale) / 2;

    return g_menu_is_coordinate_scaling != 0 ? ((int32_t)y * height) / 2400 + center : (int32_t)y + center;
}

/* Origine : 0x004118A0 SubmitRenderPlacementRecord. */
/* Dessine un libellé : son image (déjà préparée dans resource), puis son texte. */
/** @brief Dessine un libellé : son image (déjà préparée), puis son texte (voir script_player_runtime.h). */
void ft_app_submit_render_placement_record(const FtMenuTextElement *element,
                                           const FtSoftwareRendererResourceHandle *resource)
{
    uint8_t *saved_lookup_table;

    if (element == 0) {
        return;
    }
    if (element->image_pixels != 0) {
        ft_app_draw_page_resource_at_pixel_position(resource, page_pixel_x(element->image_x),
                                                    page_pixel_y(element->image_y));
    }
    if (element->text == 0) {
        return;
    }

    saved_lookup_table = g_render_active_color_lookup_table;
    g_render_active_color_lookup_table = g_race_color_lookup_table;
    ft_render_lft_text(element->text, g_menu_font_table[element->font_index], page_pixel_x(element->x),
                       page_pixel_y(element->y));
    g_render_active_color_lookup_table = saved_lookup_table;
}



/* Origine : 0x00411A50 DrawSoftwareResourceAtPixelPositionByOffset411A50. */
/** @brief Dessine une ressource de rendu à une position en pixels (voir script_player_runtime.h). */
int32_t ft_app_draw_page_resource_at_pixel_position(
    const FtSoftwareRendererResourceHandle *resource,
    int32_t x,
    int32_t y)
{
    int32_t position[2]; /* x, y en 256e de pixel */

    position[0] = x << 8;
    position[1] = y << 8;
    return ft_render_draw_software_resource(resource, position, NULL);
}



/**
 * @brief Prépare l'image d'un libellé. Une taille nulle ou négative (négative seulement si negative_only)
 *        prend celle de l'écran.
 * @param element Libellé.
 * @param negative_only Non nul : seule une taille négative prend celle de l'écran.
 * @param resource Reçoit l'image préparée.
 */
static void build_caption_image(const FtMenuTextElement *element, int negative_only,
                                FtSoftwareRendererResourceHandle **resource)
{
    g_menu_page_sprite_descriptor.width = element->image_width;
    if (negative_only ? g_menu_page_sprite_descriptor.width < 0 : g_menu_page_sprite_descriptor.width <= 0) {
        g_menu_page_sprite_descriptor.width = (int32_t)g_menu_display_width;
    }
    g_menu_page_sprite_descriptor.height = element->image_height;
    if (negative_only ? g_menu_page_sprite_descriptor.height < 0 : g_menu_page_sprite_descriptor.height <= 0) {
        g_menu_page_sprite_descriptor.height = (int32_t)g_menu_display_height;
    }
    g_menu_page_sprite_descriptor.pitch = element->image_pitch;
    g_menu_page_sprite_descriptor.origin_x = 0;
    g_menu_page_sprite_descriptor.origin_y = 0;
    g_menu_page_sprite_descriptor.pixels = element->image_pixels;
    *resource = ft_render_manage_software_resource_handle(&g_menu_page_sprite_descriptor, *resource);
}

/* Origine : 0x00411A80 BuildRendererEntryResource. */
/*
 * Prépare l'image d'une entrée de la page active : son libellé (use_secondary_resource nul), ou celle
 * de sa valeur choisie, ou à défaut celle du libellé de saisie de son champ. Les libellés sans image
 * sont ignorés. Retourne 0 pour une entrée sans libellés ou hors de la page, 1 sinon.
 */
/**
 * @brief Prépare l'image d'une entrée de la page active : son libellé, ou celle de sa valeur choisie, ou
 *        à défaut celle du libellé de saisie de son champ (voir script_player_runtime.h).
 */
int32_t ft_app_build_renderer_entry_resource(
    int32_t entry_index,
    int32_t use_secondary_resource,
    int32_t is_current_entry)
{
    const FtMenuItem *item = &g_menu_active_page->items[entry_index];
    const FtMenuTextElement *caption;
    int32_t caption_index;

    if (item->captions == 0) {
        return 0;
    }
    if (entry_index < 0 || entry_index >= g_menu_active_page->item_count) {
        return 0;
    }

    caption_index = item_caption_index(item, is_current_entry);
    if (use_secondary_resource == 0) {
        caption = &item->captions[caption_index];
        if (caption->image_pixels != 0) {
            build_caption_image(caption, 1, &g_menu_resource_pairs[entry_index].first);
        }
        return 1;
    }

    if (item->value != 0) {
        caption = &item->captions[caption_index + (*item->value - item->minimum) * 2 + 2];
    } else {
        caption = item->value_field != 0 ? item->value_field->editing_caption : 0;
        if (caption == 0) {
            return 1;
        }
    }
    if (caption->image_pixels != 0) {
        build_caption_image(caption, 0, &g_menu_resource_pairs[entry_index].second);
    }
    return 1;
}



/* Origine : 0x00492AF0 g_FtKeyboardKeyNameStorage. */
uint8_t g_keyboard_key_name_storage[1720] = {
    68, 73, 75, 32, 70, 70, 0, 0, 68, 73, 75, 32, 70, 69, 0, 0,
    68, 73, 75, 32, 70, 68, 0, 0, 68, 73, 75, 32, 70, 67, 0, 0,
    68, 73, 75, 32, 70, 66, 0, 0, 68, 73, 75, 32, 70, 65, 0, 0,
    68, 73, 75, 32, 70, 57, 0, 0, 68, 73, 75, 32, 70, 56, 0, 0,
    68, 73, 75, 32, 70, 55, 0, 0, 68, 73, 75, 32, 70, 54, 0, 0,
    68, 73, 75, 32, 70, 53, 0, 0, 68, 73, 75, 32, 70, 52, 0, 0,
    68, 73, 75, 32, 70, 51, 0, 0, 68, 73, 75, 32, 70, 50, 0, 0,
    68, 73, 75, 32, 70, 49, 0, 0, 68, 73, 75, 32, 70, 48, 0, 0,
    68, 73, 75, 32, 69, 70, 0, 0, 68, 73, 75, 32, 69, 69, 0, 0,
    68, 73, 75, 32, 69, 68, 0, 0, 68, 73, 75, 32, 69, 67, 0, 0,
    68, 73, 75, 32, 69, 66, 0, 0, 68, 73, 75, 32, 69, 65, 0, 0,
    68, 73, 75, 32, 69, 57, 0, 0, 68, 73, 75, 32, 69, 56, 0, 0,
    68, 73, 75, 32, 69, 55, 0, 0, 68, 73, 75, 32, 69, 54, 0, 0,
    68, 73, 75, 32, 69, 53, 0, 0, 68, 73, 75, 32, 69, 52, 0, 0,
    68, 73, 75, 32, 69, 51, 0, 0, 68, 73, 75, 32, 69, 50, 0, 0,
    68, 73, 75, 32, 69, 49, 0, 0, 68, 73, 75, 32, 69, 48, 0, 0,
    68, 73, 75, 32, 68, 70, 0, 0, 68, 73, 75, 32, 68, 69, 0, 0,
    65, 80, 80, 77, 69, 78, 85, 0, 87, 73, 78, 32, 68, 0, 0, 0,
    87, 73, 78, 32, 71, 0, 0, 0, 68, 73, 75, 32, 68, 65, 0, 0,
    68, 73, 75, 32, 68, 57, 0, 0, 68, 73, 75, 32, 68, 56, 0, 0,
    68, 73, 75, 32, 68, 55, 0, 0, 68, 73, 75, 32, 68, 54, 0, 0,
    68, 73, 75, 32, 68, 53, 0, 0, 68, 73, 75, 32, 68, 52, 0, 0,
    83, 85, 80, 80, 82, 0, 0, 0, 73, 78, 83, 69, 82, 0, 0, 0,
    80, 71, 32, 66, 65, 83, 0, 0, 66, 65, 83, 0, 70, 73, 78, 0,
    68, 73, 75, 32, 67, 69, 0, 0, 68, 73, 75, 32, 67, 67, 0, 0,
    68, 73, 75, 32, 67, 65, 0, 0, 80, 71, 32, 72, 65, 85, 84, 0,
    72, 65, 85, 84, 0, 0, 0, 0, 68, 69, 66, 85, 84, 0, 0, 0,
    68, 73, 75, 32, 67, 54, 0, 0, 68, 73, 75, 32, 67, 53, 0, 0,
    68, 73, 75, 32, 67, 52, 0, 0, 68, 73, 75, 32, 67, 51, 0, 0,
    68, 73, 75, 32, 67, 50, 0, 0, 68, 73, 75, 32, 67, 49, 0, 0,
    68, 73, 75, 32, 67, 48, 0, 0, 68, 73, 75, 32, 66, 70, 0, 0,
    68, 73, 75, 32, 66, 69, 0, 0, 68, 73, 75, 32, 66, 68, 0, 0,
    68, 73, 75, 32, 66, 67, 0, 0, 68, 73, 75, 32, 66, 66, 0, 0,
    68, 73, 75, 32, 66, 65, 0, 0, 68, 73, 75, 32, 66, 57, 0, 0,
    65, 76, 84, 32, 71, 82, 0, 0, 73, 77, 80, 82, 32, 69, 67, 82,
    0, 0, 0, 0, 68, 73, 75, 32, 66, 54, 0, 0, 78, 85, 77, 32,
    47, 0, 0, 0, 68, 73, 75, 32, 66, 52, 0, 0, 78, 85, 77, 32,
    44, 0, 0, 0, 68, 73, 75, 32, 66, 50, 0, 0, 68, 73, 75, 32,
    66, 49, 0, 0, 68, 73, 75, 32, 66, 48, 0, 0, 68, 73, 75, 32,
    65, 70, 0, 0, 68, 73, 75, 32, 65, 69, 0, 0, 68, 73, 75, 32,
    65, 68, 0, 0, 68, 73, 75, 32, 65, 67, 0, 0, 68, 73, 75, 32,
    65, 66, 0, 0, 68, 73, 75, 32, 65, 65, 0, 0, 68, 73, 75, 32,
    65, 57, 0, 0, 68, 73, 75, 32, 65, 56, 0, 0, 68, 73, 75, 32,
    65, 55, 0, 0, 68, 73, 75, 32, 65, 54, 0, 0, 68, 73, 75, 32,
    65, 53, 0, 0, 68, 73, 75, 32, 65, 52, 0, 0, 68, 73, 75, 32,
    65, 51, 0, 0, 68, 73, 75, 32, 65, 50, 0, 0, 68, 73, 75, 32,
    65, 49, 0, 0, 68, 73, 75, 32, 65, 48, 0, 0, 68, 73, 75, 32,
    57, 70, 0, 0, 68, 73, 75, 32, 57, 69, 0, 0, 67, 84, 82, 76,
    32, 68, 0, 0, 78, 85, 77, 32, 69, 78, 84, 0, 68, 73, 75, 32,
    57, 66, 0, 0, 68, 73, 75, 32, 57, 65, 0, 0, 68, 73, 75, 32,
    57, 57, 0, 0, 68, 73, 75, 32, 57, 56, 0, 0, 68, 73, 75, 32,
    57, 55, 0, 0, 68, 73, 75, 32, 57, 54, 0, 0, 46, 0, 0, 0,
    68, 73, 75, 32, 57, 52, 0, 0, 95, 0, 0, 0, 64, 0, 0, 0,
    68, 73, 75, 32, 56, 70, 0, 0, 68, 73, 75, 32, 56, 69, 0, 0,
    78, 85, 77, 32, 61, 0, 0, 0, 68, 73, 75, 32, 56, 67, 0, 0,
    68, 73, 75, 32, 56, 66, 0, 0, 68, 73, 75, 32, 56, 65, 0, 0,
    68, 73, 75, 32, 56, 57, 0, 0, 68, 73, 75, 32, 56, 56, 0, 0,
    68, 73, 75, 32, 56, 55, 0, 0, 68, 73, 75, 32, 56, 54, 0, 0,
    68, 73, 75, 32, 56, 53, 0, 0, 68, 73, 75, 32, 56, 52, 0, 0,
    68, 73, 75, 32, 56, 51, 0, 0, 68, 73, 75, 32, 56, 50, 0, 0,
    68, 73, 75, 32, 56, 49, 0, 0, 68, 73, 75, 32, 56, 48, 0, 0,
    68, 73, 75, 32, 55, 70, 0, 0, 68, 73, 75, 32, 55, 69, 0, 0,
    68, 73, 75, 32, 55, 68, 0, 0, 68, 73, 75, 32, 55, 67, 0, 0,
    68, 73, 75, 32, 55, 66, 0, 0, 68, 73, 75, 32, 55, 65, 0, 0,
    68, 73, 75, 32, 55, 57, 0, 0, 68, 73, 75, 32, 55, 56, 0, 0,
    68, 73, 75, 32, 55, 55, 0, 0, 68, 73, 75, 32, 55, 54, 0, 0,
    68, 73, 75, 32, 55, 53, 0, 0, 68, 73, 75, 32, 55, 52, 0, 0,
    68, 73, 75, 32, 55, 51, 0, 0, 68, 73, 75, 32, 55, 50, 0, 0,
    68, 73, 75, 32, 55, 49, 0, 0, 68, 73, 75, 32, 55, 48, 0, 0,
    68, 73, 75, 32, 54, 70, 0, 0, 68, 73, 75, 32, 54, 69, 0, 0,
    68, 73, 75, 32, 54, 68, 0, 0, 68, 73, 75, 32, 54, 67, 0, 0,
    68, 73, 75, 32, 54, 66, 0, 0, 68, 73, 75, 32, 54, 65, 0, 0,
    68, 73, 75, 32, 54, 57, 0, 0, 68, 73, 75, 32, 54, 56, 0, 0,
    68, 73, 75, 32, 54, 55, 0, 0, 70, 49, 53, 0, 70, 49, 52, 0,
    70, 49, 51, 0, 68, 73, 75, 32, 54, 51, 0, 0, 68, 73, 75, 32,
    54, 50, 0, 0, 68, 73, 75, 32, 54, 49, 0, 0, 68, 73, 75, 32,
    54, 48, 0, 0, 68, 73, 75, 32, 53, 70, 0, 0, 68, 73, 75, 32,
    53, 69, 0, 0, 68, 73, 75, 32, 53, 68, 0, 0, 68, 73, 75, 32,
    53, 67, 0, 0, 68, 73, 75, 32, 53, 66, 0, 0, 68, 73, 75, 32,
    53, 65, 0, 0, 68, 73, 75, 32, 53, 57, 0, 0, 70, 49, 50, 0,
    70, 49, 49, 0, 73, 78, 70, 0, 68, 73, 75, 32, 53, 53, 0, 0,
    68, 73, 75, 32, 53, 52, 0, 0, 78, 85, 77, 32, 46, 0, 0, 0,
    78, 85, 77, 32, 48, 0, 0, 0, 78, 85, 77, 32, 51, 0, 0, 0,
    78, 85, 77, 32, 50, 0, 0, 0, 78, 85, 77, 32, 49, 0, 0, 0,
    78, 85, 77, 32, 43, 0, 0, 0, 78, 85, 77, 32, 54, 0, 0, 0,
    78, 85, 77, 32, 53, 0, 0, 0, 78, 85, 77, 32, 52, 0, 0, 0,
    78, 85, 77, 32, 45, 0, 0, 0, 78, 85, 77, 32, 57, 0, 0, 0,
    78, 85, 77, 32, 56, 0, 0, 0, 78, 85, 77, 32, 55, 0, 0, 0,
    65, 82, 82, 32, 68, 69, 70, 0, 86, 69, 82, 82, 32, 78, 85, 77,
    0, 0, 0, 0, 70, 49, 48, 0, 70, 57, 0, 0, 70, 56, 0, 0,
    70, 55, 0, 0, 70, 54, 0, 0, 70, 53, 0, 0, 70, 52, 0, 0,
    70, 51, 0, 0, 70, 50, 0, 0, 70, 49, 0, 0, 86, 69, 82, 82,
    32, 77, 65, 74, 0, 0, 0, 0, 69, 83, 80, 65, 67, 69, 0, 0,
    65, 76, 84, 0, 78, 85, 77, 32, 42, 0, 0, 0, 83, 72, 73, 70,
    84, 32, 68, 0, 33, 0, 0, 0, 58, 0, 0, 0, 59, 0, 0, 0,
    44, 0, 0, 0, 78, 0, 0, 0, 66, 0, 0, 0, 86, 0, 0, 0,
    67, 0, 0, 0, 88, 0, 0, 0, 87, 0, 0, 0, 42, 0, 0, 0,
    83, 72, 73, 70, 84, 32, 71, 0, 67, 65, 82, 82, 69, 0, 0, 0,
    85, 32, 71, 82, 65, 86, 69, 0, 77, 0, 0, 0, 76, 0, 0, 0,
    75, 0, 0, 0, 74, 0, 0, 0, 72, 0, 0, 0, 71, 0, 0, 0,
    70, 0, 0, 0, 68, 0, 0, 0, 83, 0, 0, 0, 81, 0, 0, 0,
    67, 84, 82, 76, 32, 71, 0, 0, 69, 78, 84, 82, 69, 69, 0, 0,
    68, 79, 76, 76, 65, 82, 0, 0, 94, 0, 0, 0, 80, 0, 0, 0,
    79, 0, 0, 0, 73, 0, 0, 0, 85, 0, 0, 0, 89, 0, 0, 0,
    84, 0, 0, 0, 82, 0, 0, 0, 69, 0, 0, 0, 90, 0, 0, 0,
    65, 0, 0, 0, 84, 65, 66, 0, 69, 70, 70, 65, 67, 69, 0, 0,
    61, 0, 0, 0, 45, 0, 0, 0, 69, 83, 67, 65, 80, 69, 0, 0,
    68, 73, 75, 32, 48, 48, 0, 0
};

/* Commandes des touches d'une page sans table (0x004931A8) : Échap revient (0xFA), Entrée
 * valide (6), le pavé numérique entre aussi (6). */
uint8_t g_menu_fallback_key_commands[256] = {
    0, 250, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 254, 0, 0, 252, 0, 4, 0, 0,
    2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

/* Origine : 0x004932A8 g_FtKeyboardScanCodeToCharacter. */
uint8_t g_keyboard_scan_code_to_character[84] = {
    255, 255, 49, 50, 51, 52, 53, 54, 55, 56, 57, 48,
    45, 61, 255, 255, 65, 90, 69, 82, 84, 89, 85, 73,
    79, 80, 94, 255, 255, 255, 81, 83, 68, 70, 71, 72,
    74, 75, 76, 77, 85, 255, 255, 42, 87, 88, 67, 86,
    66, 78, 44, 59, 58, 33, 255, 42, 255, 32, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 55,
    56, 57, 45, 52, 53, 54, 43, 49, 50, 51, 48, 46
};

/* Origine : 0x00493300 g_FtKeyboardScanCodeNames. */
uint8_t * g_keyboard_scan_code_names[256] = {
    g_keyboard_key_name_storage + 1712,
    g_keyboard_key_name_storage + 1704,
    (uint8_t *)"1",
    (uint8_t *)"2",
    (uint8_t *)"3",
    (uint8_t *)"4",
    (uint8_t *)"5",
    (uint8_t *)"6",
    (uint8_t *)"7",
    (uint8_t *)"8",
    (uint8_t *)"9",
    (uint8_t *)"0",
    g_keyboard_key_name_storage + 1700,
    g_keyboard_key_name_storage + 1696,
    g_keyboard_key_name_storage + 1688,
    g_keyboard_key_name_storage + 1684,
    g_keyboard_key_name_storage + 1680,
    g_keyboard_key_name_storage + 1676,
    g_keyboard_key_name_storage + 1672,
    g_keyboard_key_name_storage + 1668,
    g_keyboard_key_name_storage + 1664,
    g_keyboard_key_name_storage + 1660,
    g_keyboard_key_name_storage + 1656,
    g_keyboard_key_name_storage + 1652,
    g_keyboard_key_name_storage + 1648,
    g_keyboard_key_name_storage + 1644,
    g_keyboard_key_name_storage + 1640,
    g_keyboard_key_name_storage + 1632,
    g_keyboard_key_name_storage + 1624,
    g_keyboard_key_name_storage + 1616,
    g_keyboard_key_name_storage + 1612,
    g_keyboard_key_name_storage + 1608,
    g_keyboard_key_name_storage + 1604,
    g_keyboard_key_name_storage + 1600,
    g_keyboard_key_name_storage + 1596,
    g_keyboard_key_name_storage + 1592,
    g_keyboard_key_name_storage + 1588,
    g_keyboard_key_name_storage + 1584,
    g_keyboard_key_name_storage + 1580,
    g_keyboard_key_name_storage + 1576,
    g_keyboard_key_name_storage + 1568,
    g_keyboard_key_name_storage + 1560,
    g_keyboard_key_name_storage + 1552,
    g_keyboard_key_name_storage + 1548,
    g_keyboard_key_name_storage + 1544,
    g_keyboard_key_name_storage + 1540,
    g_keyboard_key_name_storage + 1536,
    g_keyboard_key_name_storage + 1532,
    g_keyboard_key_name_storage + 1528,
    g_keyboard_key_name_storage + 1524,
    g_keyboard_key_name_storage + 1520,
    g_keyboard_key_name_storage + 1516,
    g_keyboard_key_name_storage + 1512,
    g_keyboard_key_name_storage + 1508,
    g_keyboard_key_name_storage + 1500,
    g_keyboard_key_name_storage + 1492,
    g_keyboard_key_name_storage + 1488,
    g_keyboard_key_name_storage + 1480,
    g_keyboard_key_name_storage + 1468,
    g_keyboard_key_name_storage + 1464,
    g_keyboard_key_name_storage + 1460,
    g_keyboard_key_name_storage + 1456,
    g_keyboard_key_name_storage + 1452,
    g_keyboard_key_name_storage + 1448,
    g_keyboard_key_name_storage + 1444,
    g_keyboard_key_name_storage + 1440,
    g_keyboard_key_name_storage + 1436,
    g_keyboard_key_name_storage + 1432,
    g_keyboard_key_name_storage + 1428,
    g_keyboard_key_name_storage + 1416,
    g_keyboard_key_name_storage + 1408,
    g_keyboard_key_name_storage + 1400,
    g_keyboard_key_name_storage + 1392,
    g_keyboard_key_name_storage + 1384,
    g_keyboard_key_name_storage + 1376,
    g_keyboard_key_name_storage + 1368,
    g_keyboard_key_name_storage + 1360,
    g_keyboard_key_name_storage + 1352,
    g_keyboard_key_name_storage + 1344,
    g_keyboard_key_name_storage + 1336,
    g_keyboard_key_name_storage + 1328,
    g_keyboard_key_name_storage + 1320,
    g_keyboard_key_name_storage + 1312,
    g_keyboard_key_name_storage + 1304,
    g_keyboard_key_name_storage + 1296,
    g_keyboard_key_name_storage + 1288,
    g_keyboard_key_name_storage + 1284,
    g_keyboard_key_name_storage + 1280,
    g_keyboard_key_name_storage + 1276,
    g_keyboard_key_name_storage + 1268,
    g_keyboard_key_name_storage + 1260,
    g_keyboard_key_name_storage + 1252,
    g_keyboard_key_name_storage + 1244,
    g_keyboard_key_name_storage + 1236,
    g_keyboard_key_name_storage + 1228,
    g_keyboard_key_name_storage + 1220,
    g_keyboard_key_name_storage + 1212,
    g_keyboard_key_name_storage + 1204,
    g_keyboard_key_name_storage + 1196,
    g_keyboard_key_name_storage + 1188,
    g_keyboard_key_name_storage + 1184,
    g_keyboard_key_name_storage + 1180,
    g_keyboard_key_name_storage + 1176,
    g_keyboard_key_name_storage + 1168,
    g_keyboard_key_name_storage + 1160,
    g_keyboard_key_name_storage + 1152,
    g_keyboard_key_name_storage + 1144,
    g_keyboard_key_name_storage + 1136,
    g_keyboard_key_name_storage + 1128,
    g_keyboard_key_name_storage + 1120,
    g_keyboard_key_name_storage + 1112,
    g_keyboard_key_name_storage + 1104,
    g_keyboard_key_name_storage + 1096,
    g_keyboard_key_name_storage + 1088,
    g_keyboard_key_name_storage + 1080,
    g_keyboard_key_name_storage + 1072,
    g_keyboard_key_name_storage + 1064,
    g_keyboard_key_name_storage + 1056,
    g_keyboard_key_name_storage + 1048,
    g_keyboard_key_name_storage + 1040,
    g_keyboard_key_name_storage + 1032,
    g_keyboard_key_name_storage + 1024,
    g_keyboard_key_name_storage + 1016,
    g_keyboard_key_name_storage + 1008,
    g_keyboard_key_name_storage + 1000,
    g_keyboard_key_name_storage + 992,
    g_keyboard_key_name_storage + 984,
    g_keyboard_key_name_storage + 976,
    g_keyboard_key_name_storage + 968,
    g_keyboard_key_name_storage + 960,
    g_keyboard_key_name_storage + 952,
    g_keyboard_key_name_storage + 944,
    g_keyboard_key_name_storage + 936,
    g_keyboard_key_name_storage + 928,
    g_keyboard_key_name_storage + 920,
    g_keyboard_key_name_storage + 912,
    g_keyboard_key_name_storage + 904,
    g_keyboard_key_name_storage + 896,
    g_keyboard_key_name_storage + 888,
    g_keyboard_key_name_storage + 880,
    g_keyboard_key_name_storage + 872,
    g_keyboard_key_name_storage + 864,
    g_keyboard_key_name_storage + 856,
    g_keyboard_key_name_storage + 848,
    g_keyboard_key_name_storage + 1640,
    g_keyboard_key_name_storage + 844,
    g_keyboard_key_name_storage + 1512,
    g_keyboard_key_name_storage + 840,
    g_keyboard_key_name_storage + 832,
    g_keyboard_key_name_storage + 828,
    g_keyboard_key_name_storage + 820,
    g_keyboard_key_name_storage + 812,
    g_keyboard_key_name_storage + 804,
    g_keyboard_key_name_storage + 796,
    g_keyboard_key_name_storage + 788,
    g_keyboard_key_name_storage + 780,
    g_keyboard_key_name_storage + 772,
    g_keyboard_key_name_storage + 764,
    g_keyboard_key_name_storage + 756,
    g_keyboard_key_name_storage + 748,
    g_keyboard_key_name_storage + 740,
    g_keyboard_key_name_storage + 732,
    g_keyboard_key_name_storage + 724,
    g_keyboard_key_name_storage + 716,
    g_keyboard_key_name_storage + 708,
    g_keyboard_key_name_storage + 700,
    g_keyboard_key_name_storage + 692,
    g_keyboard_key_name_storage + 684,
    g_keyboard_key_name_storage + 676,
    g_keyboard_key_name_storage + 668,
    g_keyboard_key_name_storage + 660,
    g_keyboard_key_name_storage + 652,
    g_keyboard_key_name_storage + 644,
    g_keyboard_key_name_storage + 636,
    g_keyboard_key_name_storage + 628,
    g_keyboard_key_name_storage + 620,
    g_keyboard_key_name_storage + 612,
    g_keyboard_key_name_storage + 604,
    g_keyboard_key_name_storage + 596,
    g_keyboard_key_name_storage + 588,
    g_keyboard_key_name_storage + 580,
    g_keyboard_key_name_storage + 572,
    g_keyboard_key_name_storage + 564,
    g_keyboard_key_name_storage + 552,
    g_keyboard_key_name_storage + 544,
    g_keyboard_key_name_storage + 536,
    g_keyboard_key_name_storage + 528,
    g_keyboard_key_name_storage + 520,
    g_keyboard_key_name_storage + 512,
    g_keyboard_key_name_storage + 504,
    g_keyboard_key_name_storage + 496,
    g_keyboard_key_name_storage + 488,
    g_keyboard_key_name_storage + 480,
    g_keyboard_key_name_storage + 472,
    g_keyboard_key_name_storage + 464,
    g_keyboard_key_name_storage + 456,
    g_keyboard_key_name_storage + 448,
    g_keyboard_key_name_storage + 440,
    g_keyboard_key_name_storage + 432,
    g_keyboard_key_name_storage + 424,
    g_keyboard_key_name_storage + 416,
    g_keyboard_key_name_storage + 408,
    g_keyboard_key_name_storage + 400,
    (uint8_t *)"GAUCHE",
    g_keyboard_key_name_storage + 392,
    (uint8_t *)"DROITE",
    g_keyboard_key_name_storage + 384,
    g_keyboard_key_name_storage + 380,
    g_keyboard_key_name_storage + 376,
    g_keyboard_key_name_storage + 368,
    g_keyboard_key_name_storage + 360,
    g_keyboard_key_name_storage + 352,
    g_keyboard_key_name_storage + 344,
    g_keyboard_key_name_storage + 336,
    g_keyboard_key_name_storage + 328,
    g_keyboard_key_name_storage + 320,
    g_keyboard_key_name_storage + 312,
    g_keyboard_key_name_storage + 304,
    g_keyboard_key_name_storage + 296,
    g_keyboard_key_name_storage + 288,
    g_keyboard_key_name_storage + 280,
    g_keyboard_key_name_storage + 272,
    g_keyboard_key_name_storage + 264,
    g_keyboard_key_name_storage + 256,
    g_keyboard_key_name_storage + 248,
    g_keyboard_key_name_storage + 240,
    g_keyboard_key_name_storage + 232,
    g_keyboard_key_name_storage + 224,
    g_keyboard_key_name_storage + 216,
    g_keyboard_key_name_storage + 208,
    g_keyboard_key_name_storage + 200,
    g_keyboard_key_name_storage + 192,
    g_keyboard_key_name_storage + 184,
    g_keyboard_key_name_storage + 176,
    g_keyboard_key_name_storage + 168,
    g_keyboard_key_name_storage + 160,
    g_keyboard_key_name_storage + 152,
    g_keyboard_key_name_storage + 144,
    g_keyboard_key_name_storage + 136,
    g_keyboard_key_name_storage + 128,
    (uint8_t *)"PAD A", /* recomp : bouton de manette */
    (uint8_t *)"PAD B", /* recomp : bouton de manette */
    (uint8_t *)"PAD X", /* recomp : bouton de manette */
    (uint8_t *)"PAD Y", /* recomp : bouton de manette */
    (uint8_t *)"PAD LB", /* recomp : bouton de manette */
    (uint8_t *)"PAD RB", /* recomp : bouton de manette */
    (uint8_t *)"PAD LT", /* recomp : bouton de manette */
    (uint8_t *)"PAD RT", /* recomp : bouton de manette */
    (uint8_t *)"PAD HAUT", /* recomp : bouton de manette */
    (uint8_t *)"PAD BAS", /* recomp : bouton de manette */
    (uint8_t *)"PAD GAUCHE", /* recomp : bouton de manette */
    (uint8_t *)"PAD DROITE", /* recomp : bouton de manette */
    g_keyboard_key_name_storage + 24,
    g_keyboard_key_name_storage + 16,
    g_keyboard_key_name_storage + 8,
    g_keyboard_key_name_storage + 0,
};


} /* extern "C" */
