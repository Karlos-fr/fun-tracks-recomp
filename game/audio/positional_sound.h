/**
 * @file positional_sound.h
 * @brief Atténuation selon la distance et son positionné.
 */
#ifndef FUNTRACKS_POSITIONAL_SOUND_H
#define FUNTRACKS_POSITIONAL_SOUND_H
#include <math.h>
#include "game/world/world.h"
#include "game/data/absolute_symbols.h"
#include "game/audio/sound_runtime.h"
#include "game/audio/audio.h"
#include "game/simulation/car.h"

/** Caméra de fin de course (3 par circuit) : position et orientation. Même disposition que la
 *  déclaration de race_presentation.h, qui la lit sous d'autres noms de champs. */


#define FT_CARS ((FtSimCar *)(uintptr_t)g_car_state_base)
#define FT_SOUND_REQUEST (*(FtAudioSoundRequest *)(void *)g_audio_sound_request)
/* Le sélecteur occupe les octets 24 à 27 du bloc du nom de la région. */
#define FT_SECOND_LISTENER_SELECTOR g_race_is_single_view


/**
 * @brief Joue un son atténué selon sa distance au point de la route ou à la voiture observée (en gardant la
 *        plus forte des deux voitures).
 * @param bank_index Banque de sons.
 * @param block_index Bloc dans la banque.
 * @param resource_index Son dans le bloc.
 * @param loop_count Nombre de répétitions.
 * @param level Volume avant atténuation.
 * @param playback_rate_hz Fréquence de lecture, en hertz.
 * @param priority_bias Priorité de la voix.
 * @param position_x Abscisse de la source.
 * @param position_z Profondeur de la source.
 * @return La poignée de la voix, ou 0.
 */
int32_t ft_sound_start_positional_sound(
    int32_t bank_index, int32_t block_index, int32_t resource_index,
    int32_t loop_count, int32_t level, int32_t playback_rate_hz, int32_t priority_bias,
    float position_x, float position_z);
#endif
