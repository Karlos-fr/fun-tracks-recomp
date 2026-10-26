/*
 * Input mode switch handlers and menu input reset (0x004045C0-0x00404A3E).
 *
 * Original file proven by its constant pool, 0x00479180 (0.01), a value the
 * preceding file keeps in its own copy. 004045F0-004047E0 use no constant and
 * stay with 004045C0.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */

#include "game/application/record_bank_storage.h"
#include "game/application/menu_pages.h"
#include "game/settings/game_settings.h"
#include "game/data/absolute_symbols.h"
#include "game/input/reset_menu_input_and_selection_state.h"
#include <string.h>
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/menu_text_tables.h"
#include "game/application/race_session_loading.h"
#include "game/application/session_asset_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/update_script_player_object_transforms.h"
#include "game/application/world_asset_loading.h"
#include "game/data/unresolved_absolute_tables.h"
#include "game/simulation/active_car_auxiliary_position.h"
#include "game/simulation/active_car_ghost_recording.h"
#include "game/simulation/active_car_sound_response.h"
#include "game/simulation/active_car_surface_effect.h"
#include "game/simulation/animated_object.h"
#include "game/simulation/dynamic_world_object_insert.h"
#include "game/simulation/dynamic_world_object_pool.h"
#include "game/simulation/dynamic_world_object_update.h"
#include "game/simulation/eligible_car_race_times.h"
#include "game/simulation/ghost_car_playback.h"
#include "game/simulation/participant_speed_range_flags.h"
#include "game/simulation/race_participant_vehicles.h"
#include "game/simulation/race_timing_reset.h"
#include "game/simulation/race_world_initialization.h"
#include "game/simulation/world_object_slot_pool.h"
#include "game/ui/pause_menu_overlay.h"
#include "game/world/transparent_sprite_object_update.h"
#include "platform/engine/directplay_session_shutdown.h"

/* Persistent input configuration fields (unaligned DWORDs in the bank). */
#define FT_DIRECTPLAY_MODE_SELECTION g_menu_pending_network_role_selection
#define FT_SESSION_SELECTION_STATE_ADDRESS ((uint8_t *)&g_menu_network_session)
#define FT_DIRECTPLAY_LIST_REFRESH_FLAG g_menu_network_session.sync_stage
/* Double view of input rate B (low dword symbol at 0x004BE8A0). */

/* Origine : 0x004045C0 SetInputCounterAndRateBOnCode6. */
void ft_sys_set_input_counter_and_rate_b_on_code6(int32_t unused, unsigned char code)
{
    (void)unused;
    if (code == 6u) {
        ft_app_set_menu_input_lock_time(0x320);
        g_menu_start_race_fade_time = 0.01;
    }
}

/* Origine : 0x004045F0 ReinitializeRuntimeSubsystemsForModeChange. */
/*
 * Code 6 (entrée « Jeu en réseau ») : ferme la session réseau, laisse le joueur en choisir une,
 * puis prépare la page du réseau ou revient au menu.
 *
 * Parameters:
 *   unused: ignored first caller argument.
 *   code: command byte; only value 6 runs the reinitialization sequence.
 * Returns: nothing.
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
        *(unsigned char *)(uintptr_t)(g_input_state_byte_table_base + 1) = 1;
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
        *(unsigned char *)(uintptr_t)(g_input_state_byte_table_base + 1u) = 1u;
    }
}

/* Origine : 0x00404770 DeleteBundledGhostFilesOnCode6. */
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

/* Origine : 0x004047E0 ResetMenuInputAndSelectionState. */
void ft_sys_reset_menu_input_and_selection_state(void)
{
    int offset;
    int i;

    for (offset = 0; offset < 100; offset += 4) {
        *(int *)((char *)((int *)&g_settings_menu.menu_option_values[0]) + offset) =
            (*(FtOptionRecord **)((char *)((FtOptionRecord **)g_menu_pages) + offset))->value;
    }

    if (g_settings_menu.menu_option_values[0] == 1) {
        g_settings_menu.is_two_players = g_settings_menu.menu_option_values[2] ^ 1;
    } else {
        g_settings_menu.is_two_players = 0;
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
}
