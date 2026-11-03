/**
 * @file ft_math.c
 * @brief Fonctions trigonométriques identiques au bit près sur toutes les plates-formes.
 *
 * D'après fdlibm 5.3 (k_sin.c, k_cos.c, k_tan.c, e_rem_pio2.c, s_sin.c, s_cos.c, s_tan.c, s_atan.c,
 * e_atan2.c, e_asin.c) :
 *
 *   Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *   Developed at SunPro, a Sun Microsystems, Inc. business.
 *   Permission to use, copy, modify, and distribute this software is freely granted,
 *   provided that this notice is preserved.
 *
 * Écarts avec fdlibm : la réduction d'argument des très grands angles (au-delà de 2^19 × π/2,
 * jamais atteints par le jeu) passe par fmod, exacte elle aussi ; la réduction moyenne fait
 * toujours son contrôle d'annulation (fdlibm le saute pour les 32 premiers multiples de π/2).
 *
 * Toutes les opérations sont des additions, multiplications, divisions et racines carrées en
 * double précision : leur résultat IEEE est le même en SSE (64 bits, et 32 bits compilé en SSE2)
 * qu'ailleurs. Aucune contraction en fma ne doit être autorisée (/fp:precise par défaut).
 */
#include "platform/ft_math.h"

#include <math.h>
#include <stdint.h>
#include <string.h>

/**
 * @brief Mot haut (signe, exposant, 20 bits hauts de la mantisse) d'un double.
 * @param x Valeur.
 * @return Le mot haut.
 */
static int32_t high_word(double x)
{
    uint64_t bits;

    memcpy(&bits, &x, sizeof(bits));
    return (int32_t)(uint32_t)(bits >> 32);
}

/**
 * @brief Mot bas (32 bits bas de la mantisse) d'un double.
 * @param x Valeur.
 * @return Le mot bas.
 */
static uint32_t low_word(double x)
{
    uint64_t bits;

    memcpy(&bits, &x, sizeof(bits));
    return (uint32_t)bits;
}

/**
 * @brief Double de mots haut et bas donnés.
 * @param high Mot haut.
 * @param low Mot bas.
 * @return Le double.
 */
static double from_words(int32_t high, uint32_t low)
{
    uint64_t bits = ((uint64_t)(uint32_t)high << 32) | low;
    double x;

    memcpy(&x, &bits, sizeof(x));
    return x;
}

/**
 * @brief Sinus sur [−π/4, π/4] (k_sin.c).
 * @param x Angle réduit.
 * @param y Correction de x.
 * @param has_tail Non nul si y n'est pas nul.
 * @return Le sinus.
 */
static double kernel_sin(double x, double y, int has_tail)
{
    static const double s1 = -1.66666666666666324348e-01;
    static const double s2 = 8.33333333332248946124e-03;
    static const double s3 = -1.98412698298579493134e-04;
    static const double s4 = 2.75573137070700676789e-06;
    static const double s5 = -2.50507602534068634195e-08;
    static const double s6 = 1.58969099521155010221e-10;
    double z;
    double v;
    double r;

    if ((high_word(x) & 0x7fffffff) < 0x3e400000 && (int)x == 0) {
        return x; /* |x| < 2^-27 */
    }
    z = x * x;
    v = z * x;
    r = s2 + z * (s3 + z * (s4 + z * (s5 + z * s6)));
    if (!has_tail) {
        return x + v * (s1 + z * r);
    }
    return x - ((z * (0.5 * y - v * r) - y) - v * s1);
}

/**
 * @brief Cosinus sur [−π/4, π/4] (k_cos.c).
 * @param x Angle réduit.
 * @param y Correction de x.
 * @return Le cosinus.
 */
static double kernel_cos(double x, double y)
{
    static const double c1 = 4.16666666666666019037e-02;
    static const double c2 = -1.38888888888741095749e-03;
    static const double c3 = 2.48015872894767294178e-05;
    static const double c4 = -2.75573143513906633035e-07;
    static const double c5 = 2.08757232129817482790e-09;
    static const double c6 = -1.13596475577881948265e-11;
    int32_t ix = high_word(x) & 0x7fffffff;
    double z;
    double r;
    double quarter;

    if (ix < 0x3e400000 && (int)x == 0) {
        return 1.0; /* |x| < 2^-27 */
    }
    z = x * x;
    r = z * (c1 + z * (c2 + z * (c3 + z * (c4 + z * (c5 + z * c6)))));
    if (ix < 0x3FD33333) {
        return 1.0 - (0.5 * z - (z * r - x * y)); /* |x| < 0,3 */
    }
    quarter = ix > 0x3fe90000 ? 0.28125 : from_words(ix - 0x00200000, 0);
    return (1.0 - quarter) - ((0.5 * z - quarter) - (z * r - x * y));
}

/**
 * @brief Réduit x modulo π/2 (e_rem_pio2.c, réduction moyenne en trois étapes de Cody et Waite).
 * @param x Angle.
 * @param y Reçoit x − n × π/2 en y[0] + y[1].
 * @return n.
 */
static int32_t reduce_half_pi(double x, double y[2])
{
    static const double inverse_half_pi = 6.36619772367581382433e-01;
    static const double half_pi_1 = 1.57079632673412561417e+00;
    static const double half_pi_1_tail = 6.07710050650619224932e-11;
    static const double half_pi_2 = 6.07710050630396597660e-11;
    static const double half_pi_2_tail = 2.02226624879595063154e-21;
    static const double half_pi_3 = 2.02226624871116645580e-21;
    static const double half_pi_3_tail = 8.47842766036889956997e-32;
    int32_t hx = high_word(x);
    int32_t ix = hx & 0x7fffffff;
    double t;
    double r;
    double w;
    double fn;
    int32_t n;
    int32_t exponent;

    if (ix <= 0x3fe921fb) { /* |x| ≤ π/4 */
        y[0] = x;
        y[1] = 0.0;
        return 0;
    }
    if (ix < 0x4002d97c) { /* |x| < 3π/4 : un seul quart */
        if (hx > 0) {
            double z = x - half_pi_1;

            if (ix != 0x3ff921fb) {
                y[0] = z - half_pi_1_tail;
                y[1] = (z - y[0]) - half_pi_1_tail;
            } else {
                z -= half_pi_2;
                y[0] = z - half_pi_2_tail;
                y[1] = (z - y[0]) - half_pi_2_tail;
            }
            return 1;
        } else {
            double z = x + half_pi_1;

            if (ix != 0x3ff921fb) {
                y[0] = z + half_pi_1_tail;
                y[1] = (z - y[0]) + half_pi_1_tail;
            } else {
                z += half_pi_2;
                y[0] = z + half_pi_2_tail;
                y[1] = (z - y[0]) + half_pi_2_tail;
            }
            return -1;
        }
    }
    if (ix > 0x413921fb) {
        /* Au-delà de 2^19 × π/2 : ramené dans [−2π, 2π] par fmod, exacte. */
        return reduce_half_pi(fmod(x, 6.28318530717958647692), y);
    }
    t = fabs(x);
    n = (int32_t)(t * inverse_half_pi + 0.5);
    fn = (double)n;
    r = t - fn * half_pi_1;
    w = fn * half_pi_1_tail;
    exponent = ix >> 20;
    y[0] = r - w;
    if (exponent - ((high_word(y[0]) >> 20) & 0x7ff) > 16) {
        /* Annulation : deuxième étape, 118 bits de π/2. */
        t = r;
        w = fn * half_pi_2;
        r = t - w;
        w = fn * half_pi_2_tail - ((t - r) - w);
        y[0] = r - w;
        if (exponent - ((high_word(y[0]) >> 20) & 0x7ff) > 49) {
            /* Troisième étape, 151 bits de π/2. */
            t = r;
            w = fn * half_pi_3;
            r = t - w;
            w = fn * half_pi_3_tail - ((t - r) - w);
            y[0] = r - w;
        }
    }
    y[1] = (r - y[0]) - w;
    if (hx < 0) {
        y[0] = -y[0];
        y[1] = -y[1];
        return -n;
    }
    return n;
}

/** @brief Sinus, le même sur toutes les plateformes (s_sin.c) (voir ft_math.h). */
double ft_sin(double x)
{
    double y[2];
    int32_t ix = high_word(x) & 0x7fffffff;

    if (ix <= 0x3fe921fb) {
        return kernel_sin(x, 0.0, 0);
    }
    if (ix >= 0x7ff00000) {
        return x - x; /* infini ou NaN */
    }
    switch (reduce_half_pi(x, y) & 3) {
    case 0:
        return kernel_sin(y[0], y[1], 1);
    case 1:
        return kernel_cos(y[0], y[1]);
    case 2:
        return -kernel_sin(y[0], y[1], 1);
    default:
        return -kernel_cos(y[0], y[1]);
    }
}

/** @brief Cosinus, le même sur toutes les plateformes (s_cos.c) (voir ft_math.h). */
double ft_cos(double x)
{
    double y[2];
    int32_t ix = high_word(x) & 0x7fffffff;

    if (ix <= 0x3fe921fb) {
        return kernel_cos(x, 0.0);
    }
    if (ix >= 0x7ff00000) {
        return x - x;
    }
    switch (reduce_half_pi(x, y) & 3) {
    case 0:
        return kernel_cos(y[0], y[1]);
    case 1:
        return -kernel_sin(y[0], y[1], 1);
    case 2:
        return -kernel_cos(y[0], y[1]);
    default:
        return kernel_sin(y[0], y[1], 1);
    }
}

/** @brief Arc tangente (s_atan.c) (voir ft_math.h). */
double ft_atan(double x)
{
    static const double atan_high[4] = {4.63647609000806093515e-01, 7.85398163397448278999e-01,
                                        9.82793723247329054082e-01, 1.57079632679489655800e+00};
    static const double atan_low[4] = {2.26987774529616870924e-17, 3.06161699786838301793e-17,
                                       1.39033110312309984516e-17, 6.12323399573676603587e-17};
    static const double a[11] = {3.33333333333329318027e-01,  -1.99999999998764832476e-01,
                                 1.42857142725034663711e-01,  -1.11111104054623557880e-01,
                                 9.09088713343650656196e-02,  -7.69187620504482999495e-02,
                                 6.66107313738753120669e-02,  -5.83357013379057348645e-02,
                                 4.97687799461593236017e-02,  -3.65315727442169155270e-02,
                                 1.62858201153657823623e-02};
    int32_t hx = high_word(x);
    int32_t ix = hx & 0x7fffffff;
    int id;
    double z;
    double w;
    double s1;
    double s2;

    if (ix >= 0x44100000) { /* |x| ≥ 2^66 */
        if (ix > 0x7ff00000 || (ix == 0x7ff00000 && low_word(x) != 0)) {
            return x + x; /* NaN */
        }
        return hx > 0 ? atan_high[3] + atan_low[3] : -atan_high[3] - atan_low[3];
    }
    if (ix < 0x3fdc0000) { /* |x| < 0,4375 */
        if (ix < 0x3e200000) {
            return x; /* |x| < 2^-29 */
        }
        id = -1;
    } else {
        x = fabs(x);
        if (ix < 0x3ff30000) { /* |x| < 1,1875 */
            if (ix < 0x3fe60000) { /* 7/16 ≤ |x| < 11/16 */
                id = 0;
                x = (2.0 * x - 1.0) / (2.0 + x);
            } else { /* 11/16 ≤ |x| < 19/16 */
                id = 1;
                x = (x - 1.0) / (x + 1.0);
            }
        } else if (ix < 0x40038000) { /* |x| < 2,4375 */
            id = 2;
            x = (x - 1.5) / (1.0 + 1.5 * x);
        } else { /* 2,4375 ≤ |x| < 2^66 */
            id = 3;
            x = -1.0 / x;
        }
    }
    z = x * x;
    w = z * z;
    s1 = z * (a[0] + w * (a[2] + w * (a[4] + w * (a[6] + w * (a[8] + w * a[10])))));
    s2 = w * (a[1] + w * (a[3] + w * (a[5] + w * (a[7] + w * a[9]))));
    if (id < 0) {
        return x - x * (s1 + s2);
    }
    z = atan_high[id] - ((x * (s1 + s2) - atan_low[id]) - x);
    return hx < 0 ? -z : z;
}

/** @brief Angle du point (x, y) (e_atan2.c) (voir ft_math.h). */
double ft_atan2(double y, double x)
{
    static const double quarter_pi = 7.8539816339744827900E-01;
    static const double half_pi = 1.5707963267948965580E+00;
    static const double pi = 3.1415926535897931160E+00;
    static const double pi_low = 1.2246467991473531772E-16;
    int32_t hx = high_word(x);
    int32_t hy = high_word(y);
    uint32_t lx = low_word(x);
    uint32_t ly = low_word(y);
    int32_t ix = hx & 0x7fffffff;
    int32_t iy = hy & 0x7fffffff;
    int32_t m;
    int32_t k;
    double z;

    if ((uint32_t)ix > 0x7ff00000u || (ix == 0x7ff00000 && lx != 0) || (uint32_t)iy > 0x7ff00000u ||
        (iy == 0x7ff00000 && ly != 0)) {
        return x + y; /* NaN */
    }
    if (hx == 0x3ff00000 && lx == 0) {
        return ft_atan(y); /* x = 1 */
    }
    m = ((hy >> 31) & 1) | ((hx >> 30) & 2); /* 2 × signe de x + signe de y */
    if ((iy | (int32_t)ly) == 0) { /* y = 0 */
        switch (m) {
        case 0:
        case 1:
            return y;
        case 2:
            return pi;
        default:
            return -pi;
        }
    }
    if ((ix | (int32_t)lx) == 0) { /* x = 0 */
        return hy < 0 ? -half_pi : half_pi;
    }
    if (ix == 0x7ff00000) { /* x infini */
        if (iy == 0x7ff00000) {
            switch (m) {
            case 0:
                return quarter_pi;
            case 1:
                return -quarter_pi;
            case 2:
                return 3.0 * quarter_pi;
            default:
                return -3.0 * quarter_pi;
            }
        }
        switch (m) {
        case 0:
            return 0.0;
        case 1:
            return -0.0;
        case 2:
            return pi;
        default:
            return -pi;
        }
    }
    if (iy == 0x7ff00000) { /* y infini */
        return hy < 0 ? -half_pi : half_pi;
    }
    k = (iy - ix) >> 20;
    if (k > 60) {
        z = half_pi + 0.5 * pi_low; /* |y / x| > 2^60 */
    } else if (hx < 0 && k < -60) {
        z = 0.0; /* |y| / x < −2^60 */
    } else {
        z = ft_atan(fabs(y / x));
    }
    switch (m) {
    case 0:
        return z;
    case 1:
        return -z;
    case 2:
        return pi - (z - pi_low);
    default:
        return (z - pi_low) - pi;
    }
}

/** @brief Arc sinus (e_asin.c) (voir ft_math.h). */
double ft_asin(double x)
{
    static const double half_pi_high = 1.57079632679489655800e+00;
    static const double half_pi_low = 6.12323399573676603587e-17;
    static const double quarter_pi_high = 7.85398163397448278999e-01;
    static const double p0 = 1.66666666666666657415e-01;
    static const double p1 = -3.25565818622400915405e-01;
    static const double p2 = 2.01212532134862925881e-01;
    static const double p3 = -4.00555345006794114027e-02;
    static const double p4 = 7.91534994289814532176e-04;
    static const double p5 = 3.47933107596021167570e-05;
    static const double q1 = -2.40339491173441421878e+00;
    static const double q2 = 2.02094576023350569471e+00;
    static const double q3 = -6.88283971605453293030e-01;
    static const double q4 = 7.70381505559019352791e-02;
    int32_t hx = high_word(x);
    int32_t ix = hx & 0x7fffffff;
    double t;
    double w;
    double p;
    double q;
    double s;

    if (ix >= 0x3ff00000) { /* |x| ≥ 1 */
        if (ix == 0x3ff00000 && low_word(x) == 0) {
            return x * half_pi_high + x * half_pi_low; /* ±π/2 */
        }
        return (x - x) / (x - x); /* NaN */
    }
    if (ix < 0x3fe00000) { /* |x| < 0,5 */
        if (ix < 0x3e400000) {
            return x; /* |x| < 2^-27 */
        }
        t = x * x;
        p = t * (p0 + t * (p1 + t * (p2 + t * (p3 + t * (p4 + t * p5)))));
        q = 1.0 + t * (q1 + t * (q2 + t * (q3 + t * q4)));
        return x + x * (p / q);
    }
    /* 0,5 ≤ |x| < 1 */
    w = 1.0 - fabs(x);
    t = w * 0.5;
    p = t * (p0 + t * (p1 + t * (p2 + t * (p3 + t * (p4 + t * p5)))));
    q = 1.0 + t * (q1 + t * (q2 + t * (q3 + t * q4)));
    s = sqrt(t);
    if (ix >= 0x3FEF3333) { /* |x| > 0,975 */
        t = half_pi_high - (2.0 * (s + s * (p / q)) - half_pi_low);
    } else {
        double c;

        w = from_words(high_word(s), 0);
        c = (t - w * w) / (s + w);
        p = 2.0 * s * (p / q) - (half_pi_low - 2.0 * c);
        q = quarter_pi_high - 2.0 * w;
        t = quarter_pi_high - (p - q);
    }
    return hx > 0 ? t : -t;
}

/**
 * @brief Tangente sur [−π/4, π/4] (k_tan.c, version corrigée de 2004).
 * @param x Angle réduit.
 * @param y Correction de x.
 * @param odd 1 pour tan, −1 pour −1/tan.
 * @return La valeur demandée.
 */
static double kernel_tan(double x, double y, int odd)
{
    static const double t[13] = {
        3.33333333333334091986e-01, 1.33333333333201242699e-01, 5.39682539762260521377e-02,
        2.18694882948595424599e-02, 8.86323982359930005737e-03, 3.59207910759131235356e-03,
        1.45620945432529025516e-03, 5.88041240820264096874e-04, 2.46463134818469906812e-04,
        7.81794442939557092300e-05, 7.14072491382608190305e-05, -1.85586374855275456654e-05,
        2.59073051863633712884e-05
    };
    static const double quarter_pi = 7.85398163397448278999e-01;
    static const double quarter_pi_low = 3.06161699786838301793e-17;
    int32_t hx = high_word(x);
    int32_t ix = hx & 0x7fffffff;
    double z;
    double r;
    double v;
    double w;
    double s;
    double a;
    double inverse;

    if (ix < 0x3e300000 && (int)x == 0) { /* |x| < 2^-28 */
        if (((uint32_t)ix | low_word(x) | (uint32_t)(odd + 1)) == 0) {
            return 1.0 / fabs(x);
        }
        if (odd == 1) {
            return x;
        }
        /* −1 / (x + y), soigneusement. */
        w = x + y;
        z = from_words(high_word(w), 0);
        v = y - (z - x);
        a = -1.0 / w;
        inverse = from_words(high_word(a), 0);
        s = 1.0 + inverse * z;
        return inverse + a * (s + inverse * v);
    }
    if (ix >= 0x3FE59428) { /* |x| ≥ 0,6744 : tan(π/4 − x) */
        if (hx < 0) {
            x = -x;
            y = -y;
        }
        z = quarter_pi - x;
        w = quarter_pi_low - y;
        x = z + w;
        y = 0.0;
    }
    z = x * x;
    w = z * z;
    r = t[1] + w * (t[3] + w * (t[5] + w * (t[7] + w * (t[9] + w * t[11]))));
    v = z * (t[2] + w * (t[4] + w * (t[6] + w * (t[8] + w * (t[10] + w * t[12])))));
    s = z * x;
    r = y + z * (s * (r + v) + y);
    r += t[0] * s;
    w = x + r;
    if (ix >= 0x3FE59428) {
        v = (double)odd;
        return (double)(1 - ((hx >> 30) & 2)) * (v - 2.0 * (x - (w * w / (w + v) - r)));
    }
    if (odd == 1) {
        return w;
    }
    /* −1 / (x + r), soigneusement. */
    z = from_words(high_word(w), 0);
    v = r - (z - x);
    a = -1.0 / w;
    inverse = from_words(high_word(a), 0);
    s = 1.0 + inverse * z;
    return inverse + a * (s + inverse * v);
}

/** @brief Tangente (s_tan.c) (voir ft_math.h). */
double ft_tan(double x)
{
    double y[2];
    int32_t ix = high_word(x) & 0x7fffffff;
    int32_t n;

    if (ix <= 0x3fe921fb) {
        return kernel_tan(x, 0.0, 1);
    }
    if (ix >= 0x7ff00000) {
        return x - x;
    }
    n = reduce_half_pi(x, y);
    return kernel_tan(y[0], y[1], 1 - ((n & 1) << 1)); /* 1 : n pair, −1 : n impair */
}

/** État du générateur de ft_rand ; 1 au lancement, comme la bibliothèque C de Microsoft. */
static uint32_t s_random_state = 1;

/** @brief Nombre au hasard entre 0 et 32767 (voir ft_math.h).
 *  @return Le tirage suivant de la suite de rand de Microsoft. */
int ft_rand(void)
{
    s_random_state = s_random_state * 214013u + 2531011u;
    return (int)((s_random_state >> 16) & 0x7fffu);
}

/** @brief Nouveau germe des tirages (voir ft_math.h).
 *  @param seed Germe, comme celui de srand. */
void ft_srand(unsigned int seed)
{
    s_random_state = seed;
}
