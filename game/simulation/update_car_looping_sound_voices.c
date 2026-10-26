/*
 * ft_sim_update_car_looping_sound_voices, ft_sim_update_ghost_car_objects: one original source file
 * (0x004453E0, 0x00445A60).
 * Boundary with the previous file (update_active_car_sound_response): 120.0 at
 * 0x0047ACC0 and 0x0047AC88; 0.8 at 0x0047ACD0 and 0x0047AC90; 1500.0 at 0x0047ACD8 and
 * 0x0047AC98.
 * No duplicated constant between ft_sim_update_car_looping_sound_voices and ft_sim_update_ghost_car_objects:
 * kept together. Routines of other units follow (0x00445D30...).
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "game/simulation/update_car_looping_sound_voices.h"
#include "game/data/global_data_links.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/race_session_loading.h"
#include "game/application/render_race_hud_status.h"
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

/* update car looping sound voices */
/* Distance attenuation and response tables for looping car sounds.
 */


/* The shared secondary-distance calculation keeps both magnitudes on x87.
 * The result is truncated to long before the caller takes its square root.
 * This is a reconstruction helper, not an identified original routine. */
static __inline int32_t loop_sound_squared_distance(double x, double z)
{
    x = fabs(x);
    z = fabs(z);
    return (int32_t)(x * x + z * z);
}

/*
 * Règle la hauteur et le volume d'un son de moteur en boucle. Le volume vient de la table de la
 * voiture, atténuée par la distance à l'auditeur.
 * Bizarrerie d'origine : le volume est lu une case avant la hauteur (index response_index - 1,
 * table à +0x71F et +0x8AF au lieu de +0x720 et +0x8B0).
 */
static __inline void update_engine_voice(int32_t handle, int32_t pitch, int32_t response_index,
                                         double attenuation, const signed char *volume_table)
{
    FtAudioVoice *voice = ft_audio_resolve_sound_voice_handle(handle);
    if (voice != 0) {
        voice->playback_rate_hz = pitch;
        voice->volume = (int32_t)(volume_table[response_index - 1] * attenuation * 650.0);
    }
}

/* Origine : 0x004453E0 UpdateCarLoopingSoundVoices. */
/* Updates two car voices and an optional ghost voice.
 * Parameters: none. Returns: nothing.
 */
void ft_sim_update_car_looping_sound_voices(void)
{
    FtSimCar *car;
    FtSimCar *reference;
    unsigned char *voice;
    int32_t camera_index;
    int32_t squared_distance;
    int32_t response_index;
    int32_t pitch;
    double delta_x;
    double delta_z;

    /* Each mode path reloads the car base; the two cars in mode 1 share
     * that snapshot, while the final 0x604 test reads a fresh base. */
    car = FT_SIM_ACTIVE_CAR;
    if (car->is_recovering_fall == 0 && car->is_recovering_crash == 0 && car->is_recovering_drowned == 0) {
        if (g_dynamic_world_object_distance_gate_value >= 120.0 &&
            ((g_race_is_two_players == 0 && (reference = FT_SIM_CAR(0))->has_finished == 1) ||
             (g_race_is_two_players == 1 && (reference = FT_SIM_CAR(0))->has_finished == 1 && reference[1].has_finished == 1)) &&
            g_sim_trackside_camera_index != 3 && FT_SIM_CAR(0)->is_qualified != 1) {
            camera_index = g_app_selected_track_index * 3 + g_sim_trackside_camera_index;
            delta_x = fabs(car->position_x - g_car_sound_track_references[camera_index].x);
            delta_z = fabs(car->position_z - g_car_sound_track_references[camera_index].z);
        } else {
            reference = FT_SIM_CAR(g_app_observed_car_index);
            delta_x = fabs(car->position_x - reference->position_x);
            delta_z = fabs(car->position_z - reference->position_z);
        }
        if (delta_x != 0.0 || delta_z != 0.0) {
            delta_x *= 0.8;
            delta_z *= 0.8;
        }
        /* Once the squared distance is consumed, delta_z retains the gain.
         * Reusing this finished magnitude preserves the two-slot x87 frame. */
        squared_distance = (int32_t)(delta_x * delta_x + delta_z * delta_z);
        if (squared_distance != 0)
            delta_z = (1500.0 - sqrt((double)squared_distance)) * 0.0006666666666666666;
        else
            delta_z = 1.0;
        if (0.0 > delta_z)
            delta_z = 0.0;
        if (g_race_is_two_players == 1 && g_race_is_single_view == 0) {
            squared_distance = loop_sound_squared_distance(
                car->position_x - FT_SIM_CAR(1)->position_x,
                car->position_z - FT_SIM_CAR(1)->position_z);
            if (squared_distance != 0)
                delta_x = (1500.0 - sqrt((double)squared_distance)) * 0.0006666666666666666;
            else
                delta_x = (1500 - squared_distance) / 1500;
            if (!(delta_z >= delta_x))
                delta_z = delta_x;
        }
        response_index = (int32_t)car->engine_rpm_percent * 2;
        if (response_index > 199) response_index = 199;
        if (response_index < 1) response_index = 1;
        pitch = FT_SIM_ACTIVE_CAR->engine_pitch_table_a[response_index] * 600 + 20000;
        update_engine_voice(car->engine_voice_handles[0], pitch, response_index, delta_z,
            FT_SIM_ACTIVE_CAR->engine_volume_table_a);
            pitch = FT_SIM_ACTIVE_CAR->engine_pitch_table_b[response_index] * 600 + 20000;
        update_engine_voice(FT_SIM_ACTIVE_CAR->engine_voice_handles[1], pitch,
            response_index, delta_z, FT_SIM_ACTIVE_CAR->engine_volume_table_b);
    } else {
        voice = (unsigned char *)ft_audio_resolve_sound_voice_handle(car->engine_voice_handles[0]);
        if (voice != 0) *(int32_t *)(voice + 12) = 0;
        voice = (unsigned char *)ft_audio_resolve_sound_voice_handle(FT_SIM_ACTIVE_CAR->engine_voice_handles[1]);
        if (voice != 0) *(int32_t *)(voice + 12) = 0;
    }
    if (g_race_is_ghost_car_enabled != 1 || g_race_game_mode != 2)
        return;
    car = FT_SIM_ACTIVE_CAR;
    if (car->is_recovering_fall == 0 && car->is_recovering_crash == 0 && car->is_recovering_drowned == 0) {
        if (g_dynamic_world_object_distance_gate_value >= 120.0 &&
            ((g_race_is_two_players == 0 && (reference = FT_SIM_CAR(0))->has_finished == 1) ||
             (g_race_is_two_players == 1 && (reference = FT_SIM_CAR(0))->has_finished == 1 && reference[1].has_finished == 1))) {
            camera_index = g_app_selected_track_index * 3 + g_sim_trackside_camera_index;
            delta_x = fabs((double)FT_SIM_GHOST_OBJECTS[0].position_x - g_car_sound_track_references[camera_index].x);
            delta_z = fabs((double)FT_SIM_GHOST_OBJECTS[0].position_z - g_car_sound_track_references[camera_index].z);
        } else {
            reference = FT_SIM_CAR(g_app_observed_car_index);
            delta_x = fabs((double)FT_SIM_GHOST_OBJECTS[0].position_x - reference->position_x);
            delta_z = fabs((double)FT_SIM_GHOST_OBJECTS[0].position_z - reference->position_z);
        }
        squared_distance = (int32_t)(delta_x * delta_x + delta_z * delta_z);
        if (squared_distance != 0)
            delta_z = (1500.0 - sqrt((double)squared_distance)) * 0.0006666666666666666;
        else
            delta_z = 1.0;
        if (0.0 > delta_z) delta_z = 0.0;
        if (g_race_is_two_players == 1) {
            squared_distance = loop_sound_squared_distance(
                (double)FT_SIM_GHOST_OBJECTS[0].position_x -
                    FT_SIM_CAR(1)->position_x,
                (double)FT_SIM_GHOST_OBJECTS[0].position_z -
                    FT_SIM_CAR(1)->position_z);
            if (squared_distance != 0)
                delta_x = (1500.0 - sqrt((double)squared_distance)) * 0.0006666666666666666;
            else
                delta_x = (1500 - squared_distance) / 1500;
            if (!(delta_z >= delta_x)) delta_z = delta_x;
        }
        voice = (unsigned char *)ft_audio_resolve_sound_voice_handle(g_race_ghost_car_sound_handle);
        if (voice != 0) *(int32_t *)(voice + 12) = (int32_t)(delta_z * 35000.0);
    } else {
        voice = (unsigned char *)ft_audio_resolve_sound_voice_handle(g_race_ghost_car_sound_handle);
        if (voice != 0) *(int32_t *)(voice + 12) = 0;
        /* Both independent handle lookups are present in the original. */
        voice = (unsigned char *)ft_audio_resolve_sound_voice_handle(g_race_ghost_car_sound_handle);
        if (voice != 0) *(int32_t *)(voice + 12) = 0;
    }
}

/* ghost car playback */


/* Shade each polygon field of one wheel mesh. The destination offset is
 * measured in longs; the historical wheel shade stride is 2080 bytes. */
static __inline void shade_ghost_wheel_mesh(FtWorldMesh **slot, int32_t shade, int32_t word_offset)
{
    int32_t shade_offset;
    FtGhostMeshHeader *mesh;

    mesh = (FtGhostMeshHeader *)*slot;
    shade_offset = 0;
    while (shade_offset < mesh->polygon_count * 5) {
        ((int32_t *)FT_GHOST_CAR_PLAYBACK_GHOST_WHEEL_SHADE)[
            mesh->vertex_count * 3 +
            shade_offset + word_offset] = shade;
        shade_offset += 5;
    }
}

/* Origine : 0x00445A60 UpdateGhostCarObjects. */
/* Apply a captured ghost frame to body and four wheel spatial objects.
 * Parameters: none. Returns: nothing.
 * Preserve transformed values across calls and reload the shared object base
 * before each store. Mesh count/base loads remain inside the shade loops. */
void ft_sim_update_ghost_car_objects(void)
{
    FtAnimatedObjectTransform *objects;
    FtGhostCarFrame *frame;
    double position_x;
    double position_y;
    double position_z;
    double angle_x;
    double angle_y;
    double angle_z;
    int32_t body_shade;
    FtGhostMeshHeader *body_mesh;
    int32_t wheel_shade;
    int32_t shade_offset;
    int32_t wheel_index;
    int32_t simulation_threshold;
    double pulse;
    double angle_conversion;
    int32_t position_x_integer;
    int32_t position_y_integer;
    int32_t position_z_integer;
    int32_t angle_x_integer;
    int32_t angle_y_integer;
    int32_t angle_z_integer;

    simulation_threshold = FT_GHOST_CAR_PLAYBACK_SIMULATION_THRESHOLD_REACHED;
    if (simulation_threshold == 1) {
        return;
    }

    frame = &FT_GHOST_CAR_PLAYBACK_GHOST_FRAMES[FT_GHOST_CAR_PLAYBACK_GHOST_FRAME_CURSOR];
    position_x = (double)((int32_t)frame->position_x + FT_GHOST_CAR_PLAYBACK_GHOST_POSITION_BIAS);
    position_y = (double)frame->position_y;
    position_z = (double)((int32_t)frame->position_z + FT_GHOST_CAR_PLAYBACK_GHOST_POSITION_BIAS);
    angle_x = (double)frame->angle_x * 0.0009765625;
    angle_z = (double)frame->angle_z * 0.0009765625;
    angle_y = (double)frame->angle_y * 0.0009765625;

    pulse = FT_GHOST_CAR_PLAYBACK_GHOST_TIME * 0.3333333333333333;
    pulse = sin(pulse);
    pulse = pulse * 3.0;
    body_shade = (int32_t)pulse + FT_GHOST_CAR_PLAYBACK_GHOST_SHADE_BASE;
    /* The body mesh header (vertex and polygon counts) precedes its shade
     * fields; both counts are read again after each store into the mesh. */
    body_mesh = (FtGhostMeshHeader *)&FT_GHOST_CAR_PLAYBACK_BODY_VERTEX_COUNT;
    shade_offset = 0;
    while (shade_offset < body_mesh->polygon_count * FT_GHOST_CAR_PLAYBACK_GHOST_SHADE_FIELD_STRIDE) {
        ((int32_t *)FT_GHOST_CAR_PLAYBACK_GHOST_BODY_SHADE)[body_mesh->vertex_count * 3 + shade_offset] = body_shade;
        shade_offset += FT_GHOST_CAR_PLAYBACK_GHOST_SHADE_FIELD_STRIDE;
    }

    pulse = FT_GHOST_CAR_PLAYBACK_GHOST_TIME + 9.0;
    pulse = pulse * 0.3333333333333333;
    pulse = sin(pulse);
    pulse = pulse * 3.0;
    wheel_shade = (int32_t)pulse + FT_GHOST_CAR_PLAYBACK_GHOST_SHADE_BASE;
    /* Index the mesh table directly: MSVC strength-reduces it into the
     * original table cursor (EDX) beside the shade offset (EDI). */
    wheel_index = 0;
    do {
        shade_ghost_wheel_mesh(&FT_GHOST_CAR_PLAYBACK_GHOST_WHEEL_MESH_TABLE[FT_GHOST_CAR_PLAYBACK_PLAYBACK_CAR_INDEX * 4 + wheel_index], wheel_shade, wheel_index * 520);
        ++wheel_index;
    } while (wheel_index < FT_GHOST_CAR_PLAYBACK_GHOST_WHEEL_COUNT);

    position_x_integer = (int32_t)position_x;
    FT_SIM_GHOST_OBJECTS[0].position_x = position_x_integer;
    position_y_integer = (int32_t)position_y;
    FT_SIM_GHOST_OBJECTS[0].position_y = position_y_integer;
    position_z_integer = (int32_t)position_z;
    FT_SIM_GHOST_OBJECTS[0].position_z = position_z_integer;
    angle_conversion = angle_x * 57.295779513082195;
    angle_conversion = angle_conversion * 10.0;
    angle_x_integer = (int32_t)angle_conversion;
    FT_SIM_GHOST_OBJECTS[0].angle_x = angle_x_integer;
    angle_conversion = angle_y * 57.295779513082195;
    angle_conversion = angle_conversion * 10.0;
    angle_y_integer = (int32_t)angle_conversion;
    FT_SIM_GHOST_OBJECTS[0].angle_y = angle_y_integer;
    angle_conversion = angle_z * 57.295779513082195;
    angle_conversion = angle_conversion * 10.0;
    angle_z_integer = (int32_t)angle_conversion;
    FT_SIM_GHOST_OBJECTS[0].angle_z = angle_z_integer;

    objects = FT_SIM_GHOST_OBJECTS;
    if (objects->movement_mode == 0) {
        ft_scene_insert_world_spatial_object(objects);
    } else {
        objects = FT_SIM_GHOST_OBJECTS;
        if (ft_scene_move_world_object(objects) != 0) {
            ft_diag_debug_log(FT_GHOST_CAR_PLAYBACK_GHOST_BODY_ERROR);
        }
    }

    /* Copy captured converted values, rather than body fields after calls. */
    wheel_index = 1;
    do {
        FT_SIM_GHOST_OBJECTS[wheel_index].position_x = position_x_integer;
        FT_SIM_GHOST_OBJECTS[wheel_index].position_y = position_y_integer;
        FT_SIM_GHOST_OBJECTS[wheel_index].position_z = position_z_integer;
        FT_SIM_GHOST_OBJECTS[wheel_index].angle_x = angle_x_integer;
        FT_SIM_GHOST_OBJECTS[wheel_index].angle_y = angle_y_integer;
        FT_SIM_GHOST_OBJECTS[wheel_index].angle_z = angle_z_integer;
        objects = &FT_SIM_GHOST_OBJECTS[wheel_index];
        if (objects->movement_mode == 0) {
            ft_scene_insert_world_spatial_object(objects);
        } else if (ft_scene_move_world_object(objects) != 0) {
            ft_diag_debug_log(FT_GHOST_CAR_PLAYBACK_GHOST_WHEEL_ERROR);
        }
        ++wheel_index;
    } while (wheel_index < FT_GHOST_CAR_PLAYBACK_GHOST_OBJECT_COUNT);
}
