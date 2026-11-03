/**
 * @file fixed_point_test.c
 * @brief Banc d'essai : calculs en virgule fixe en C (game/math) contre les blocs assembleur
 * d'origine.
 *
 * Origine de la référence : les blocs __asm du decomp, recopiés tels quels (octets identiques à
 * FUN_WIN.EXE) : 0x00458370 (sound_resource_bank.c), 0x00412580 (world_geometry_pipeline.c),
 * 0x00465EF0 et 0x00465EC0 (sound_backend.c).
 */
#include "game/math/fixed_point.h"
#include "tests/units/unit_test.h"

/**
 * @brief Référence 0x00458370 : deux DIV de 32 bits.
 * @param divisor Diviseur.
 * @return 2^32 / divisor, sur 32 bits.
 */
static uint32_t reference_q32_reciprocal(uint32_t divisor)
{
    uint32_t result;

    __asm {
        mov ecx, divisor
        mov eax, 1
        xor edx, edx
        div ecx
        xor eax, eax
        div ecx
        mov result, eax
    }
    return result;
}

/**
 * @brief Référence 0x00412580 : IDIV de (numérateur << 16) sur 64 bits.
 * @param numerator Numérateur.
 * @param denominator Dénominateur.
 * @return Le quotient.
 */
static int32_t reference_q16_ratio(int32_t numerator, int32_t denominator)
{
    int32_t ratio;

    __asm {
        push ebx
        mov eax, numerator
        mov ebx, denominator
        mov edx, eax
        shl eax, 16
        sar edx, 16
        idiv ebx
        mov ratio, eax
        pop ebx
    }
    return ratio;
}

/**
 * @brief Référence 0x00465EF0 : MUL, moitié haute.
 * @param left Premier facteur.
 * @param right Second facteur.
 * @return Les 32 bits hauts du produit.
 */
static uint32_t reference_multiply_high32(uint32_t left, uint32_t right)
{
    uint32_t result;

    __asm {
        push ebx
        mov eax, left
        mov ebx, right
        mul ebx
        mov result, edx
        pop ebx
    }
    return result;
}

/**
 * @brief Référence 0x00465EC0 : avance d'une position 32.32.
 * @param step Pas.
 * @param position_high Mot haut de la position, avancé.
 * @param position_low Mot bas de la position, avancé.
 * @param divisor Diviseur du pas.
 */
static void reference_advance(uint32_t step, uint32_t *position_high, uint32_t *position_low, uint32_t divisor)
{
    __asm {
        push ebx
        push esi
        push edi
        mov eax, step
        mov esi, position_high
        mov edi, position_low
        mov ecx, divisor
        xor edx, edx
        shl eax, 8
        div ecx
        mov ebx, eax
        xor eax, eax
        div ecx
        and eax, 0fffffff0h
        add dword ptr [edi], eax
        adc dword ptr [esi], ebx
        pop edi
        pop esi
        pop ebx
    }
}

/** Nombre d'essais par calcul. */
#define TRIAL_COUNT 100000

/** @brief Banc des calculs en virgule fixe (voir unit_test.h). */
int ft_unit_test_fixed_point(void)
{
    int trial;
    int failures = 0;

    for (trial = 0; trial < TRIAL_COUNT && failures < 5; ++trial) {
        uint32_t divisor = ft_unit_random() >> (ft_unit_random() % 32);
        int32_t numerator = (int32_t)ft_unit_random() >> (ft_unit_random() % 32);
        int32_t denominator = (int32_t)ft_unit_random() >> (ft_unit_random() % 32);
        uint32_t left = ft_unit_random();
        uint32_t right = ft_unit_random() >> (ft_unit_random() % 32);
        uint32_t step = ft_unit_random() >> (ft_unit_random() % 32);
        uint32_t step_divisor = ft_unit_random() >> (ft_unit_random() % 32);
        uint32_t high_reference = ft_unit_random();
        uint32_t low_reference = ft_unit_random();
        uint32_t high = high_reference;
        uint32_t low = low_reference;

        if (divisor == 0) {
            divisor = 1;
        }
        if (reference_q32_reciprocal(divisor) != ft_math_q32_reciprocal(divisor)) {
            ft_unit_report("virgule fixe", trial, "inverse de %lu", (unsigned long)divisor);
            ++failures;
        }
        /* Le quotient doit tenir sur 32 bits (sinon le processeur lève une exception). */
        if (denominator != 0) {
            int64_t quotient = ((int64_t)numerator * 65536) / denominator;

            if (quotient >= INT32_MIN && quotient <= INT32_MAX &&
                reference_q16_ratio(numerator, denominator) != ft_math_q16_ratio(numerator, denominator)) {
                ft_unit_report("virgule fixe", trial, "quotient %ld / %ld", (long)numerator, (long)denominator);
                ++failures;
            }
        }
        if (reference_multiply_high32(left, right) != ft_math_multiply_high32(left, right)) {
            ft_unit_report("virgule fixe", trial, "produit %lu x %lu", (unsigned long)left, (unsigned long)right);
            ++failures;
        }
        /* Le quotient entier du pas doit tenir sur 32 bits : diviseur non nul. */
        if (step_divisor != 0) {
            reference_advance(step, &high_reference, &low_reference, step_divisor);
            ft_math_advance_q32_position(step, &high, &low, step_divisor);
            if (high != high_reference || low != low_reference) {
                ft_unit_report("virgule fixe", trial, "avance %lu / %lu", (unsigned long)step, (unsigned long)step_divisor);
                ++failures;
            }
        }
    }
    return ft_unit_summary("virgule fixe", trial, failures);
}
