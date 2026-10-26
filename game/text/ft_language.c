/**
 * @file ft_language.c
 * @brief Langue du jeu : choix du joueur, langue du système, anglais par défaut.
 *
 * Origine : aucune ; ajout de la recomp (docs/LANGUAGES_PLAN.md).
 */
#include "game/text/ft_language.h"

#include <ctype.h>
#include <string.h>

#include "platform/ft_locale.h"
#include "platform/ft_settings.h"
#include "tests/harness/ft_harness.h"

/** Codes ISO 639-1 des langues du jeu, dans l'ordre de ses tables. */
static const char *const s_language_codes[FT_LANGUAGE_COUNT] = { "en", "de", "it", "es", "sv", "fr" };

/** Nombre de langues préférées du système examinées. */
#define PREFERRED_LANGUAGE_COUNT 8

/** Choix du joueur ; s_is_choice_loaded à 0 tant qu'il n'est pas lu. */
static int s_choice = FT_LANGUAGE_AUTO;
static int s_is_choice_loaded;
/** Langue du système, cherchée une fois (-1 : pas encore cherchée). */
static int s_system_language = -1;

/**
 * @brief Code ISO 639-1 d'une langue du jeu.
 * @param language Langue (FtLanguage).
 * @return « en », « de », « it », « es », « sv » ou « fr » ; « auto » pour FT_LANGUAGE_AUTO.
 */
const char *ft_language_code(int language)
{
    if (language >= 0 && language < FT_LANGUAGE_COUNT) {
        return s_language_codes[language];
    }
    return "auto";
}

/**
 * @brief Langue du jeu d'un code de langue (« fr », « fr_CA », « FR »…).
 * @param code Code ISO 639-1, suivi ou non d'une région.
 * @return La langue, FT_LANGUAGE_AUTO pour « auto », -2 si le code n'est pas une langue du jeu.
 */
int ft_language_from_code(const char *code)
{
    char letters[3];
    int language;

    if (code == NULL) {
        return -2;
    }
    if (strcmp(code, "auto") == 0 || strcmp(code, "AUTO") == 0) {
        return FT_LANGUAGE_AUTO;
    }
    /* Deux lettres, puis la fin ou une région (« fr_CA », « fr-CA »). */
    if (code[0] == '\0' || code[1] == '\0' || isalpha((unsigned char)code[2])) {
        return -2;
    }
    letters[0] = (char)tolower((unsigned char)code[0]);
    letters[1] = (char)tolower((unsigned char)code[1]);
    letters[2] = '\0';
    for (language = 0; language < FT_LANGUAGE_COUNT; ++language) {
        if (strcmp(letters, s_language_codes[language]) == 0) {
            return language;
        }
    }
    return -2;
}

/**
 * @brief Langue du système : la première des langues préférées de l'utilisateur que le jeu
 *        connaît, sinon l'anglais.
 * @return La langue (FtLanguage).
 */
int ft_language_detect_system(void)
{
    char codes[PREFERRED_LANGUAGE_COUNT][FT_LOCALE_CODE_SIZE];
    int count;
    int index;

    if (s_system_language >= 0) {
        return s_system_language;
    }
    s_system_language = FT_LANGUAGE_ENGLISH;
    count = ft_locale_get_preferred_languages(codes, PREFERRED_LANGUAGE_COUNT);
    for (index = 0; index < count; ++index) {
        int language = ft_language_from_code(codes[index]);

        if (language >= 0) {
            s_system_language = language;
            break;
        }
    }
    return s_system_language;
}

/**
 * @brief Choix du joueur, lu dans fun_tracks_recomp.ini au premier appel (langue du scénario dans
 *        le harnais).
 * @return FT_LANGUAGE_AUTO ou une langue (FtLanguage).
 */
int ft_language_get_choice(void)
{
    if (!s_is_choice_loaded) {
        const char *harness_code = ft_harness_language_code();
        int choice = ft_language_from_code(harness_code != NULL ? harness_code
                                                                : ft_settings_get(FT_LANGUAGE_SETTING_NAME, "auto"));

        s_choice = choice >= 0 ? choice : FT_LANGUAGE_AUTO;
        s_is_choice_loaded = 1;
    }
    return s_choice;
}

/**
 * @brief Change le choix du joueur et l'écrit dans fun_tracks_recomp.ini.
 * @param choice FT_LANGUAGE_AUTO ou une langue (FtLanguage).
 */
void ft_language_set_choice(int choice)
{
    if (choice < FT_LANGUAGE_AUTO || choice >= FT_LANGUAGE_COUNT) {
        choice = FT_LANGUAGE_AUTO;
    }
    s_choice = choice;
    s_is_choice_loaded = 1;
    /* Les parties du harnais n'écrivent pas les réglages du joueur. */
    if (ft_harness_language_code() == NULL) {
        ft_settings_set(FT_LANGUAGE_SETTING_NAME, ft_language_code(choice));
    }
}

/**
 * @brief Langue à employer : choisie par le joueur, sinon celle du système (anglais si le système
 *        parle une autre langue ; langue du scénario dans le harnais).
 * @return La langue (FtLanguage).
 */
int ft_language_current(void)
{
    const char *harness_code = ft_harness_language_code();
    int choice = ft_language_get_choice();

    if (choice >= 0) {
        return choice;
    }
    if (harness_code != NULL) {
        /* Harnais : « auto » vaut la langue du scénario, pas celle du système. */
        choice = ft_language_from_code(harness_code);
        return choice >= 0 ? choice : FT_LANGUAGE_FRENCH;
    }
    return ft_language_detect_system();
}
