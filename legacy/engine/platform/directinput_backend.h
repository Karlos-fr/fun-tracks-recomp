#ifndef FUNTRACKS_DIRECTINPUT_BACKEND_H
#define FUNTRACKS_DIRECTINPUT_BACKEND_H

#include "base_types.h"

/* dinput.h layouts used by the backend routines. */
struct FtDirectInputGuid {
    uint32_t data1;
    uint16_t data2;
    uint16_t data3;
    uint8_t data4[8];
};
struct FtDirectInputKeyboardFormat {
    uint32_t size;
    uint32_t object_size;
    uint32_t flags;
    uint32_t data_size;
    uint32_t object_count;
    FtAddress32 objects;
};
struct FtDirectInputBufferProperty {
    uint32_t size;
    uint32_t header_size;
    uint32_t object;
    uint32_t how;
    uint32_t capacity;
};

/* dinput.h GUID, defined by the WinMain file (application_main_window.c, INITGUID). */
extern const struct FtDirectInputGuid GUID_SysKeyboard;
/* dinput.h data format, defined by the DirectX SDK dinput.lib. */
extern const struct FtDirectInputKeyboardFormat c_dfDIKeyboard;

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
/** Rappel facultatif appelé après chaque lecture du clavier par la minuterie ; remis à zéro, jamais posé. Origine : 0x0050E678. */
extern FtCodePtr32 g_direct_input_timer_poll_hook;
/** Délai avant la première répétition d'une touche tenue (ms). Origine : 0x0050DF64. */
extern uint32_t g_keyboard_repeat_delay_ms;
/** Intervalle entre deux répétitions d'une touche tenue (ms). Origine : 0x0050E274. */
extern uint32_t g_keyboard_repeat_interval_ms;
/** Période de la minuterie multimédia qui lit le clavier (ms), gardée pour la réinitialisation. Origine : 0x0050E67C. */
extern uint32_t g_direct_input_timer_period_ms;
extern unsigned long g_direct_input_timer_event_id;
extern FtAddress32 g_direct_input_interface;

int ft_platform_reset_direct_input_state(void);
long ft_platform_initialize_direct_input(unsigned long repeat_delay, unsigned long repeat_interval);
long ft_platform_initialize_direct_input_with_timer(unsigned long timer_period, unsigned long repeat_delay, unsigned long repeat_interval);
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
void FT_STDCALL ft_platform_poll_direct_input_events_timer_callback(
    unsigned long timer_id, unsigned long message, FtAddress32 user_data,
    FtAddress32 reserved1, FtAddress32 reserved2);


extern unsigned char g_direct_input_state_bytes[256];
extern unsigned char g_input_repeat_state_bytes[256];
#endif /* FUNTRACKS_DIRECTINPUT_BACKEND_H */
