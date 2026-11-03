/**
 * @file sound_voice_mixer_test.c
 * @brief Banc d'essai : mélange d'une voix en C (game/audio) contre le noyau assembleur d'origine.
 *
 * Origine de la référence : FUN_WIN.EXE 0x00469018 (game/audio/sound_voice_runtime.asm,
 * octets identiques à l'original après relocation). Les deux mélangent les mêmes voix tirées au
 * hasard ; tampon de mixage et état de la voix doivent être identiques.
 */
#include "game/audio/sound_voice_mixer.h"
#include "tests/units/unit_test.h"

#include <stdlib.h>
#include <string.h>

/** Son dans la disposition lue par le noyau : échantillons, nombre, début et longueur de boucle. */
typedef struct KernelSample {
    const uint8_t *samples;
    int32_t sample_count;
    int32_t loop_start;
    int32_t loop_length;
} KernelSample;

/** Voix dans la disposition lue par le noyau (FtAudioVoice, 24 premiers octets). */
typedef struct KernelVoice {
    const KernelSample *sample;
    uint32_t position;
    uint32_t position_fraction;
    uint32_t volume;
    uint32_t playback_rate_hz;
    uint32_t loops_left;
} KernelVoice;

/** Réglages dans la disposition lue par le noyau : table, fréquence de sortie, niveau. */
typedef struct KernelMixer {
    const int16_t *scale_table;
    uint32_t output_sample_rate;
    uint32_t output_level;
} KernelMixer;

/** Noyau d'origine (ESI = voix, EBX = tampon, EAX = nombre d'images, EDI = réglages). */
extern void ft_audio_mix_sound_voice_kernel(void);

/**
 * @brief Appelle le noyau d'origine avec ses registres.
 * @param voice Voix.
 * @param mix Tampon de mélange.
 * @param frame_count Nombre d'images.
 * @param mixer Table du mélangeur.
 */
static void mix_with_kernel(KernelVoice *voice, int16_t *mix, int32_t frame_count, const KernelMixer *mixer)
{
    __asm {
        push ebx
        push esi
        push edi
        mov esi, voice
        mov ebx, mix
        mov eax, frame_count
        mov edi, mixer
        push ebp
        call ft_audio_mix_sound_voice_kernel
        pop ebp
        pop edi
        pop esi
        pop ebx
    }
}

/** Nombre de voix essayées. */
#define TRIAL_COUNT 100000
/** Taille maximale d'un son essayé, en échantillons. */
#define MAX_SAMPLES 6000
/** Taille maximale d'un mélange, en images. */
#define MAX_FRAMES 2400

/** @brief Banc du mélangeur de voix (voir unit_test.h). */
int ft_unit_test_sound_voice_mixer(void)
{
    static const uint32_t output_rates[] = { 11025, 22050, 44100, 8000 };
    /* Table de volume alignée sur 512 octets, assez grande pour toutes les lignes. */
    int16_t *table_allocation = (int16_t *)malloc(0x20000 * sizeof(int16_t) + 512);
    int16_t *table = (int16_t *)(((uintptr_t)table_allocation + 511u) & ~(uintptr_t)511u);
    uint8_t *samples = (uint8_t *)malloc(MAX_SAMPLES + 4096);
    int16_t *mix_kernel = (int16_t *)malloc(MAX_FRAMES * sizeof(int16_t));
    int16_t *mix_c = (int16_t *)malloc(MAX_FRAMES * sizeof(int16_t));
    int trial;
    int failures = 0;
    int index;

    for (index = 0; index < 0x10000; ++index) {
        table[index] = (int16_t)ft_unit_random();
    }
    for (trial = 0; trial < TRIAL_COUNT && failures < 5; ++trial) {
        KernelSample kernel_sample;
        KernelVoice kernel_voice;
        KernelMixer kernel_mixer;
        FtAudioSampleInfo sample;
        FtAudioVoiceState voice;
        FtAudioMixerTable mixer;
        int32_t frame_count = (int32_t)(ft_unit_random() % MAX_FRAMES);
        int32_t sample_count = 32 + (int32_t)(ft_unit_random() % (MAX_SAMPLES - 32));
        /* Boucle d'au moins 16 échantillons, plus que le pas de lecture : sinon la position
         * dépasse la fin de la boucle de plus d'une longueur et le noyau d'origine lit et écrit
         * hors des tampons (cas absent du jeu). */
        int32_t loop_start = (int32_t)(ft_unit_random() % (uint32_t)(sample_count - 16));
        int32_t loop_length = 16 + (int32_t)(ft_unit_random() % (uint32_t)(sample_count - loop_start - 15));
        uint32_t loops_left = ft_unit_random() % 4;
        uint32_t end = loops_left != 0 ? (uint32_t)(loop_start + loop_length) : (uint32_t)sample_count;

        for (index = 0; index < MAX_SAMPLES + 4096; ++index) {
            samples[index] = (uint8_t)ft_unit_random();
        }
        for (index = 0; index < MAX_FRAMES; ++index) {
            mix_kernel[index] = (int16_t)ft_unit_random();
        }
        memcpy(mix_c, mix_kernel, MAX_FRAMES * sizeof(int16_t));

        kernel_sample.samples = samples;
        kernel_sample.sample_count = sample_count;
        kernel_sample.loop_start = loop_start;
        kernel_sample.loop_length = loop_length;
        kernel_voice.sample = &kernel_sample;
        /* Position avant la fin (le jeu ne mélange pas une voix arrivée au bout). */
        kernel_voice.position = ft_unit_random() % end;
        kernel_voice.position_fraction = ft_unit_random();
        kernel_voice.volume = ft_unit_random() % 0x14000;
        /* Fréquences du jeu (borne 160 000), entre 1/16 et 16 fois la sortie : au-delà, la
         * division du noyau d'origine déborde (exception du processeur), cas que le jeu
         * n'atteint pas (sortie à 22 050 Hz). */
        kernel_mixer.output_sample_rate = output_rates[ft_unit_random() % 4];
        {
            uint32_t lowest = kernel_mixer.output_sample_rate / 16 + 1;
            uint32_t highest = kernel_mixer.output_sample_rate * 16 - 1;

            if (highest > 160000) {
                highest = 160000;
            }
            kernel_voice.playback_rate_hz = lowest + ft_unit_random() % (highest - lowest + 1);
        }
        kernel_voice.loops_left = loops_left;
        kernel_mixer.scale_table = table;
        kernel_mixer.output_level = ft_unit_random() % 0x20000;

        sample.samples = samples;
        sample.sample_count = sample_count;
        sample.loop_start = loop_start;
        sample.loop_length = loop_length;
        voice.position = kernel_voice.position;
        voice.position_fraction = kernel_voice.position_fraction;
        voice.volume = kernel_voice.volume;
        voice.playback_rate_hz = kernel_voice.playback_rate_hz;
        voice.loops_left = kernel_voice.loops_left;
        mixer.scale_table = table;
        mixer.output_sample_rate = kernel_mixer.output_sample_rate;
        mixer.output_level = kernel_mixer.output_level;

        mix_with_kernel(&kernel_voice, mix_kernel, frame_count, &kernel_mixer);
        ft_audio_mix_voice(&voice, &sample, mix_c, frame_count, &mixer);

        if (memcmp(mix_kernel, mix_c, MAX_FRAMES * sizeof(int16_t)) != 0 ||
            voice.position != kernel_voice.position ||
            voice.position_fraction != kernel_voice.position_fraction ||
            voice.playback_rate_hz != kernel_voice.playback_rate_hz ||
            voice.loops_left != kernel_voice.loops_left) {
            ft_unit_report("mixeur de voix", trial,
                           "images %ld, son %ld, boucle %ld+%ld, boucles %lu, fréquence %lu/%lu", (long)frame_count,
                           (long)sample_count, (long)loop_start, (long)loop_length, (unsigned long)loops_left,
                           (unsigned long)kernel_voice.playback_rate_hz, (unsigned long)kernel_mixer.output_sample_rate);
            ++failures;
        }
    }
    free(table_allocation);
    free(samples);
    free(mix_kernel);
    free(mix_c);
    return ft_unit_summary("mixeur de voix", trial, failures);
}
