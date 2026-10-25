#ifndef FUNTRACKS_DIRECTINPUT_BACKEND_H
#define FUNTRACKS_DIRECTINPUT_BACKEND_H

#include "base_types.h"

#ifndef FT_STDCALL
#if defined(_MSC_VER)
#define FT_STDCALL __stdcall
#elif defined(__i386__)
#define FT_STDCALL __attribute__((stdcall))
#else
#define FT_STDCALL
#endif
#endif

/** Rappel facultatif appelé à chaque touche (pressée, code) ; remis à zéro, jamais posé par le jeu. Origine : 0x0050DE14. */
extern FtCodePtr32 g_keyboard_event_hook;
/** Délai avant la première répétition d'une touche tenue (ms). Origine : 0x0050DF64. */
extern uint32_t g_keyboard_repeat_delay_ms;
/** Intervalle entre deux répétitions d'une touche tenue (ms). Origine : 0x0050E274. */
extern uint32_t g_keyboard_repeat_interval_ms;

int ft_platform_reset_direct_input_state(void);
long ft_platform_initialize_direct_input(unsigned long repeat_delay, unsigned long repeat_interval);
long ft_platform_release_direct_input(void);
long ft_platform_shutdown_direct_input(void);
long ft_platform_reinitialize_direct_input(void);
void ft_platform_poll_direct_input_events(void);
unsigned long ft_platform_get_keyboard_key_state(unsigned char key_code);
long ft_platform_clear_input_state_byte_by_index(unsigned char state_index);
long ft_platform_clear_input_repeat_state_byte_by_index(unsigned char state_index);
void ft_platform_dispatch_keyboard_event_hook(unsigned long pressed, unsigned long key_code);
void ft_platform_append_keyboard_text_code(unsigned long unused, unsigned long key_code);
char *ft_platform_find_and_consume_keyboard_cheat_code(char *cheat_code);


extern unsigned char g_direct_input_state_bytes[256];
extern unsigned char g_input_repeat_state_bytes[256];
#endif /* FUNTRACKS_DIRECTINPUT_BACKEND_H */
