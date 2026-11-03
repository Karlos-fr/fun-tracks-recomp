/**
 * @file unit_test.c
 * @brief Programme des bancs d'essai : lance chaque banc et rend 0 si tous réussissent.
 *
 * Origine : aucune (outil de la recomp, étape 8 du plan).
 */
#include "tests/units/unit_test.h"

#include <stdarg.h>
#include <stdio.h>

/** État du tirage (xorshift 32 bits). */
static uint32_t s_random_state = 0x2545F491u;

/** @brief Nombre pseudo-aléatoire sur 32 bits (voir unit_test.h). */
uint32_t ft_unit_random(void)
{
    s_random_state ^= s_random_state << 13;
    s_random_state ^= s_random_state >> 17;
    s_random_state ^= s_random_state << 5;
    return s_random_state;
}

/** @brief Note l'échec d'un essai (voir unit_test.h). */
void ft_unit_report(const char *test, int trial, const char *format, ...)
{
    va_list arguments;

    printf("  %s : échec à l'essai %d : ", test, trial);
    va_start(arguments, format);
    vprintf(format, arguments);
    va_end(arguments);
    printf("\n");
}

/** @brief Bilan d'un banc (voir unit_test.h). */
int ft_unit_summary(const char *test, int trial_count, int failure_count)
{
    if (failure_count == 0) {
        printf("  %s : %d essais identiques\n", test, trial_count);
        return 0;
    }
    printf("  %s : %d échec(s)\n", test, failure_count);
    return 1;
}

/**
 * @brief Lance tous les bancs d'essai.
 * @return 0 si tous réussissent, 1 sinon.
 */
int main(void)
{
    int failures = 0;

    failures += ft_unit_test_sound_voice_mixer();
    failures += ft_unit_test_cdp_frame_decoder();
    failures += ft_unit_test_spatial_bounds();
    failures += ft_unit_test_fixed_point();
    failures += ft_unit_test_sprite_blit();
    failures += ft_unit_test_rotated_sprite();
    failures += ft_unit_test_flat();
    failures += ft_unit_test_settings_file();
    failures += ft_unit_test_ghost_file();
    failures += ft_unit_test_srf_file();
    failures += ft_unit_test_math();
    failures += ft_unit_test_recomp_settings();
    return failures != 0;
}
