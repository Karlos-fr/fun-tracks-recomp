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
#include "tests/harness/ft_harness.h"

#include <string.h>

/* DirectInput return codes used here. */
#define FT_DI_BUFFER_OVERFLOW 1
#define FT_DIERR_INPUT_LOST ((long)0x8007001eu)

typedef struct FtDirectInputDeviceData {
    unsigned long offset;
    unsigned long data;
    unsigned long timestamp;
    unsigned long sequence;
    /* DirectInput 8 : donnée d'application ajoutée (20 octets au lieu des 16 de DirectInput 5). */
    uintptr_t application_data;
} FtDirectInputDeviceData;


/* IDirectInputA and IDirectInputDeviceA method tables (C COM layout). */
typedef struct FtDirectInputVtbl {
    FtCodePtr32 query_interface_00;
    FtCodePtr32 add_ref_04;
    long (FT_STDCALL *release_08)(FtAddress32 self);
    long (FT_STDCALL *create_device_0c)(FtAddress32 self, const struct FtDirectInputGuid *guid,
                                        FtAddress32 *device, FtAddress32 outer);
} FtDirectInputVtbl;

typedef struct FtDirectInputDeviceVtbl {
    FtCodePtr32 query_interface_00;
    FtCodePtr32 add_ref_04;
    long (FT_STDCALL *release_08)(FtAddress32 self);
    FtCodePtr32 get_capabilities_0c;
    FtCodePtr32 enum_objects_10;
    FtCodePtr32 get_property_14;
    long (FT_STDCALL *set_property_18)(FtAddress32 self, FtAddress32 property,
                                       const struct FtDirectInputBufferProperty *value);
    long (FT_STDCALL *acquire_1c)(FtAddress32 self);
    long (FT_STDCALL *unacquire_20)(FtAddress32 self);
    FtCodePtr32 get_device_state_24;
    long (FT_STDCALL *get_device_data_28)(FtAddress32 self, unsigned long object_data_size,
                                          FtDirectInputDeviceData *events,
                                          unsigned long *event_count, unsigned long flags);
    long (FT_STDCALL *set_data_format_2c)(FtAddress32 self,
                                          const struct FtDirectInputKeyboardFormat *format);
    FtCodePtr32 set_event_notification_30;
    long (FT_STDCALL *set_cooperative_level_34)(FtAddress32 self, FtAddress32 window,
                                                unsigned long flags);
} FtDirectInputDeviceVtbl;

#define FT_DIRECTINPUT(object) (*(FtDirectInputVtbl **)(object))
#define FT_DIRECTINPUT_DEVICE(object) (*(FtDirectInputDeviceVtbl **)(object))

typedef void (FT_STDCALL *FtInputTimerCallback)(
    unsigned long, unsigned long, FtAddress32, FtAddress32, FtAddress32);
typedef void (*FtKeyboardEventHook)(unsigned long pressed, unsigned long key_code);
typedef void (*FtInputPollHook)(void);

/* DirectInput 8 (SDK Windows actuel) à la place de DirectInputCreateA de DirectInput 5 : les méthodes
 * utilisées ont la même place dans IDirectInput8A et IDirectInputDevice8A. */
extern long FT_STDCALL DirectInput8Create(
    FtAddress32 instance, unsigned long version, const void *interface_id, FtAddress32 *output,
    FtAddress32 outer);
/* IID_IDirectInput8A {BF798030-483A-4DA2-AA99-5D64ED369700}. */
static const unsigned char s_iid_direct_input_8a[16] = {
    0x30, 0x80, 0x79, 0xBF, 0x3A, 0x48, 0xA2, 0x4D, 0xAA, 0x99, 0x5D, 0x64, 0xED, 0x36, 0x97, 0x00};
#define FT_DIRECTINPUT_VERSION_8 0x0800
extern __declspec(dllimport) unsigned long FT_STDCALL timeSetEvent(
    unsigned long delay, unsigned long resolution, FtInputTimerCallback callback,
    FtAddress32 user_data, unsigned long flags);
extern __declspec(dllimport) unsigned long FT_STDCALL timeKillEvent(unsigned long event_id);

extern FtAddress32 g_application_instance_handle;

/* Uninitialized data of this object: the block 0x0050DE10-0x0050E67F is read
 * and written only by the routines of this file (the game reads only the key
 * states 0x0050E068, at 0x0040957B). */
/* Origine : 0x0050E26C g_FtKeyboardDirectInputDevice. */
FtAddress32 g_keyboard_direct_input_device;
/* Origine : 0x0050E270 g_FtKeyboardDirectInputAcquired. */
long g_keyboard_direct_input_acquired;
/* Origine : 0x0050E168 g_FtKeyboardTransitionLatched. */
unsigned char g_keyboard_transition_latched[256];
/* Origine : 0x0050E278 g_FtKeyboardRepeatDeadlines. */
long g_keyboard_repeat_deadlines[256];
/* Origine : 0x0050E268 g_FtDirectInputLastPollMilliseconds. */
long g_direct_input_last_poll_milliseconds;
/* Origine : 0x0050DE18 g_FtKeyboardTextRing. */
uint8_t g_keyboard_text_ring[65];
/* Origine : 0x0050E67C g_FtDirectInputTimerContextByOffset50E67C. */
uint32_t g_direct_input_timer_period_ms;
/* Origine : 0x0050DF64 g_FtDirectInputValueByOffset50DF64. */
uint32_t g_keyboard_repeat_delay_ms;
/* Origine : 0x0050E274 g_FtDirectInputValueByOffset50E274. */
uint32_t g_keyboard_repeat_interval_ms;

/* Origine : 0x00455BE0 ResetDirectInputState. */
int ft_platform_reset_direct_input_state(void)
{
    g_keyboard_event_hook = 0;
    g_direct_input_timer_poll_hook = 0;
    return 0;
}

/* Initialized data of this object, first of the engine library: the raster
 * library's data ends at 0x004BA64F and these words precede the key text. */
/* Origine : 0x004BA650 g_FtDirectInputTimerEventId. */
unsigned long g_direct_input_timer_event_id = 0;
/* Origine : 0x004BA654 g_FtDirectInputTimerModeEnabled. */
int32_t g_direct_input_timer_mode_enabled = 0;

/* Text for DirectInput key codes 0x00..0x53; 0xFF marks a key without text. */
/* Origine : 0x004BA658 g_FtKeyboardCodeToText. */
uint8_t g_keyboard_code_to_text[84] =
    "\377\377" "1234567890-=" "\377\377" "QWERTYUIOP{}" "\377\377" "ASDFGHJKL;'"
    "\377\377" "\\ZXCVBNM,./" "\377*\377 "
    "\377\377\377\377\377\377\377\377\377\377\377\377\377" "789-456+1230.";

/* Origine : 0x0050E678 g_FtInputPollHookByOffset50E678. */
FtCodePtr32 g_direct_input_timer_poll_hook;

/* Origine : 0x0050DE10 g_FtKeyboardTextRingCursor. */
FtAddress32 g_keyboard_text_ring_cursor;

/* Origine : 0x0050DE14 g_FtKeyboardEventHookByOffset50DE14. */
FtCodePtr32 g_keyboard_event_hook;

/* Origine : 0x00455BF0 InitializeDirectInput. */
long ft_platform_initialize_direct_input(unsigned long repeat_delay, unsigned long repeat_interval)
{
    struct FtDirectInputGuid keyboard;
    struct FtDirectInputBufferProperty buffer;
    long result;
    long index;

    keyboard = GUID_SysKeyboard;
    buffer.size = 20;
    buffer.header_size = 16;
    buffer.object = 0;
    buffer.how = 0;
    buffer.capacity = 32;
    if (DirectInput8Create(g_application_instance_handle, FT_DIRECTINPUT_VERSION_8,
            s_iid_direct_input_8a, &g_direct_input_interface, 0) != 0)
        return 0;
    if (FT_DIRECTINPUT(g_direct_input_interface)->create_device_0c(
            g_direct_input_interface, &keyboard, &g_keyboard_direct_input_device, 0) != 0)
        return 0;
    if (FT_DIRECTINPUT_DEVICE(g_keyboard_direct_input_device)->set_data_format_2c(
            g_keyboard_direct_input_device, &c_dfDIKeyboard) != 0)
        return 0;
    if (FT_DIRECTINPUT_DEVICE(g_keyboard_direct_input_device)->set_cooperative_level_34(
            g_keyboard_direct_input_device, g_game_main_window, 6) != 0)
        return 0;
    if (FT_DIRECTINPUT_DEVICE(g_keyboard_direct_input_device)->set_property_18(
            g_keyboard_direct_input_device, 1, &buffer) != 0)
        return 0;
    result = FT_DIRECTINPUT_DEVICE(g_keyboard_direct_input_device)->acquire_1c(
        g_keyboard_direct_input_device);
    g_keyboard_direct_input_acquired = 1;
    if (result < 0)
        g_keyboard_direct_input_acquired = 0;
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
    g_direct_input_timer_mode_enabled = 0;
    g_direct_input_timer_event_id = 0;
    return 1;
}

/* Origine : 0x00455D90 InitializeDirectInputWithTimer. */
long ft_platform_initialize_direct_input_with_timer(unsigned long timer_period,
                                             unsigned long repeat_delay, unsigned long repeat_interval)
{
    struct FtDirectInputGuid keyboard;
    struct FtDirectInputBufferProperty buffer;
    long result;
    long index;

    keyboard = GUID_SysKeyboard;
    buffer.size = 20;
    buffer.header_size = 16;
    buffer.object = 0;
    buffer.how = 0;
    buffer.capacity = 32;
    if (DirectInput8Create(g_application_instance_handle, FT_DIRECTINPUT_VERSION_8,
            s_iid_direct_input_8a, &g_direct_input_interface, 0) != 0)
        return 0;
    if (FT_DIRECTINPUT(g_direct_input_interface)->create_device_0c(
            g_direct_input_interface, &keyboard, &g_keyboard_direct_input_device, 0) != 0)
        return 0;
    if (FT_DIRECTINPUT_DEVICE(g_keyboard_direct_input_device)->set_data_format_2c(
            g_keyboard_direct_input_device, &c_dfDIKeyboard) != 0)
        return 0;
    if (FT_DIRECTINPUT_DEVICE(g_keyboard_direct_input_device)->set_cooperative_level_34(
            g_keyboard_direct_input_device, g_game_main_window, 6) != 0)
        return 0;
    if (FT_DIRECTINPUT_DEVICE(g_keyboard_direct_input_device)->set_property_18(
            g_keyboard_direct_input_device, 1, &buffer) != 0)
        return 0;
    result = FT_DIRECTINPUT_DEVICE(g_keyboard_direct_input_device)->acquire_1c(
        g_keyboard_direct_input_device);
    g_keyboard_direct_input_acquired = 1;
    if (result < 0)
        g_keyboard_direct_input_acquired = 0;
    g_keyboard_text_ring_cursor = (FtAddress32)g_keyboard_text_ring;
    memset(g_keyboard_text_ring, 0xff, 64);
    g_keyboard_text_ring[64] = 0;
    memset(g_input_repeat_state_bytes, 0, 256);
    memset(g_keyboard_key_states, 0, 256);
    for (index = 0; index < 256; ++index) {
        g_direct_input_state_bytes[index] = 0;
        g_keyboard_transition_latched[index] = 0;
        g_keyboard_repeat_deadlines[index] = 0;
    }
    g_keyboard_repeat_delay_ms = repeat_delay;
    g_keyboard_repeat_interval_ms = repeat_interval;
    g_direct_input_timer_period_ms = timer_period;
    g_direct_input_last_poll_milliseconds = g_application_clock_milliseconds;
    g_direct_input_timer_mode_enabled = 1;
    g_direct_input_timer_event_id = timeSetEvent(
        timer_period, timer_period, ft_platform_poll_direct_input_events_timer_callback, 0, 1);
    return g_direct_input_timer_event_id != 0;
}

/* Origine : 0x0050DE60 g_FtKeyboardKeyStates. */
uint8_t g_keyboard_key_states[256];

/* Origine : 0x0050DF60 g_FtDirectInputInterface. */
FtAddress32 g_direct_input_interface;

/* Origine : 0x00455F50 ReleaseDirectInput. */
long ft_platform_release_direct_input(void)
{
    if (g_keyboard_direct_input_acquired != 0) {
        FT_DIRECTINPUT_DEVICE(g_keyboard_direct_input_device)->unacquire_20(g_keyboard_direct_input_device);
        g_keyboard_direct_input_acquired = 0;
    }

    if (g_keyboard_direct_input_device != 0u) {
        FT_DIRECTINPUT_DEVICE(g_keyboard_direct_input_device)->release_08(g_keyboard_direct_input_device);
        g_keyboard_direct_input_device = 0;
    }

    if (g_direct_input_interface != 0u) {
        FT_DIRECTINPUT(g_direct_input_interface)->release_08(g_direct_input_interface);
        g_direct_input_interface = 0;
    }

    if (g_direct_input_timer_mode_enabled != 0) {
        timeKillEvent(g_direct_input_timer_event_id);
    }

    return 1;
}

/* Origine : 0x00455FD0 ShutdownDirectInput. */
long ft_platform_shutdown_direct_input(void)
{
    ft_platform_release_direct_input();
    return 1;
}

/* Origine : 0x00455FE0 ReinitializeDirectInput. */
long ft_platform_reinitialize_direct_input(void)
{
    if (g_direct_input_timer_mode_enabled != 0) {
        ft_platform_initialize_direct_input_with_timer(
            g_direct_input_timer_period_ms,
            g_keyboard_repeat_delay_ms,
            g_keyboard_repeat_interval_ms);
        return 1;
    }

    ft_platform_initialize_direct_input(
        g_keyboard_repeat_delay_ms,
        g_keyboard_repeat_interval_ms);
    return 1;
}

/* Harnais (étape 2) : remplace GetDeviceData par les touches du scénario dues à ce tick. */
static long read_harness_key_events(FtDirectInputDeviceData *events, unsigned long *event_count)
{
    unsigned long count = 0;
    int key_code;
    bool is_pressed;
    unsigned int timestamp_ms;
    unsigned int sequence;

    while (count < *event_count &&
           ft_harness_pop_key_event(&key_code, &is_pressed, &timestamp_ms, &sequence)) {
        events[count].offset = (unsigned long)key_code;
        events[count].data = is_pressed ? 0x80u : 0u;
        events[count].timestamp = timestamp_ms;
        events[count].sequence = sequence;
        events[count].application_data = 0;
        ++count;
    }
    *event_count = count;
    return 0;
}

/* Origine : 0x00456020 PollDirectInputEvents. */
void ft_platform_poll_direct_input_events(void)
{
    unsigned long event_count;
    FtDirectInputDeviceData events[32];
    long index;
    long *repeat_deadline;
    long repeat_time;
    long repeat_threshold;
    long result;
    unsigned long key_code;

    /* Advance the repeat clock of the keys held down. */
    event_count = 32;
    index = 0;
    for (repeat_deadline = g_keyboard_repeat_deadlines;
         repeat_deadline < g_keyboard_repeat_deadlines + 256; ++repeat_deadline) {
        if (g_keyboard_key_states[index] == 1) {
            repeat_time = *repeat_deadline - g_direct_input_last_poll_milliseconds +
                          g_application_clock_milliseconds;
            repeat_threshold = (long)g_keyboard_repeat_delay_ms +
                               (long)g_keyboard_repeat_interval_ms;
            *repeat_deadline = repeat_time;
            if (repeat_threshold <= repeat_time) {
                g_input_repeat_state_bytes[index] = 1;
                *repeat_deadline = repeat_time - (long)g_keyboard_repeat_interval_ms;
            }
        }
        ++index;
    }

    if (ft_harness_is_active())
        result = read_harness_key_events(events, &event_count);
    else
        result = FT_DIRECTINPUT_DEVICE(g_keyboard_direct_input_device)->get_device_data_28(
            g_keyboard_direct_input_device, sizeof(FtDirectInputDeviceData), events, &event_count, 0);

    if (result == FT_DIERR_INPUT_LOST) {
        g_keyboard_direct_input_acquired = 0;
        if (FT_DIRECTINPUT_DEVICE(g_keyboard_direct_input_device)->acquire_1c(g_keyboard_direct_input_device) >= 0) {
            g_keyboard_direct_input_acquired = 1;
        }
        return;
    }
    if (result == 0 || result == FT_DI_BUFFER_OVERFLOW) {
        for (index = 0; index < (long)event_count; ++index) {
            key_code = events[index].offset & 0xffu;
            if ((events[index].data & 0x80u) != 0) {
                g_keyboard_key_states[key_code] = 1;
                if (g_keyboard_transition_latched[key_code] == 0) {
                    g_direct_input_state_bytes[key_code] = 1;
                    g_keyboard_transition_latched[key_code] = 1;
                }
                if (g_keyboard_repeat_deadlines[key_code] == 0)
                    g_input_repeat_state_bytes[key_code] = 1;
                ft_platform_dispatch_keyboard_event_hook(1, key_code);
                ft_platform_append_keyboard_text_code(1, events[index].offset & 0xffu);
            } else {
                g_keyboard_key_states[key_code] = 0;
                g_direct_input_state_bytes[key_code] = 0;
                g_keyboard_transition_latched[key_code] = 0;
                g_input_repeat_state_bytes[key_code] = 0;
                g_keyboard_repeat_deadlines[key_code] = 0;
                ft_platform_dispatch_keyboard_event_hook(0, key_code);
            }
        }
    }

    g_direct_input_last_poll_milliseconds = g_application_clock_milliseconds;
}

/* Origine : 0x004561A0 GetKeyboardKeyState. */
unsigned long ft_platform_get_keyboard_key_state(unsigned char key_code)
{
    return g_keyboard_key_states[key_code];
}

/* Origine : 0x004561B0 ClearInputStateByteByIndex. */
long ft_platform_clear_input_state_byte_by_index(unsigned char state_index)
{
    if (g_direct_input_state_bytes[state_index] != 0) {
        g_direct_input_state_bytes[state_index] = 0;
        return 1;
    }
    return 0;
}

/* Origine : 0x004561D0 ClearInputRepeatStateByteByIndex. */
long ft_platform_clear_input_repeat_state_byte_by_index(unsigned char state_index)
{
    if (g_input_repeat_state_bytes[state_index] != 0) {
        g_input_repeat_state_bytes[state_index] = 0;
        return 1;
    }
    return 0;
}

/* Origine : 0x004561F0 DispatchKeyboardEventHook. */
void ft_platform_dispatch_keyboard_event_hook(unsigned long pressed, unsigned long key_code)
{
    FtKeyboardEventHook hook;

    hook = (FtKeyboardEventHook)g_keyboard_event_hook;
    if (hook != 0) {
        hook(pressed, key_code);
    }
}

/* Origine : 0x00456210 AppendKeyboardTextCode. */
/* Append the text code of a key to the 32-byte ring (mirrored 32 bytes on). */
void ft_platform_append_keyboard_text_code(unsigned long unused, unsigned long key_code)
{
    unsigned char mapped_code;
    unsigned char *cursor;

    if ((long)key_code <= 0x53) {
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
char *ft_platform_find_and_consume_keyboard_cheat_code(char *cheat_code)
{
    char *match;

    match = strstr((const char *)g_keyboard_text_ring, strupr(cheat_code));
    if (match != 0) {
        memset(g_keyboard_text_ring, 0xff, 64);
    }
    return match;
}

/* Origine : 0x00456290 PollDirectInputEventsTimerCallback. */
void FT_STDCALL ft_platform_poll_direct_input_events_timer_callback(
    unsigned long timer_id,
    unsigned long message,
    FtAddress32 user_data,
    FtAddress32 reserved1,
    FtAddress32 reserved2)
{
    FtInputPollHook hook;

    ft_platform_poll_direct_input_events();
    hook = (FtInputPollHook)g_direct_input_timer_poll_hook;
    if (hook != 0) {
        hook();
    }
}

/* Origine : 0x0050E068 g_FtDirectInputStateBytes. */
unsigned char g_direct_input_state_bytes[256];

/* Origine : 0x0050DF68 g_FtInputRepeatStateBytes. */
unsigned char g_input_repeat_state_bytes[256];
