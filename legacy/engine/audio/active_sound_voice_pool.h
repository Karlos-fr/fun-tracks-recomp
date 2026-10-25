#ifndef FUNTRACKS_ACTIVE_SOUND_VOICE_POOL_H
#define FUNTRACKS_ACTIVE_SOUND_VOICE_POOL_H

#include "audio/audio.h"

typedef struct FtActiveSoundVoicePoolState {
    FtAddress32 active_voice_head;
    FtActiveSoundVoicePartial voices[256];
    FtAddress32 free_voice_stack[256];
    unsigned long free_voice_count;
    long output_level;
} FtActiveSoundVoicePoolState;

#endif
