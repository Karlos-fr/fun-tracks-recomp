/**
 * @file pause_menu_overlay.c
 * @brief État de la course partagé par le menu pause, l'écran des résultats et la boucle de course.
 *
 * Les routines du menu pause sont dans race_presentation.c ; ce fichier ne garde que des
 * données, placées ici par l'ordre de l'original.
 */
#include "game/application/race_presentation.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/process_main_menu_input_and_state.h"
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


/* Pause menu texts: per language, CONTINUE, RESTART, QUIT, CD TRACK,
 * RETRY, DEFAULT and RANDOM in 30-byte cells; the code indexes the language
 * row (210 bytes) from each column name. The column names are interior
 * names of this table (resolved at link time). */
/* Defined by game_lifecycle_graphics.c (0x00494D38). */


/** Mode de jeu de la course, copié de g_settings_race.game_mode au chargement : 0 championnat,
 *  1 course unique, 2 temps limite, 3 poursuite. */
/* Origine : 0x00527F6C g_FtCdTrackSelectionByOffset527F6C. */
int32_t g_race_game_mode;


/** Piste du CD jouée pendant la course (1 à n), tirée au chargement de g_settings_race.cd_track. */
/* Origine : 0x00552E54 g_FtSelectedCdTrackNumberByOffset552E54. */
int32_t g_race_cd_track_number;

/** Mode de connexion, copié de g_settings_race.network_mode : 2 seul, 3 hôte d'une partie en
 *  réseau, 4 invité. Son adresse sert aussi de début du bloc d'état transmis en réseau. */
/* Origine : 0x00552F10 g_FtRaceModeByOffset552F10. */
int32_t g_race_network_mode;

/** Essais restants en championnat (3 au départ) : un essai est consommé pour recommencer une
 *  course, depuis le menu pause ou après une place au-delà de la troisième. */
/* Origine : 0x00552F28 g_FtRaceParticipantCountByOffset552F28. */
int32_t g_race_championship_retries_left;

/** Étape de l'écran des résultats en fin de course : 0 course en cours, 1 à 5 pages des
 *  classements, 6 et 7 qualification du championnat, 8 total des points. */
/* Origine : 0x005530A8 g_FtRaceSetupStateByOffset5530A8. */
int32_t g_race_results_screen_step;

/** Ligne choisie dans le menu pause : 0 continuer, 1 recommencer, 2 quitter, 3 piste du CD. */
/* Origine : 0x00563C04 g_FtPauseMenuSelectionByOffset563C04. */
int32_t g_race_pause_menu_selection;

/** 1 quand le joueur a choisi « réessayer » sur l'écran des résultats du championnat ; les
 *  commandes ne sont plus lues jusqu'à la course suivante. */
/* Origine : 0x00563DA8 g_FtRaceStateFlagByOffset563DA8. */
int32_t g_race_is_results_retry_taken;

/** Recommencement demandé depuis le menu pause en championnat : 0 aucun, sinon temps écoulé
 *  depuis la confirmation (unités d'horloge du jeu) ; au-delà de 20, la course se termine. */
/* Origine : 0x00563DB4 g_FtRaceStateFlagByOffset563DB4. */
int32_t g_race_pause_restart_ticks;
