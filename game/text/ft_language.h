/**
 * @file ft_language.h
 * @brief Langue du jeu : choix du joueur, langue du système, anglais par défaut.
 *
 * Le jeu de 1997 contient six langues (menus et textes de course), rangées dans cet ordre dans
 * toutes ses tables ; la version française imposait la langue 5. La recomp prend la langue choisie
 * par le joueur (réglage « language » de fun_tracks_recomp.ini, ligne « langue » des options de
 * jeu), sinon celle du système, sinon l'anglais. Une partie du harnais part de la langue de son
 * scénario (« fr » par défaut) et n'écrit pas le réglage.
 *
 * Origine : aucune ; ajout de la recomp (docs/LANGUAGES_PLAN.md).
 */
#ifndef FT_LANGUAGE_H
#define FT_LANGUAGE_H

#ifdef __cplusplus
extern "C" {
#endif

/** Langues du jeu, dans l'ordre de ses tables (FtSettings.language). */
typedef enum FtLanguage {
    FT_LANGUAGE_ENGLISH = 0,
    FT_LANGUAGE_GERMAN = 1,
    FT_LANGUAGE_ITALIAN = 2,
    FT_LANGUAGE_SPANISH = 3,
    FT_LANGUAGE_SWEDISH = 4,
    FT_LANGUAGE_FRENCH = 5,
    FT_LANGUAGE_COUNT = 6
} FtLanguage;

/** Choix « langue du système » (réglage « language = auto »). */
#define FT_LANGUAGE_AUTO (-1)

/** Nom du réglage de fun_tracks_recomp.ini. */
#define FT_LANGUAGE_SETTING_NAME "language"

/**
 * @brief Code ISO 639-1 d'une langue du jeu.
 * @param language Langue (FtLanguage).
 * @return « en », « de », « it », « es », « sv » ou « fr » ; « auto » pour FT_LANGUAGE_AUTO.
 */
const char *ft_language_code(int language);

/**
 * @brief Langue du jeu d'un code de langue (« fr », « fr_CA », « FR »…).
 * @param code Code ISO 639-1, suivi ou non d'une région.
 * @return La langue, FT_LANGUAGE_AUTO pour « auto », -2 si le code n'est pas une langue du jeu.
 */
int ft_language_from_code(const char *code);

/**
 * @brief Langue du système : la première des langues préférées de l'utilisateur que le jeu
 *        connaît, sinon l'anglais.
 * @return La langue (FtLanguage).
 */
int ft_language_detect_system(void);

/**
 * @brief Choix du joueur, lu dans fun_tracks_recomp.ini au premier appel (langue du scénario dans
 *        le harnais).
 * @return FT_LANGUAGE_AUTO ou une langue (FtLanguage).
 */
int ft_language_get_choice(void);

/**
 * @brief Change le choix du joueur et l'écrit dans fun_tracks_recomp.ini.
 * @param choice FT_LANGUAGE_AUTO ou une langue (FtLanguage).
 */
void ft_language_set_choice(int choice);

/**
 * @brief Langue à employer : choisie par le joueur, sinon celle du système (anglais si le système
 *        parle une autre langue ; langue du scénario dans le harnais).
 * @return La langue (FtLanguage).
 */
int ft_language_current(void);

#ifdef __cplusplus
}
#endif

#endif /* FT_LANGUAGE_H */
