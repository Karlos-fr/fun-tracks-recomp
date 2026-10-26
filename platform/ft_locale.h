/**
 * @file ft_locale.h
 * @brief Langues préférées de l'utilisateur, données par le système (Windows, Linux, macOS,
 * Android), dans son ordre de préférence.
 *
 * Origine : aucune ; ajout de la recomp (choix automatique de la langue du jeu).
 */
#ifndef FT_LOCALE_H
#define FT_LOCALE_H

#ifdef __cplusplus
extern "C" {
#endif

/** Taille d'un code de langue rangé par ft_locale_get_preferred_languages (deux ou trois lettres
 *  et le zéro final). */
#define FT_LOCALE_CODE_SIZE 4

/**
 * @brief Langues préférées de l'utilisateur, en codes ISO 639 en minuscules (« fr », « en »…),
 *        sans la région.
 * @param codes Reçoit les codes, dans l'ordre de préférence.
 * @param capacity Nombre de codes que codes peut recevoir.
 * @return Nombre de codes rangés (0 si le système n'en donne pas).
 */
int ft_locale_get_preferred_languages(char codes[][FT_LOCALE_CODE_SIZE], int capacity);

#ifdef __cplusplus
}
#endif

#endif /* FT_LOCALE_H */
