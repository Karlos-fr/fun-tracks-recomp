#ifndef FUNTRACKS_MAIN_MENU_RUNTIME_H
#define FUNTRACKS_MAIN_MENU_RUNTIME_H
/* Shared declarations of the three original main-menu files (0x00404A40-0x0040C926):
 * process_main_menu_input_and_state.c, update_and_render_main_menu.c and
 * render_main_menu_screen.c. */
#include "game/renderer/display_modes.h"
#include "game/renderer/display_menu_runtime.h"
#include "game/application/menu_canada_resources.h"
#include "render/world/world_scene.h"
#include "game/base_types.h"
#include "game/application/update_and_render_main_menu.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/render_main_menu_screen.h"
#include "render/software/sprite_descriptor.h"
#include "game/application/menu_pages.h"
#include "game/application/menu_network_session.h"
#include "game/renderer/cdp_types.h"
#include "game/data/global_data_links.h"
#include "render/software/software_render_parameters.h"
#include "game/application/record_bank_initialization.h"
#include "game/application/menu_object_records.h"



/* Phase-local typed views refer to the same existing storage. They introduce
 * neither definitions nor new owners; their byte widths come from the old C. */

#ifndef FUNTRACKS_FT_EXCLUSION_LOCALS_DEFINED
#define FUNTRACKS_FT_EXCLUSION_LOCALS_DEFINED
#pragma pack(push, 1)
typedef struct FtExclusionLocals {
    volatile int count;
    signed char indices[4];
} FtExclusionLocals;
#pragma pack(pop)
#endif

#ifndef FUNTRACKS_FT_MENU_UPDATE_SCRATCH_DEFINED
#define FUNTRACKS_FT_MENU_UPDATE_SCRATCH_DEFINED
#endif

#if (!0 || 0)  && !defined(FUNTRACKS_MAIN_MENU_RENDER_CALLBACK_TYPES)
#define FUNTRACKS_MAIN_MENU_RENDER_CALLBACK_TYPES
#endif

#ifndef FUNTRACKS_FT_MENU_DISPLAY_DIMENSIONS_DEFINED
#define FUNTRACKS_FT_MENU_DISPLAY_DIMENSIONS_DEFINED
#endif

#ifndef FUNTRACKS_FT_MENU_PREVIEW_RENDER_STATE_DEFINED
#define FUNTRACKS_FT_MENU_PREVIEW_RENDER_STATE_DEFINED

#endif

#if !0 && !defined(FUNTRACKS_MAIN_MENU_GLOBAL_DECLARATIONS)
#define FUNTRACKS_MAIN_MENU_GLOBAL_DECLARATIONS
/* Shared storage remains in its owning subsystem. Observed interior views
 * resolve to the existing storage through the documented COFF aliases. */
/* Raw owner storage; FtDisplayDimensions provides the established 8-byte view. */
#include "platform/engine/joystick_devices.h"
/* Screen, result formatting and render-state dependencies. Definitions remain
 * in the single storage owners recorded by reconstruction/units/main_menu_runtime.json. */

#endif
#endif
