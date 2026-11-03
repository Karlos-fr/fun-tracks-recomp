/**
 * @file math_test.c
 * @brief Banc d'essai : fonctions trigonométriques de la recomp (platform/ft_math) contre la
 * bibliothèque C, sur des arguments tirés au hasard. Écart admis : une unité du dernier bit.
 */
#include "platform/ft_math.h"
#include "tests/units/unit_test.h"

#include <math.h>
#include <stdint.h>
#include <string.h>

/** Nombre d'essais par fonction. */
#define TRIAL_COUNT 200000

/**
 * @brief Écart en unités du dernier bit entre deux doubles de même signe (ou nuls).
 * @param a Premier double.
 * @param b Second double.
 * @return L'écart.
 */
static uint64_t ulp_distance(double a, double b)
{
    int64_t ia;
    int64_t ib;

    if (a == b) {
        return 0;
    }
    memcpy(&ia, &a, sizeof(ia));
    memcpy(&ib, &b, sizeof(ib));
    if (ia < 0) {
        ia = INT64_MIN - ia;
    }
    if (ib < 0) {
        ib = INT64_MIN - ib;
    }
    return ia > ib ? (uint64_t)(ia - ib) : (uint64_t)(ib - ia);
}

/**
 * @brief Double tiré entre minimum et maximum.
 * @param minimum Plus petite valeur.
 * @param maximum Plus grande valeur.
 * @return Le double tiré.
 */
static double random_between(double minimum, double maximum)
{
    double unit = (double)ft_unit_random() / 4294967296.0;

    return minimum + (maximum - minimum) * unit;
}

/** Compare une fonction à une variable sur trial_count arguments ; rend le nombre d'échecs. */
static int compare_unary(const char *name, double (*tested)(double), double (*reference)(double), double minimum,
                         double maximum)
{
    int failures = 0;
    int trial;

    for (trial = 0; trial < TRIAL_COUNT; ++trial) {
        double x = random_between(minimum, maximum);
        double got = tested(x);
        double expected = reference(x);

        if (ulp_distance(got, expected) > 1) {
            if (failures++ < 5) {
                ft_unit_report(name, trial, "x = %.17g : %.17g au lieu de %.17g", x, got, expected);
            }
        }
    }
    return ft_unit_summary(name, TRIAL_COUNT, failures);
}

/** @brief Banc des fonctions mathématiques (voir unit_test.h). */
int ft_unit_test_math(void)
{
    int failures = 0;
    int trial;
    int atan2_failures = 0;

    failures += compare_unary("ft_sin", ft_sin, sin, -1000.0, 1000.0);
    failures += compare_unary("ft_cos", ft_cos, cos, -1000.0, 1000.0);
    failures += compare_unary("ft_sin (petits angles)", ft_sin, sin, -1.0, 1.0);
    failures += compare_unary("ft_cos (petits angles)", ft_cos, cos, -1.0, 1.0);
    failures += compare_unary("ft_atan", ft_atan, atan, -100.0, 100.0);
    failures += compare_unary("ft_asin", ft_asin, asin, -1.0, 1.0);
    failures += compare_unary("ft_tan", ft_tan, tan, -1000.0, 1000.0);
    failures += compare_unary("ft_tan (petits angles)", ft_tan, tan, -1.5, 1.5);
    for (trial = 0; trial < TRIAL_COUNT; ++trial) {
        double y = random_between(-30000.0, 30000.0);
        double x = random_between(-30000.0, 30000.0);

        if (ulp_distance(ft_atan2(y, x), atan2(y, x)) > 1) {
            if (atan2_failures++ < 5) {
                ft_unit_report("ft_atan2", trial, "(%.17g, %.17g) : %.17g au lieu de %.17g", y, x, ft_atan2(y, x),
                               atan2(y, x));
            }
        }
    }
    failures += ft_unit_summary("ft_atan2", TRIAL_COUNT, atan2_failures);
    return failures;
}
