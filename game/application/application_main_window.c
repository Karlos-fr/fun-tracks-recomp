/* Audit 2026-10-17: reconstructed bodies 0x00411FE0-0x00412499 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
#include "game/application/application_main_window.h"
#include "platform/engine/directinput_backend.h"
#include "platform/ft_time.h"
#include "platform/ft_window.h"
#include "render/ft_render.h"
#include "game/application/directplay_session_enumeration.h"
#include "game/application/race_session_loading.h"
#include "game/application/session_asset_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/update_script_player_object_transforms.h"
#include "game/application/world_asset_loading.h"
#include "game/data/unresolved_absolute_tables.h"
#include "game/simulation/active_car_auxiliary_position.h"
#include "game/simulation/active_car_ghost_recording.h"
#include "game/simulation/active_car_sound_response.h"
#include "game/simulation/active_car_surface_effect.h"
#include "game/simulation/animated_object.h"
#include "game/simulation/dynamic_world_object_insert.h"
#include "game/simulation/dynamic_world_object_pool.h"
#include "game/simulation/dynamic_world_object_update.h"
#include "game/simulation/eligible_car_race_times.h"
#include "game/simulation/ghost_car_playback.h"
#include "game/simulation/participant_speed_range_flags.h"
#include "game/simulation/race_participant_vehicles.h"
#include "game/simulation/race_timing_reset.h"
#include "game/simulation/race_world_initialization.h"
#include "game/simulation/world_object_slot_pool.h"
#include "game/ui/pause_menu_overlay.h"
#include "game/world/transparent_sprite_object_update.h"
#include "platform/engine/directplay_state_initialization.h"

/* The WinMain file defined the DirectX GUIDs (INITGUID): the original keeps
 * them in this object's constants, 0x004793D8-0x00479567, right after those
 * of the preceding file (cubic_interpolation_segments, 0x004793C8), in
 * header order: ddraw.h, dinput.h (both removed, steps 5 and 6), then the game's DirectPlay application
 * GUID, which WinMain uses. */

/* Origine : 0x00479558 g_net_direct_play_application_guid. */
/* GUID {1D29FDA4-955E-11D0-9833-00400523DFFD}, dans l'ordre de ses octets en mémoire. */
const FtNetApplicationId g_net_direct_play_application_guid = {{
    0xA4, 0xFD, 0x29, 0x1D, 0x5E, 0x95, 0xD0, 0x11, 0x98, 0x33, 0x00, 0x40, 0x05, 0x23, 0xDF, 0xFD}};

/* Origine : 0x00411FE0 WinMain. */
/*
 * Recomp (étape 5) : la fenêtre et ses événements viennent de ft_window (SDL3) ; plus de classe
 * de fenêtre ni de boucle PeekMessage/GetMessage. Comme en 1997 : fenêtre active, un événement
 * en attente est traité, sinon une image du jeu est jouée ; fenêtre inactive, on attend.
 */
int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR command_line, int show_command)
{
    FtWindowEvent event;

    (void)previous;
    (void)command_line;
    (void)show_command;

    g_direct_play_application_guid_pointer = &g_net_direct_play_application_guid;
    g_application_instance_handle = instance;

    if (!ft_window_initialize()) {
        return 0;
    }
    /* Recomp (étape 5) : l'horloge vient de ft_time, plus du compteur Windows ni de winmm. */
    ft_time_initialize();

    ft_platform_prepare_application_subsystems();
    if (!ft_app_initialize_application_subsystems()) {
        return 0;
    }

    for (;;) {
        if (g_application_window_active != 0) {
            if (ft_window_poll_event(&event)) {
                if (!ft_app_handle_window_event(&event)) {
                    break;
                }
                continue;
            }
            if (!ft_app_idle_frame_dispatch()) {
                ft_app_request_main_window_close();
            }
            continue;
        }
        ft_window_wait_event(&event);
        if (!ft_app_handle_window_event(&event)) {
            break;
        }
    }
    ft_window_shutdown();
    return 0;
}

/* Origine : 0x00412170 IdleFrameDispatch. */
int32_t ft_app_idle_frame_dispatch(void)
{
    int32_t phase;
    int32_t shutdown_completed;

    phase = g_application_lifecycle_phase;
    if (phase != 0) {
        goto dispatch_active_phase;
    }
    if (g_application_initialization_dispatched != 0) {
        goto dispatch_active_phase;
    }

    g_application_initialization_dispatched = 1;
    g_application_clock_milliseconds = ft_app_read_application_clock_milliseconds();
    ft_app_initialize_game_lifecycle();
    g_application_lifecycle_phase = 1;

return_active:
    return 1;

dispatch_active_phase:
    shutdown_completed = g_application_shutdown_completed;
    if (phase == 1 && shutdown_completed == 0) {
        g_application_clock_milliseconds = ft_app_read_application_clock_milliseconds();
        ft_app_run_game_frame();
        return 1;
    }

    if (phase != 2 || shutdown_completed != 0) {
        goto return_active;
    }

    g_application_clock_milliseconds = ft_app_read_application_clock_milliseconds();
    ft_app_shutdown_game_lifecycle();
    ft_platform_shutdown_memory_subsystem();
    g_application_shutdown_completed = 1;
    return 0;
}

/* Origine : 0x00412210 MainWindowProc. */
/*
 * Recomp (étape 5) : traite un événement de ft_window comme la procédure de fenêtre de 1997
 * traitait ses messages. Renvoie 0 quand le jeu doit s'arrêter (WM_DESTROY puis PostQuitMessage).
 */
int ft_app_handle_window_event(const FtWindowEvent *event)
{
    switch (event->kind) {
    case FT_WINDOW_EVENT_CLOSE:
        /* WM_CLOSE détruisait la fenêtre ; WM_DESTROY arrêtait le jeu hors changement de mode. */
        if (g_graphics_mode_switch_in_progress == 0) {
            ft_app_shutdown_graphics_and_input();
            ft_window_destroy();
            return 0;
        }
        break;

    case FT_WINDOW_EVENT_MOVED:
        ft_window_get_client_rect(g_app_main_window_client_rectangle);
        break;

    case FT_WINDOW_EVENT_ACTIVATED:
        g_application_window_active = 1;
        /* WM_SETCURSOR : pas de pointeur en plein écran. */
        ft_window_set_cursor_visible(g_app_fullscreen_graphics_mode_enabled == 0);
        break;

    case FT_WINDOW_EVENT_DEACTIVATED:
        g_application_window_active = 0;
        break;

    case FT_WINDOW_EVENT_TOGGLE_RENDER_MODE:
        /* Recomp (étape 7.5) : F11 bascule entre la 3D moderne et l'image d'origine. */
        ft_render_toggle_scene_3d();
        break;

    case FT_WINDOW_EVENT_TOGGLE_FULLSCREEN:
        /* Alt+Entrée : la fenêtre est refaite dans l'autre mode. */
        if (g_application_subsystems_initialized == 1) {
            g_graphics_mode_switch_in_progress = 1;
            ft_platform_release_direct_input();
            ft_render_shutdown_graphics_backend();
            ft_window_destroy();
            g_app_fullscreen_graphics_mode_enabled =
                g_app_fullscreen_graphics_mode_enabled == 0;
            ft_render_initialize_graphics_backend();
            ft_platform_initialize_direct_input(FT_DIRECTINPUT_ORIGINAL_REPEAT_DELAY_MS,
                                  FT_DIRECTINPUT_ORIGINAL_REPEAT_INTERVAL_MS);
            ft_window_set_cursor_visible(g_app_fullscreen_graphics_mode_enabled == 0);
            g_graphics_mode_switch_in_progress = 0;
        }
        break;

    default:
        break;
    }
    return 1;
}

/* Origine : 0x004123A0 ReadApplicationClockMilliseconds. */
int32_t ft_app_read_application_clock_milliseconds(void)
{
    /* Recomp (étape 5) : le cumul du temps actif est fait par ft_time (harnais compris). */
    return ft_time_read_milliseconds(g_application_window_active != 0);
}

/* Origine : 0x00412440 InitializeApplicationSubsystems. */
int ft_app_initialize_application_subsystems(void)
{
    ft_render_configure_graphics_backend(0);

    if (!ft_render_initialize_graphics_backend()) {
        goto initialization_failed;
    }
    if (!ft_platform_initialize_direct_input(FT_DIRECTINPUT_ORIGINAL_REPEAT_DELAY_MS,
                               FT_DIRECTINPUT_ORIGINAL_REPEAT_INTERVAL_MS)) {
        goto initialization_failed;
    }

    g_application_subsystems_initialized = 1;
    return 1;

initialization_failed:
    return 0;
}

/* Origine : 0x00412470 RequestMainWindowClose. */
void ft_app_request_main_window_close(void)
{
    ft_window_request_close();
}

/* Origine : 0x00412490 ShutdownGraphicsAndInput. */
int ft_app_shutdown_graphics_and_input(void)
{
    ft_render_shutdown_graphics_backend();
    return ft_platform_release_direct_input();
}


/* Origine : 0x00493708 g_FtFullscreenGraphicsModeEnabled. */
int32_t g_app_fullscreen_graphics_mode_enabled = 1;
/* Origine : 0x0049370C g_FtGraphicsModeSwitchInProgress. */
int32_t g_graphics_mode_switch_in_progress = 0;
/* Origine : 0x00493714 g_FtApplicationLifecyclePhase. */
int32_t g_application_lifecycle_phase = 0;
/* Origine : 0x0049371C g_FtApplicationClockMilliseconds. */
int32_t g_application_clock_milliseconds = 0;
/* Origine : 0x00493758 g_FtApplicationWindowTitle. */
char g_application_window_title[52] = "Fun Tracks";
/* Origine : 0x00493790 g_FtApplicationInitializationDispatched. */
int32_t g_application_initialization_dispatched = 0;
/* Origine : 0x00493794 g_FtApplicationShutdownCompleted. */
int32_t g_application_shutdown_completed = 0;

/* Origine : 0x004C5384 g_FtApplicationWindowActive. */
int32_t g_application_window_active;

/* Origine : 0x004C5350 g_FtMainWindowClientRectangle. */
int32_t g_app_main_window_client_rectangle[4];

/* Origine : 0x004C5390 g_FtApplicationSubsystemsInitialized. */
int32_t g_application_subsystems_initialized;
