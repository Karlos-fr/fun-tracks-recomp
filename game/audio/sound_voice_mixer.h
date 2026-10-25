/**
 * @file sound_voice_mixer.h
 * @brief Mélange d'une voix (un son 8 bits joué à une fréquence donnée) dans le tampon de mixage.
 *
 * Origine : FUN_WIN.EXE 0x00469018 (noyau assembleur de mélange d'une voix, appelé par
 * MixSoundVoiceSamples 0x00465F00). Le son est lu échantillon par échantillon à un pas en virgule
 * fixe 32.32 (fréquence du son / fréquence de sortie) ; chaque échantillon passe par une ligne de
 * la table de volume (256 valeurs 16 bits par ligne, ligne choisie par le volume de la voix et le
 * niveau général) et s'ajoute au tampon de mixage 16 bits. Les boucles du son sont rejouées tant
 * qu'il en reste.
 */
#ifndef FT_SOUND_VOICE_MIXER_H
#define FT_SOUND_VOICE_MIXER_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Son joué : échantillons 8 bits non signés et boucle. */
typedef struct FtAudioSampleInfo {
    const uint8_t *samples; /**< Premier échantillon. */
    int32_t sample_count;   /**< Nombre d'échantillons (fin du son sans boucle). */
    int32_t loop_start;     /**< Premier échantillon de la boucle. */
    int32_t loop_length;    /**< Longueur de la boucle, en échantillons. */
} FtAudioSampleInfo;

/** État d'une voix, lu et mis à jour par le mélange. */
typedef struct FtAudioVoiceState {
    uint32_t position;          /**< Échantillon courant (partie entière de la position). */
    uint32_t position_fraction; /**< Partie fractionnaire de la position (32 bits). */
    uint32_t volume;            /**< Volume de la voix (borné à 0xFFFF au mélange). */
    uint32_t playback_rate_hz;  /**< Fréquence du son ; mise à 0 quand le son se termine. */
    uint32_t loops_left;        /**< Répétitions de la boucle restantes. */
} FtAudioVoiceState;

/** Réglages du mélangeur. */
typedef struct FtAudioMixerTable {
    const int16_t *scale_table;  /**< Table de volume, alignée sur 512 octets : lignes de 256 valeurs. */
    uint32_t output_sample_rate; /**< Fréquence de sortie, en hertz. */
    uint32_t output_level;       /**< Niveau général, multiplié par le volume de la voix. */
} FtAudioMixerTable;

/**
 * @brief Ajoute une voix au tampon de mixage.
 * @param voice État de la voix : position avancée, fréquence mise à 0 si le son se termine,
 *        boucles décomptées.
 * @param sample Son joué.
 * @param mix Tampon de mixage, une valeur 16 bits par image de sortie.
 * @param frame_count Nombre d'images de sortie à mélanger.
 * @param mixer Table de volume et réglages.
 * @note La fréquence du son doit être comprise entre 1/16 et 16 fois la fréquence de sortie :
 * au-delà, la division du noyau d'origine débordait (exception du processeur) ; le jeu reste
 * dans ces bornes. Origine : 0x00469018.
 */
void ft_audio_mix_voice(FtAudioVoiceState *voice, const FtAudioSampleInfo *sample, int16_t *mix,
                        int32_t frame_count, const FtAudioMixerTable *mixer);

#ifdef __cplusplus
}
#endif

#endif /* FT_SOUND_VOICE_MIXER_H */
