/**
 * @file record_bank_initialization_symbols.h
 * @brief Adresses des pages et des tables du menu employées par
 * ft_app_initialize_track_label_record_banks.
 */
#ifndef FUNTRACKS_RECORD_BANK_INITIALIZATION_SYMBOLS_H
#define FUNTRACKS_RECORD_BANK_INITIALIZATION_SYMBOLS_H

#include "game/renderer/display_modes.h"
#include "game/application/menu_object_records.h"
#include "game/application/record_bank_initialization.h"
#include "game/application/script_player_runtime.h"
#include "game/application/render_main_menu_screen.h"
#include "platform/engine/file_utility.h"
#include "game/application/menu_pages.h"
#include "game/settings/game_settings.h"




/* Adresses des pages et tables du menu employées par l'initialisation. */
struct FtMenuObjectRecord;
#define FT_ADDRESS_OF(storage) ((void *)(storage))
#define FT_INITIAL_MENU_OBJECT0_ADDRESS FT_ADDRESS_OF(&g_menu_en_main)
#define FT_INITIAL_MENU_OBJECT1_ADDRESS FT_ADDRESS_OF(&g_menu_en_options)
#define FT_INITIAL_MENU_OBJECT2_ADDRESS FT_ADDRESS_OF(&g_menu_en_multiplayer)
#define FT_INITIAL_MENU_OBJECT3_ADDRESS FT_ADDRESS_OF(&g_menu_en_game_mode)
#define FT_INITIAL_MENU_OBJECT4_ADDRESS FT_ADDRESS_OF(&g_menu_en_player1_car)
#define FT_INITIAL_MENU_OBJECT5_ADDRESS FT_ADDRESS_OF(&g_menu_en_player2_car)
#define FT_INITIAL_MENU_OBJECT6_ADDRESS FT_ADDRESS_OF(&g_menu_en_track)
#define FT_INITIAL_MENU_OBJECT7_ADDRESS FT_ADDRESS_OF(&g_menu_en_network_role)
#define FT_INITIAL_MENU_OBJECT8_ADDRESS FT_ADDRESS_OF(&g_menu_en_network_session)
#define FT_INITIAL_MENU_OBJECT9_ADDRESS FT_ADDRESS_OF(&g_menu_en_display_options)
#define FT_INITIAL_MENU_OBJECT10_ADDRESS FT_ADDRESS_OF(&g_menu_en_sound_options)
#define FT_INITIAL_MENU_OBJECT11_ADDRESS FT_ADDRESS_OF(&g_menu_en_player1_options)
#define FT_INITIAL_MENU_OBJECT12_ADDRESS FT_ADDRESS_OF(&g_menu_en_player2_options)
#define FT_INITIAL_MENU_OBJECT13_ADDRESS FT_ADDRESS_OF(&g_menu_en_player1_keys)
#define FT_INITIAL_MENU_OBJECT14_ADDRESS FT_ADDRESS_OF(&g_menu_en_player2_keys)
#define FT_INITIAL_MENU_OBJECT15_ADDRESS FT_ADDRESS_OF(&g_menu_en_race_options)
#define FT_INITIAL_MENU_OBJECT16_ADDRESS FT_ADDRESS_OF(&g_menu_en_best_times)
#define FT_INITIAL_MENU_OBJECT17_ADDRESS FT_ADDRESS_OF(&g_menu_en_player1_joystick_calibration)
#define FT_INITIAL_MENU_OBJECT18_ADDRESS FT_ADDRESS_OF(&g_menu_en_player2_joystick_calibration)
#define FT_INITIAL_MENU_OBJECT19_ADDRESS FT_ADDRESS_OF(&g_menu_en_player1_pedals_calibration)
#define FT_INITIAL_MENU_OBJECT20_ADDRESS FT_ADDRESS_OF(&g_menu_en_player2_pedals_calibration)
#define FT_DEFAULT_MENU_OBJECT_ADDRESS FT_ADDRESS_OF(&g_menu_language_page)
#define FT_INITIAL_MENU_OBJECT22_ADDRESS FT_ADDRESS_OF(&g_menu_en_quit_confirmation)
#define FT_INITIAL_MENU_OBJECT23_ADDRESS FT_ADDRESS_OF(&g_menu_en_restore_settings_confirmation)
#define FT_INITIAL_MENU_OBJECT24_ADDRESS FT_ADDRESS_OF(&g_menu_en_reset_ghost_confirmation)
/* 0x004BE768: 25 menu object pointers, walked by byte offset. */
#define FT_INITIAL_MENU_OBJECT_TABLE_BYTES ((unsigned char *)g_menu_pages)
/* 0x004BFA87 : les 25 indices choisis sont à l'octet 1287 des 1431 octets des réglages. */
#define FT_MENU_SELECTION_INDICES ((uint32_t *)&g_settings_menu.menu_option_values[0])
#define FT_SERIALIZED_INPUT_CONFIGURATION_ADDRESS FT_ADDRESS_OF(&g_settings_menu)
/* 0x00490788: six original 100-byte menu object pointer tables. */
#define FT_ORIGINAL_MENU_OBJECT_TABLE_BYTES ((unsigned char *)g_menu_default_language_pages)
/* 0x004BE8C8: the six runtime copies of those tables. */
#define FT_MENU_OBJECT_POINTER_BANK_BYTES ((unsigned char *)g_menu_language_pages)
#define FT_MENU_OBJECT_BANK_STORAGE1_ADDRESS FT_ADDRESS_OF(g_menu_de_screens)
#define FT_MENU_OBJECT_BANK_STORAGE2_ADDRESS FT_ADDRESS_OF(g_menu_it_screens)
#define FT_MENU_OBJECT_BANK_STORAGE0_ADDRESS FT_ADDRESS_OF(g_menu_en_screens)
#define FT_MENU_OBJECT_BANK_STORAGE3_ADDRESS FT_ADDRESS_OF(g_menu_es_screens)
#define FT_MENU_OBJECT_BANK_STORAGE4_ADDRESS FT_ADDRESS_OF(g_menu_sv_screens)
#define FT_MENU_OBJECT_BANK_STORAGE5_ADDRESS FT_ADDRESS_OF(g_menu_fr_screens)
#define FT_RENDERER_DEFAULT_TRANSITION_CALLBACKS_ADDRESS FT_ADDRESS_OF(g_menu_default_transition_callbacks)
#define FT_INPUT_STATE_BYTES_ADDRESS FT_ADDRESS_OF(g_direct_input_state_bytes)
#define FT_RENDERER_DEFAULT_AUXILIARY_TABLE_ADDRESS FT_ADDRESS_OF(g_menu_default_assignable_keys)
#define FT_RENDERER_DEFAULT_TRANSITIONS_ADDRESS FT_ADDRESS_OF(g_render_default_transitions)
#define FT_SYSTEM_FONT_HANDLES_ADDRESS FT_ADDRESS_OF(g_app_system_font_handles)

#endif /* FUNTRACKS_RECORD_BANK_INITIALIZATION_SYMBOLS_H */
