/**
 * @file active_sound_voice_pool.h
 * @brief Voix de son actives : liste, réserve et pile des voix libres.
 */
#ifndef FUNTRACKS_ACTIVE_SOUND_VOICE_POOL_H
#define FUNTRACKS_ACTIVE_SOUND_VOICE_POOL_H

#include "game/audio/audio.h"

typedef struct FtActiveSoundVoicePoolState {
    FtAudioVoice *active_voice_head;
    FtAudioVoice voices[256];
    FtAudioVoice *free_voice_stack[256];
    uint32_t free_voice_count;
    int32_t output_level;
} FtActiveSoundVoicePoolState;

#endif
