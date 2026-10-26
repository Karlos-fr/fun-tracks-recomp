/**
 * @file audio.h
 * @brief Structures partagées du son : réglages du système, demande de lecture, voix active.
 */
#ifndef FUNTRACKS_AUDIO_H
#define FUNTRACKS_AUDIO_H

#include <stddef.h>
#include "base_types.h"

/** Volume maximal d'une voix ou d'une demande (1.0 en virgule fixe 16.16). */
#define FT_AUDIO_FULL_VOLUME 65536

/** Réglages passés à ft_audio_initialize_sound_system (0x004578D0) : 12 octets. */
typedef struct FtAudioSystemConfig {
    uint32_t output_lead_frame_count; /**< +0x00, avance de l'écriture sur la lecture du tampon
                                           de sortie, en périodes du mélangeur (5 aux menus, 10
                                           en course). */
    uint32_t unread_setting;  /**< +0x04, 100 aux menus comme en course ; recopié dans deux
                                   globales que rien ne lit. */
    uint16_t mixed_voice_count; /**< +0x08, voix réellement mélangées, les plus fortes après tri
                                     (2 à 256 ; 2 aux menus, 6 en course) ; les autres avancent
                                     sans être entendues. */
    uint16_t reserved;        /**< +0x0A, jamais lu ni écrit. */
} FtAudioSystemConfig;

/**
 * Demande de lecture d'un son, lue par ft_audio_start_sound_voice (0x00457AE0) : 32 octets.
 * ft_sound_start_positional_sound (0x0043E830) remplit les champs +0x00 à +0x18 de la demande
 * partagée de la course, après avoir atténué le volume selon la distance.
 */
typedef struct FtAudioSoundRequest {
    uint32_t bank_index;      /**< +0x00, banque de sons. */
    uint32_t block_index;     /**< +0x04, bloc dans la banque. */
    uint32_t resource_index;  /**< +0x08, son dans le bloc. */
    uint32_t loop_count;      /**< +0x0C, répétitions de la boucle de l'échantillon ; -1 sans fin. */
    uint32_t volume;          /**< +0x10, 0 à FT_AUDIO_FULL_VOLUME. */
    uint32_t playback_rate_hz; /**< +0x14, fréquence de lecture ; 0 : celle de la ressource. */
    uint32_t priority_bias;   /**< +0x18, biais du tri des voix (voir FtAudioVoice) ; 0 partout. */
    uint32_t is_kept_when_finished; /**< +0x1C, 1 : la voix reste allouée à la fin du son ; 0 partout. */
} FtAudioSoundRequest;

/**
 * Voix active : 36 octets, prise par ft_audio_start_sound_voice dans la réserve de 256 voix
 * (0x005C7C74). Son descripteur rendu au jeu vaut (rang << 16) + génération de la voix.
 */
typedef struct FtAudioVoice {
    const struct FtSoundSampleBuffer *resource; /**< +0x00, ressource jouée (échantillon et boucle). */
    uint32_t sample_position;  /**< +0x04, position dans l'échantillon, en octets. */
    uint32_t sample_position_fraction; /**< +0x08, partie fractionnaire de la position. */
    uint32_t volume;           /**< +0x0C, 0 à FT_AUDIO_FULL_VOLUME (borné à 0xFFFF au mélange). */
    uint32_t playback_rate_hz; /**< +0x10, borné à 160 000 ; 0 : son terminé ou arrêté. */
    uint32_t loops_left;       /**< +0x14, répétitions de la boucle restantes. */
    uint32_t priority_bias;    /**< +0x18, le tri multiplie l'intensité de la voix par
                                    (priority_bias + 128). */
    uint32_t is_kept_when_finished; /**< +0x1C, 1 : non rendue à la réserve quand elle s'arrête. */
    struct FtAudioVoice *next; /**< +0x20, voix active suivante. */
} FtAudioVoice;

/* Dispositions d'origine : vérifiées à la compilation. */
typedef char FtAudioSystemConfigSizeCheck[sizeof(FtAudioSystemConfig) == 12 ? 1 : -1];
typedef char FtAudioSoundRequestSizeCheck[sizeof(FtAudioSoundRequest) == 32 ? 1 : -1];
#if UINTPTR_MAX == 0xFFFFFFFFu
typedef char FtAudioVoiceSizeCheck[sizeof(FtAudioVoice) == 36 ? 1 : -1];
typedef char FtAudioVoiceNextOffsetCheck[offsetof(FtAudioVoice, next) == 0x20 ? 1 : -1];
#endif

#endif /* FUNTRACKS_AUDIO_H */
