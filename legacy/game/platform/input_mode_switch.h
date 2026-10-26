#ifndef FUNTRACKS_INPUT_MODE_SWITCH_H
#define FUNTRACKS_INPUT_MODE_SWITCH_H

#include "application/record_bank_storage.h"
#include "runtime/file_utility.h"
#include "application/multiplayer_sync.h"
#include "platform/directinput_backend.h"
#include "audio/sound_runtime.h"
#include "renderer/configure_current_display_mode.h"
#include "application/script_player_runtime.h"
#include "platform/reset_menu_input_and_selection_state.h"
#include "platform/set_input_counter_and_rate_a_on_code6.h"
#include "application/render_main_menu_screen.h"
#include "application/directplay.h"
#include "renderer/graphics_dispatch.h"
#include "application/menu_pages.h"
#include "application/menu_network_session.h"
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

typedef int32_t (FT_STDCALL *FtDestroyWindowProc)(FtAddress32 window);

extern __declspec(dllimport) int32_t FT_STDCALL DestroyWindow(FtAddress32 window);


extern int32_t g_app_fullscreen_graphics_mode_enabled;
extern int32_t g_graphics_mode_switch_in_progress;
extern double g_menu_ripple_in_time;
extern FtAddress32 g_menu_palette;
extern int32_t g_menu_pending_network_role_selection;
extern int32_t g_game_skip_display_mode_prepass_once;
extern FtAddress32 g_game_main_window;
extern int32_t g_net_session_mode;
extern double g_menu_quit_fade_time;
extern double g_menu_start_race_fade_time;
extern FtAddress32 g_input_state_byte_table_base;

typedef struct FtOptionRecord {
    unsigned char reserved[0x14];
    int value;
} FtOptionRecord;

extern int32_t g_menu_available_car_indices[11];
extern FtAddress32 g_menu_car_short_names[12];

/* Command handlers; the first argument is ignored by the byte-code handlers. */

#endif
