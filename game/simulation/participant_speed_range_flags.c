/* Speed-rule storage; routines are in race_session.c. */
#include "game/application/race_session.h"
#include "game/simulation/participant_speed_range_flags.h"

/* Origine : 0x00552F30 g_FtParticipant0SpeedRangeFlag. */
int32_t g_sim_participant0_speed_range_flag;
/* Origine : 0x00552F34 g_FtParticipant1SpeedRangeFlag. */
int32_t g_sim_participant1_speed_range_flag;
/* Origine : 0x00553774 g_FtRaceSpeedRangeRuleMode. */
int32_t g_race_speed_range_rule_mode;
