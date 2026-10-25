#ifndef FUNTRACKS_POSITIONAL_SOUND_H
#define FUNTRACKS_POSITIONAL_SOUND_H
/*
 * Distance attenuation and shared positional sound request.
 * Probable original compilation unit: 0x0043E830-0x0043EAD0.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include <math.h>
#include "reconstruction/absolute_symbols.h"
#include "audio/audio.h"
#include "simulation/car.h"

/** Caméra de fin de course (3 par circuit) : position et orientation. Même disposition que la
 *  déclaration de race_presentation.h, qui la lit sous d'autres noms de champs. */
typedef struct FtCarSoundReferencePartial {
    float x;          /**< +0x00, unités du monde. */
    float y;          /**< +0x04, hauteur. */
    float z;          /**< +0x08. */
    float pitch_rad;  /**< +0x0C. */
    float yaw_rad;    /**< +0x10. */
} FtCarSoundReferencePartial;

extern double g_dynamic_world_object_distance_gate_value;
extern long g_FtRaceModeByOffset55306C;
extern long g_app_selected_track_index;
extern long g_car_sound_reference_variant;
extern long g_app_observed_car_index;
extern char g_track_region_name[128];
extern FtCarSoundReferencePartial g_car_sound_track_references[21];
extern unsigned char g_FtObservedAbsoluteData_005532D0[28];
extern long ft_audio_start_sound_voice(const FtAudioSoundRequest *request);

#define FT_CARS ((FtCarStatePartial *)(uintptr_t)g_car_state_base)
#define FT_SOUND_REQUEST (*(FtAudioSoundRequest *)(void *)g_FtObservedAbsoluteData_005532D0)
/* The selector occupies bytes24..27 of the existing region-name block. */
#define FT_SECOND_LISTENER_SELECTOR (*(long *)(void *)(g_track_region_name + 24))


long ft_sound_start_positional_sound(
    long bank_index, long block_index, long resource_index,
    long loop_count, long level, long playback_rate_hz, long priority_bias,
    float position_x, float position_z);
#endif
