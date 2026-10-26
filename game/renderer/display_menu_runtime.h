#ifndef FUNTRACKS_DISPLAY_MENU_RUNTIME_H
#define FUNTRACKS_DISPLAY_MENU_RUNTIME_H
#include "game/renderer/display_modes.h"
#include "game/application/menu_object_records.h"
#include "game/base_types.h"
#include "game/renderer/store_timed_text_message.h"
#include "game/renderer/initialize_menu_resources_and_state.h"
#include "game/renderer/apply_animated_menu_framebuffer_ripple.h"
#include "render/world/world_scene.h"
#include "game/renderer/cdp_decoder.h"
#include "game/application/multiplayer_sync.h"
#include "game/application/menu_canada_resources.h"
#include "game/renderer/update_frontend_sequence_frame.h"
#include "game/audio/sound_resource_bank.h"
#include "game/input/reset_menu_input_and_selection_state.h"
#include "game/application/script_player_runtime.h"
#include "game/input/set_input_counter_and_rate_a_on_code6.h"
#include "game/renderer/configure_current_display_mode.h"
#include "platform/engine/directinput_backend.h"
#include "game/application/race_session.h"
#include "game/audio/sound_runtime.h"
#include "game/audio/cd_audio.h"
#include "platform/engine/file_utility.h"
#include "render/software/lft_font.h"
#include "render/software/graphics_dispatch.h"
#include "render/software/sprite_descriptor.h"
#include "game/application/menu_pages.h"
#include "game/application/menu_network_session.h"
#include "game/renderer/cdp_types.h"
#include "render/software/software_render_parameters.h"
#include "game/audio/audio.h"
#include "game/application/record_bank_initialization.h"
#include "game/renderer/menu_frontend_state.h"

/** Vue partielle de l'état du rendu 3D des menus (g_game_main_render_state_address) : seuls
 *  les champs écrits par les menus sont nommés, le reste est l'état du rendu non décrit ici. */
typedef struct FtDisplayMenuRenderStatePartial {
    double camera_position[3];             /**< +0x00, x, y, z (1000, 1100, 800 au menu Canada). */
    unsigned char other_state_a[0x18];     /**< +0x18, non lu par les menus. */
    double projection_scale_30;            /**< +0x30, 1.0 aux menus. */
    unsigned char other_state_b[0x64];     /**< +0x38, non lu par les menus. */
    int32_t viewport_center_x_9c;             /**< +0x9C, demi-largeur de l'affichage. */
    int32_t viewport_center_y_a0;             /**< +0xA0. */
    uint32_t other_state_c;           /**< +0xA4, non lu par les menus. */
} FtDisplayMenuRenderStatePartial;


typedef struct FtLongPairPartial {
    int32_t low;
    int32_t high;
} FtLongPairPartial;

#define FT_MENU_FRAMEBUFFER_BYTE_COUNT 64000u
#define FT_ENTER_KEY_CODE 0x1cu
#define FT_LFT_FONT_SLOT_STRIDE 0x640u

/*
 * Shared declarations of the five original files of the display/menu runtime
 * (0x00402970-0x00404587): update_frontend_sequence_frame.c,
 * configure_current_display_mode.c, initialize_menu_resources_and_state.c,
 * store_timed_text_message.c and apply_animated_menu_framebuffer_ripple.c.
 */

/* Interior fields of the front-end state blocks (evidence aliases). The code
 * addresses them through the block offsets of their owner blocks below. */

/* Front-end sequence state and dependencies. */
#include "platform/engine/joystick_devices.h"

#include "game/data/absolute_symbols.h"

/* Menu scene, display, sound and shutdown state. */
#include "platform/engine/graphics.h"


extern int sprintf(char *destination, const char *format, ...);
extern double asin(double value);
extern double cos(double value);


/* Front-end dependencies re-declared with their parameter names, as the
 * proven build declares them. */

/* Shutdown and scene initialization dependencies. */
extern void ft_raster_initialize_kernels(uint32_t width, uint32_t height, uint8_t *context);
extern int abs(int value);


/* Interior fields of the menu state blocks (evidence aliases). */

#endif /* FUNTRACKS_DISPLAY_MENU_RUNTIME_H */
