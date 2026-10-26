#ifndef FUNTRACKS_ACTIVE_SOUND_VOICE_POOL_H
#define FUNTRACKS_ACTIVE_SOUND_VOICE_POOL_H

#include "audio/audio.h"

typedef struct FtActiveSoundVoicePoolState {
    FtAddress32 active_voice_head;
    FtAudioVoice voices[256];
    FtAddress32 free_voice_stack[256];
    uint32_t free_voice_count;
    int32_t output_level;
} FtActiveSoundVoicePoolState;

#endif
