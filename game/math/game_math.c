/**
 * @file game_math.c
 * @brief Petites fonctions mathématiques du jeu (voir game_math.h).
 *
 * Origine : FUN_WIN.EXE 0x00411D00-0x00411FDD et 0x004462B0-0x0044650F. Les calculs gardent
 * l'ordre et les types d'origine (float pour la courbe, double ailleurs) : le harnais compare
 * leurs résultats au bit près.
 */
#include "game/math/game_math.h"

#include "platform/engine/application_diagnostics.h"
#include "platform/ft_math.h"

/* Pente imposée au départ du premier morceau de courbe (bizarrerie d'origine, voir game_math.h). */
#define FT_MATH_CUBIC_START_SLOPE 1.2f
/* 2 pi tel que l'original l'écrit. */
#define FT_MATH_TWO_PI 6.2831853071796
#define FT_MATH_RANDOM_BITS_MASK 0x3fff
#define FT_MATH_RANDOM_SCALE (1.0 / 16384.0)

/* Origine : 0x00411D00 SampleCubicInterpolationSegments. */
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
                                   int32_t y2, int32_t x3, int32_t y3, int16_t *out)
{
    /* Coefficients de chaque morceau : a t^3 + b t^2 + slope t + start. */
    float cubic[4];
    float slope[4];
    float quadratic[4];
    float start[4];
    int32_t width_first;
    int32_t output_index;
    int32_t width_last;
    int32_t width_middle;
    int32_t step;

    slope[1] = (float)(y2 - y0) / (float)(x2 - x0);
    slope[2] = (float)(y3 - y1) / (float)(x3 - x1);

    width_first = x1 - x0;
    cubic[0] = ((slope[1] + FT_MATH_CUBIC_START_SLOPE) * (float)width_first + (float)(2 * (y0 - y1))) /
               (float)(width_first * width_first * width_first);
    quadratic[0] = ((float)(3 * (y1 - y0)) - (slope[1] + 2.4f) * (float)width_first) /
                   (float)(width_first * width_first);
    start[0] = (float)y0;

    width_middle = x2 - x1;
    cubic[1] = ((slope[1] + slope[2]) * (float)width_middle + (float)(2 * (y1 - y2))) /
               (float)(width_middle * width_middle * width_middle);
    quadratic[1] = ((float)(3 * (y2 - y1)) - (2.0f * slope[1] + slope[2]) * (float)width_middle) /
                   (float)(width_middle * width_middle);
    start[1] = (float)y1;

    width_last = x3 - x2;
    cubic[2] = (slope[2] * (float)width_last + (float)(2 * (y2 - y3))) /
               (float)(width_last * width_last * width_last);
    quadratic[2] = ((float)(3 * (y3 - y2)) - (2.0f * slope[2]) * (float)width_last) /
                   (float)(width_last * width_last);
    start[2] = (float)y2;

    output_index = 0;
    {
        int32_t first_step;
        for (first_step = 0; first_step < width_first; ++first_step)
            out[output_index++] =
                (int16_t)((((cubic[0] * (float)first_step + quadratic[0]) * (float)first_step +
                            FT_MATH_CUBIC_START_SLOPE) * (float)first_step) + start[0]);
    }
    for (step = 0; step < width_middle; ++step)
        out[output_index++] = (int16_t)((((cubic[1] * (float)step + quadratic[1]) * (float)step +
                                          slope[1]) * (float)step) + start[1]);
    for (step = 0; step < width_last; ++step)
        out[output_index++] = (int16_t)((((cubic[2] * (float)step + quadratic[2]) * (float)step +
                                          slope[2]) * (float)step) + start[2]);
    out[output_index] = (int16_t)y3;
}

/* Origine : 0x004462B0 GenerateUnitRandomFloat. */
/**
 * @brief Tire un nombre au hasard dans [0, 1[ à partir de 14 bits de rand().
 * @return Un multiple de 1/16384.
 * @note Consomme un tirage de rand() ; écrit « FLUM SLUMP!! » au journal si le résultat sortait
 * de [0, 1] (impossible).
 * Origine : 0x004462B0 GenerateUnitRandomFloat.
 */
float ft_math_draw_random_unit(void)
{
    float result;

    result = (float)((ft_rand() & FT_MATH_RANDOM_BITS_MASK) * FT_MATH_RANDOM_SCALE);
    if (result < 0.0f || result > 1.0) {
        ft_diag_debug_log("FLUM SLUMP!!\n");
    }
    return result;
}

/* Origine : 0x00446300 ClassifyDoubleSign. */
/**
 * @brief Donne le signe d'un double.
 * @param value Valeur testée.
 * @return 1.0 si positive, 0.0 si nulle (+0 ou -0), -1.0 si négative.
 * Bizarrerie d'origine : -2.0 pour un NaN.
 * Origine : 0x00446300 ClassifyDoubleSign.
 */
double ft_math_classify_sign(double value)
{
    /* Mots du double, poids faible d'abord (x86) : le zéro se reconnaît sans son bit de signe. */
    const uint32_t *words = (const uint32_t *)&value;
    uint32_t magnitude_high;
    uint32_t magnitude_low;

    if (value > 0.0) {
        return 1.0;
    }
    magnitude_high = words[1] & 0x7fffffffu;
    magnitude_low = words[0];
    if ((magnitude_high | magnitude_low) == 0) {
        return 0.0;
    }
    if (value < 0.0) {
        return -1.0;
    }
    return -2.0;
}

/* Origine : 0x00446460 WrapAngleRadians. */
/**
 * @brief Ramène un angle en radians dans [0, 2 pi[ par ajouts ou retraits de 2 pi.
 * @param angle Angle en radians.
 * @return L'angle équivalent dans [0, 2 pi[ (2 pi pris à 6.2831853071796).
 * Origine : 0x00446460 WrapAngleRadians.
 */
double ft_math_wrap_radians(double angle)
{
    if (angle < 0.0) {
        do {
            angle += FT_MATH_TWO_PI;
        } while (angle < 0.0);
    }
    while (angle >= FT_MATH_TWO_PI) {
        angle -= FT_MATH_TWO_PI;
    }
    return angle;
}

/* Origine : 0x004464C0 WrapValueToPeriod. */
/**
 * @brief Ramène une valeur dans [0, period[ par ajouts ou retraits de la période.
 * @param value Valeur à ramener.
 * @param period Période, strictement positive.
 * @return La valeur équivalente dans [0, period[.
 * Origine : 0x004464C0 WrapValueToPeriod.
 */
double ft_math_wrap_to_period(double value, double period)
{
    if (value < 0.0) {
        while (value < 0.0) {
            value += period;
        }
    } else {
        while (value >= period) {
            value -= period;
        }
    }
    return value;
}
