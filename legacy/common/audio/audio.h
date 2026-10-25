#ifndef FUNTRACKS_AUDIO_H
#define FUNTRACKS_AUDIO_H

#include "base_types.h"

/* Configuration consumed by ft_audio_initialize_sound_system (0x004578D0). */
typedef struct FtSoundInitializationConfigPartial {
    uint32_t field_00;
    uint32_t field_04;
    uint16_t field_08;
    uint16_t unknown_0a;
} FtSoundInitializationConfigPartial;

/*
 * Request block consumed by ft_audio_start_sound_voice (0x00457AE0).
 *
 * ft_sound_start_positional_sound (0x0043E830) fills offsets 0x00..0x18 in the global
 * request block at 0x005532D0 after applying distance attenuation to field_10.
 * Offset 0x1C is consumed by ft_audio_start_sound_voice but is not written by that helper,
 * so it intentionally remains semantically unknown.
 */
typedef struct FtSoundRequestPartial {
    uint32_t lookup_key_00;          /* +0x00 */
    uint32_t lookup_key_04;          /* +0x04 */
    uint32_t lookup_key_08;          /* +0x08 */
    uint32_t field_0c;               /* +0x0C -> active voice +0x14 */
    uint32_t attenuated_field_10;    /* +0x10 -> active voice +0x0C */
    uint32_t field_14;               /* +0x14 -> voice +0x10 or resource default */
    uint32_t field_18;               /* +0x18 -> active voice +0x18 */
    uint32_t field_1c;               /* +0x1C -> active voice +0x1C */
} FtSoundRequestPartial;

/*
 * Active voice record allocated by ft_audio_start_sound_voice from the free-list at
 * 0x005C7C74.  The function links records through +0x20 and uses a record size
 * of 0x24 when deriving the returned index/generation handle.
 */
typedef struct FtActiveSoundVoicePartial {
    FtAddress32 resource_00;         /* +0x00 */
    uint32_t field_04;               /* +0x04, cleared on allocation */
    uint32_t field_08;               /* +0x08, cleared on allocation */
    uint32_t field_0c;               /* +0x0C */
    uint32_t field_10;               /* +0x10, capped at 0x27100 */
    uint32_t field_14;               /* +0x14 */
    uint32_t field_18;               /* +0x18 */
    uint32_t field_1c;               /* +0x1C */
    FtAddress32 next_20;             /* +0x20, active-list link */
} FtActiveSoundVoicePartial;


#endif /* FUNTRACKS_AUDIO_H */
