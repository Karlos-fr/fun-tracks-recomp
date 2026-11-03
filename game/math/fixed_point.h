/**
 * @file fixed_point.h
 * @brief Calculs en virgule fixe du jeu, écrits en assembleur dans l'original.
 *
 * Origine : FUN_WIN.EXE 0x00458370 (ComputeUnsignedQ32Reciprocal), 0x00412580
 * (ComputeSignedQ16Ratio), 0x00465EF0 (UnsignedMultiplyHigh32), 0x00465EC0
 * (AdvanceSoundVoicePosition) : blocs assembleur dans des routines C, à cause des divisions et
 * produits sur 64 bits que MSVC 4.2 aurait confiés à des routines de la bibliothèque C.
 */
#ifndef FT_FIXED_POINT_H
#define FT_FIXED_POINT_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 2^32 / divisor, sur 32 bits (le quotient complet est tronqué : divisor = 1 rend 0). Origine :
 *        0x00458370.
 * @param divisor Diviseur non nul.
 * @return Le quotient.
 */
uint32_t ft_math_q32_reciprocal(uint32_t divisor);

/**
 * @brief (numerator × 65 536) / denominator, en entiers signés (dividende sur 64 bits). Origine : 0x00412580.
 * @param numerator Numérateur.
 * @param denominator Dénominateur non nul ; le quotient doit tenir sur 32 bits.
 * @return Le quotient.
 */
int32_t ft_math_q16_ratio(int32_t numerator, int32_t denominator);

/**
 * @brief Moitié haute du produit non signé de deux mots de 32 bits. Origine : 0x00465EF0.
 * @param left Premier facteur.
 * @param right Second facteur.
 * @return Les 32 bits hauts du produit.
 */
uint32_t ft_math_multiply_high32(uint32_t left, uint32_t right);

/**
 * @brief Avance une position 32.32 de (step × 256) / divisor ; la fraction du pas garde ses
 * 28 bits hauts (4 bits bas mis à 0).
 * @param step Pas (fréquence d'un son).
 * @param position_high Partie entière de la position.
 * @param position_low Partie fractionnaire de la position.
 * @param divisor Diviseur non nul. Origine : 0x00465EC0.
 */
void ft_math_advance_q32_position(uint32_t step, uint32_t *position_high, uint32_t *position_low,
                                  uint32_t divisor);

#ifdef __cplusplus
}
#endif

#endif /* FT_FIXED_POINT_H */
