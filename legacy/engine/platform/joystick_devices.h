#ifndef FUNTRACKS_JOYSTICK_DEVICES_H
#define FUNTRACKS_JOYSTICK_DEVICES_H

#include <stddef.h>
#include "base_types.h"

#pragma pack(push, 4)
typedef struct FtWinmmJoyInfoExPartial {
    unsigned long size_00;          /* 0x00 */
    unsigned long flags_04;         /* 0x04 */
    unsigned long x_position_08;    /* 0x08 */
    unsigned long y_position_0c;    /* 0x0C */
    unsigned long z_position_10;    /* 0x10 */
    unsigned long r_position_14;    /* 0x14 */
    unsigned long u_position_18;    /* 0x18 */
    unsigned long v_position_1c;    /* 0x1C */
    unsigned long buttons_20;       /* 0x20 */
    unsigned long button_number_24; /* 0x24 */
    unsigned long pov_28;           /* 0x28 */
    unsigned long reserved1_2c;     /* 0x2C */
    unsigned long reserved2_30;     /* 0x30 */
} FtWinmmJoyInfoExPartial;

typedef struct FtWinmmJoyInfoCursorPartial {
    unsigned long flags_00;         /* 0x00 */
    unsigned long x_position_04;    /* 0x04 */
    unsigned long y_position_08;    /* 0x08 */
    unsigned long z_position_0c;    /* 0x0C */
    unsigned long r_position_10;    /* 0x10 */
    unsigned long u_position_14;    /* 0x14 */
    unsigned long v_position_18;    /* 0x18 */
    unsigned long buttons_1c;       /* 0x1C */
    unsigned long button_number_20; /* 0x20 */
    unsigned long pov_24;           /* 0x24 */
    unsigned long reserved1_28;     /* 0x28 */
    unsigned long reserved2_2c;     /* 0x2C */
    unsigned long reserved3_30;     /* 0x30 */
} FtWinmmJoyInfoCursorPartial;

typedef struct FtJoystickRuntimeStatePartial {
    long present_00;              /* 0x00 */
    long enabled_04;              /* 0x04 */
    long query_mode_08;           /* 0x08 */
    long button_count_0c;         /* 0x0C */
    short x_axis_10;              /* 0x10 */
    short y_axis_12;              /* 0x12 */
    short z_axis_14;              /* 0x14 */
    short r_axis_16;              /* 0x16 */
    short u_axis_18;              /* 0x18 */
    short v_axis_1a;              /* 0x1A */
    short raw_extra_axis_1c;      /* 0x1C */
    short optional_axes_1e;       /* 0x1E */
    unsigned char button_20[36];  /* 0x20 */
} FtJoystickRuntimeStatePartial;
#pragma pack(pop)


extern unsigned char g_FtObservedAbsoluteData_004BA9E8[264];
extern unsigned char g_joystick_caps_query_buffer[404];
extern unsigned char g_joystick_query_records[104];
extern const unsigned char g_FtRdataConstantBlock_0047AEE0[];
extern double g_FtObservedPlayerScale_0050F548[2];
extern double g_FtObservedPlayerScale_0050F558[2];
extern double g_FtObservedPlayerScale_0050F568[2];
extern double g_FtObservedPlayerScale_0050F578[2];
extern double g_FtObservedPlayerScale_0050F588[2];
extern double g_FtObservedPlayerScale_0050F598[2];


long ft_platform_initialize_joystick_input_devices(void);
long ft_platform_poll_joystick_input_state(void);
long ft_platform_shutdown_joystick_input(void);

#endif
