/**
 * @file game_math.h
 * @brief Petites fonctions mathématiques du jeu : hasard, signes, angles et valeurs périodiques,
 * interpolation cubique.
 *
 * Origine : FUN_WIN.EXE 0x00411D00-0x00411FDD et 0x004462B0-0x0044650F (fichiers
 * cubic_interpolation_segments, generate_unit_random_float, sign_math, wrap_angle_degrees,
 * wrap_angle_radians et wrap_value_to_period du decomp).
 */
#ifndef FT_GAME_MATH_H
#define FT_GAME_MATH_H

#include <stdlib.h>
#include "base_types.h"

/**
 * @brief Échantillonne une courbe cubique par morceaux passant par quatre points.
 *
 * Trois morceaux : [x0, x1[, [x1, x2[ et [x2, x3[ ; une valeur par abscisse entière, puis y3.
 * Les pentes en x1 et x2 sont celles des cordes (y2 - y0) / (x2 - x0) et (y3 - y1) / (x3 - x1).
 * Bizarrerie d'origine : la pente de départ du premier morceau vaut toujours 1,2, quelle que soit
 * la courbe.
 * @param x0 Abscisse du premier point ; x0 < x1 < x2 < x3.
 * @param y0 Ordonnée du premier point.
 * @param x1 Abscisse du deuxième point.
 * @param y1 Ordonnée du deuxième point.
 * @param x2 Abscisse du troisième point.
 * @param y2 Ordonnée du troisième point.
 * @param x3 Abscisse du dernier point.
 * @param y3 Ordonnée du dernier point.
 * @param out Reçoit x3 - x0 + 1 valeurs.
 * Origine : 0x00411D00 SampleCubicInterpolationSegments.
 */
void ft_math_sample_cubic_segments(int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t x2,
                                   int32_t y2, int32_t x3, int32_t y3, int16_t *out);

/**
 * @brief Tire un nombre au hasard dans [0, 1[ à partir de 14 bits de rand().
 * @return Un multiple de 1/16384.
 * @note Consomme un tirage de rand() ; écrit « FLUM SLUMP!! » au journal si le résultat sortait
 * de [0, 1] (impossible).
 * Origine : 0x004462B0 GenerateUnitRandomFloat.
 */
float ft_math_draw_random_unit(void);

/**
 * @brief Donne le signe d'un double.
 * @param value Valeur testée.
 * @return 1.0 si positive, 0.0 si nulle (+0 ou -0), -1.0 si négative.
 * Bizarrerie d'origine : -2.0 pour un NaN.
 * Origine : 0x00446300 ClassifyDoubleSign.
 */
double ft_math_classify_sign(double value);

/**
 * @brief Donne le signe d'un entier : 1, 0 ou -1.
 * @param value Valeur testée.
 * @return 1, 0 ou -1.
 * @note Jamais appelée par le jeu.
 * Origine : 0x00446350 GetIntegerSign.
 */
int32_t ft_math_get_long_sign(int32_t value);

/**
 * @brief Ramène un angle en degrés dans [0, 360[ par ajouts ou retraits de 360.
 * @param angle Angle en degrés.
 * @return L'angle équivalent dans [0, 360[.
 * @note Jamais appelée par le jeu.
 * Origine : 0x00446400 WrapAngleDegrees.
 */
double ft_math_wrap_degrees(double angle);

/**
 * @brief Ramène un angle en radians dans [0, 2 pi[ par ajouts ou retraits de 2 pi.
 * @param angle Angle en radians.
 * @return L'angle équivalent dans [0, 2 pi[ (2 pi pris à 6.2831853071796).
 * Origine : 0x00446460 WrapAngleRadians.
 */
double ft_math_wrap_radians(double angle);

/**
 * @brief Ramène une valeur dans [0, period[ par ajouts ou retraits de la période.
 * @param value Valeur à ramener.
 * @param period Période, strictement positive.
 * @return La valeur équivalente dans [0, period[.
 * Origine : 0x004464C0 WrapValueToPeriod.
 */
double ft_math_wrap_to_period(double value, double period);

#endif /* FT_GAME_MATH_H */
