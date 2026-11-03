/**
 * @file reset_menu_input_and_selection_state.c
 * @brief Actions des entrées de menu et report des choix des menus dans les réglages
 * (0x004045C0-0x00404A3E).
 *
 * Fichier d'origine établi par sa réserve de constantes, 0x00479180 (0,01), valeur dont le
 * fichier précédent garde sa propre copie. 004045F0 à 004047E0 n'emploient aucune constante
 * et restent avec 004045C0. Profil du compilateur : MSVC 4.2 /O2 /G5.
 */

#include "game/application/record_bank_storage.h"
#include "platform/ft_input.h"
#include "game/application/menu_pages.h"
#include "game/settings/game_settings.h"
#include "game/data/absolute_symbols.h"
#include "game/input/reset_menu_input_and_selection_state.h"
#include "game/players/local_players.h"
#include "tests/harness/ft_harness.h"
#include <string.h>
#include "game/application/menu_text_tables.h"
#include "platform/engine/directplay_session_shutdown.h"

/* Champs de la session réseau des menus. */
#define FT_DIRECTPLAY_MODE_SELECTION g_menu_pending_network_role_selection
#define FT_SESSION_SELECTION_STATE_ADDRESS ((uint8_t *)&g_menu_network_session)
#define FT_DIRECTPLAY_LIST_REFRESH_FLAG g_menu_network_session.sync_stage
/* Origine : 0x004045C0 SetInputCounterAndRateBOnCode6. */
/**
 * @brief Action « Départ » (code 6) : bloque les commandes du menu et lance le fondu de départ de la
 *        course (g_menu_start_race_fade_time) (voir reset_menu_input_and_selection_state.h).
 */
void ft_sys_set_input_counter_and_rate_b_on_code6(int32_t unused, unsigned char code)
{
    (void)unused;
    if (code == 6u) {
        ft_app_set_menu_input_lock_time(800);
        g_menu_start_race_fade_time = 0.01;
    }
}

/* Origine : 0x004045F0 ReinitializeRuntimeSubsystemsForModeChange. */
/*
 * Code 6 (entrée « Jeu en réseau ») : ferme la session réseau, laisse le joueur en choisir une,
 * puis prépare la page du réseau ou revient au menu.
 *
 * Paramètres : unused est ignoré ; seul le code 6 lance la séquence.
 */
/**
 * @brief Entrée « Jeu en réseau » (code 6) : ferme la session réseau, laisse le joueur en choisir une,
 *        puis prépare la page du réseau ou revient au menu (voir reset_menu_input_and_selection_state.h).
 */
void ft_sys_reinitialize_runtime_subsystems_for_mode_change(
    int32_t unused,
    unsigned char code)
{
    (void)unused;
    ft_net_shutdown_direct_play_session();
    if (code != 6) {
        return;
    }

    /*
     * En 1997, le jeu quittait ici le plein écran (son, DirectInput et DirectDraw arrêtés, fenêtre
     * détruite puis recréée) pour montrer le dialogue Windows de DirectPlay, puis y revenait de la
     * même façon. Le réseau (ft_net) n'ouvre plus de dialogue Windows : les deux bascules sont
     * retirées ; elles faisaient planter le jeu sous le harnais (mémoire libérée relue par ddraw).
     */
    ft_net_initialize_direct_play_state_and_open_configuration_dialog();

    if (g_net_session_mode != 3 && g_net_session_mode != 4) {
        g_input_state_byte_table_base[FT_KEY_ESCAPE] = 1;
    } else {
        ft_net_refresh_direct_play_player_list();
        FT_DIRECTPLAY_MODE_SELECTION = 1;
        if (g_net_session_mode != 3) {
            FT_DIRECTPLAY_MODE_SELECTION = 2;
        }
        FT_DIRECTPLAY_LIST_REFRESH_FLAG = 0;
    }

    g_game_skip_display_mode_prepass_once = 1;
    ft_gfx_configure_current_display_mode();
    ft_render_upload_graphics_palette(g_menu_palette);
    ft_app_reset_session_selection_state(FT_SESSION_SELECTION_STATE_ADDRESS);
}

/* Origine : 0x00404720 ResetInputDefaultsPreservingSelectedFieldsOnCode6. */
/**
 * @brief Action « Réglages par défaut » (code 6) : remet les réglages d'origine en gardant les voitures
 *        bonus débloquées et la langue (voir reset_menu_input_and_selection_state.h).
 */
void ft_sys_reset_input_defaults_preserving_selected_fields_on_code6(
    int32_t unused,
    unsigned char code)
{
    int32_t saved_field_0b;
    int32_t saved_field_07;
    int32_t saved_field_13;

    (void)unused;
    if (code == 6u) {
        saved_field_07 = g_settings_menu.unlocked_bonus_car_count;
        saved_field_0b = g_settings_menu.is_last_bonus_car_unlocked;
        saved_field_13 = g_settings_menu.language;
        ft_app_initialize_input_defaults();
        g_settings_menu.unlocked_bonus_car_count = saved_field_07;
        g_settings_menu.is_last_bonus_car_unlocked = saved_field_0b;
        g_settings_menu.language = saved_field_13;
        g_input_state_byte_table_base[FT_KEY_ESCAPE] = 1u;
    }
}

/* Origine : 0x00404770 DeleteBundledGhostFilesOnCode6. */
/**
 * @brief Action « Effacer les fantômes » (code 6) : supprime les sept fichiers .GST du dossier GHOSTS
 *        (voir reset_menu_input_and_selection_state.h).
 */
void ft_sys_delete_bundled_ghost_files_on_code6(
    int32_t unused,
    unsigned char code)
{
    unsigned char *input_state;

    (void)unused;
    if (code == 6) {
        ft_file_delete_file_and_map_result("GHOSTS\\CAPETHOR.GST");
        ft_file_delete_file_and_map_result("GHOSTS\\MOOSEJAW.GST");
        ft_file_delete_file_and_map_result("GHOSTS\\GOLDRUSH.GST");
        ft_file_delete_file_and_map_result("GHOSTS\\SNAKEISL.GST");
        ft_file_delete_file_and_map_result("GHOSTS\\YODELPEA.GST");
        ft_file_delete_file_and_map_result("GHOSTS\\TOKYOBUL.GST");
        ft_file_delete_file_and_map_result("GHOSTS\\LOSTRUIN.GST");
        input_state = (unsigned char *)(uintptr_t)g_input_state_byte_table_base;
        input_state[1] = 1;
    }
}

/**
 * @brief Recomp (docs/MULTIPLAYER_PLAN.md, étape 3) : à plusieurs, les joueurs 3 à 6 du poste prennent
 *        les participants 2 à 5 : leur voiture, leur boîte et leur nom ; en contre la montre, la course
 *        n'a que les joueurs. À 1 et 2 joueurs, rien ne change.
 */
static void add_local_players(void)
{
    int32_t count = g_settings_menu.is_two_players == 1 ? ft_local_players_count() : 1;
    int32_t player;

    if (count <= 2) {
        return;
    }
    for (player = 2; player < count; ++player) {
        const FtLocalPlayer *entry = ft_local_player(player);
        int32_t car = entry->car >= 0 && entry->car < 11 ? entry->car : 0;

        g_settings_menu.participant_cars[player] = g_menu_available_car_indices[car];
        g_settings_menu.participant_gearboxes[player] = entry->gearbox;
        g_settings_menu.participant_controls[player] = 0;
        strncpy(g_settings_menu.participant_names[player],
                entry->name[0] != '\0' ? entry->name : g_menu_car_short_names[g_settings_menu.participant_cars[player]],
                FT_SETTINGS_NAME_LENGTH - 1);
        g_settings_menu.participant_names[player][FT_SETTINGS_NAME_LENGTH - 1] = '\0';
    }
    if (g_settings_menu.game_mode == 2) {
        g_settings_menu.participant_count = count;
    }
}

/* Origine : 0x004047E0 ResetMenuInputAndSelectionState. */
/** Reporte les choix des pages de menu dans g_settings_menu (mode de jeu, voitures, noms,
 *  boîtes, commandes, circuit, nombre de participants), avant l'écriture de fun_win.btz. */
void ft_sys_reset_menu_input_and_selection_state(void)
{
    int i;

    /* Entrée choisie de chacune des 25 pages. */
    for (i = 0; i < FT_MENU_PAGE_COUNT; ++i) {
        g_settings_menu.menu_option_values[i] = g_menu_pages[i]->selected_item;
    }

    if (g_settings_menu.menu_option_values[0] == 1) {
        g_settings_menu.is_two_players = g_settings_menu.menu_option_values[2] ^ 1;
    } else {
        g_settings_menu.is_two_players = 0;
    }
    /* Recomp : harnais (commande « players »), course à plusieurs sans passer par les menus. */
    if (ft_harness_player_count() > 1) {
        g_settings_menu.is_two_players = 1;
    }

    if (g_settings_menu.menu_option_values[3] == 0) {
        g_settings_menu.game_mode = 0;
    } else if (g_settings_menu.menu_option_values[3] == 1) {
        g_settings_menu.game_mode = 1;
    } else if (g_settings_menu.menu_option_values[3] == 2) {
        g_settings_menu.game_mode = 2;
    } else if (g_settings_menu.menu_option_values[3] == 3) {
        g_settings_menu.game_mode = 3;
    }

    g_settings_menu.participant_cars[0] = g_menu_available_car_indices[g_settings_menu.player_cars[0]];
    if (g_settings_menu.is_two_players == 1) {
        g_settings_menu.participant_cars[1] = g_menu_available_car_indices[g_settings_menu.player_cars[1]];
    } else {
        g_settings_menu.participant_cars[1] = 1;
    }

    for (i = 2; i < 8; ++i) {
        g_settings_menu.participant_cars[i] = i;
    }

    {
        char *label;
        int *selection;
        selection = &g_settings_menu.participant_cars[1];
        label = g_settings_menu.participant_names[1];
        do {
            strcpy(label, g_menu_car_short_names[*selection]);
            ++selection;
            label += 15;
        } while (label < ((char *)&g_settings_menu.player2_name[0]));
    }

    if (g_settings_menu.is_two_players == 1) {
        strcpy(g_settings_menu.participant_names[1], g_settings_menu.player2_name);
    }

    if (g_settings_menu.is_two_players == 1) {
        g_settings_menu.participant_gearboxes[1] = g_settings_menu.player2_gearbox;
    } else {
        g_settings_menu.participant_gearboxes[1] = 1;
    }

    for (i = 0; i < 6; ++i) {
        ((int *)&g_settings_menu.participant_gearboxes[2])[i] = 1;
    }

    g_settings_menu.participant_controls[0] = 0;
    if (g_menu_network_session.role != 2) {
        g_settings_menu.participant_controls[0] = 2;
    }

    g_settings_menu.participant_controls[1] = 0;
    if (g_settings_menu.is_two_players != 1) {
        g_settings_menu.participant_controls[1] = 1;
    }

    for (i = 0; i < 6; ++i) {
        ((int *)&g_settings_menu.participant_controls[2])[i] = 1;
    }

    if (g_settings_menu.game_mode == 0) {
        g_settings_menu.track_index = 0;
    } else {
        g_settings_menu.track_index = g_settings_menu.menu_option_values[6];
    }

    g_settings_menu.view_size_index = 3 - g_settings_menu.screen_size;

    if (g_settings_menu.game_mode != 2) {
        g_settings_menu.participant_count = 6;
    } else {
        g_settings_menu.participant_count = 2;
        if (g_settings_menu.is_two_players == 0) {
            g_settings_menu.participant_count = 1;
        }
    }

    for (i = 0; i < 8; ++i) {
        g_settings_menu.participant_order[i] = i;
    }

    g_settings_menu.network_mode = g_menu_network_session.role;
    g_settings_menu.cleared_on_menu_reset = 0;
    add_local_players();
}
