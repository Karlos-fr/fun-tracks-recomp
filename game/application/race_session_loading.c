#include "game/application/race_loading.h"
#include "game/simulation/car.h"
#include "game/application/race_session_loading.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/world_asset_loading.h"
#include "game/simulation/active_car_auxiliary_position.h"

/* Origine : 0x00525E64 g_FtColorLookupTableByOffset525E64. */
/** Table de correspondance des couleurs du niveau, publiée comme table active du rendu logiciel
 *  pendant la course. */
uint8_t *g_race_color_lookup_table;

/* Origine : 0x0055306C g_FtRaceModeByOffset55306C. */
/** Course à deux joueurs sur écran partagé (réglage is_two_players, 0 ou 1), recopié au départ
 *  de la course ; la voiture 1 est alors pilotée par le second joueur. */
int32_t g_race_is_two_players;

/* Origine : 0x00563D40 g_FtRaceLargeWorkBufferByOffset563D40. */
/** Grande zone de travail de la course (fond composé de la pause et des messages). */
uint8_t *g_race_large_work_buffer;

/* Origine : 0x00563D88 g_FtRaceSmallWorkBufferBByOffset563D88. */
/** Petite zone de travail de la course, allouée au chargement. */
uint8_t *g_race_small_work_buffer_b;

/* Origine : 0x00563D90 g_FtRaceSmallWorkBufferAByOffset563D90. */
/** Petite zone de travail de la course, allouée au chargement. */
uint8_t *g_race_small_work_buffer_a;

/* Origine : 0x00552FFC g_FtRaceParticipantBase. */
FtSimRaceParticipant *g_race_participant_base;

/* Origine : 0x0054F900 g_FtLevelColorFileBuffer. */
uint8_t *g_level_color_file_buffer;

/* Origine : 0x005C43C0 g_FtRenderDataByOffset5C43C0. */
/** Données de rendu du monde chargées avec le niveau, passées à la scène du monde. */
uint8_t *g_race_world_render_data;

/* Origine : 0x00563BE4 g_FtLevelShadowData. */
uint8_t *g_level_shadow_data;
