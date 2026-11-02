/**
 * @file ft_math.h
 * @brief Fonctions trigonométriques de la recomp, identiques au bit près sur toutes les plates-formes.
 *
 * Les bibliothèques C de Windows 32 bits, Windows 64 bits ou Linux ne donnent pas toujours le
 * même dernier bit pour sin, cos, tan ou atan2 ; une valeur arrondie à l'entier (sommet d'une roue,
 * pixel) change alors parfois d'une unité et la course dérive. Ces fonctions n'emploient que les
 * quatre opérations et la racine carrée en double précision IEEE, qui sont exactes partout : le
 * jeu calcule ainsi la même chose en 32 et en 64 bits.
 *
 * Algorithmes : fdlibm (Sun Microsystems, 1993), précision d'environ une unité du dernier bit.
 *
 * Hasard : ft_rand et ft_srand reprennent le générateur de rand de la bibliothèque C de Microsoft
 * (LIBC.LIB, avec laquelle le jeu de 1997 était lié). Celles de Linux et d'Android en ont un autre :
 * avec elles, les tirages, donc les courses, changeaient d'une plate-forme à l'autre.
 */
#ifndef FT_MATH_H
#define FT_MATH_H

#ifdef __cplusplus
extern "C" {
#endif

/** Sinus de x (radians). */
double ft_sin(double x);
/** Cosinus de x (radians). */
double ft_cos(double x);
/** Arc tangente de x, entre −π/2 et π/2. */
double ft_atan(double x);
/** Angle du point (x, y), entre −π et π. */
double ft_atan2(double y, double x);
/** Arc sinus de x, entre −π/2 et π/2 ; NaN hors de [−1, 1]. */
double ft_asin(double x);
/** Tangente de x (radians). */
double ft_tan(double x);

/** Nombre au hasard entre 0 et 32767, suite de rand de Microsoft (germe 1 au lancement). */
int ft_rand(void);
/** Nouveau germe des tirages de ft_rand (srand de Microsoft). */
void ft_srand(unsigned int seed);

#ifdef __cplusplus
}
#endif

#endif /* FT_MATH_H */
