/* Audit 2026-10-17: reconstructed bodies 0x00455BE0-0x004562A2 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/*
 * DirectInput keyboard/input backend compilation unit.
 *
 * Probable original compilation unit: 0x00455BE0-0x004562A2
 */
#include "base_types.h"
#include "reconstruction/absolute_symbols.h"
#include "platform/directinput_backend.h"
#include "platform/ft_input.h"

#include <string.h>

typedef void (*FtKeyboardEventHook)(uint32_t pressed, uint32_t key_code);

/* Uninitialized data of this object: the block 0x0050DE10-0x0050E67F is read
 * and written only by the routines of this file (the game reads only the key
 * states 0x0050E068, at 0x0040957B). */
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
int ft_platform_reset_direct_input_state(void)
{
    g_keyboard_event_hook = 0;
    return 0;
}

/* Initialized data of this object, first of the engine library: the raster
 * library's data ends at 0x004BA64F and these words precede the key text. */

/* Text for DirectInput key codes 0x00..0x53; 0xFF marks a key without text. */
/* Origine : 0x004BA658 g_FtKeyboardCodeToText. */
uint8_t g_keyboard_code_to_text[84] =
    "\377\377" "1234567890-=" "\377\377" "QWERTYUIOP{}" "\377\377" "ASDFGHJKL;'"
    "\377\377" "\\ZXCVBNM,./" "\377*\377 "
    "\377\377\377\377\377\377\377\377\377\377\377\377\377" "789-456+1230.";

/* Origine : 0x0050DE10 g_FtKeyboardTextRingCursor. */
FtAddress32 g_keyboard_text_ring_cursor;

/* Origine : 0x0050DE14 g_FtKeyboardEventHookByOffset50DE14. */
FtCodePtr32 g_keyboard_event_hook;

/* Origine : 0x00455BF0 InitializeDirectInput. */
/* Recomp (étape 5) : le clavier vient de ft_input (SDL3) ; l'état du jeu est remis à zéro comme
 * en 1997. La variante à minuterie multimédia (0x00455D90), jamais appelée, est retirée. */
int32_t ft_platform_initialize_direct_input(uint32_t repeat_delay, uint32_t repeat_interval)
{
    int32_t index;

    if (!ft_input_initialize())
        return 0;
    g_keyboard_direct_input_acquired = 1;
    g_keyboard_text_ring_cursor = (FtAddress32)g_keyboard_text_ring;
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
int32_t ft_platform_release_direct_input(void)
{
    if (g_keyboard_direct_input_acquired != 0) {
        ft_input_release_keyboard();
        g_keyboard_direct_input_acquired = 0;
    }
    return 1;
}

/* Origine : 0x00455FD0 ShutdownDirectInput. */
int32_t ft_platform_shutdown_direct_input(void)
{
    ft_platform_release_direct_input();
    return 1;
}

/* Origine : 0x00455FE0 ReinitializeDirectInput. */
int32_t ft_platform_reinitialize_direct_input(void)
{
    ft_platform_initialize_direct_input(
        g_keyboard_repeat_delay_ms,
        g_keyboard_repeat_interval_ms);
    return 1;
}

/* Origine : 0x00456020 PollDirectInputEvents. */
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
}

/* Origine : 0x004561A0 GetKeyboardKeyState. */
uint32_t ft_platform_get_keyboard_key_state(unsigned char key_code)
{
    return g_keyboard_key_states[key_code];
}

/* Origine : 0x004561B0 ClearInputStateByteByIndex. */
int32_t ft_platform_clear_input_state_byte_by_index(unsigned char state_index)
{
    if (g_direct_input_state_bytes[state_index] != 0) {
        g_direct_input_state_bytes[state_index] = 0;
        return 1;
    }
    return 0;
}

/* Origine : 0x004561D0 ClearInputRepeatStateByteByIndex. */
int32_t ft_platform_clear_input_repeat_state_byte_by_index(unsigned char state_index)
{
    if (g_input_repeat_state_bytes[state_index] != 0) {
        g_input_repeat_state_bytes[state_index] = 0;
        return 1;
    }
    return 0;
}

/* Origine : 0x004561F0 DispatchKeyboardEventHook. */
void ft_platform_dispatch_keyboard_event_hook(uint32_t pressed, uint32_t key_code)
{
    FtKeyboardEventHook hook;

    hook = (FtKeyboardEventHook)g_keyboard_event_hook;
    if (hook != 0) {
        hook(pressed, key_code);
    }
}

/* Origine : 0x00456210 AppendKeyboardTextCode. */
/* Append the text code of a key to the 32-byte ring (mirrored 32 bytes on). */
void ft_platform_append_keyboard_text_code(uint32_t unused, uint32_t key_code)
{
    unsigned char mapped_code;
    unsigned char *cursor;

    if ((int32_t)key_code <= 0x53) {
        mapped_code = g_keyboard_code_to_text[key_code];
        cursor = (unsigned char *)g_keyboard_text_ring_cursor;
        cursor[0] = mapped_code;
        cursor[32] = mapped_code;
        ++g_keyboard_text_ring_cursor;
        if (g_keyboard_text_ring_cursor == (FtAddress32)&g_keyboard_text_ring[32]) {
            g_keyboard_text_ring_cursor = (FtAddress32)&g_keyboard_text_ring[0];
        }
    }
}

/* Origine : 0x00456250 FindAndConsumeKeyboardCheatCode. */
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
