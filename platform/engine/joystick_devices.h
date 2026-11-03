/**
 * @file joystick_devices.h
 * @brief Manettes : état, étalonnage et échelles des axes.
 */
#ifndef FUNTRACKS_JOYSTICK_DEVICES_H
#define FUNTRACKS_JOYSTICK_DEVICES_H

#include <stddef.h>
#include "game/base_types.h"

/** Nombre de manettes gérées (identifiants WinMM 0 et 1). */
#define FT_JOYSTICK_COUNT 2
/** Nombre de boutons lus par manette (un masque par bouton). */
#define FT_JOYSTICK_BUTTON_COUNT 32

#pragma pack(push, 4)
/** JOYINFOEX de WinMM (mmsystem.h), 52 octets. */
typedef struct FtWinmmJoyInfoEx {
    uint32_t size;
    uint32_t flags;
    uint32_t x_position;
    uint32_t y_position;
    uint32_t z_position;
    uint32_t r_position;
    uint32_t u_position;
    uint32_t v_position;
    uint32_t buttons;          /**< Un bit par bouton enfoncé. */
    uint32_t button_number;
    uint32_t pov;
    uint32_t reserved1;
    uint32_t reserved2;
} FtWinmmJoyInfoEx;

/** JOYCAPSA de WinMM (mmsystem.h), 404 octets ; bornes des axes et nombre de boutons. */
typedef struct FtWinmmJoyCapsA {
    unsigned short manufacturer_id;
    unsigned short product_id;
    char product_name[32];
    uint32_t x_min;            /**< +36 */
    uint32_t x_max;
    uint32_t y_min;
    uint32_t y_max;
    uint32_t z_min;
    uint32_t z_max;
    uint32_t button_count;
    uint32_t period_min;
    uint32_t period_max;
    uint32_t r_min;            /**< +72 */
    uint32_t r_max;
    uint32_t u_min;
    uint32_t u_max;
    uint32_t v_min;
    uint32_t v_max;
    uint32_t caps;             /**< +96 : JOYCAPS_HASZ (1), HASR (2), HASU (4), HASV (8), HASPOV (16). */
    uint32_t max_axes;
    uint32_t axis_count;
    uint32_t max_buttons;      /**< +108 */
    char registry_key[32];
    char oem_vxd[260];
} FtWinmmJoyCapsA;

/**
 * État d'une manette lu par le jeu, enregistrement d'origine de 68 octets. Axes en pourcentage
 * (-100 à 100), boutons à 0 ou 1.
 */
typedef struct FtJoystickState {
    int32_t is_present;                /**< 1 si joyGetDevCapsA a réussi. */
    int32_t is_enabled;                /**< 1 si un joueur utilise cette manette (réglages du menu). */
    int32_t query_mode;                /**< 1 : joyGetPosEx avec JOY_RETURNALL (0x8FF), sinon flags à 0. */
    int32_t button_count;              /**< Mis à 4 à l'initialisation ; borne la lecture des boutons. */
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
    uint32_t button_masks[FT_JOYSTICK_BUTTON_COUNT]; /**< +0x88 */
} FtJoystickDevices;

/** Constantes des axes, en .rdata à l'origine : étendue et centre en pourcentage. */
typedef struct FtJoystickAxisConstants {
    double span_percent;            /**< 200 : une course complète de l'axe. */
    double center_percent;          /**< 100 : retranché pour centrer l'axe sur zéro. */
} FtJoystickAxisConstants;
#pragma pack(pop)

FT_LAYOUT32_CHECK(FtJoystickStateSizeCheck, sizeof(FtJoystickState) == 68);
FT_LAYOUT32_CHECK(FtJoystickDevicesSizeCheck, sizeof(FtJoystickDevices) == 264);
FT_LAYOUT32_CHECK(FtWinmmJoyCapsASizeCheck, offsetof(FtWinmmJoyCapsA, max_buttons) == 108);
FT_LAYOUT32_CHECK(FtWinmmJoyInfoExSizeCheck, sizeof(FtWinmmJoyInfoEx) == 52);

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
/** Échelle de l'axe X de chaque manette. */
extern double g_joystick_x_axis_scale[FT_JOYSTICK_COUNT];
/** Échelle de l'axe Y de chaque manette. */
extern double g_joystick_y_axis_scale[FT_JOYSTICK_COUNT];
/** Échelle de l'axe Z de chaque manette. */
extern double g_joystick_z_axis_scale[FT_JOYSTICK_COUNT];
/** Échelle de l'axe U de chaque manette. */
extern double g_joystick_u_axis_scale[FT_JOYSTICK_COUNT];
/** Échelle de l'axe V de chaque manette. */
extern double g_joystick_v_axis_scale[FT_JOYSTICK_COUNT];


/**
 * @brief Prépare les tampons et l'état des deux manettes, puis interroge les manettes 0 et 1 ; la première
 *        manette est activée en sortie.
 * @return 1, même si une interrogation échoue.
 */
int32_t ft_platform_initialize_joystick_input_devices(void);
/**
 * @brief Lit les deux manettes. Pour chaque manette présente et activée, range les axes convertis et l'état
 *        de chaque bouton dans g_joystick_devices.
 * @return 1, 2 pour un identifiant de manette inattendu, ou 5000, 5010, 5020 pour une erreur WinMM.
 */
int32_t ft_platform_poll_joystick_input_state(void);
/**
 * @brief Arrête les manettes : rien à libérer.
 * @return 0.
 */
int32_t ft_platform_shutdown_joystick_input(void);

#endif
