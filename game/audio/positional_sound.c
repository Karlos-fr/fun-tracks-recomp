/**
 * @file positional_sound.c
 * @brief Atténuation selon la distance et son positionné (0x0043E830-0x0043EAD0).
 */
#include "game/audio/positional_sound.h"
#include "game/players/race_humans.h"
#include "game/audio/sound_runtime.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/race_session_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/world_asset_loading.h"
#include "game/data/global_data_links.h"
#include "game/simulation/active_car_sound_response.h"
#include "game/simulation/dynamic_world_object_insert.h"

/* Origine : 0x0043E830 StartPositionalSound. */
/**
 * @brief Joue un son atténué selon sa distance au point de la route ou à la voiture observée (en gardant
 *        la plus forte des deux voitures) (voir positional_sound.h).
 */
int32_t ft_sound_start_positional_sound(
    int32_t bank_index, int32_t block_index, int32_t resource_index,
    int32_t loop_count, int32_t level, int32_t playback_rate_hz, int32_t priority_bias,
    float position_x, float position_z)
{
    double delta_x;
    double delta_z;
    double attenuation;
    FtSimCar *car;
    int32_t reference_index;
    int32_t observed_index;
    int32_t listener;

    if (g_dynamic_world_object_distance_gate_value >= 120.0 &&
        ft_race_humans_finished()) {
        /* Course finie : l'auditeur est la caméra de fin de course du circuit. */
        reference_index = g_app_selected_track_index*3 + g_sim_trackside_camera_index;
        delta_x = fabs((double)position_x - g_car_sound_track_references[reference_index].x);
        delta_z = fabs((double)position_z - g_car_sound_track_references[reference_index].z);
    } else {
        observed_index = g_app_observed_car_index;
        car = &FT_CARS[observed_index];
        delta_x = fabs((double)position_x - car->position_x);
        delta_z = fabs((double)position_z - car->position_z);
    }
    if (delta_x != 0.0 || delta_z != 0.0) {
        delta_x *= 0.8;
        delta_z *= 0.8;
    }
    delta_x = delta_x*delta_x;
    delta_x += delta_z*delta_z;
    if (delta_x != 0.0) {
        attenuation = (1500.0 - sqrt(delta_x))*(1.0/1500.0);
    } else {
        attenuation = (1500.0 - delta_x)*(1.0/1500.0);
    }
    if (0.0 > attenuation) {
        attenuation = 0.0;
    }
    /* Recomp (docs/MULTIPLAYER_PLAN.md) : un auditeur de plus par joueur du poste ; le son est
     * entendu depuis le plus proche. */
    for (listener = 1; listener < ft_race_human_count() && FT_SECOND_LISTENER_SELECTOR == 0; ++listener) {
        delta_x = fabs((double)position_x - FT_CARS[listener].position_x);
        delta_z = fabs((double)position_z - FT_CARS[listener].position_z);
        if (delta_x != 0.0 || delta_z != 0.0) {
            delta_x *= 0.8;
            delta_z *= 0.8;
        }
        delta_x = delta_x*delta_x;
        delta_x += delta_z*delta_z;
        if (delta_x != 0.0) {
            delta_x = (1500.0 - sqrt(delta_x))*(1.0/1500.0);
        } else {
            delta_x = (1500.0 - delta_x)*(1.0/1500.0);
        }
        /* La seconde contribution n'est pas bornée avant cette comparaison. */
        if (attenuation < delta_x) {
            attenuation = delta_x;
        }
    }
    attenuation *= (double)level;
    FT_SOUND_REQUEST.bank_index = bank_index;
    FT_SOUND_REQUEST.block_index = block_index;
    FT_SOUND_REQUEST.resource_index = resource_index;
    FT_SOUND_REQUEST.loop_count = loop_count;
    FT_SOUND_REQUEST.volume = (int32_t)attenuation;
    FT_SOUND_REQUEST.playback_rate_hz = playback_rate_hz;
    FT_SOUND_REQUEST.priority_bias = priority_bias;
    return ft_audio_start_sound_voice(&FT_SOUND_REQUEST);
}
