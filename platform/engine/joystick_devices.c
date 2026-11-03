/* Audit 2026-10-17: reconstructed bodies 0x004597D0-0x00459E62 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/**
 * @file joystick_devices.c
 * @brief Manettes : initialisation, lecture des axes et des boutons, arrêt (ft_input depuis l'étape 5).
 *
 * Origine : FUN_WIN.EXE 0x004597D0-0x00459E62.
 */
#include <string.h>
#include "platform/engine/joystick_devices.h"

#include "platform/ft_input.h"

/* Bornes d'un axe converti et codes d'erreur WinMM traités. */
#define FT_AXIS_MINIMUM_PERCENT (-100)
#define FT_AXIS_MAXIMUM_PERCENT 100
#define FT_JOYSTICK_RETURN_ALL 2303
#define FT_JOYERR_UNPLUGGED 167
#define FT_MMSYSERR_NODRIVER 11
#define FT_MMSYSERR_NOMEM 6

/*
 * Recomp (étape 5) : les manettes viennent de ft_input (SDL3) au lieu de joyGetDevCapsA et
 * joyGetPosEx de winmm. Ces deux fonctions remplissent les mêmes structures, dans les mêmes
 * unités, pour que le jeu les convertisse comme en 1997.
 */

/**
 * @brief Description d'une manette au format de joyGetDevCapsA.
 * @param joystick_id Manette (0 ou 1).
 * @param capabilities Reçoit la description.
 * @return 0 si elle est branchée, un code d'erreur WinMM sinon.
 */
static unsigned int query_joystick_caps(unsigned int joystick_id, FtWinmmJoyCapsA *capabilities)
{
    FtInputJoystickCaps caps;

    if (!ft_input_get_joystick_caps((int)joystick_id, &caps)) {
        return FT_JOYERR_UNPLUGGED;
    }
    capabilities->x_min = capabilities->y_min = capabilities->z_min = caps.axis_min;
    capabilities->r_min = capabilities->u_min = capabilities->v_min = caps.axis_min;
    capabilities->x_max = capabilities->y_max = capabilities->z_max = caps.axis_max;
    capabilities->r_max = capabilities->u_max = capabilities->v_max = caps.axis_max;
    capabilities->caps = (uint32_t)caps.optional_axes;
    capabilities->button_count = (uint32_t)caps.button_count;
    capabilities->max_buttons = (uint32_t)caps.button_count;
    return 0;
}

/**
 * @brief Position d'une manette au format de joyGetPosEx.
 * @param joystick_id Manette (0 ou 1).
 * @param position Reçoit la position.
 * @return 0, ou FT_JOYERR_UNPLUGGED.
 */
static uint32_t query_joystick_position(unsigned int joystick_id, FtWinmmJoyInfoEx *position)
{
    FtInputJoystickPosition state;

    if (!ft_input_read_joystick((int)joystick_id, &state)) {
        return FT_JOYERR_UNPLUGGED;
    }
    position->x_position = state.axes[0];
    position->y_position = state.axes[1];
    position->z_position = state.axes[2];
    position->r_position = state.axes[3];
    position->u_position = state.axes[4];
    position->v_position = state.axes[5];
    position->buttons = state.buttons;
    position->pov = state.pov;
    return 0;
}

/* Origine : 0x004597D0 InitializeJoystickInputDevices. */
/* Prépare les tampons et l'état des deux manettes, puis interroge les manettes 0 et 1.
 * Renvoie 1, même si une interrogation échoue ; la première manette est activée en sortie. */
/**
 * @brief Prépare les tampons et l'état des deux manettes, puis interroge les manettes 0 et 1
 *        (voir joystick_devices.h).
 */
int32_t __cdecl ft_platform_initialize_joystick_input_devices(void)
{
    FtWinmmJoyInfoEx *query;
    FtJoystickState *state;

    query = g_joystick_query_records;
    do {
        query->size = sizeof(FtWinmmJoyInfoEx);
        ++query;
    } while (query < g_joystick_query_records + FT_JOYSTICK_COUNT);

    /* optional_axes et max_buttons ne sont pas remis à zéro. */
    state = g_joystick_devices.joysticks;
    do {
        state->is_present = 0;
        state->is_enabled = 0;
        state->button_count = 4;
        state->query_mode = 1;
        state->x_axis = 0;
        state->y_axis = 0;
        state->z_axis = 0;
        state->r_axis = 0;
        state->u_axis = 0;
        state->v_axis = 0;
        state->pov = 0;
        memset(state->buttons, 0, sizeof(state->buttons));
        ++state;
    } while (state < g_joystick_devices.joysticks + FT_JOYSTICK_COUNT);

    if (query_joystick_caps(0, &g_joystick_caps_query_buffer) == 0) {
        g_joystick_devices.joysticks[0].optional_axes = (short)g_joystick_caps_query_buffer.caps;
        g_joystick_devices.joysticks[0].max_buttons = (short)g_joystick_caps_query_buffer.max_buttons;
        g_joystick_devices.joysticks[0].is_enabled = 0;
        g_joystick_devices.joysticks[0].is_present = 1;
        g_joystick_x_axis_scale[0] = g_joystick_axis_constants.span_percent /
            ((double)g_joystick_caps_query_buffer.x_max - (double)g_joystick_caps_query_buffer.x_min);
        g_joystick_y_axis_scale[0] = g_joystick_axis_constants.span_percent /
            ((double)g_joystick_caps_query_buffer.y_max - (double)g_joystick_caps_query_buffer.y_min);
        g_joystick_z_axis_scale[0] = g_joystick_axis_constants.span_percent /
            ((double)g_joystick_caps_query_buffer.z_max - (double)g_joystick_caps_query_buffer.z_min);
        g_joystick_r_axis_scale[0] = g_joystick_axis_constants.span_percent /
            ((double)g_joystick_caps_query_buffer.r_max - (double)g_joystick_caps_query_buffer.r_min);
        g_joystick_u_axis_scale[0] = g_joystick_axis_constants.span_percent /
            ((double)g_joystick_caps_query_buffer.u_max - (double)g_joystick_caps_query_buffer.u_min);
        g_joystick_v_axis_scale[0] = g_joystick_axis_constants.span_percent /
            ((double)g_joystick_caps_query_buffer.v_max - (double)g_joystick_caps_query_buffer.v_min);
    }
    if (query_joystick_caps(1, &g_joystick_caps_query_buffer) == 0) {
        g_joystick_devices.joysticks[1].is_enabled = 0;
        g_joystick_devices.joysticks[1].optional_axes = (short)g_joystick_caps_query_buffer.caps;
        g_joystick_devices.joysticks[1].max_buttons = (short)g_joystick_caps_query_buffer.max_buttons;
        g_joystick_devices.joysticks[1].is_present = 1;
        g_joystick_x_axis_scale[1] = g_joystick_axis_constants.span_percent /
            ((double)g_joystick_caps_query_buffer.x_max - (double)g_joystick_caps_query_buffer.x_min);
        g_joystick_y_axis_scale[1] = g_joystick_axis_constants.span_percent /
            ((double)g_joystick_caps_query_buffer.y_max - (double)g_joystick_caps_query_buffer.y_min);
        g_joystick_z_axis_scale[1] = g_joystick_axis_constants.span_percent /
            ((double)g_joystick_caps_query_buffer.z_max - (double)g_joystick_caps_query_buffer.z_min);
        g_joystick_r_axis_scale[1] = g_joystick_axis_constants.span_percent /
            ((double)g_joystick_caps_query_buffer.r_max - (double)g_joystick_caps_query_buffer.r_min);
        g_joystick_u_axis_scale[1] = g_joystick_axis_constants.span_percent /
            ((double)g_joystick_caps_query_buffer.u_max - (double)g_joystick_caps_query_buffer.u_min);
        g_joystick_v_axis_scale[1] = g_joystick_axis_constants.span_percent /
            ((double)g_joystick_caps_query_buffer.v_max - (double)g_joystick_caps_query_buffer.v_min);
    }
    g_joystick_devices.joysticks[0].is_enabled = 1;
    return 1;
}

/**
 * @brief Un axe brut converti en pourcentage centré, borné à [-100, 100].
 * @param raw_position Position brute.
 * @param scale Échelle de l'axe.
 * @return Le pourcentage.
 */
static short convert_axis(uint32_t raw_position, double scale)
{
    int64_t raw_axis;
    short axis;

    raw_axis = raw_position;
    axis = (short)(int32_t)((double)raw_axis * scale - g_joystick_axis_constants.center_percent);
    if (axis < FT_AXIS_MINIMUM_PERCENT) {
        axis = FT_AXIS_MINIMUM_PERCENT;
    } else if (axis > FT_AXIS_MAXIMUM_PERCENT) {
        axis = FT_AXIS_MAXIMUM_PERCENT;
    }
    return axis;
}

/* Origine : 0x00459B50 PollJoystickInputState. */
/*
 * Lit les deux manettes par WinMM. Pour chaque manette présente et activée, range les axes
 * convertis et l'état de chaque bouton dans g_joystick_devices.
 * Renvoie 1, 2 pour un identifiant de manette inattendu, ou 5000, 5010, 5020 pour une erreur WinMM.
 */
/** @brief Lit les deux manettes (voir joystick_devices.h). */
int32_t ft_platform_poll_joystick_input_state(void)
{
    int32_t joystick_index;
    FtJoystickState *state;
    FtWinmmJoyInfoEx *position;
    uint32_t *button_mask;
    int32_t *button_limit;
    int32_t button_index;
    uint32_t poll_result;
    unsigned int joystick_id;

    for (joystick_index = 0; joystick_index < FT_JOYSTICK_COUNT; ++joystick_index) {
        state = &g_joystick_devices.joysticks[joystick_index];
        position = &g_joystick_query_records[joystick_index];
        if (state->is_present == 0 || state->is_enabled == 0) {
            continue;
        }
        if (state->query_mode == 1) {
            position->flags = FT_JOYSTICK_RETURN_ALL;
        } else {
            position->flags = 0;
        }

        if (joystick_index == 0) {
            joystick_id = 0;
        } else if (joystick_index == 1) {
            joystick_id = 1;
        } else {
            return 2;
        }

        poll_result = query_joystick_position(joystick_id, position);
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

        state->x_axis = convert_axis(position->x_position, g_joystick_x_axis_scale[joystick_index]);
        state->y_axis = convert_axis(position->y_position, g_joystick_y_axis_scale[joystick_index]);
        if ((state->optional_axes & 1) != 0) {
            state->z_axis = convert_axis(position->z_position, g_joystick_z_axis_scale[joystick_index]);
        }
        if ((state->optional_axes & 2) != 0) {
            state->r_axis = convert_axis(position->r_position, g_joystick_r_axis_scale[joystick_index]);
        }
        if ((state->optional_axes & 4) != 0) {
            state->u_axis = convert_axis(position->u_position, g_joystick_u_axis_scale[joystick_index]);
        }
        if ((state->optional_axes & 8) != 0) {
            state->v_axis = convert_axis(position->v_position, g_joystick_v_axis_scale[joystick_index]);
        }
        if ((state->optional_axes & 16) != 0) {
            state->pov = (short)position->pov;
        }

        /*
         * Bizarrerie d'origine : la borne du bouton n est lue dans le button_count de la n-ième
         * manette (pas de celle en cours) : le pointeur avance d'un enregistrement de 68 octets
         * par bouton et sort du bloc dès le cinquième, sur les masques puis au-delà. La boucle
         * reste limitée aux 32 masques.
         */
        button_index = 0;
        if (g_joystick_devices.joysticks[0].button_count > 0) {
            button_limit = &g_joystick_devices.joysticks[0].button_count;
            button_mask = g_joystick_devices.button_masks;
            while (button_mask < g_joystick_devices.button_masks + FT_JOYSTICK_BUTTON_COUNT) {
                state->buttons[button_index] = ((position->buttons & *button_mask) >= 1);
                button_limit = (int32_t *)((unsigned char *)button_limit + sizeof(FtJoystickState));
                ++button_mask;
                ++button_index;
                if (*button_limit <= button_index) {
                    break;
                }
            }
        }
    }

    return 1;
}

/* Origine : 0x00459E60 ShutdownJoystickInput. */
/* Rien à libérer ; renvoie 0. */
/** @brief Arrête les manettes : rien à libérer (voir joystick_devices.h). */
int32_t ft_platform_shutdown_joystick_input(void)
{
    return 0;
}


/* Origine : 0x004BA9E8 g_FtObservedAbsoluteData_004BA9E8. */
FtJoystickDevices g_joystick_devices = {
    { { 0 }, { 0 } },
    {
        0x00000001u, 0x00000002u, 0x00000004u, 0x00000008u,
        0x00000010u, 0x00000020u, 0x00000040u, 0x00000080u,
        0x00000100u, 0x00000200u, 0x00000400u, 0x00000800u,
        0x00001000u, 0x00002000u, 0x00004000u, 0x00008000u,
        0x00010000u, 0x00020000u, 0x00040000u, 0x00080000u,
        0x00100000u, 0x00200000u, 0x00400000u, 0x00800000u,
        0x01000000u, 0x02000000u, 0x04000000u, 0x08000000u,
        0x10000000u, 0x20000000u, 0x40000000u, 0x80000000u
    }
};
/* Origine : 0x0050F548 g_FtObservedPlayerScale_0050F548. */
double g_joystick_r_axis_scale[FT_JOYSTICK_COUNT];
/* Origine : 0x0050F558 g_FtObservedPlayerScale_0050F558. */
double g_joystick_x_axis_scale[FT_JOYSTICK_COUNT];
/* Origine : 0x0050F568 g_FtObservedPlayerScale_0050F568. */
double g_joystick_y_axis_scale[FT_JOYSTICK_COUNT];
/* Origine : 0x0050F578 g_FtObservedPlayerScale_0050F578. */
double g_joystick_z_axis_scale[FT_JOYSTICK_COUNT];
/* Origine : 0x0050F588 g_FtObservedPlayerScale_0050F588. */
double g_joystick_u_axis_scale[FT_JOYSTICK_COUNT];
/* Origine : 0x0050F598 g_FtObservedPlayerScale_0050F598. */
double g_joystick_v_axis_scale[FT_JOYSTICK_COUNT];

/* Origine : 0x0047AEE0 g_FtRdataConstantBlock_0047AEE0. */
const FtJoystickAxisConstants g_joystick_axis_constants = { 200.0, 100.0 };

/* Origine : 0x0050F5A8 g_FtJoystickCapsQueryBuffer. */
FtWinmmJoyCapsA g_joystick_caps_query_buffer;

/* Origine : 0x0050F740 g_FtJoystickQueryRecords. */
FtWinmmJoyInfoEx g_joystick_query_records[FT_JOYSTICK_COUNT];
