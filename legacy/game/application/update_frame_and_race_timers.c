#define FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
/* UpdateFrameAndRaceTimers (0x00420D00-0x00420E90). Original file: pool
 * 0x004799F8-0x00479A1F; ProcessRaceFrameInputAndState repeats -1 (0x004799F8
 * here, 0x00479A20 there). The routines without constants after it stay with
 * it (no evidence either way).
 */
#include "application/update_frame_and_race_timers.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#define FT_RACE_CONTROL_TIME g_FtRaceControlTimeValueByOffset552E48
#define FT_RACE_TRIGGER_FLAG (*(int32_t *)(g_FtTrackRegionName + 0x18))
#define FT_RACE_MODE g_FtRaceModeByOffset55306C
#define FT_RACE_FRAME_COUNTER g_FtRaceFrameCounter
#define FT_RACE_TIMING_STATE g_FtRaceTimingState
#define FT_DISTANCE_GATE_VALUE g_FtDynamicWorldObjectDistanceGateValue
#define FT_SIMULATION_THRESHOLD_REACHED g_FtSimulationThresholdReached
#define FT_SIMULATION_FRAME_DELTA g_FtSimulationFrameDelta
#define FT_RACE_STATE_COUNTER g_FtRaceStateFlagByOffset563DA8
#define FT_RACE_TIMING_CARS \
    ((FtRaceTimingCarPartial *)(uintptr_t)g_FtCarStateBase)

// FUNCTION: FUNWIN 0x00420D00
void UpdateFrameAndRaceTimers(void)
{
    if (FT_RACE_CONTROL_TIME > (-1.0)) {
        FT_RACE_CONTROL_TIME =
            (double)(g_FtApplicationClockMilliseconds -
                g_FtRaceClockBaselineMilliseconds) *
            0.036;

        if (FT_RACE_CONTROL_TIME >= 200.0 ||
            FT_RACE_TIMING_STATE == 1) {
            if (FT_RACE_CONTROL_TIME < 200.0) {
                g_FtRaceClockBaselineMilliseconds = (int32_t)(
                    -(5555.555555555556 -
                        (double)g_FtApplicationClockMilliseconds));
            } else {
                ComputeFrameDelta();
                ResetRaceTimingState();
            }

            FT_RACE_CONTROL_TIME = -1.0;
            FT_RACE_TIMING_STATE = 2;
            FT_RACE_TIMING_CARS[0].countdown_4844 = 10;
        }
    }

    ++FT_RACE_FRAME_COUNTER;
    UpdateEligibleCarRaceTimes();

    if (FT_RACE_MODE == 1 &&
        FT_RACE_TIMING_CARS[0].timing_gate_0528 == 1 &&
        FT_RACE_TIMING_CARS[1].timing_gate_0528 == 1 &&
        FT_RACE_TRIGGER_FLAG == 0 &&
        /* A literal preserves the original FLD value / FCOMP threshold order. */
        FT_DISTANCE_GATE_VALUE >= 120.0) {
        FT_RACE_TRIGGER_FLAG = 1;
        ConfigureRaceGraphicsMode();
    }

    if (FT_RACE_STATE_COUNTER > 0) {
        FT_RACE_STATE_COUNTER = (int32_t)(
            (double)FT_RACE_STATE_COUNTER + FT_SIMULATION_FRAME_DELTA);
        if (FT_RACE_STATE_COUNTER > 20) {
            FT_SIMULATION_THRESHOLD_REACHED = 1;
        }
    }
}
#undef FT_RACE_CONTROL_TIME
#undef FT_RACE_TRIGGER_FLAG
#undef FT_RACE_MODE
#undef FT_RACE_FRAME_COUNTER
#undef FT_RACE_TIMING_STATE
#undef FT_DISTANCE_GATE_VALUE
#undef FT_SIMULATION_THRESHOLD_REACHED
#undef FT_SIMULATION_FRAME_DELTA
#undef FT_RACE_STATE_COUNTER
#undef FT_RACE_TIMING_CARS
#define FT_GAME_PAUSED g_FtGamePaused
#define FT_ACTIVE_RACE_PARTICIPANT_INDEX g_FtActiveRaceParticipantIndex
#define FT_RACE_PARTICIPANT_BASE g_FtRaceParticipantBase

// FUNCTION: FUNWIN 0x00420E50
void UpdateActiveParticipantControls(void)
{
    FtRaceParticipantControlPartial *participants;
    int32_t control_mode;

    if (FT_GAME_PAUSED == 0) {
        participants = (FtRaceParticipantControlPartial *)(uintptr_t)
            FT_RACE_PARTICIPANT_BASE;
        control_mode =
            participants[FT_ACTIVE_RACE_PARTICIPANT_INDEX].control_mode_08;
        if (control_mode > 0) {
            UpdateActiveCarInputAndAudio();
        }
        ProcessActiveCarKeyboardControls();
    } else {
        UpdateActiveCarSimulation(0, 0, 0, 0);
    }
}
#undef FT_GAME_PAUSED
#undef FT_ACTIVE_RACE_PARTICIPANT_INDEX
#undef FT_RACE_PARTICIPANT_BASE

// GLOBAL: FUNWIN 0x00563D80
double g_FtSimulationFrameDelta;

// GLOBAL: FUNWIN 0x005285C0
int32_t g_FtActiveRaceParticipantIndex;

/* Tracking declarations are read here so the 21 existing bodies keep their context. */
#undef FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
#include "application/race_session.h"
