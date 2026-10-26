#ifndef FUNTRACKS_DIRECTINPUT_BACKEND_H
#define FUNTRACKS_DIRECTINPUT_BACKEND_H

#include "game/base_types.h"

#ifndef FT_STDCALL
#if defined(_MSC_VER)
#define FT_STDCALL __stdcall
#elif defined(__i386__)
#define FT_STDCALL __attribute__((stdcall))
#else
#define FT_STDCALL
#endif
#endif

/** Rappel facultatif appelé à chaque touche (pressée, code). */
typedef void (*FtKeyboardEventHook)(uint32_t pressed, uint32_t key_code);
/** Rappel des touches ; remis à zéro, jamais posé par le jeu. Origine : 0x0050DE14. */
extern FtKeyboardEventHook g_keyboard_event_hook;
/** Délai avant la première répétition d'une touche tenue (ms). Origine : 0x0050DF64. */
extern uint32_t g_keyboard_repeat_delay_ms;
/** Intervalle entre deux répétitions d'une touche tenue (ms). Origine : 0x0050E274. */
extern uint32_t g_keyboard_repeat_interval_ms;

int ft_platform_reset_direct_input_state(void);
/** Recomp (étape 5) : le clavier vient de ft_input (SDL3) ; l'état du jeu est remis à zéro comme
 * en 1997. La variante à minuterie multimédia (0x00455D90), jamais appelée, est retirée. */
int32_t ft_platform_initialize_direct_input(uint32_t repeat_delay, uint32_t repeat_interval);
int32_t ft_platform_release_direct_input(void);
void ft_platform_poll_direct_input_events(void);
uint32_t ft_platform_get_keyboard_key_state(unsigned char key_code);
void ft_platform_dispatch_keyboard_event_hook(uint32_t pressed, uint32_t key_code);
void ft_platform_append_keyboard_text_code(uint32_t unused, uint32_t key_code);
char *ft_platform_find_and_consume_keyboard_cheat_code(const char *cheat_code);


extern unsigned char g_direct_input_state_bytes[256];
extern unsigned char g_input_repeat_state_bytes[256];
/** Text for DirectInput key codes 0x00..0x53; 0xFF marks a key without text. */
extern uint8_t g_keyboard_code_to_text[84];
extern uint8_t g_keyboard_key_states[256];
extern uint8_t g_keyboard_text_ring[65];
extern uint8_t *g_keyboard_text_ring_cursor;

#endif /* FUNTRACKS_DIRECTINPUT_BACKEND_H */
