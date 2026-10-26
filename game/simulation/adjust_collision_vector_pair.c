/* ft_sim_adjust_collision_vector_pair (0x0042A8D0). Original file: pool 0x00479F28
 * (0.0, the constant of its 0.0 >= rotated_x test), a third copy of 0.0 after
 * those of ft_sim_update_collision_object (0x00479EB8) and ft_sim_update_world_object_sound_voices
 * (0x00479F50): one copy per file, so it was a file of its own.
 */
#include "game/simulation/adjust_collision_vector_pair.h"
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

/* Origine : 0x0042A8D0 AdjustCollisionVectorPair. */
/* Rotate the velocity into the normal's frame, reflect its first component
 * when nonpositive, and rotate it back. The normal is left unchanged.
 *
 * Parameters: vector_pair: 48-byte normal/velocity pair of double triplets.
 * Returns: nothing.
 */
void ft_sim_adjust_collision_vector_pair(void *vector_pair)
{
    /* This local order and the reused sine/cosine preserve the original
     * x87 lifetimes under MSVC 4.2. */
    double rotated_x;
    double x;
    double y;
    double z;
    double yaw;
    double cosine;
    double sine;
    double pitch;
    double first_x;
    double first_z;
    double inverse_cosine;
    double inverse_sine;
    FtCollisionVectorPair *pair;
    double inverse_x;
    double rotated_y;
    double inverse_y;

    pair = (FtCollisionVectorPair *)vector_pair;
    x = pair->velocity.x;
    y = pair->velocity.y;
    z = pair->velocity.z;
    yaw = atan2(pair->normal.z, pair->normal.x);
    cosine = cos(-yaw);
    sine = sin(-yaw);
    pitch = atan2(pair->normal.y,
                  pair->normal.x * cosine - pair->normal.z * sine);
    first_x = x * cosine - z * sine;
    first_z = z * cosine + x * sine;
    cosine = cos(-pitch);
    sine = sin(-pitch);
    rotated_x = first_x * cosine - y * sine;
    rotated_y = y * cosine + first_x * sine;

    /* An unordered component skips reflection. */
    if (0.0 >= rotated_x) {
        rotated_x = -rotated_x;
        cosine = cos(pitch);
        sine = sin(pitch);
        inverse_x = rotated_x * cosine - rotated_y * sine;
        inverse_y = rotated_y * cosine + rotated_x * sine;
        inverse_cosine = cos(yaw);
        inverse_sine = sin(yaw);
        rotated_x = inverse_x * inverse_cosine - first_z * inverse_sine;
        first_z = first_z * inverse_cosine + inverse_x * inverse_sine;

        /* Using the original argument for X/Y preserves the split X copy
         * and the intervening x87 stores. Z can keep the read alias. */
        ((FtCollisionVectorPair *)vector_pair)->velocity.x = rotated_x;
        ((FtCollisionVectorPair *)vector_pair)->velocity.y = inverse_y;
        pair->velocity.z = first_z;
    }
}
