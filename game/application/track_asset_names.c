/* Existing track-name storage; routine body belongs to race_loading.c. */
#include "game/application/race_loading.h"
#include "game/simulation/car.h"
#include "game/world/world.h"
#include "game/application/race_session_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/world_asset_loading.h"
#include "game/simulation/active_car_auxiliary_position.h"

/** Nom du circuit (« CAPETHOR », « MOOSEJAW »...), base des fichiers LEVELS\<pays>\<nom>.PLC, .MSH, .TEX, .SRF et .TRI. */
/* Origine : 0x00552F40 g_FtTrackRegionName+0x0. */
char g_track_region_name[12];
/** Fondu de fin de course : 100 au départ, décompté une fois la simulation arrêtée ; à 0, le fantôme est enregistré et la course se termine. */
/* Origine : 0x00552F4C g_FtTrackRegionName+0xc. */
int32_t g_race_end_fade_countdown;
/** Hauteur de la vue de course en pixels (hauteur de l'image x échelle de la taille d'écran choisie). */
/* Origine : 0x00552F50 g_FtTrackRegionName+0x10. */
int32_t g_race_view_height;
/** Image courante du fantôme, à l'enregistrement comme à la lecture (0 à FT_GHOST_FRAME_COUNT - 1). */
/* Origine : 0x00552F54 g_FtTrackRegionName+0x14. */
int32_t g_ghost_frame_cursor;
/** 1 quand les deux joueurs d'une course à deux ont fini : l'écran partagé redevient une seule vue (et un seul auditeur des sons). 0 au départ. */
/* Origine : 0x00552F58 g_FtTrackRegionName+0x18. */
int32_t g_race_is_single_view;
/** Échelle verticale de projection du monde : hauteur de l'image x 327,675 ; base de taille des sprites et des objets transitoires. */
/* Origine : 0x00552F5C g_FtTrackRegionName+0x1c. */
int32_t g_race_view_height_scale;
/** Segments de la piste (FtSimTrackSegment), un par segment, construits au chargement du circuit. */
/* Origine : 0x00552F60 g_FtTrackRegionName+0x20. */
FtSimTrackSegment *g_race_track_segments;
/** Angle de l'entrée du panneau des résultats (0 à pi/2 par pas de 0,1) ; son sinus place le panneau. */
/* Origine : 0x00552F68 g_FtTrackRegionName+0x28. */
double g_race_results_panel_angle_rad;
/** Transformations des caisses des voitures (32 octets par voiture). */
/* Origine : 0x00552F70 g_FtTrackRegionName+0x30. */
FtAnimatedObjectTransform *g_race_car_body_transforms;
/** Nombre d'objets de piste animés ou spéciaux (FtSimTrackObjectEntry) recensés au chargement. */
/* Origine : 0x00552F78 g_FtTrackRegionName+0x38. */
int32_t g_race_track_effect_emitter_count;
/** Maillage de la flèche au-dessus de la voiture du joueur : en-tête et un sommet, remplis à la création des objets. */
/* Origine : 0x00552F80 g_FtTrackRegionName+0x40. */
int32_t g_race_car_arrow_bounds[14];
/** Transformations des roues des voitures (quatre de 32 octets par voiture). */
/* Origine : 0x00552FBC g_FtTrackRegionName+0x7c. */
FtAnimatedObjectTransform *g_race_car_wheel_transforms;
/* Graphics mode chosen with the race keys (0 to 2). */
/* Origine : 0x00552FC0 g_FtGraphicsModeSelection. */
int32_t g_graphics_mode_selection;
/* Origine : 0x00552FC4 g_FtSelectedTrackIndex. */
int32_t g_app_selected_track_index;
/* Origine : 0x005532A0 g_FtTrackLevelName. */
char g_track_level_name[12];
/* Origine : 0x00553790 g_FtTrackDirectoryPrefix. */
char g_track_directory_prefix[64];

