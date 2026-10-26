/**
 * @file fixed_point.c
 * @brief Calculs en virgule fixe du jeu en C, à l'identique des blocs assembleur d'origine.
 *
 * Origine : FUN_WIN.EXE 0x00458370, 0x00412580, 0x00465EF0, 0x00465EC0. Vérifié contre les blocs
 * d'origine par tests/units/fixed_point_test.c.
 */
#include "game/math/fixed_point.h"

/**
 * @brief 2^32 / divisor, sur 32 bits (le quotient complet est tronqué : divisor = 1 rend 0).
 * @param divisor Diviseur non nul. Origine : 0x00458370.
 */
uint32_t ft_math_q32_reciprocal(uint32_t divisor)
{
    return (uint32_t)(UINT64_C(0x100000000) / divisor);
}

/**
 * @brief (numerator × 65 536) / denominator, en entiers signés (dividende sur 64 bits).
 * @param numerator Numérateur.
 * @param denominator Dénominateur non nul ; le quotient doit tenir sur 32 bits. Origine : 0x00412580.
 */
int32_t ft_math_q16_ratio(int32_t numerator, int32_t denominator)
{
    return (int32_t)(((int64_t)numerator * 65536) / denominator);
}

/**
 * @brief Moitié haute du produit non signé de deux mots de 32 bits.
 * Origine : 0x00465EF0.
 */
uint32_t ft_math_multiply_high32(uint32_t left, uint32_t right)
{
    return (uint32_t)(((uint64_t)left * right) >> 32);
}

/**
 * @brief Avance une position 32.32 de (step × 256) / divisor ; la fraction du pas garde ses
 * 28 bits hauts (4 bits bas mis à 0).
 * @param step Pas (fréquence d'un son).
 * @param position_high Partie entière de la position.
 * @param position_low Partie fractionnaire de la position.
 * @param divisor Diviseur non nul. Origine : 0x00465EC0.
 */
void ft_math_advance_q32_position(uint32_t step, uint32_t *position_high, uint32_t *position_low,
                                  uint32_t divisor)
{
    uint32_t scaled = step << 8;
    uint32_t whole = scaled / divisor;
    uint32_t fraction = (uint32_t)(((uint64_t)(scaled % divisor) << 32) / divisor) & ~0xFu;
    uint32_t low = *position_low + fraction;

    *position_high += whole + (low < *position_low);
    *position_low = low;
}
