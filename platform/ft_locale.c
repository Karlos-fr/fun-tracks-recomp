/**
 * @file ft_locale.c
 * @brief Langues préférées de l'utilisateur, par SDL (même code sur toutes les plates-formes).
 *
 * Origine : aucune ; ajout de la recomp (choix automatique de la langue du jeu).
 */
#include "platform/ft_locale.h"

#include <SDL3/SDL.h>

/**
 * @brief Langues préférées de l'utilisateur, en codes ISO 639 en minuscules (« fr », « en »…),
 *        sans la région.
 * @param codes Reçoit les codes, dans l'ordre de préférence.
 * @param capacity Nombre de codes que codes peut recevoir.
 * @return Nombre de codes rangés (0 si le système n'en donne pas).
 */
int ft_locale_get_preferred_languages(char codes[][FT_LOCALE_CODE_SIZE], int capacity)
{
    int locale_count = 0;
    int stored = 0;
    int index;
    SDL_Locale **locales = SDL_GetPreferredLocales(&locale_count);

    if (locales == NULL) {
        return 0;
    }
    for (index = 0; index < locale_count && stored < capacity; ++index) {
        const char *language = locales[index]->language;
        int length = 0;

        if (language == NULL) {
            continue;
        }
        while (language[length] != '\0' && length < FT_LOCALE_CODE_SIZE - 1) {
            codes[stored][length] = (char)SDL_tolower((unsigned char)language[length]);
            ++length;
        }
        codes[stored][length] = '\0';
        if (length > 0) {
            ++stored;
        }
    }
    SDL_free(locales);
    return stored;
}
