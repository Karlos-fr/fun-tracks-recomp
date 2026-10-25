#ifndef FUNTRACKS_INPUT_MODE_SWITCH_H
#define FUNTRACKS_INPUT_MODE_SWITCH_H

#include "application/record_bank_storage.h"
#include "reconstruction/absolute_symbols.h"

/* Shared declarations of set_input_counter_and_rate_a_on_code6.c and
 * reset_menu_input_and_selection_state.c (0x00404590-0x00404A3E): ABI
 * declarations and external storage; no globals are defined here. */
#if defined(_MSC_VER)
#define FT_STDCALL __stdcall
#elif defined(__i386__)
#define FT_STDCALL __attribute__((stdcall))
#else
#define FT_STDCALL
#endif

typedef long (FT_STDCALL *FtDestroyWindowProc)(FtAddress32 window);

extern __declspec(dllimport) long FT_STDCALL DestroyWindow(FtAddress32 window);

extern long ft_gfx_configure_current_display_mode(void);
extern long ft_app_reset_session_selection_state(FtAddress32 state);
extern long ft_platform_shutdown_direct_input(void);
extern long ft_platform_reinitialize_direct_input(void);
extern long ft_render_initialize_graphics_backend(void);
extern long ft_render_shutdown_graphics_backend(void);
extern long ft_render_graphics_backend_dispatch30(FtAddress32 palette_data);
extern long ft_audio_suspend_sound_system(void);
extern long ft_audio_resume_sound_system(void);
extern long ft_net_initialize_direct_play_state_and_open_configuration_dialog(void);
extern long ft_net_shutdown_direct_play_session(void);
extern long ft_net_refresh_direct_play_player_list(void);
extern long SetInputCounterByOffset4C4E5C(long value);
extern void ft_app_initialize_input_defaults(void);
extern long ft_file_delete_file_and_map_result(const char *file_name);

extern long g_app_fullscreen_graphics_mode_enabled;
extern long g_graphics_mode_switch_in_progress;
extern double g_menu_ripple_in_time;
extern FtAddress32 g_menu_palette;
extern unsigned char g_FtObservedAbsoluteData_004BE634[4];
extern long g_game_skip_display_mode_prepass_once;
extern unsigned char g_FtObservedAbsoluteData_004BE710[4];
extern unsigned char g_FtObservedAbsoluteData_004BE718[4];
extern FtAddress32 g_game_main_window;
extern long g_FtNetworkModeByOffset50F9E4;
extern double g_FtInputRateAField4BE8C0;
extern double g_FtInputRateBField4BE8A0;
extern FtAddress32 g_input_state_byte_table_base;

typedef struct FtOptionRecord {
    unsigned char reserved[0x14];
    int value;
} FtOptionRecord;

extern unsigned char g_FtObservedDataBlock_00404A40_004BE768[100];
extern int32_t g_FtCheatIndexOrderByOffset4BE6E0[11];
extern FtAddress32 g_FtObservedPointer_0047E558[12];

/* Command handlers; the first argument is ignored by the byte-code handlers. */
void ft_sys_set_input_counter_and_rate_a_on_code6(long unused, unsigned char code);
void ft_sys_set_input_counter_and_rate_b_on_code6(long unused, unsigned char code);
void ft_sys_reinitialize_runtime_subsystems_for_mode_change(
    long unused, unsigned char code);
void ft_sys_reset_input_defaults_preserving_selected_fields_on_code6(
    unsigned long unused, unsigned char code);
void ft_sys_delete_bundled_ghost_files_on_code6(unsigned long unused, unsigned char code);
void ft_sys_reset_menu_input_and_selection_state(void);

#endif
