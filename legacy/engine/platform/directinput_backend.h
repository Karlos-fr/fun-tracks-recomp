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

extern FtCodePtr32 g_FtKeyboardEventHookByOffset50DE14;
extern FtCodePtr32 g_FtInputPollHookByOffset50E678;
extern unsigned long g_FtDirectInputTimerEventId;
extern FtAddress32 g_FtDirectInputInterface;

int ResetDirectInputState(void);
long InitializeDirectInput(unsigned long repeat_delay, unsigned long repeat_interval);
long InitializeDirectInputWithTimer(unsigned long timer_period, unsigned long repeat_delay, unsigned long repeat_interval);
long ReleaseDirectInput(void);
long ShutdownDirectInput(void);
long ReinitializeDirectInput(void);
void PollDirectInputEvents(void);
unsigned long GetKeyboardKeyState(unsigned char key_code);
long ClearInputStateByteByIndex(unsigned char state_index);
long ClearInputRepeatStateByteByIndex(unsigned char state_index);
void DispatchKeyboardEventHook(unsigned long pressed, unsigned long key_code);
void AppendKeyboardTextCode(unsigned long unused, unsigned long key_code);
char *FindAndConsumeKeyboardCheatCode(char *cheat_code);
void FT_STDCALL PollDirectInputEventsTimerCallback(
    unsigned long timer_id, unsigned long message, FtAddress32 user_data,
    FtAddress32 reserved1, FtAddress32 reserved2);


extern unsigned char g_FtDirectInputStateBytes[256];
extern unsigned char g_FtInputRepeatStateBytes[256];
#endif /* FUNTRACKS_DIRECTINPUT_BACKEND_H */
