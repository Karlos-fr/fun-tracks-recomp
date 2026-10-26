/**
 * @file input_mode_switch.h
 * @brief Déclarations communes des actions des entrées de menu (dossier game/input).
 */
#ifndef FUNTRACKS_INPUT_MODE_SWITCH_H
#define FUNTRACKS_INPUT_MODE_SWITCH_H

#include "game/application/record_bank_storage.h"
#include "game/application/menu_object_records.h"
#include "platform/engine/file_utility.h"
#include "game/application/multiplayer_sync.h"
#include "platform/engine/directinput_backend.h"
#include "game/audio/sound_runtime.h"
#include "game/renderer/configure_current_display_mode.h"
#include "game/application/script_player_runtime.h"
#include "game/input/reset_menu_input_and_selection_state.h"
#include "game/input/set_input_counter_and_rate_a_on_code6.h"
#include "game/application/render_main_menu_screen.h"
#include "platform/engine/directplay.h"
#include "render/software/graphics_dispatch.h"
#include "game/application/menu_pages.h"
#include "game/application/menu_network_session.h"
#include "game/data/absolute_symbols.h"

/* Déclarations communes de set_input_counter_and_rate_a_on_code6.c et de
 * reset_menu_input_and_selection_state.c (0x00404590-0x00404A3E) ; aucune donnée n'est
 * définie ici. */
#if defined(_MSC_VER)
#define FT_STDCALL __stdcall
#elif defined(__i386__)
#define FT_STDCALL __attribute__((stdcall))
#else
#define FT_STDCALL
#endif





/** Vue d'une page de menu réduite à son entrée choisie (mot +0x14). */
typedef struct FtOptionRecord {
    unsigned char reserved[0x14];
    int value;
} FtOptionRecord;



#endif
