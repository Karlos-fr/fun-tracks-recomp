#ifndef FUNTRACKS_APPLICATION_MENU_TEXT_TABLES_H
#define FUNTRACKS_APPLICATION_MENU_TEXT_TABLES_H

#include "game/base_types.h"
#include "game/renderer/display_modes.h"

/* Textes des menus : une rangée de 50 textes par langue (0 anglais à 5 français), puis les
 * noms des crédits. Le code lit un texte par son rang dans la rangée de la langue courante. */
typedef struct FtMenuTextsByLanguage {
    const char *texts[6][50];
    const char *credits_names[18];
} FtMenuTextsByLanguage;

extern FtMenuTextsByLanguage g_menu_texts_by_language;
/** Noms des circuits, par rang (le dernier : nom vide). */
extern char *g_menu_track_display_names[8];

extern unsigned char g_app_default_configuration_word_storage[840];
extern double g_app_timed_text_slot_countdowns[10];
/** Les trois modes : 320 × 200, 640 × 480, 800 × 600. Origine : 0x0047DC28. */
extern FtDisplayDimensions g_display_dimensions[3];
/** Cheat codes, read by ft_app_process_keyboard_cheat_codes (0x00409ED0). */
extern const char *g_keyboard_cheat_code_table[7];
extern const char *g_menu_car_short_names[12];
extern uint8_t g_menu_credits_phases[128];
extern uint8_t g_menu_default_assignable_keys[256];
extern uint8_t g_menu_default_key_commands[256];
extern FtMenuTransitionCallback g_menu_default_transition_callbacks[5];
extern const char *g_menu_intro_video_files[6];
extern int32_t g_menu_is_ambient_sound_pending;
extern int32_t g_menu_is_first_frontend_entry;
extern uint8_t g_menu_key_commands[256];
extern int32_t g_menu_renderer_offsets[8];
extern int32_t g_sound_card_warning_acknowledged;

#endif /* FUNTRACKS_APPLICATION_MENU_TEXT_TABLES_H */
