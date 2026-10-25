/*
 * Input mode switch handlers and menu input reset (0x004045C0-0x00404A3E).
 *
 * Original file proven by its constant pool, 0x00479180 (0.01), a value the
 * preceding file keeps in its own copy. 004045F0-004047E0 use no constant and
 * stay with 004045C0.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */

#include "application/record_bank_storage.h"
#include "settings/game_settings.h"
#include "reconstruction/absolute_symbols.h"
#include "platform/reset_menu_input_and_selection_state.h"
#include <string.h>

/* Persistent input configuration fields (unaligned DWORDs in the bank). */
#define g_FtInputConfigPersistentField07 g_settings_menu.unlocked_bonus_car_count
#define g_FtInputConfigPersistentField0B g_settings_menu.is_last_bonus_car_unlocked
#define g_FtInputConfigPersistentField13 g_settings_menu.language
#define FT_MENU_GRAPHICS_DISPATCH_ARGUMENT (*(FtAddress32 *)(void *)(g_FtObservedAbsoluteData_004BE5A8 + 8))
#define FT_DIRECTPLAY_MODE_SELECTION (*(long *)(void *)g_FtObservedAbsoluteData_004BE634)
#define FT_SESSION_SELECTION_STATE_ADDRESS ((FtAddress32)(uintptr_t)g_FtObservedAbsoluteData_004BE710)
#define FT_DIRECTPLAY_LIST_REFRESH_FLAG (*(long *)(void *)g_FtObservedAbsoluteData_004BE718)
/* Double view of input rate B (low dword symbol at 0x004BE8A0). */
#define FT_INPUT_RATE_B g_FtInputRateBField4BE8A0

/* Origine : 0x004045C0 SetInputCounterAndRateBOnCode6. */
void ft_sys_set_input_counter_and_rate_b_on_code6(long unused, unsigned char code)
{
    (void)unused;
    if (code == 6u) {
        SetInputCounterByOffset4C4E5C(0x320);
        FT_INPUT_RATE_B = 0.01;
    }
}

/* Origine : 0x004045F0 ReinitializeRuntimeSubsystemsForModeChange. */
/*
 * Reinitializes window, graphics, input, sound and DirectPlay state when code 6
 * asks for a runtime mode change.
 *
 * Parameters:
 *   unused: ignored first caller argument.
 *   code: command byte; only value 6 runs the reinitialization sequence.
 * Returns: nothing.
 */
void ft_sys_reinitialize_runtime_subsystems_for_mode_change(
    long unused,
    unsigned char code)
{
    FtAddress32 main_window;

    (void)unused;
    ft_net_shutdown_direct_play_session();
    if (code != 6) {
        return;
    }

    g_graphics_mode_switch_in_progress = 1;
    ft_audio_suspend_sound_system();
    ft_platform_shutdown_direct_input();
    ft_render_shutdown_graphics_backend();
    main_window = g_game_main_window;
    DestroyWindow(main_window);
    g_app_fullscreen_graphics_mode_enabled = g_app_fullscreen_graphics_mode_enabled == 0;
    ft_render_initialize_graphics_backend();
    ft_platform_reinitialize_direct_input();
    ft_audio_resume_sound_system();
    g_graphics_mode_switch_in_progress = 0;

    ft_net_initialize_direct_play_state_and_open_configuration_dialog();

    g_graphics_mode_switch_in_progress = 1;
    ft_audio_suspend_sound_system();
    ft_platform_shutdown_direct_input();
    ft_render_shutdown_graphics_backend();
    main_window = g_game_main_window;
    DestroyWindow(main_window);
    g_app_fullscreen_graphics_mode_enabled = g_app_fullscreen_graphics_mode_enabled == 0;
    ft_render_initialize_graphics_backend();
    ft_platform_reinitialize_direct_input();
    ft_audio_resume_sound_system();
    g_graphics_mode_switch_in_progress = 0;

    if (g_FtNetworkModeByOffset50F9E4 != 3 && g_FtNetworkModeByOffset50F9E4 != 4) {
        *(unsigned char *)(uintptr_t)(g_input_state_byte_table_base + 1) = 1;
    } else {
        ft_net_refresh_direct_play_player_list();
        FT_DIRECTPLAY_MODE_SELECTION = 1;
        if (g_FtNetworkModeByOffset50F9E4 != 3) {
            FT_DIRECTPLAY_MODE_SELECTION = 2;
        }
        FT_DIRECTPLAY_LIST_REFRESH_FLAG = 0;
    }

    g_game_skip_display_mode_prepass_once = 1;
    ft_gfx_configure_current_display_mode();
    ft_render_graphics_backend_dispatch30(FT_MENU_GRAPHICS_DISPATCH_ARGUMENT);
    ft_app_reset_session_selection_state(FT_SESSION_SELECTION_STATE_ADDRESS);
}

/* Origine : 0x00404720 ResetInputDefaultsPreservingSelectedFieldsOnCode6. */
void ft_sys_reset_input_defaults_preserving_selected_fields_on_code6(
    unsigned long unused,
    unsigned char code)
{
    long saved_field_0b;
    long saved_field_07;
    long saved_field_13;

    (void)unused;
    if (code == 6u) {
        saved_field_07 = g_FtInputConfigPersistentField07;
        saved_field_0b = g_FtInputConfigPersistentField0B;
        saved_field_13 = g_FtInputConfigPersistentField13;
        ft_app_initialize_input_defaults();
        g_FtInputConfigPersistentField07 = saved_field_07;
        g_FtInputConfigPersistentField0B = saved_field_0b;
        g_FtInputConfigPersistentField13 = saved_field_13;
        *(unsigned char *)(uintptr_t)(g_input_state_byte_table_base + 1u) = 1u;
    }
}

/* Origine : 0x00404770 DeleteBundledGhostFilesOnCode6. */
void ft_sys_delete_bundled_ghost_files_on_code6(
    unsigned long unused,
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
            (*(FtOptionRecord **)((char *)((FtOptionRecord * *)g_FtObservedDataBlock_00404A40_004BE768) + offset))->value;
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

    g_settings_menu.participant_cars[0] = g_FtCheatIndexOrderByOffset4BE6E0[g_settings_menu.player_cars[0]];
    if (g_settings_menu.is_two_players == 1) {
        g_settings_menu.participant_cars[1] = g_FtCheatIndexOrderByOffset4BE6E0[g_settings_menu.player_cars[1]];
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
            strcpy(label, ((const char * *)g_FtObservedPointer_0047E558)[*selection]);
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
    if ((*(int *)g_FtObservedAbsoluteData_004BE710) != 2) {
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

    g_settings_menu.network_mode = (*(int *)g_FtObservedAbsoluteData_004BE710);
    g_settings_menu.cleared_on_menu_reset = 0;
}
