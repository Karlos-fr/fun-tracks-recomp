/**
 * @file directinput_backend.c
 * @brief Clavier : états des touches, répétition, texte tapé et codes secrets
 * (0x00455BE0-0x004562A2).
 */
#include "game/base_types.h"
#include "game/data/absolute_symbols.h"
#include "platform/engine/directinput_backend.h"
#include "platform/ft_input.h"
#include "platform/input/ft_input_devices.h"
#include "game/application/application_main_window.h"

#include <string.h>


/* Données non initialisées de ce fichier : le bloc 0x0050DE10-0x0050E67F n'est lu et écrit que
 * par ses routines (le jeu ne lit que les états des touches, en 0x0040957B). */
/* Origine : 0x0050E270 g_FtKeyboardDirectInputAcquired. */
int32_t g_keyboard_direct_input_acquired;
/* Origine : 0x0050E168 g_FtKeyboardTransitionLatched. */
unsigned char g_keyboard_transition_latched[256];
/* Origine : 0x0050E278 g_FtKeyboardRepeatDeadlines. */
int32_t g_keyboard_repeat_deadlines[256];
/* Origine : 0x0050E268 g_FtDirectInputLastPollMilliseconds. */
int32_t g_direct_input_last_poll_milliseconds;
/* Origine : 0x0050DE18 g_FtKeyboardTextRing. */
uint8_t g_keyboard_text_ring[65];
/* Origine : 0x0050DF64 g_FtDirectInputValueByOffset50DF64. */
uint32_t g_keyboard_repeat_delay_ms;
/* Origine : 0x0050E274 g_FtDirectInputValueByOffset50E274. */
uint32_t g_keyboard_repeat_interval_ms;

/* Origine : 0x00455BE0 ResetDirectInputState. */
/** @brief Remet à zéro l'état du clavier (voir directinput_backend.h). */
int ft_platform_reset_direct_input_state(void)
{
    g_keyboard_event_hook = 0;
    return 0;
}

/* Données initialisées de ce fichier, premier de la bibliothèque du moteur. */

/* Text for DirectInput key codes 0x00..0x53; 0xFF marks a key without text. */
/* Origine : 0x004BA658 g_FtKeyboardCodeToText. */
uint8_t g_keyboard_code_to_text[84] =
    "\377\377" "1234567890-=" "\377\377" "QWERTYUIOP{}" "\377\377" "ASDFGHJKL;'"
    "\377\377" "\\ZXCVBNM,./" "\377*\377 "
    "\377\377\377\377\377\377\377\377\377\377\377\377\377" "789-456+1230.";

/* Origine : 0x0050DE10 g_FtKeyboardTextRingCursor. */
uint8_t *g_keyboard_text_ring_cursor;

/* Origine : 0x0050DE14 g_FtKeyboardEventHookByOffset50DE14. */
FtKeyboardEventHook g_keyboard_event_hook;

/**
 * @brief Recomp : état d'une touche pour les appareils de jeu (ft_input_devices).
 * @param key_code Code de la touche (DIK).
 * @return 1 si elle est enfoncée, 0 sinon.
 */
static int read_keyboard_key_state(int key_code)
{
    return key_code > 0 && key_code < 256 && g_keyboard_key_states[key_code] == 1;
}

/* Origine : 0x00455BF0 InitializeDirectInput. */
/* Recomp (étape 5) : le clavier vient de ft_input (SDL3) ; l'état du jeu est remis à zéro comme
 * en 1997. La variante à minuterie multimédia (0x00455D90), jamais appelée, est retirée. */
/** @brief Recomp (étape 5) : le clavier vient de ft_input (SDL3) (voir directinput_backend.h). */
int32_t ft_platform_initialize_direct_input(uint32_t repeat_delay, uint32_t repeat_interval)
{
    int32_t index;

    if (!ft_input_initialize())
        return 0;
    /* Recomp (docs/MULTIPLAYER_PLAN.md) : les appareils de jeu lisent le clavier dans l'état du jeu,
     * qui suit aussi les touches du harnais. */
    ft_input_devices_set_key_reader(read_keyboard_key_state);
    ft_input_devices_initialize();
    g_keyboard_direct_input_acquired = 1;
    g_keyboard_text_ring_cursor = g_keyboard_text_ring;
    memset(g_keyboard_text_ring, 0xff, 64);
    g_keyboard_text_ring[64] = 0;
    memset(g_input_repeat_state_bytes, 0, 256);
    memset(g_keyboard_key_states, 0, 256);
    for (index = 0; index < 256; ++index) {
        g_direct_input_state_bytes[index] = 0;
        g_keyboard_repeat_deadlines[index] = 0;
        g_keyboard_transition_latched[index] = 0;
    }
    g_keyboard_repeat_delay_ms = repeat_delay;
    g_keyboard_repeat_interval_ms = repeat_interval;
    g_direct_input_last_poll_milliseconds = g_application_clock_milliseconds;
    return 1;
}

/* Origine : 0x0050DE60 g_FtKeyboardKeyStates. */
uint8_t g_keyboard_key_states[256];

/* Origine : 0x00455F50 ReleaseDirectInput. */
/** @brief Libère le clavier (voir directinput_backend.h). */
int32_t ft_platform_release_direct_input(void)
{
    if (g_keyboard_direct_input_acquired != 0) {
        ft_input_release_keyboard();
        g_keyboard_direct_input_acquired = 0;
    }
    return 1;
}

/* Origine : 0x00456020 PollDirectInputEvents. */
/** Lit les événements du clavier : états, répétition, rappel et texte tapé. */
void ft_platform_poll_direct_input_events(void)
{
    int32_t event_count;
    FtInputKeyEvent events[32];
    int32_t index;
    int32_t *repeat_deadline;
    int32_t repeat_time;
    int32_t repeat_threshold;
    uint32_t key_code;

    /* Avance l'horloge de répétition des touches tenues. */
    index = 0;
    for (repeat_deadline = g_keyboard_repeat_deadlines;
         repeat_deadline < g_keyboard_repeat_deadlines + 256; ++repeat_deadline) {
        if (g_keyboard_key_states[index] == 1) {
            repeat_time = *repeat_deadline - g_direct_input_last_poll_milliseconds +
                          g_application_clock_milliseconds;
            repeat_threshold = (int32_t)g_keyboard_repeat_delay_ms +
                               (int32_t)g_keyboard_repeat_interval_ms;
            *repeat_deadline = repeat_time;
            if (repeat_threshold <= repeat_time) {
                g_input_repeat_state_bytes[index] = 1;
                *repeat_deadline = repeat_time - (int32_t)g_keyboard_repeat_interval_ms;
            }
        }
        ++index;
    }

    /* Recomp (étape 5) : les touches viennent de ft_input (le harnais y injecte les siennes). */
    event_count = ft_input_read_key_events(events, 32);
    for (index = 0; index < event_count; ++index) {
        key_code = (uint32_t)events[index].key_code & 0xffu;
        if (events[index].is_pressed) {
            g_keyboard_key_states[key_code] = 1;
            if (g_keyboard_transition_latched[key_code] == 0) {
                g_direct_input_state_bytes[key_code] = 1;
                g_keyboard_transition_latched[key_code] = 1;
            }
            if (g_keyboard_repeat_deadlines[key_code] == 0)
                g_input_repeat_state_bytes[key_code] = 1;
            ft_platform_dispatch_keyboard_event_hook(1, key_code);
            ft_platform_append_keyboard_text_code(1, key_code);
        } else {
            g_keyboard_key_states[key_code] = 0;
            g_direct_input_state_bytes[key_code] = 0;
            g_keyboard_transition_latched[key_code] = 0;
            g_input_repeat_state_bytes[key_code] = 0;
            g_keyboard_repeat_deadlines[key_code] = 0;
            ft_platform_dispatch_keyboard_event_hook(0, key_code);
        }
    }

    g_direct_input_last_poll_milliseconds = g_application_clock_milliseconds;
    /* Recomp (docs/MULTIPLAYER_PLAN.md) : état de chaque appareil de jeu, après celui du clavier. */
    ft_input_devices_update();
}

/* Origine : 0x004561A0 GetKeyboardKeyState. */
/** @brief État d'une touche (voir directinput_backend.h). */
uint32_t ft_platform_get_keyboard_key_state(unsigned char key_code)
{
    return g_keyboard_key_states[key_code];
}

/* Origine : 0x004561F0 DispatchKeyboardEventHook. */
/** @brief Appelle le rappel du clavier pour une touche, s'il y en a un (voir directinput_backend.h). */
void ft_platform_dispatch_keyboard_event_hook(uint32_t pressed, uint32_t key_code)
{
    FtKeyboardEventHook hook;

    hook = g_keyboard_event_hook;
    if (hook != 0) {
        hook(pressed, key_code);
    }
}

/* Origine : 0x00456210 AppendKeyboardTextCode. */
/**
 * @brief Ajoute le caractère d'une touche à l'anneau de 32 octets (recopié 32 octets plus loin)
 *        (voir directinput_backend.h).
 */
void ft_platform_append_keyboard_text_code(uint32_t unused, uint32_t key_code)
{
    unsigned char mapped_code;
    unsigned char *cursor;

    if ((int32_t)key_code <= 83) {
        mapped_code = g_keyboard_code_to_text[key_code];
        cursor = (unsigned char *)g_keyboard_text_ring_cursor;
        cursor[0] = mapped_code;
        cursor[32] = mapped_code;
        ++g_keyboard_text_ring_cursor;
        if (g_keyboard_text_ring_cursor == &g_keyboard_text_ring[32]) {
            g_keyboard_text_ring_cursor = &g_keyboard_text_ring[0];
        }
    }
}

/* Origine : 0x00456250 FindAndConsumeKeyboardCheatCode. */
/** @brief Cherche un code secret dans le texte tapé (voir directinput_backend.h). */
char *ft_platform_find_and_consume_keyboard_cheat_code(const char *cheat_code)
{
    char *match;

    /* L'original passait le code par strupr ; les sept codes sont déjà en majuscules. */
    match = strstr((const char *)g_keyboard_text_ring, cheat_code);
    if (match != 0) {
        memset(g_keyboard_text_ring, 0xff, 64);
    }
    return match;
}

/* Origine : 0x0050E068 g_FtDirectInputStateBytes. */
unsigned char g_direct_input_state_bytes[256];

/* Origine : 0x0050DF68 g_FtInputRepeatStateBytes. */
unsigned char g_input_repeat_state_bytes[256];
