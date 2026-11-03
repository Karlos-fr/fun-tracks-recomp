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

/**
 * @brief Sinus, le même sur toutes les plateformes (s_sin.c).
 * @param x Angle en radians.
 * @return Le sinus.
 */
double ft_sin(double x);
/**
 * @brief Cosinus, le même sur toutes les plateformes (s_cos.c).
 * @param x Angle en radians.
 * @return Le cosinus.
 */
double ft_cos(double x);
/**
 * @brief Arc tangente (s_atan.c).
 * @param x Valeur.
 * @return L'angle, entre −π/2 et π/2.
 */
double ft_atan(double x);
/**
 * @brief Angle du point (x, y) (e_atan2.c).
 * @param y Ordonnée.
 * @param x Abscisse.
 * @return L'angle, entre −π et π.
 */
double ft_atan2(double y, double x);
/**
 * @brief Arc sinus (e_asin.c).
 * @param x Valeur.
 * @return L'angle, entre −π/2 et π/2 ; NaN hors de [−1, 1].
 */
double ft_asin(double x);
/**
 * @brief Tangente (s_tan.c).
 * @param x Angle en radians.
 * @return La tangente.
 */
double ft_tan(double x);

/**
 * @brief Nombre au hasard, suite de rand de Microsoft (germe 1 au lancement).
 * @return Un nombre entre 0 et 32767.
 */
int ft_rand(void);
/**
 * @brief Nouveau germe des tirages de ft_rand (srand de Microsoft).
 * @param seed Germe.
 */
void ft_srand(unsigned int seed);

#ifdef __cplusplus
}
#endif

#endif /* FT_MATH_H */
