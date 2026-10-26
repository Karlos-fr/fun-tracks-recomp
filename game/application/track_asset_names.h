/**
 * @file track_asset_names.h
 * @brief Noms des fichiers du circuit choisi et état de la vue de course.
 */
/**
 * @file track_asset_names.h
 * @brief Données globales définies par track_asset_names.c.
 */
#ifndef FT_GAME_APPLICATION_TRACK_ASSET_NAMES_H
#define FT_GAME_APPLICATION_TRACK_ASSET_NAMES_H

#include "game/base_types.h"
#include "game/simulation/car.h"
#include "game/world/world.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Circuit choisi (0 à 6). */
extern int32_t g_app_selected_track_index;
/** Image courante du fantôme, à l'enregistrement comme à la lecture (0 à FT_GHOST_FRAME_COUNT - 1). */
extern int32_t g_ghost_frame_cursor;
/** Mode graphique choisi (0 : 320 × 200, 1 : 640 × 480, 2 : 800 × 600). */
extern int32_t g_graphics_mode_selection;
/** Maillage de la flèche au-dessus de la voiture du joueur : en-tête et un sommet, remplis à la création des objets. */
extern int32_t g_race_car_arrow_bounds[14];
/** Transformations des caisses des voitures (32 octets par voiture). */
extern FtAnimatedObjectTransform *g_race_car_body_transforms;
/** Transformations des roues des voitures (quatre de 32 octets par voiture). */
extern FtAnimatedObjectTransform *g_race_car_wheel_transforms;
/** Fondu de fin de course : 100 au départ, décompté une fois la simulation arrêtée ; à 0, le fantôme est enregistré et la course se termine. */
extern int32_t g_race_end_fade_countdown;
/** 1 quand les deux joueurs d'une course à deux ont fini : l'écran partagé redevient une seule vue (et un seul auditeur des sons). 0 au départ. */
extern int32_t g_race_is_single_view;
/** Angle de l'entrée du panneau des résultats (0 à pi/2 par pas de 0,1) ; son sinus place le panneau. */
extern double g_race_results_panel_angle_rad;
/** Nombre d'objets de piste animés ou spéciaux (FtSimTrackObjectEntry) recensés au chargement. */
extern int32_t g_race_track_effect_emitter_count;
/** Segments de la piste (FtSimTrackSegment), un par segment, construits au chargement du circuit. */
extern FtSimTrackSegment *g_race_track_segments;
/** Hauteur de la vue de course en pixels (hauteur de l'image x échelle de la taille d'écran choisie). */
extern int32_t g_race_view_height;
/** Échelle verticale de projection du monde : hauteur de l'image x 327,675 ; base de taille des sprites et des objets transitoires. */
extern int32_t g_race_view_height_scale;
/** Dossier du pays du circuit choisi, dans LEVELS. */
extern char g_track_directory_prefix[64];
/** Nom du niveau du circuit choisi, base des noms de ses fichiers. */
extern char g_track_level_name[12];
/** Nom du circuit (« CAPETHOR », « MOOSEJAW »...), base des fichiers LEVELS\<pays>\<nom>.PLC, .MSH, .TEX, .SRF et .TRI. */
extern char g_track_region_name[12];

#ifdef __cplusplus
}
#endif

#endif
