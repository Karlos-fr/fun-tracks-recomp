#include "application/race_loading.h"

// GLOBAL: FUNWIN 0x00525E64
FtAddress32 g_FtColorLookupTableByOffset525E64;

/* Origine : 0x0055306C g_FtRaceModeByOffset55306C. */
/** Course à deux joueurs sur écran partagé (réglage is_two_players, 0 ou 1), recopié au départ
 *  de la course ; la voiture 1 est alors pilotée par le second joueur. */
int32_t g_race_is_two_players;

// GLOBAL: FUNWIN 0x00563D40
FtAddress32 g_FtRaceLargeWorkBufferByOffset563D40;

// GLOBAL: FUNWIN 0x00563D88
FtAddress32 g_FtRaceSmallWorkBufferBByOffset563D88;

// GLOBAL: FUNWIN 0x00563D90
FtAddress32 g_FtRaceSmallWorkBufferAByOffset563D90;

/* Origine : 0x00552FFC g_FtRaceParticipantBase. */
FtAddress32 g_race_participant_base;

/* Origine : 0x0054F900 g_FtLevelColorFileBuffer. */
FtAddress32 g_level_color_file_buffer;

// GLOBAL: FUNWIN 0x005C43C0
FtAddress32 g_FtRenderDataByOffset5C43C0;

/* Origine : 0x00563BE4 g_FtLevelShadowData. */
FtAddress32 g_level_shadow_data;
