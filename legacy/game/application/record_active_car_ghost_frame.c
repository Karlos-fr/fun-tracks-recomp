#define FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
/* ft_app_record_active_car_ghost_frame (0x00445D30). Separate original file between
 * car_simulation_runtime (0x004414B0-0x00445D2F) and race_render_runtime
 * (0x00445F40); pool 0x0047AD38-0x0047AD4F.
 */
#include "application/record_active_car_ghost_frame.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* Tracking declarations are read here so the 21 existing bodies keep their context. */
#undef FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
#include "application/race_session.h"

/* Lectures distinctes observees dans les branches et le calcul d etat ASM. */
#define FT_GHOST_CAR_RELOAD \
    ((FtGhostRecordingCarPartial *)(uintptr_t)(*(FtAddress32 *)&g_car_state_base))
#define FT_GHOST_FRAME_TIME g_ghost_frame_time
#define FT_RACE_PARTICIPANT_COUNT g_FtRaceParticipantCountByOffset5287F8
#define FT_GHOST_FRAME_CURSOR (*(long *)(g_track_region_name + 0x14))
#define FT_GHOST_BUFFER_FULL g_ghost_recording_buffer_full
#define FT_GHOST_FRAMES ((FtGhostCarFrame *)(uintptr_t)g_ghost_frame_buffer)
#define FT_GHOST_CAR ((FtGhostRecordingCarPartial *)(uintptr_t)g_car_state_base)
#define FT_SIMULATION_THRESHOLD_REACHED g_app_simulation_threshold_reached

/* Origine : 0x00445D30 RecordActiveCarGhostFrame. */
void ft_app_record_active_car_ghost_frame(void)
{
    int32_t absolute_state;
    int32_t participant_quarter;
    int32_t simulation_threshold;
    int32_t state_product;
    int32_t state_value;

    simulation_threshold = FT_SIMULATION_THRESHOLD_REACHED;
    if (simulation_threshold == 1) {
        return;
    }
    if (FT_GHOST_FRAME_TIME < 0.0) {
        return;
    }

    FT_GHOST_FRAMES[FT_GHOST_FRAME_CURSOR].position_00 =
        (int16_t)(FT_GHOST_CAR[0].position_00 - 25600.0);
    FT_GHOST_FRAMES[FT_GHOST_FRAME_CURSOR].position_02 =
        (int16_t)(FT_GHOST_CAR[0].state_flag_354 == 0 ?
            FT_GHOST_CAR[0].position_08 :
            FT_GHOST_CAR[0].position_08 + 5000.0);
    FT_GHOST_FRAMES[FT_GHOST_FRAME_CURSOR].position_04 =
        (int16_t)(FT_GHOST_CAR[0].position_10 - 25600.0);
    FT_GHOST_FRAMES[FT_GHOST_FRAME_CURSOR].angle_06 =
        (int16_t)(ft_math_wrap_radians(FT_GHOST_CAR[0].angle_108) *
            1024.0);
    FT_GHOST_FRAMES[FT_GHOST_FRAME_CURSOR].angle_08 =
        (int16_t)(ft_math_wrap_radians(FT_GHOST_CAR[0].angle_f8) *
            1024.0);
    FT_GHOST_FRAMES[FT_GHOST_FRAME_CURSOR].angle_0a =
        (int16_t)(ft_math_wrap_radians(FT_GHOST_CAR[0].angle_110) *
            1024.0);

    state_product = FT_GHOST_CAR[0].state_374;
    state_product *= FT_RACE_PARTICIPANT_COUNT + 10;
    absolute_state = abs(FT_GHOST_CAR_RELOAD[0].state_364);
    state_value = absolute_state + state_product;
    participant_quarter = FT_RACE_PARTICIPANT_COUNT / 4;
    if (participant_quarter <= absolute_state) {
        if (FT_GHOST_CAR_RELOAD[0].state_flag_378 == 0) {
            state_value = state_product;
        }
    }
    FT_GHOST_FRAMES[FT_GHOST_FRAME_CURSOR].state_0c =
        (int16_t)state_value;

    ++FT_GHOST_FRAME_CURSOR;
    if (FT_GHOST_FRAME_CURSOR >= FT_GHOST_FRAME_COUNT) {
        FT_GHOST_FRAME_CURSOR = 0;
        FT_GHOST_BUFFER_FULL = 1;
    }
}
#undef FT_GHOST_CAR_RELOAD
