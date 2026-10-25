/* Audit 2026-10-17: reconstructed bodies 0x004597D0-0x00459E62 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/* WinMM joystick initialization, polling and shutdown.
 * Functional grouping; the original object boundary remains unproven.
 */
#include <string.h>
#include "platform/joystick_devices.h"

/* The WinMM buffers are owned here: one JOYCAPSA query buffer (404 bytes at
 * 0x0050F5A8) and two JOYINFOEX records (52 bytes each at 0x0050F740). The
 * axis limits below are JOYCAPSA fields: wXmin starts at offset 36, after
 * wMid, wPid and szPname[32]. */
#define QUERY_RECORDS g_joystick_query_records
#define CAPS_QUERY_BUFFER ((void *)g_joystick_caps_query_buffer)
#define STATE_BASE g_FtObservedAbsoluteData_004BA9E8
#define AXIS_SCALE (*(const double *)(g_FtRdataConstantBlock_0047AEE0 + 0))
#define X_MIN (*(unsigned long *)(g_joystick_caps_query_buffer + 36))
#define X_MAX (*(unsigned long *)(g_joystick_caps_query_buffer + 40))
#define Y_MIN (*(unsigned long *)(g_joystick_caps_query_buffer + 44))
#define Y_MAX (*(unsigned long *)(g_joystick_caps_query_buffer + 48))
#define Z_MIN (*(unsigned long *)(g_joystick_caps_query_buffer + 52))
#define Z_MAX (*(unsigned long *)(g_joystick_caps_query_buffer + 56))
#define R_MIN (*(unsigned long *)(g_joystick_caps_query_buffer + 72))
#define R_MAX (*(unsigned long *)(g_joystick_caps_query_buffer + 76))
#define U_MIN (*(unsigned long *)(g_joystick_caps_query_buffer + 80))
#define U_MAX (*(unsigned long *)(g_joystick_caps_query_buffer + 84))
#define V_MIN (*(unsigned long *)(g_joystick_caps_query_buffer + 88))
#define V_MAX (*(unsigned long *)(g_joystick_caps_query_buffer + 92))
#define OPTIONAL_AXES (*(unsigned long *)(g_joystick_caps_query_buffer + 96))
#define MAX_BUTTONS (*(unsigned long *)(g_joystick_caps_query_buffer + 108))
#define FIRST_OPTIONAL_AXES (*(short *)(STATE_BASE + 30))
#define FIRST_BUTTON_LIMIT (*(short *)((g_FtObservedAbsoluteData_004BA9E8 + 64) + 0))
#define FIRST_PRESENT (*(long *)(STATE_BASE + 0))
#define FIRST_ENABLED (*(long *)(STATE_BASE + 4))
#define SECOND_OPTIONAL_AXES (*(short *)((g_FtObservedAbsoluteData_004BA9E8 + 98) + 0))
#define SECOND_BUTTON_LIMIT (*(short *)((g_FtObservedAbsoluteData_004BA9E8 + 132) + 0))
#define SECOND_PRESENT (*(long *)((g_FtObservedAbsoluteData_004BA9E8 + 64) + 4))
#define SECOND_ENABLED (*(long *)((g_FtObservedAbsoluteData_004BA9E8 + 64) + 8))

extern __declspec(dllimport) unsigned int __stdcall joyGetDevCapsA(
    unsigned int joystick_id, void *capabilities, unsigned int size);

/* The poller walks the JOYINFOEX records from their dwFlags field (+4). */
#define FT_JOYSTICK_QUERY_CURSOR \
    ((FtWinmmJoyInfoCursorPartial *)(g_joystick_query_records + 4))
#define FT_AXIS_CENTER_PERCENT (*(const double *)(g_FtRdataConstantBlock_0047AEE0 + 8))
#define FT_AXIS_MINIMUM_PERCENT (-100)
#define FT_AXIS_MAXIMUM_PERCENT 100
#define FT_JOYERR_UNPLUGGED 167
#define FT_MMSYSERR_NODRIVER 11
#define FT_MMSYSERR_NOMEM 6

extern __declspec(dllimport) unsigned long __stdcall joyGetPosEx(
    unsigned int joystick_id, FtWinmmJoyInfoExPartial *position);

/* Polling precedes initialization to retain MSVC 4.2 SIB operand selection
 * in the button store; the original source order is not proven. */
/* Origine : 0x004597D0 InitializeJoystickInputDevices. */
/* Initialize query headers and runtime records; query IDs0 and1 independently.
 * Parameters: none.
 * Returns: 1, including when a capability query fails.
 * The first runtime record is enabled on exit regardless of query success.
 */
long __cdecl ft_platform_initialize_joystick_input_devices(void)
{
    unsigned char *query;
    long state_offset;

    query = QUERY_RECORDS;
    do {
        *(unsigned long *)query = 52;
        query += 52;
    } while (query < QUERY_RECORDS + 104);

    state_offset = 0;
    do {
        *(long *)(STATE_BASE + state_offset + 0) = 0;
        *(long *)(STATE_BASE + state_offset + 4) = 0;
        *(long *)(STATE_BASE + state_offset + 12) = 4;
        *(long *)(STATE_BASE + state_offset + 8) = 1;
        *(short *)(STATE_BASE + state_offset + 16) = 0;
        *(short *)(STATE_BASE + state_offset + 18) = 0;
        *(short *)(STATE_BASE + state_offset + 20) = 0;
        *(short *)(STATE_BASE + state_offset + 22) = 0;
        *(short *)(STATE_BASE + state_offset + 24) = 0;
        *(short *)(STATE_BASE + state_offset + 26) = 0;
        *(short *)(STATE_BASE + state_offset + 28) = 0;
        memset(STATE_BASE + state_offset + 32, 0, 32);
        state_offset += 68;
    } while (state_offset < 136);

    if (joyGetDevCapsA(0, CAPS_QUERY_BUFFER, 404) == 0) {
        FIRST_OPTIONAL_AXES = (short)OPTIONAL_AXES;
        FIRST_BUTTON_LIMIT = (short)MAX_BUTTONS;
        FIRST_ENABLED = 0;
        FIRST_PRESENT = 1;
        g_FtObservedPlayerScale_0050F558[0] = AXIS_SCALE / ((double)X_MAX - (double)X_MIN);
        g_FtObservedPlayerScale_0050F568[0] = AXIS_SCALE / ((double)Y_MAX - (double)Y_MIN);
        g_FtObservedPlayerScale_0050F578[0] = AXIS_SCALE / ((double)Z_MAX - (double)Z_MIN);
        g_FtObservedPlayerScale_0050F548[0] = AXIS_SCALE / ((double)R_MAX - (double)R_MIN);
        g_FtObservedPlayerScale_0050F588[0] = AXIS_SCALE / ((double)U_MAX - (double)U_MIN);
        g_FtObservedPlayerScale_0050F598[0] = AXIS_SCALE / ((double)V_MAX - (double)V_MIN);
    }
    if (joyGetDevCapsA(1, CAPS_QUERY_BUFFER, 404) == 0) {
        /* Clear first: MSVC 4.2 then keeps zero in ECX for unsigned FILD. */
        SECOND_ENABLED = 0;
        SECOND_OPTIONAL_AXES = (short)OPTIONAL_AXES;
        SECOND_BUTTON_LIMIT = (short)MAX_BUTTONS;
        SECOND_PRESENT = 1;
        g_FtObservedPlayerScale_0050F558[1] = AXIS_SCALE / ((double)X_MAX - (double)X_MIN);
        g_FtObservedPlayerScale_0050F568[1] = AXIS_SCALE / ((double)Y_MAX - (double)Y_MIN);
        g_FtObservedPlayerScale_0050F578[1] = AXIS_SCALE / ((double)Z_MAX - (double)Z_MIN);
        g_FtObservedPlayerScale_0050F548[1] = AXIS_SCALE / ((double)R_MAX - (double)R_MIN);
        g_FtObservedPlayerScale_0050F588[1] = AXIS_SCALE / ((double)U_MAX - (double)U_MIN);
        g_FtObservedPlayerScale_0050F598[1] = AXIS_SCALE / ((double)V_MAX - (double)V_MIN);
    }
    FIRST_ENABLED = 1;
    return 1;
}

/* Origine : 0x00459B50 PollJoystickInputState. */
/*
 * Polls both joystick slots through WinMM. For each enabled slot, it stores
 * normalized axes in the runtime input state and converts the button bit mask
 * into byte values.
 *
 * Parameters: none.
 * Returns: 1 on normal completion, 2 for an unexpected second slot id, or a
 *          5000-series code for selected WinMM errors.
 */
#define FT_JOYSTICK_STATE_BASE g_FtObservedAbsoluteData_004BA9E8

long ft_platform_poll_joystick_input_state(void)
{
    long state_offset;
    FtWinmmJoyInfoCursorPartial *position_cursor;
    long scale_offset;
    unsigned long *button_mask;
    long *button_limit;
    __int64 raw_axis;
    long button_index;
    unsigned long poll_result;
    unsigned int joystick_id;

    state_offset = 0;
    position_cursor = FT_JOYSTICK_QUERY_CURSOR;
    scale_offset = 0;

    while (scale_offset < 16) {
        if (((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->present_00 != 0) {
            if (((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->enabled_04 != 0) {
                if (((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->query_mode_08 == 1) {
                    position_cursor->flags_00 = 2303;
                } else {
                    position_cursor->flags_00 = 0;
                }

                if (scale_offset == 0) {
                    joystick_id = 0;
                } else {
                    if (scale_offset == 8) {
                        joystick_id = 1;
                    } else {
                        return 2;
                    }
                }

                poll_result = joyGetPosEx(
                    joystick_id,
                    (FtWinmmJoyInfoExPartial *)((unsigned char *)position_cursor - 4));
                if (poll_result != 0) {
                    if (poll_result == FT_JOYERR_UNPLUGGED) {
                        return 5000;
                    }
                    if (poll_result == FT_MMSYSERR_NODRIVER) {
                        return 5010;
                    }
                    if (poll_result == FT_MMSYSERR_NOMEM) {
                        return 5020;
                    }
                }

                raw_axis = position_cursor->x_position_04;
                ((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->x_axis_10 =
                    (short)(long)((double)raw_axis *
                    *(double *)((unsigned char *)g_FtObservedPlayerScale_0050F558 + scale_offset) -
                    FT_AXIS_CENTER_PERCENT);
                if (((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->x_axis_10 < FT_AXIS_MINIMUM_PERCENT) {
                    ((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->x_axis_10 = FT_AXIS_MINIMUM_PERCENT;
                } else if (((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->x_axis_10 > FT_AXIS_MAXIMUM_PERCENT) {
                    ((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->x_axis_10 = FT_AXIS_MAXIMUM_PERCENT;
                }

                raw_axis = position_cursor->y_position_08;
                ((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->y_axis_12 =
                    (short)(long)((double)raw_axis *
                    *(double *)((unsigned char *)g_FtObservedPlayerScale_0050F568 + scale_offset) -
                    FT_AXIS_CENTER_PERCENT);
                if (((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->y_axis_12 < FT_AXIS_MINIMUM_PERCENT) {
                    ((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->y_axis_12 = FT_AXIS_MINIMUM_PERCENT;
                } else if (((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->y_axis_12 > FT_AXIS_MAXIMUM_PERCENT) {
                    ((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->y_axis_12 = FT_AXIS_MAXIMUM_PERCENT;
                }

                if ((((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->optional_axes_1e & 1) != 0) {
                    raw_axis = position_cursor->z_position_0c;
                    ((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->z_axis_14 =
                        (short)(long)((double)raw_axis *
                        *(double *)((unsigned char *)g_FtObservedPlayerScale_0050F578 + scale_offset) -
                        FT_AXIS_CENTER_PERCENT);
                    if (((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->z_axis_14 < FT_AXIS_MINIMUM_PERCENT) {
                        ((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->z_axis_14 = FT_AXIS_MINIMUM_PERCENT;
                    } else if (((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->z_axis_14 > FT_AXIS_MAXIMUM_PERCENT) {
                        ((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->z_axis_14 = FT_AXIS_MAXIMUM_PERCENT;
                    }
                }

                if ((((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->optional_axes_1e & 2) != 0) {
                    raw_axis = position_cursor->r_position_10;
                    ((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->r_axis_16 =
                        (short)(long)((double)raw_axis *
                        *(double *)((unsigned char *)g_FtObservedPlayerScale_0050F548 + scale_offset) -
                        FT_AXIS_CENTER_PERCENT);
                    if (((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->r_axis_16 < FT_AXIS_MINIMUM_PERCENT) {
                        ((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->r_axis_16 = FT_AXIS_MINIMUM_PERCENT;
                    } else if (((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->r_axis_16 > FT_AXIS_MAXIMUM_PERCENT) {
                        ((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->r_axis_16 = FT_AXIS_MAXIMUM_PERCENT;
                    }
                }

                if ((((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->optional_axes_1e & 4) != 0) {
                    raw_axis = position_cursor->u_position_14;
                    ((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->u_axis_18 =
                        (short)(long)((double)raw_axis *
                        *(double *)((unsigned char *)g_FtObservedPlayerScale_0050F588 + scale_offset) -
                        FT_AXIS_CENTER_PERCENT);
                    if (((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->u_axis_18 < FT_AXIS_MINIMUM_PERCENT) {
                        ((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->u_axis_18 = FT_AXIS_MINIMUM_PERCENT;
                    } else if (((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->u_axis_18 > FT_AXIS_MAXIMUM_PERCENT) {
                        ((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->u_axis_18 = FT_AXIS_MAXIMUM_PERCENT;
                    }
                }

                if ((((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->optional_axes_1e & 8) != 0) {
                    raw_axis = position_cursor->v_position_18;
                    ((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->v_axis_1a =
                        (short)(long)((double)raw_axis *
                        *(double *)((unsigned char *)g_FtObservedPlayerScale_0050F598 + scale_offset) -
                        FT_AXIS_CENTER_PERCENT);
                    if (((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->v_axis_1a < FT_AXIS_MINIMUM_PERCENT) {
                        ((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->v_axis_1a = FT_AXIS_MINIMUM_PERCENT;
                    } else if (((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->v_axis_1a > FT_AXIS_MAXIMUM_PERCENT) {
                        ((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->v_axis_1a = FT_AXIS_MAXIMUM_PERCENT;
                    }
                }

                if ((((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->optional_axes_1e & 16) != 0) {
                    ((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->raw_extra_axis_1c =
                        (short)position_cursor->pov_24;
                }

                button_index = 0;
                if (((FtJoystickRuntimeStatePartial *)FT_JOYSTICK_STATE_BASE)->button_count_0c > 0) {
                    button_limit = &((FtJoystickRuntimeStatePartial *)FT_JOYSTICK_STATE_BASE)->button_count_0c;
                    button_mask = (unsigned long *)
                        (g_FtObservedAbsoluteData_004BA9E8 + 136);
                    while (button_mask < (unsigned long *)(g_FtObservedAbsoluteData_004BA9E8 + 264)) {
                        ((FtJoystickRuntimeStatePartial *)(FT_JOYSTICK_STATE_BASE + state_offset))->button_20[button_index] =
                            ((position_cursor->buttons_1c & *button_mask) >= 1);
                        button_limit = (long *)((unsigned char *)button_limit + 68);
                        ++button_mask;
                        ++button_index;
                        if (*button_limit <= button_index) {
                            break;
                        }
                    }
                }
            }
        }

        position_cursor = (FtWinmmJoyInfoCursorPartial *)
            ((unsigned char *)position_cursor + 52);
        state_offset += 68;
        scale_offset += 8;
    }

    return 1;
}

/* Origine : 0x00459E60 ShutdownJoystickInput. */
/* No teardown is performed. Parameters: none. Returns: 0. */
long ft_platform_shutdown_joystick_input(void)
{
    return 0;
}


/** Chaîne de version en tête des données du module d'origine ; aucune routine ne la lit. */
/* Origine : 0x004BA9E0 g_FtString004BA9E0. */
char g_platform_joystick_version_string[] = "1.00.0";
// GLOBAL: FUNWIN 0x004BA9E8
uint8_t g_FtObservedAbsoluteData_004BA9E8[264] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 0, 0, 0,
    2, 0, 0, 0,
    4, 0, 0, 0,
    8, 0, 0, 0,
    16, 0, 0, 0,
    32, 0, 0, 0,
    64, 0, 0, 0,
    128, 0, 0, 0,
    0, 1, 0, 0,
    0, 2, 0, 0,
    0, 4, 0, 0,
    0, 8, 0, 0,
    0, 16, 0, 0,
    0, 32, 0, 0,
    0, 64, 0, 0,
    0, 128, 0, 0,
    0, 0, 1, 0,
    0, 0, 2, 0,
    0, 0, 4, 0,
    0, 0, 8, 0,
    0, 0, 16, 0,
    0, 0, 32, 0,
    0, 0, 64, 0,
    0, 0, 128, 0,
    0, 0, 0, 1,
    0, 0, 0, 2,
    0, 0, 0, 4,
    0, 0, 0, 8,
    0, 0, 0, 16,
    0, 0, 0, 32,
    0, 0, 0, 64,
    0, 0, 0, 128
};
// GLOBAL: FUNWIN 0x0050F548
double g_FtObservedPlayerScale_0050F548[2];


// GLOBAL: FUNWIN 0x0050F558
double g_FtObservedPlayerScale_0050F558[2];


// GLOBAL: FUNWIN 0x0050F568
double g_FtObservedPlayerScale_0050F568[2];


// GLOBAL: FUNWIN 0x0050F578
double g_FtObservedPlayerScale_0050F578[2];


// GLOBAL: FUNWIN 0x0050F588
double g_FtObservedPlayerScale_0050F588[2];


// GLOBAL: FUNWIN 0x0050F598
double g_FtObservedPlayerScale_0050F598[2];


/* WinMM query storage owned by this unit (zero-initialized in the original
 * .data section). The caps buffer is one JOYCAPSA; the records are two
 * JOYINFOEX structures (dwSize = 52 each). */
// GLOBAL: FUNWIN 0x0047AEE0
const unsigned char g_FtRdataConstantBlock_0047AEE0[16] = {
    0, 0, 0, 0, 0, 0, 105, 64, 0, 0, 0, 0, 0, 0, 89, 64
};

/* Origine : 0x0050F5A8 g_FtJoystickCapsQueryBuffer. */
unsigned char g_joystick_caps_query_buffer[404];

/* Origine : 0x0050F740 g_FtJoystickQueryRecords. */
unsigned char g_joystick_query_records[104];

/* Keep additional layout assertions after the routines: MSVC 4.2 typedef
 * bookkeeping before the poller changes its register allocation. */

