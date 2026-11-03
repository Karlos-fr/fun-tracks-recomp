/**
 * @file application_main_window.c
 * @brief Fenêtre principale et boucle du jeu : WinMain, événements, horloge, initialisation et arrêt
 * des sous-systèmes (0x00411FE0-0x00412499).
 */
#include "game/application/application_main_window.h"

#include <SDL3/SDL_main.h>
#include "platform/ft_update.h"

#include "platform/engine/directinput_backend.h"
#include "render/ft_render_texture_pack.h"
#include "tests/harness/crash_report.h"
#include "tests/harness/ft_harness.h"
#include "platform/ft_time.h"
#include "platform/ft_window.h"
#include "render/ft_render.h"
#include "game/application/directplay_session_enumeration.h"
#include "game/application/missing_game_file.h"
#include "game/application/game_edition.h"
#include "platform/ft_fs.h"
#include "platform/engine/directplay_state_initialization.h"

/* Le fichier de WinMain définissait les GUID DirectX (INITGUID) : l'original les garde dans les
 * constantes de ce fichier, 0x004793D8-0x00479567, juste après celles du fichier précédent
 * (cubic_interpolation_segments, 0x004793C8), dans l'ordre des en-têtes : ddraw.h, dinput.h
 * (retirés aux étapes 5 et 6), puis le GUID DirectPlay du jeu, que WinMain emploie. */

/* Origine : 0x00479558 g_net_direct_play_application_guid. */
/* GUID {1D29FDA4-955E-11D0-9833-00400523DFFD}, dans l'ordre de ses octets en mémoire. */
const FtNetApplicationId g_net_direct_play_application_guid = {{
    0xA4, 0xFD, 0x29, 0x1D, 0x5E, 0x95, 0xD0, 0x11, 0x98, 0x33, 0x00, 0x40, 0x05, 0x23, 0xDF, 0xFD}};

/* Origine : 0x00411FE0 WinMain. */
/*
 * Recomp (étape 5) : la fenêtre et ses événements viennent de ft_window (SDL3) ; plus de classe
 * de fenêtre ni de boucle PeekMessage/GetMessage. Comme en 1997 : fenêtre active, un événement
 * en attente est traité, sinon une image du jeu est jouée ; fenêtre inactive, on attend.
 * Recomp (étape 10) : point d'entrée main de SDL (SDL_main.h fournit WinMain sous Windows et
 * l'entrée de l'activité Android), le même sur toutes les plateformes.
 */
/**
 * @brief Point d'entrée : initialise les sous-systèmes, fait tourner la boucle des événements et des images,
 *        puis arrête le jeu.
 * @param argc Nombre d'arguments de la ligne de commande (ignoré).
 * @param argv Arguments de la ligne de commande (ignorés).
 * @return 0, à la fin du jeu comme en cas d'échec de l'initialisation.
 */
int main(int argc, char *argv[])
{
    FtWindowEvent event;

    (void)argc;
    (void)argv;

    ft_crash_report_install();
    /* Recomp (docs/RECOMP_LAYER_PLAN.md, étape 5) : le harnais se branche ici, et seulement ici. */
    ft_harness_install();
    g_direct_play_application_guid_pointer = &g_net_direct_play_application_guid;

    /* Recomp (issue 10) : un fichier du jeu introuvable est nommé dans un message, au lieu d'un
     * plantage plus loin ou d'un arrêt sans un mot. */
    ft_fs_set_missing_file_handler(ft_app_report_missing_game_file);
    /* Recomp (docs/EDITIONS_PLAN.md) : noms des fichiers des autres éditions (Ignition, GOG, Steam),
     * édition présente et fichier de ses réglages (ign_win.btz pour Ignition). */
    ft_game_edition_install();
    ft_game_edition_detect();
    g_app_settings_file_name = (char *)ft_game_edition_settings_file();
    if (!ft_window_initialize()) {
        return 0;
    }
    /* Recomp (étape 5) : l'horloge vient de ft_time, plus du compteur Windows ni de winmm. */
    ft_time_initialize();

    ft_platform_prepare_application_subsystems();
    if (!ft_app_initialize_application_subsystems()) {
        return 0;
    }
    /* Recomp : packs de textures HD fabriqués au premier lancement, en arrière-plan, avec le moteur
     * 3D seulement : en logiciel (consoles portables sous Linux), ils occuperaient le processeur et
     * la carte mémoire pour rien ; ft_app_change_render_engine les lance au passage en 3D. */
    if (ft_render_get_engine() != FT_RENDER_ENGINE_SOFTWARE) {
        ft_render_texture_pack_build_start();
    }

    /* Recomp : le jeu de 1997 attendait, figé, que sa fenêtre redevienne active ; la recomp
     * continue de tourner fenêtre inactive (deuxième écran), comme les jeux d'aujourd'hui. */
    for (;;) {
        if (ft_window_poll_event(&event)) {
            if (!ft_app_handle_window_event(&event)) {
                break;
            }
            continue;
        }
        if (!ft_app_idle_frame_dispatch()) {
            ft_app_request_main_window_close();
        }
    }
    ft_window_shutdown();
    /* Recomp : nouvelle version téléchargée (update_notice.h) : elle prend la place de cet exe et se lance. */
    ft_update_install_on_exit();
    return 0;
}

/* Origine : 0x00412170 IdleFrameDispatch. */
/**
 * @brief Une itération de la boucle principale hors événements : initialisation au premier passage, puis
 *        une image de jeu (voir application_main_window.h).
 */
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

/**
 * @brief Refait la fenêtre et l'affichage (Alt+Entrée, changement de moteur), la palette du jeu
 *        gardée. Correction de la recomp : en 1997, l'affichage refait repartait avec sa palette de
 *        départ (couleur 0 noire, les autres blanches) jusqu'au prochain envoi de palette du jeu,
 *        parfois la course suivante.
 * @param toggle_fullscreen Non nul : passe aussi de la fenêtre au plein écran, ou l'inverse.
 */
static void recreate_display(int toggle_fullscreen)
{
    unsigned char palette[3 * 256];

    if (g_application_subsystems_initialized != 1) {
        return;
    }
    /* Recomp : Alt+Entrée change seulement le mode de la fenêtre ; refaire tout le moteur 3D
     * (périphérique, shaders, textures) prenait plusieurs secondes. */
    if (toggle_fullscreen &&
        ft_window_set_fullscreen(g_app_fullscreen_graphics_mode_enabled == 0, FT_RENDER_DISPLAY_WIDTH,
                                 FT_RENDER_DISPLAY_HEIGHT)) {
        g_app_fullscreen_graphics_mode_enabled = g_app_fullscreen_graphics_mode_enabled == 0;
        ft_window_set_cursor_visible(g_app_fullscreen_graphics_mode_enabled == 0);
        return;
    }
    ft_render_get_palette(palette);
    g_graphics_mode_switch_in_progress = 1;
    ft_platform_release_direct_input();
    ft_render_shutdown_graphics_backend();
    ft_window_destroy();
    if (toggle_fullscreen) {
        g_app_fullscreen_graphics_mode_enabled = g_app_fullscreen_graphics_mode_enabled == 0;
    }
    ft_render_initialize_graphics_backend();
    ft_render_set_palette(palette);
    ft_platform_initialize_direct_input(FT_DIRECTINPUT_ORIGINAL_REPEAT_DELAY_MS,
                                        FT_DIRECTINPUT_ORIGINAL_REPEAT_INTERVAL_MS);
    ft_window_set_cursor_visible(g_app_fullscreen_graphics_mode_enabled == 0);
    g_graphics_mode_switch_in_progress = 0;
}

/** Dernier moteur 3D demandé, repris par F11 depuis le moteur logiciel (FtRenderEngineKind). */
static int s_last_3d_engine = -1;

/** @brief Change de moteur d'affichage et refait la fenêtre (voir application_main_window.h). */
void ft_app_change_render_engine(int kind)
{
    if (kind == ft_render_get_engine() && kind == ft_render_active_engine()) {
        return;
    }
    if (kind != FT_RENDER_ENGINE_SOFTWARE) {
        s_last_3d_engine = kind;
        /* Packs de textures HD : ils ne servent qu'en 3D, fabriqués au premier passage en 3D. */
        ft_render_texture_pack_build_start();
    }
    ft_render_set_engine(kind);
    recreate_display(0);
}

/* Origine : 0x00412210 MainWindowProc. */
/*
 * Recomp (étape 5) : traite un événement de ft_window comme la procédure de fenêtre de 1997
 * traitait ses messages. Renvoie 0 quand le jeu doit s'arrêter (WM_DESTROY puis PostQuitMessage).
 */
/**
 * @brief Recomp (étape 5) : traite un événement de ft_window comme la procédure de fenêtre de 1997
 *        traitait ses messages (voir application_main_window.h).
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
        /* Recomp : F11 passe du moteur 3D au moteur logiciel, ou du logiciel au dernier moteur 3D
         * choisi (le premier de la plateforme au départ), comme la ligne MOTEUR du menu. */
        if (ft_render_active_engine() != FT_RENDER_ENGINE_SOFTWARE) {
            ft_app_change_render_engine(FT_RENDER_ENGINE_SOFTWARE);
        } else {
            ft_app_change_render_engine(s_last_3d_engine >= 0 ? s_last_3d_engine
                                                               : ft_render_engine_at(1));
        }
        break;

    case FT_WINDOW_EVENT_TOGGLE_FULLSCREEN:
        /* Alt+Entrée : la fenêtre est refaite dans l'autre mode. */
        recreate_display(1);
        break;

    default:
        break;
    }
    return 1;
}

/* Origine : 0x004123A0 ReadApplicationClockMilliseconds. */
/** @brief Horloge du jeu en millisecondes (voir application_main_window.h). */
int32_t ft_app_read_application_clock_milliseconds(void)
{
    /* Recomp (étape 5) : le cumul du temps est fait par ft_time (harnais compris). Le jeu tourne
     * aussi fenêtre inactive : son horloge avance toujours. */
    return ft_time_read_milliseconds(1);
}

/* Origine : 0x00412440 InitializeApplicationSubsystems. */
/** @brief Initialise le graphisme et les entrées (clavier, manettes) (voir application_main_window.h). */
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
/** Demande la fermeture de la fenêtre du jeu. */
void ft_app_request_main_window_close(void)
{
    ft_window_request_close();
}

/* Origine : 0x00412490 ShutdownGraphicsAndInput. */
/** @brief Arrête le graphisme et les entrées (voir application_main_window.h). */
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
