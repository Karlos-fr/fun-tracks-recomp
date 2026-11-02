/**
 * @file menu_text_tables.c
 * @brief Textes et tables des menus : les données initialisées d'un fichier d'origine sans code
 * (0x0047C680-0x0047E91F).
 *
 * Preuve (2026-10-22) : MSVC 4.2 émet chaque chaîne littérale à part ; celles des
 * initialisations précèdent les variables du fichier, dans l'ordre inverse de leur première
 * apparition. Dans l'original, les 300 chaînes de 0x0047C680-0x0047DC27 sont toutes atteintes
 * par les 349 pointeurs de 0x0047DC28-0x0047E91F, exactement dans l'ordre inverse de leurs
 * adresses : ce sont les chaînes d'un seul fichier dont les variables commencent en 0x0047DC28.
 * Le fichier suit les données de level_mesh_processing (0x0047C044-0x0047C67F) et précède les
 * constantes de update_frontend_sequence_frame (0x0047E920) ; d'autres fichiers emploient
 * aussi certains de ces textes, et l'éditeur de liens garde la première copie, celle-ci.
 */

#include "game/renderer/display_modes.h"
#include "game/base_types.h"
#include "game/input/reset_menu_input_and_selection_state.h"
#include "game/input/set_input_counter_and_rate_a_on_code6.h"
#include "game/application/menu_text_tables.h"
#include "game/application/menu_object_records.h"
#include "game/players/players_menu.h"
#include "game/application/network_lobby.h"
#include "game/application/settings_menu.h"

/* Origine : 0x0047DC28 g_FtDisplayDimensions. */
FtDisplayDimensions g_display_dimensions[3] = { { 320, 200 }, { 640, 480 }, { 800, 600 } };

/* Origine : 0x0047DC40 g_FtObservedAbsoluteData_0047DC40. */
int32_t g_menu_is_ambient_sound_pending = 1;

/* Origine : 0x0047DC44 g_FtSoundCardWarningAcknowledged. */
int32_t g_sound_card_warning_acknowledged = 0;

/* Origine : 0x0047DC48 g_FtObservedPointer_0047DC48. */
const char *g_menu_intro_video_files[6] = {
    "baltazar\\data\\ign1.cdp",
    "baltazar\\data\\ign2.cdp",
    "baltazar\\data\\fun3_0.cdp",
    "baltazar\\data\\fun3_1.cdp",
    "baltazar\\data\\fun3_2.cdp",
    "baltazar\\data\\fun3_3.cdp"
};

/* Recomp : Ignition, la version anglaise du jeu (CD de Steam et GOG), nomme ign3_0 à ign3_3 les
 * quatre parties de l'intro que Fun Tracks nomme fun3_0 à fun3_3 (issue 1). */
const char *g_menu_intro_video_files_ignition[6] = {
    "baltazar\\data\\ign1.cdp",
    "baltazar\\data\\ign2.cdp",
    "baltazar\\data\\ign3_0.cdp",
    "baltazar\\data\\ign3_1.cdp",
    "baltazar\\data\\ign3_2.cdp",
    "baltazar\\data\\ign3_3.cdp"
};

/* Origine : 0x0047DC60 g_FtObservedAbsoluteData_0047DC60. */
int32_t g_menu_is_first_frontend_entry = 1;

/* Origine : 0x0047DC68 g_FtObservedByteLookup_0047DC68. */
uint8_t g_menu_default_key_commands[256] = {
    0, 250, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 250, 0,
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
    0, 0, 0, 0, 0, 0, 0, 0, 255, 0, 0, 253, 0, 3, 0, 0,
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
/* Origine : 0x0047DD68 g_FtObservedByteLookup_0047DD68. */
uint8_t g_menu_key_commands[256] = {
    0, 250, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 250, 0,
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
    0, 0, 0, 0, 0, 0, 0, 0, 255, 0, 0, 253, 0, 3, 0, 0,
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
/* Origine : 0x0047DE68 g_FtRendererDefaultAuxiliaryTable. */
uint8_t g_menu_default_assignable_keys[256] = {
    1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1,
    1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1
};

/* Callbacks of src/platform/input_mode_switch.c; the last two take an
 * unsigned first parameter. */
/* Origine : 0x0047DF68 g_FtRendererDefaultTransitionCallbacks. */
/* Recomp : sixième, septième et huitième rappels, les entrées JOUEURS (docs/MULTIPLAYER_PLAN.md), 3DFX
 * (docs/3DFX_PLAN.md) et ATMOSPHÈRE (docs/SKY_PLAN.md) de la page OPTIONS ; le troisième, entrée JEU EN RÉSEAU, ouvre le salon
 * (docs/NETWORK_PLAN.md), qui appelle ensuite ReinitializeRuntimeSubsystemsForModeChange. */
FtMenuTransitionCallback g_menu_default_transition_callbacks[FT_MENU_TRANSITION_CALLBACK_COUNT] = {
    ft_sys_set_input_counter_and_rate_a_on_code6,
    ft_sys_set_input_counter_and_rate_b_on_code6,
    ft_network_lobby_callback,
    ft_sys_reset_input_defaults_preserving_selected_fields_on_code6,
    ft_sys_delete_bundled_ghost_files_on_code6,
    ft_players_menu_options_callback,
    ft_settings_menu_3dfx_callback,
    ft_settings_menu_atmosphere_callback
};

/* Cheat codes, read by ft_app_process_keyboard_cheat_codes (0x00409ED0). */
/* Origine : 0x0047DF80 g_FtKeyboardCheatCodeTable. */
const char *g_keyboard_cheat_code_table[7] = {
    "BANARNE",
    "SURMULE",
    "SLASKTRATT",
    "FILMJOLK",
    "SKUNK",
    "SVINPOLE",
    "STRINGS"
};

/* Origine : 0x0047DFA0 g_FtObservedDataBlock_00404A40_0047DFA0. */
char *g_menu_track_display_names[8] = {
    "MOOSEJAW F.",
    "GOLD RUSH",
    "SNAKE ISLAND",
    "LOST RUINS",
    "YODEL PEAKS",
    "CAPE THOR",
    "TOKYO BULLET",
    "MOOSEJAW FALLS"
};

/* Origine : 0x0047DFC0 g_FtMenuRendererOffsets. */
int32_t g_menu_renderer_offsets[8] = {
    11385, 22770, 34155, 68310, 45540, 0, 56925, 0
};

/* Origine : 0x0047E490 g_FtMenuTextsByLanguage (noms du générique, fin de la table). Les textes des menus par langue sont
 * dans game/text/ft_text.c. */
const char *g_menu_credits_names[18] = {
    "OSKAR BURMAN",
    "MIKAEL EMTINGER",
    "JIMMY GUSTAFSSON",
    "CARL LUNDQVIST",
    "PETER ZETTERBERG",
    "MICHAEL BRUNNSTRcM",
    "HANS HbRRcD",
    "TORD JANSSON",
    "TONY HINDS",
    "TOMAS ANDERSSON",
    "MIKKO TbHTINEN",
    "DANIEL STRANDGREN",
    "NILS-ERIK KARLSSON",
    "CHRISTIAN BJcRKLUND",
    "PETRA KARLSSON",
    "KLAUS LYNGELED",
    "MARCUS IREMONGER",
    0
};

/* Origine : 0x0047E4D8 g_FtObservedInitializedBlock_0047E4D8. */
uint8_t g_menu_credits_phases[128] = {
    255, 255, 255, 255, 255, 255, 255, 255, 254, 255, 255, 255, 255, 255, 255, 255,
    253, 255, 255, 255, 255, 255, 255, 255, 15, 0, 16, 0, 255, 255, 255, 255,
    24, 0, 8, 0, 255, 255, 255, 255, 16, 0, 4, 0, 255, 255, 255, 255,
    17, 0, 0, 0, 255, 255, 255, 255, 13, 0, 1, 0, 255, 255, 255, 255,
    18, 0, 2, 0, 255, 255, 255, 255, 20, 0, 13, 0, 255, 255, 255, 255,
    19, 0, 6, 0, 11, 0, 3, 0, 14, 0, 10, 0, 9, 0, 255, 255,
    23, 0, 15, 0, 255, 255, 255, 255, 21, 0, 12, 0, 7, 0, 5, 0,
    22, 0, 14, 0, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255
};

/* Origine : 0x0047E558 g_FtObservedPointer_0047E558. */
const char *g_menu_car_short_names[12] = {
    "COO",
    "BAN",
    "VAC",
    "ENF",
    "RED",
    "BUS",
    "MON",
    "BUG",
    "SMO",
    "VEG",
    "IGN",
    0
};

/* Origine : 0x0047E588 g_FtDefaultConfigurationWordStorage. */
unsigned char g_app_default_configuration_word_storage[840] = {
    79, 83, 75, 0, 84, 79, 77, 0, 85, 68, 83, 0, 69, 77, 80, 0,
    68, 32, 83, 0, 0, 0, 0, 0, 0, 32, 98, 64, 0, 0, 0, 0,
    0, 0, 100, 64, 0, 0, 0, 0, 0, 160, 100, 64, 0, 0, 0, 0,
    0, 64, 101, 64, 0, 0, 0, 0, 0, 224, 101, 64, 79, 83, 75, 0,
    84, 79, 77, 0, 85, 68, 83, 0, 69, 77, 80, 0, 68, 32, 83, 0,
    0, 0, 0, 0, 0, 0, 72, 64, 0, 0, 0, 0, 0, 0, 74, 64,
    0, 0, 0, 0, 0, 128, 74, 64, 0, 0, 0, 0, 0, 0, 75, 64,
    0, 0, 0, 0, 0, 128, 75, 64, 80, 69, 90, 0, 67, 89, 80, 0,
    78, 69, 75, 0, 80, 81, 76, 0, 79, 83, 75, 0, 0, 0, 0, 0,
    0, 128, 93, 64, 0, 0, 0, 0, 0, 160, 96, 64, 0, 0, 0, 0,
    0, 64, 97, 64, 0, 0, 0, 0, 0, 224, 97, 64, 0, 0, 0, 0,
    0, 128, 98, 64, 80, 69, 90, 0, 67, 89, 80, 0, 78, 69, 75, 0,
    80, 81, 76, 0, 79, 83, 75, 0, 0, 0, 0, 0, 0, 128, 67, 64,
    0, 0, 0, 0, 0, 128, 69, 64, 0, 0, 0, 0, 0, 0, 70, 64,
    0, 0, 0, 0, 0, 128, 70, 64, 0, 0, 0, 0, 0, 0, 71, 64,
    74, 73, 71, 0, 77, 82, 75, 0, 78, 69, 75, 0, 83, 72, 82, 0,
    85, 68, 83, 0, 0, 0, 0, 0, 0, 224, 101, 64, 0, 0, 0, 0,
    0, 192, 103, 64, 0, 0, 0, 0, 0, 96, 104, 64, 0, 0, 0, 0,
    0, 0, 105, 64, 0, 0, 0, 0, 0, 160, 105, 64, 74, 73, 71, 0,
    77, 82, 75, 0, 78, 69, 75, 0, 83, 72, 82, 0, 85, 68, 83, 0,
    0, 0, 0, 0, 0, 0, 77, 64, 0, 0, 0, 0, 0, 0, 79, 64,
    0, 0, 0, 0, 0, 128, 79, 64, 0, 0, 0, 0, 0, 0, 80, 64,
    0, 0, 0, 0, 0, 64, 80, 64, 69, 77, 80, 0, 68, 32, 83, 0,
    67, 89, 80, 0, 75, 79, 84, 0, 80, 77, 75, 0, 0, 0, 0, 0,
    0, 96, 105, 64, 0, 0, 0, 0, 0, 64, 107, 64, 0, 0, 0, 0,
    0, 224, 107, 64, 0, 0, 0, 0, 0, 128, 108, 64, 0, 0, 0, 0,
    0, 32, 109, 64, 69, 77, 80, 0, 68, 32, 83, 0, 67, 89, 80, 0,
    75, 79, 84, 0, 80, 77, 75, 0, 0, 0, 0, 0, 0, 192, 80, 64,
    0, 0, 0, 0, 0, 192, 81, 64, 0, 0, 0, 0, 0, 0, 82, 64,
    0, 0, 0, 0, 0, 64, 82, 64, 0, 0, 0, 0, 0, 128, 82, 64,
    80, 81, 76, 0, 75, 32, 76, 0, 74, 73, 71, 0, 79, 83, 75, 0,
    77, 82, 75, 0, 0, 0, 0, 0, 0, 96, 105, 64, 0, 0, 0, 0,
    0, 64, 107, 64, 0, 0, 0, 0, 0, 224, 107, 64, 0, 0, 0, 0,
    0, 128, 108, 64, 0, 0, 0, 0, 0, 32, 109, 64, 80, 81, 76, 0,
    75, 32, 76, 0, 74, 73, 71, 0, 79, 83, 75, 0, 77, 82, 75, 0,
    0, 0, 0, 0, 0, 192, 80, 64, 0, 0, 0, 0, 0, 192, 81, 64,
    0, 0, 0, 0, 0, 0, 82, 64, 0, 0, 0, 0, 0, 64, 82, 64,
    0, 0, 0, 0, 0, 128, 82, 64, 83, 72, 82, 0, 80, 77, 75, 0,
    80, 81, 76, 0, 80, 69, 90, 0, 84, 79, 77, 0, 0, 0, 0, 0,
    0, 224, 101, 64, 0, 0, 0, 0, 0, 192, 103, 64, 0, 0, 0, 0,
    0, 96, 104, 64, 0, 0, 0, 0, 0, 0, 105, 64, 0, 0, 0, 0,
    0, 160, 105, 64, 83, 72, 82, 0, 80, 77, 75, 0, 80, 81, 76, 0,
    80, 69, 90, 0, 84, 79, 77, 0, 0, 0, 0, 0, 0, 0, 77, 64,
    0, 0, 0, 0, 0, 0, 79, 64, 0, 0, 0, 0, 0, 128, 79, 64,
    0, 0, 0, 0, 0, 0, 80, 64, 0, 0, 0, 0, 0, 64, 80, 64,
    75, 79, 84, 0, 84, 79, 82, 0, 69, 77, 80, 0, 74, 73, 71, 0,
    75, 32, 76, 0, 0, 0, 0, 0, 0, 32, 109, 64, 0, 0, 0, 0,
    0, 0, 111, 64, 0, 0, 0, 0, 0, 160, 111, 64, 0, 0, 0, 0,
    0, 32, 112, 64, 0, 0, 0, 0, 0, 112, 112, 64, 75, 79, 84, 0,
    84, 79, 82, 0, 69, 77, 80, 0, 74, 73, 71, 0, 75, 32, 76, 0,
    0, 0, 0, 0, 0, 64, 83, 64, 0, 0, 0, 0, 0, 64, 84, 64,
    0, 0, 0, 0, 0, 128, 84, 64, 0, 0, 0, 0, 0, 192, 84, 64,
    0, 0, 0, 0, 0, 0, 85, 64,
};

/* Origine : 0x0047E8D0 g_FtTimedTextSlotCountdowns. */
double g_app_timed_text_slot_countdowns[10] = { 0 };
