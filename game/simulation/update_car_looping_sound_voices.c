/**
 * @file update_car_looping_sound_voices.c
 * @brief Sons en boucle des voitures et objets de la voiture fantôme
 * (0x004453E0, 0x00445A60), un seul fichier d'origine.
 *
 * Limite : 120,0, 0,8 et 1500,0 répétés avec update_active_car_sound_response (avant).
 */
#include "game/simulation/update_car_looping_sound_voices.h"
#include "game/players/race_humans.h"
#include "platform/ft_math.h"
#include "game/data/global_data_links.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/race_session_loading.h"
#include "game/application/render_race_hud_status.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/world_asset_loading.h"
#include "game/simulation/active_car_ghost_recording.h"
#include "game/simulation/active_car_sound_response.h"
#include "game/simulation/dynamic_world_object_insert.h"
#include "game/simulation/ghost_car_playback.h"
#include "game/ui/pause_menu_overlay.h"

/* Distance attenuation and response tables for looping car sounds.
 */


/**
 * @brief Distance au carré entre deux points, tronquée en entier ; l'appelant en prend la racine.
 * @param x Écart en x.
 * @param z Écart en z.
 * @return La distance au carré.
 */
static __inline int32_t loop_sound_squared_distance(double x, double z)
{
    x = fabs(x);
    z = fabs(z);
    return (int32_t)(x * x + z * z);
}

/**
 * @brief Règle la hauteur et le volume d'un son de moteur en boucle. Le volume vient de la table de la
 *        voiture, atténuée par la distance à l'auditeur. Bizarrerie d'origine : le volume est lu une case
 *        avant la hauteur (index response_index - 1, table à +0x71F et +0x8AF au lieu de +0x720 et +0x8B0).
 * @param handle Poignée de la voix.
 * @param pitch Hauteur.
 * @param response_index Rang dans la table du moteur.
 * @param attenuation Atténuation par la distance.
 * @param volume_table Table des volumes de la voiture.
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
/** Sons en boucle de deux voitures et, s'il y a lieu, du fantôme. */
void ft_sim_update_car_looping_sound_voices(void)
{
    FtSimCar *car;
    FtSimCar *reference;
    FtAudioVoice *voice;
    int32_t camera_index;
    int32_t listener;
    int32_t squared_distance;
    int32_t response_index;
    int32_t pitch;
    double delta_x;
    double delta_z;

    car = FT_SIM_ACTIVE_CAR;
    if (car->is_recovering_fall == 0 && car->is_recovering_crash == 0 && car->is_recovering_drowned == 0) {
        if (g_dynamic_world_object_distance_gate_value >= 120.0 &&
            ft_race_humans_finished() &&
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
        squared_distance = (int32_t)(delta_x * delta_x + delta_z * delta_z);
        if (squared_distance != 0)
            delta_z = (1500.0 - sqrt((double)squared_distance)) * 0.0006666666666666666;
        else
            delta_z = 1.0;
        if (0.0 > delta_z)
            delta_z = 0.0;
        /* Recomp (docs/MULTIPLAYER_PLAN.md) : entendu depuis le joueur du poste le plus proche. */
        for (listener = 1; listener < ft_race_human_count() && g_race_is_single_view == 0; ++listener) {
            squared_distance = loop_sound_squared_distance(
                car->position_x - FT_SIM_CAR(listener)->position_x,
                car->position_z - FT_SIM_CAR(listener)->position_z);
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
        voice = ft_audio_resolve_sound_voice_handle(car->engine_voice_handles[0]);
        if (voice != 0) voice->volume = 0;
        voice = ft_audio_resolve_sound_voice_handle(FT_SIM_ACTIVE_CAR->engine_voice_handles[1]);
        if (voice != 0) voice->volume = 0;
    }
    if (g_race_is_ghost_car_enabled != 1 || g_race_game_mode != 2)
        return;
    car = FT_SIM_ACTIVE_CAR;
    if (car->is_recovering_fall == 0 && car->is_recovering_crash == 0 && car->is_recovering_drowned == 0) {
        if (g_dynamic_world_object_distance_gate_value >= 120.0 &&
            ft_race_humans_finished()) {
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
        for (listener = 1; listener < ft_race_human_count(); ++listener) {
            squared_distance = loop_sound_squared_distance(
                (double)FT_SIM_GHOST_OBJECTS[0].position_x -
                    FT_SIM_CAR(listener)->position_x,
                (double)FT_SIM_GHOST_OBJECTS[0].position_z -
                    FT_SIM_CAR(listener)->position_z);
            if (squared_distance != 0)
                delta_x = (1500.0 - sqrt((double)squared_distance)) * 0.0006666666666666666;
            else
                delta_x = (1500 - squared_distance) / 1500;
            if (!(delta_z >= delta_x)) delta_z = delta_x;
        }
        voice = ft_audio_resolve_sound_voice_handle(g_race_ghost_car_sound_handle);
        if (voice != 0) voice->volume = (int32_t)(delta_z * 35000.0);
    } else {
        voice = ft_audio_resolve_sound_voice_handle(g_race_ghost_car_sound_handle);
        if (voice != 0) voice->volume = 0;
        /* L'original fait bien les deux recherches de poignée. */
        voice = ft_audio_resolve_sound_voice_handle(g_race_ghost_car_sound_handle);
        if (voice != 0) voice->volume = 0;
    }
}



/**
 * @brief Teinte chaque face d'un maillage de roue (pas de 2 080 octets entre les roues).
 * @param slot Maillage de roue.
 * @param shade Teinte.
 * @param word_offset Mot de la teinte dans chaque face.
 */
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
/** Applique une image du fantôme à sa caisse et à ses quatre roues. */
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
    pulse = ft_sin(pulse);
    pulse = pulse * 3.0;
    body_shade = (int32_t)pulse + FT_GHOST_CAR_PLAYBACK_GHOST_SHADE_BASE;
    /* L'en-tête du maillage de la caisse (nombres de sommets et de faces) précède ses teintes. */
    body_mesh = (FtGhostMeshHeader *)&FT_GHOST_CAR_PLAYBACK_BODY_VERTEX_COUNT;
    shade_offset = 0;
    while (shade_offset < body_mesh->polygon_count * FT_GHOST_CAR_PLAYBACK_GHOST_SHADE_FIELD_STRIDE) {
        ((int32_t *)FT_GHOST_CAR_PLAYBACK_GHOST_BODY_SHADE)[body_mesh->vertex_count * 3 + shade_offset] = body_shade;
        shade_offset += FT_GHOST_CAR_PLAYBACK_GHOST_SHADE_FIELD_STRIDE;
    }

    pulse = FT_GHOST_CAR_PLAYBACK_GHOST_TIME + 9.0;
    pulse = pulse * 0.3333333333333333;
    pulse = ft_sin(pulse);
    pulse = pulse * 3.0;
    wheel_shade = (int32_t)pulse + FT_GHOST_CAR_PLAYBACK_GHOST_SHADE_BASE;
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
