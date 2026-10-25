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

typedef struct FtCarSoundReferencePartial {
    float position_00;
    float field_04;
    float position_08;
    float field_0c;
    float field_10;
} FtCarSoundReferencePartial;

extern double g_FtDynamicWorldObjectDistanceGateValue;
extern long g_FtRaceModeByOffset55306C;
extern long g_FtSelectedTrackIndex;
extern long g_FtCarSoundReferenceVariant;
extern long g_FtObservedCarIndex;
extern char g_FtTrackRegionName[128];
extern FtCarSoundReferencePartial g_FtCarSoundTrackReferences[21];
extern unsigned char g_FtObservedAbsoluteData_005532D0[28];
extern long ft_audio_start_sound_voice(const FtSoundRequestPartial *request);

#define FT_CARS ((FtCarStatePartial *)(uintptr_t)g_FtCarStateBase)
#define FT_SOUND_REQUEST (*(FtSoundRequestPartial *)(void *)g_FtObservedAbsoluteData_005532D0)
/* The selector occupies bytes24..27 of the existing region-name block. */
#define FT_SECOND_LISTENER_SELECTOR (*(long *)(void *)(g_FtTrackRegionName + 24))


long ft_sound_start_positional_sound(
    long lookup_key_00, long lookup_key_04, long lookup_key_08,
    long field_0c, long level, long field_14, long field_18,
    float position_x, float position_z);
#endif
