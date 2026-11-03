/**
 * @file sound_voice_mixer.c
 * @brief Mélange d'une voix dans le tampon de mixage, en C, à l'identique du noyau assembleur.
 *
 * Origine : FUN_WIN.EXE 0x00469018-0x00469223 (sound_voice_runtime.asm du decomp : entrée
 * 0x00469018, tronçon 0x00469046, passe 0x004690E0, paires d'échantillons 0x00469140). Vérifié
 * contre l'assembleur d'origine par tests/units/sound_voice_mixer_test.c.
 */
#include "game/audio/sound_voice_mixer.h"

/** Pas de lecture du son : partie entière et partie fractionnaire (4 bits bas nuls). */
typedef struct VoiceStep {
    uint32_t whole;
    uint32_t fraction;
} VoiceStep;

/**
 * @brief Mélange des images de la voix à partir de sa position (passe 0x004690E0). Bizarrerie d'origine : les
 *        images sont ajoutées deux par deux en un seul mot de 32 bits, si bien qu'un débordement de la
 *        première se reporte sur la seconde ; une dernière image impaire est ajoutée seule, sur 16 bits.
 * @param voice Voix, dont la position avance.
 * @param sample Échantillon de la voix.
 * @param mix Tampon de mélange.
 * @param count Nombre d'images.
 * @param mixer Table du mélangeur et volume de sortie.
 * @param step Pas de lecture.
 */
static void mix_run(FtAudioVoiceState *voice, const FtAudioSampleInfo *sample, int16_t *mix,
                    int32_t count, const FtAudioMixerTable *mixer, VoiceStep step)
{
    uint32_t volume = (int32_t)voice->volume < 65536 ? voice->volume : 0xFFFFu;
    /* Produit sur 32 bits (MUL, dont seule la moitié basse est gardée), puis la ligne de table. */
    uint32_t level = (uint32_t)(volume * mixer->output_level) >> 16;
    const int16_t *row = mixer->scale_table + ((level >> 1) & ~0xFFu);
    const uint8_t *cursor = sample->samples + voice->position;
    uint32_t fraction = voice->position_fraction;
    int32_t index = 0;

    while (index + 1 < count) {
        uint32_t pair;
        uint32_t current;
        int16_t first;
        int16_t second;
        uint32_t next;

        next = fraction + step.fraction;
        first = row[*cursor];
        cursor += step.whole + (next < fraction);
        fraction = next;
        next = fraction + step.fraction;
        second = row[*cursor];
        cursor += step.whole + (next < fraction);
        fraction = next;
        pair = (uint32_t)(uint16_t)first | ((uint32_t)(uint16_t)second << 16);
        current = (uint32_t)(uint16_t)mix[index] | ((uint32_t)(uint16_t)mix[index + 1] << 16);
        current += pair;
        mix[index] = (int16_t)(uint16_t)current;
        mix[index + 1] = (int16_t)(uint16_t)(current >> 16);
        index += 2;
    }
    if (index < count) {
        uint32_t next = fraction + step.fraction;

        mix[index] = (int16_t)(uint16_t)((uint16_t)mix[index] + (uint16_t)row[*cursor]);
        cursor += step.whole + (next < fraction);
        fraction = next;
    }
    voice->position = (uint32_t)(cursor - sample->samples);
    voice->position_fraction = fraction;
}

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
                        int32_t frame_count, const FtAudioMixerTable *mixer)
{
    VoiceStep step;
    int32_t remaining = frame_count;

    /* Pas en virgule fixe 32.32 ; les 4 bits bas de la fraction sont mis à 0. */
    step.whole = voice->playback_rate_hz / mixer->output_sample_rate;
    step.fraction = (uint32_t)(((uint64_t)(voice->playback_rate_hz % mixer->output_sample_rate) << 32) /
                               mixer->output_sample_rate) & ~0xFu;
    for (;;) {
        uint32_t end;
        uint64_t distance;
        uint64_t quotient;
        uint64_t remainder;
        uint32_t frames;

        /* Images de sortie jusqu'à la fin de la boucle (ou du son), arrondi au-dessus. */
        end = voice->loops_left != 0 ? (uint32_t)(sample->loop_start + sample->loop_length)
                                     : (uint32_t)sample->sample_count;
        distance = ((uint64_t)(end - voice->position) << 32) - voice->position_fraction;
        if (step.whole != 0) {
            /* Division sur 28.4 bits : le pas entier tient sur ses 4 bits bas. */
            uint32_t divisor = (step.fraction >> 4) | (step.whole << 28);

            quotient = (distance >> 4) / divisor;
            remainder = (distance >> 4) % divisor;
        } else {
            quotient = distance / step.fraction;
            remainder = distance % step.fraction;
        }
        frames = (uint32_t)quotient + (remainder != 0);
        if (remaining < (int32_t)frames) {
            mix_run(voice, sample, mix, remaining, mixer, step);
            return;
        }
        mix_run(voice, sample, mix, (int32_t)frames, mixer, step);
        if (voice->loops_left == 0) {
            voice->playback_rate_hz = 0; /* Son terminé. */
            return;
        }
        mix += frames;
        remaining -= (int32_t)frames;
        --voice->loops_left;
        voice->position -= (uint32_t)sample->loop_length;
        if (remaining <= 0) {
            return;
        }
    }
}
