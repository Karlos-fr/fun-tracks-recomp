/**
 * @file application_main_window.h
 * @brief Fenêtre principale et boucle du jeu.
 */
#ifndef FUNTRACKS_APPLICATION_MAIN_WINDOW_H
#define FUNTRACKS_APPLICATION_MAIN_WINDOW_H

#include <string.h>

#include "game/data/absolute_symbols.h"
#include "game/application/game_lifecycle_graphics.h"
#include "platform/engine/memory_resource_management.h"
#include "platform/engine/directinput_backend.h"
#include "render/software/graphics_dispatch.h"
#include "game/base_types.h"
#include "platform/ft_net.h"

#if defined(_MSC_VER)
#define FT_STDCALL __stdcall
#else
#define FT_STDCALL
#endif

/** GUID {1D29FDA4-955E-11D0-9833-00400523DFFD}, dans l'ordre de ses octets en mémoire. */
extern const FtNetApplicationId g_net_direct_play_application_guid;
/** 1 quand la fenêtre du jeu est au premier plan (le temps du jeu avance). */
extern int32_t g_application_window_active;
/** Phase de la boucle principale : 0 initialisation, 1 images de jeu, 2 arrêt demandé. */
extern int32_t g_application_lifecycle_phase;
/** Horloge du jeu en millisecondes (temps passé fenêtre active), lue à
 *  chaque image. */
extern int32_t g_application_clock_milliseconds;
/** 1 une fois l'initialisation du jeu lancée. */
extern int32_t g_application_initialization_dispatched;
/** 1 une fois l'arrêt du jeu terminé. */
extern int32_t g_application_shutdown_completed;
/** 1 pendant un changement de mode graphique (fermer la fenêtre n'arrête pas alors le jeu). */
extern int32_t g_graphics_mode_switch_in_progress;
/** Rectangle intérieur de la fenêtre (gauche, haut, droite, bas). */
extern int32_t g_app_main_window_client_rectangle[4];
/** 1 en plein écran (curseur caché), 0 en fenêtre. */
extern int32_t g_app_fullscreen_graphics_mode_enabled;

/* Recomp (étape 3) : ft_platform_initialize_direct_input (0x00455BF0) prend le délai et la cadence de répétition
 * des touches. Bizarrerie d'origine : le jeu l'appelle sans argument et la routine lit ce qui est
 * sur la pile ; mesuré sur l'original (harnais, 2026-10-25) : 0x004120BA et 0x0019FF74, soit plus
 * de 28 minutes : aucune répétition automatique. Ces valeurs sont passées explicitement. */
#define FT_DIRECTINPUT_ORIGINAL_REPEAT_DELAY_MS 0x004120BAu
#define FT_DIRECTINPUT_ORIGINAL_REPEAT_INTERVAL_MS 0x0019FF74u

/**
 * @brief Une itération de la boucle principale hors événements : initialisation au premier passage, puis une
 *        image de jeu.
 * @return 1 tant que le jeu tourne, 0 quand il doit s'arrêter.
 */
int32_t ft_app_idle_frame_dispatch(void);
struct FtWindowEvent;
/**
 * @brief Recomp (étape 5) : traite un événement de ft_window comme la procédure de fenêtre de 1997 traitait
 *        ses messages.
 * @param event Événement de la fenêtre.
 * @return 0 quand le jeu doit s'arrêter (WM_DESTROY puis PostQuitMessage), 1 sinon.
 */
int ft_app_handle_window_event(const struct FtWindowEvent *event);
/**
 * @brief Horloge du jeu en millisecondes ; en 1997, elle n'avançait que fenêtre active, la recomp la fait
 *        toujours avancer.
 * @return Temps écoulé en millisecondes.
 */
int32_t ft_app_read_application_clock_milliseconds(void);
/**
 * @brief Initialise le graphisme et les entrées (clavier, manettes).
 * @return 1 si tout a démarré, 0 en cas d'échec.
 */
int ft_app_initialize_application_subsystems(void);
/** Demande la fermeture de la fenêtre du jeu. */
void ft_app_request_main_window_close(void);
/**
 * @brief Arrête le graphisme et les entrées.
 * @return Le code de ft_platform_release_direct_input (1).
 */
int ft_app_shutdown_graphics_and_input(void);
/**
 * @brief Recomp : change de moteur d'affichage (ligne MOTEUR des options graphiques, F11) ; le choix est
 *        gardé (fun_tracks_recomp.ini), puis la fenêtre et l'affichage sont refaits comme par Alt+Entrée.
 *        Repli sur le moteur logiciel si le moteur 3D ne démarre pas.
 * @param kind Moteur voulu (FtRenderEngineKind).
 */
void ft_app_change_render_engine(int kind);

/** 1 quand le graphisme et les entrées sont initialisés. */
extern int32_t g_application_subsystems_initialized;
/** Titre de la fenêtre (« Fun Tracks »). */
extern char g_application_window_title[52];

#endif
