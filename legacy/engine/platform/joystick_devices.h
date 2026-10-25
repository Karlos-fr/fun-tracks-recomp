#ifndef FUNTRACKS_JOYSTICK_DEVICES_H
#define FUNTRACKS_JOYSTICK_DEVICES_H

#include <stddef.h>
#include "base_types.h"

/** Nombre de manettes gérées (identifiants WinMM 0 et 1). */
#define FT_JOYSTICK_COUNT 2
/** Nombre de boutons lus par manette (un masque par bouton). */
#define FT_JOYSTICK_BUTTON_COUNT 32

#pragma pack(push, 4)
/** JOYINFOEX de WinMM (mmsystem.h), 52 octets. */
typedef struct FtWinmmJoyInfoEx {
    unsigned long size;
    unsigned long flags;
    unsigned long x_position;
    unsigned long y_position;
    unsigned long z_position;
    unsigned long r_position;
    unsigned long u_position;
    unsigned long v_position;
    unsigned long buttons;          /**< Un bit par bouton enfoncé. */
    unsigned long button_number;
    unsigned long pov;
    unsigned long reserved1;
    unsigned long reserved2;
} FtWinmmJoyInfoEx;

/** JOYCAPSA de WinMM (mmsystem.h), 404 octets ; bornes des axes et nombre de boutons. */
typedef struct FtWinmmJoyCapsA {
    unsigned short manufacturer_id;
    unsigned short product_id;
    char product_name[32];
    unsigned long x_min;            /**< +36 */
    unsigned long x_max;
    unsigned long y_min;
    unsigned long y_max;
    unsigned long z_min;
    unsigned long z_max;
    unsigned long button_count;
    unsigned long period_min;
    unsigned long period_max;
    unsigned long r_min;            /**< +72 */
    unsigned long r_max;
    unsigned long u_min;
    unsigned long u_max;
    unsigned long v_min;
    unsigned long v_max;
    unsigned long caps;             /**< +96 : JOYCAPS_HASZ (1), HASR (2), HASU (4), HASV (8), HASPOV (16). */
    unsigned long max_axes;
    unsigned long axis_count;
    unsigned long max_buttons;      /**< +108 */
    char registry_key[32];
    char oem_vxd[260];
} FtWinmmJoyCapsA;

/**
 * État d'une manette lu par le jeu, enregistrement d'origine de 68 octets. Axes en pourcentage
 * (-100 à 100), boutons à 0 ou 1.
 */
typedef struct FtJoystickState {
    long is_present;                /**< 1 si joyGetDevCapsA a réussi. */
    long is_enabled;                /**< 1 si un joueur utilise cette manette (réglages du menu). */
    long query_mode;                /**< 1 : joyGetPosEx avec JOY_RETURNALL (0x8FF), sinon flags à 0. */
    long button_count;              /**< Mis à 4 à l'initialisation ; borne la lecture des boutons. */
    short x_axis;                   /**< +0x10 */
    short y_axis;
    short z_axis;
    short r_axis;
    short u_axis;
    short v_axis;
    short pov;                      /**< +0x1C : dwPOV recopié tel quel. */
    short optional_axes;            /**< +0x1E : wCaps de JOYCAPSA (axes z, r, u, v et pov présents). */
    unsigned char buttons[FT_JOYSTICK_BUTTON_COUNT]; /**< +0x20 */
    short max_buttons;              /**< +0x40 : wMaxButtons de JOYCAPSA ; jamais relu. */
    unsigned char padding[2];
} FtJoystickState;

/** Les deux manettes et les masques des 32 boutons (1, 2, 4... 0x80000000). */
typedef struct FtJoystickDevices {
    FtJoystickState joysticks[FT_JOYSTICK_COUNT];
    unsigned long button_masks[FT_JOYSTICK_BUTTON_COUNT]; /**< +0x88 */
} FtJoystickDevices;

/** Constantes des axes, en .rdata à l'origine : étendue et centre en pourcentage. */
typedef struct FtJoystickAxisConstants {
    double span_percent;            /**< 200 : une course complète de l'axe. */
    double center_percent;          /**< 100 : retranché pour centrer l'axe sur zéro. */
} FtJoystickAxisConstants;
#pragma pack(pop)

typedef char FtJoystickStateSizeCheck[sizeof(FtJoystickState) == 68 ? 1 : -1];
typedef char FtJoystickDevicesSizeCheck[sizeof(FtJoystickDevices) == 264 ? 1 : -1];
typedef char FtWinmmJoyCapsASizeCheck[offsetof(FtWinmmJoyCapsA, max_buttons) == 108 ? 1 : -1];
typedef char FtWinmmJoyInfoExSizeCheck[sizeof(FtWinmmJoyInfoEx) == 52 ? 1 : -1];

/** État des deux manettes. Origine : 0x004BA9E8. */
extern FtJoystickDevices g_joystick_devices;
/** Tampon de joyGetDevCapsA, partagé par les deux manettes. Origine : 0x0050F5A8. */
extern FtWinmmJoyCapsA g_joystick_caps_query_buffer;
/** Tampons de joyGetPosEx, un par manette. Origine : 0x0050F740. */
extern FtWinmmJoyInfoEx g_joystick_query_records[FT_JOYSTICK_COUNT];
/** Étendue et centre des axes. Origine : 0x0047AEE0. */
extern const FtJoystickAxisConstants g_joystick_axis_constants;
/** Facteurs de conversion des axes en pourcentage (200 / (max - min)), un par manette. Origine : 0x0050F548 à 0x0050F598. */
extern double g_joystick_r_axis_scale[FT_JOYSTICK_COUNT];
extern double g_joystick_x_axis_scale[FT_JOYSTICK_COUNT];
extern double g_joystick_y_axis_scale[FT_JOYSTICK_COUNT];
extern double g_joystick_z_axis_scale[FT_JOYSTICK_COUNT];
extern double g_joystick_u_axis_scale[FT_JOYSTICK_COUNT];
extern double g_joystick_v_axis_scale[FT_JOYSTICK_COUNT];


long ft_platform_initialize_joystick_input_devices(void);
long ft_platform_poll_joystick_input_state(void);
int32_t ft_platform_shutdown_joystick_input(void);

#endif
