/**
 * @file recomp_settings_test.c
 * @brief Banc des réglages : création, migration des clés, conservation du texte, casse des valeurs
 * libres, écriture groupée et détachement.
 *
 * Origine : aucune ; ajout de la recomp.
 */
#include "platform/ft_fs.h"
#include "platform/ft_settings.h"
#include "render/ft_render_options.h"
#include "tests/units/unit_test.h"

#include <SDL3/SDL.h>
#include <string.h>

/** Ancien fichier : commentaires, blancs, casse, fins Windows et dernière ligne sans saut. */
static const char k_initial[] =
    "# moteur d'affichage\r\n  MOTEUR\t= 3d # choix du joueur\r\n"
    "# langue du jeu\r\nlangue = de\r\nCustomKey = AbC\r\nmeteo = pluie";
/** Migration attendue, avec traduction des valeurs, sans perdre les commentaires ni les clés inconnues. */
static const char k_migrated[] =
    "# moteur d'affichage\r\n  engine=3d # choix du joueur\r\n"
    "# langue du jeu\r\nlanguage=de\r\nCustomKey=AbC\r\nweather=rain";
/** Réécriture et ajout attendus après la migration. */
static const char k_expected[] =
    "# moteur d'affichage\r\n  engine=vulkan # choix du joueur\r\n"
    "# langue du jeu\r\nlanguage=sv\r\nCustomKey=AbC\r\nweather=rain\ntrial=1\n";

/**
 * @brief Compare le contenu réel du fichier à un texte attendu.
 * @param expected Contenu attendu, terminé par zéro.
 * @param trial Numéro de l'essai pour le diagnostic.
 * @return 1 si le contenu diffère, 0 sinon.
 */
static int check_contents(const char *expected, int trial)
{
    size_t size = 0;
    char *text = (char *)ft_fs_load_file(FT_SETTINGS_FILE_NAME, &size);
    int failure = size != strlen(expected) ||
                  (size > 0 && (text == NULL || memcmp(text, expected, size) != 0));

    if (failure) {
        ft_unit_report("réglages de la recomp", trial, "fichier obtenu : %.*s", (int)size,
                       text != NULL ? text : "");
    }
    ft_fs_free_file_contents(text);
    return failure;
}

/**
 * @brief Exerce le fichier de réglages dans un dossier temporaire, sans les données du joueur.
 * @return Nombre de bancs en échec (0 ou 1).
 */
int ft_unit_test_recomp_settings(void)
{
    char directory[512];
    const char *temporary = SDL_getenv("TEMP");
    size_t size = 0;
    char *text;
    int failures = 0;
    int option;
    int setting_count = 0;
    size_t index;

    SDL_snprintf(directory, sizeof(directory), "%s/ft_settings_test_%llu", temporary != NULL ? temporary : ".",
                 (unsigned long long)SDL_GetPerformanceCounter());
    if (!SDL_CreateDirectory(directory) || !ft_fs_mount(FT_FS_SOURCE_DIRECTORY, directory)) {
        ft_unit_report("réglages de la recomp", 0, "dossier temporaire impossible : %s", directory);
        return ft_unit_summary("réglages de la recomp", 1, 1);
    }
    /* Premier accès : le fichier complet est créé et les valeurs correspondent au comportement initial. */
    if (SDL_strcmp(ft_settings_get("language", "absent"), "auto") != 0 ||
        SDL_strcmp(ft_settings_get("engine", "absent"), "software") != 0 ||
        SDL_strcmp(ft_settings_get("aspect_ratio", "absent"), "wide") != 0 ||
        SDL_strcmp(ft_settings_get("menu_demo", "absent"), "yes") != 0 ||
        SDL_strcmp(ft_settings_get("gamepad_keyboard", "absent"), "1") != 0) {
        ft_unit_report("réglages de la recomp", 0, "valeurs par défaut incorrectes");
        ++failures;
    }
    text = (char *)ft_fs_load_file(FT_SETTINGS_FILE_NAME, &size);
    for (index = 0; text != NULL && index < size; ++index) {
        if ((text[index] == '=' && ((index > 0 && text[index - 1] == ' ') ||
                                    (index + 1 < size && text[index + 1] == ' ')))) {
            ++failures;
        }
        if (text[index] == '=') {
            ++setting_count;
        }
    }
    if (text == NULL || setting_count != 49 ||
        SDL_strcmp(ft_settings_get("weather", "absent"), "original") != 0 ||
        SDL_strcmp(ft_settings_get("fps_counter", "absent"), "no") != 0) {
        ft_unit_report("réglages de la recomp", 1, "fichier par défaut incomplet ou absent");
        ++failures;
    }
    ft_fs_free_file_contents(text);
    /* Améliorations du rendu inactives par défaut (image d'origine), sauf les images par seconde : au-delà
     * de 36, elles n'ajoutent que des images entre deux pas du jeu, sans rien changer à l'image. */
    for (option = 0; option < FT_RENDER_OPTION_COUNT; ++option) {
        if (option != FT_RENDER_OPTION_FRAME_RATE && ft_render_option_get(option) != 0) {
            ft_unit_report("réglages de la recomp", 2, "option graphique %d active par défaut", option);
            ++failures;
        }
    }

    ft_fs_write_file(FT_SETTINGS_FILE_NAME, k_initial, sizeof(k_initial) - 1);
    ft_settings_reload();
    failures += check_contents(k_migrated, 3);
    if (SDL_strcmp(ft_settings_get("LANGUAGE", "auto"), "de") != 0 ||
        SDL_strcmp(ft_settings_get("moteur", "absent"), "3d") != 0 ||
        SDL_strcmp(ft_settings_get("weather", "absent"), "rain") != 0) {
        ft_unit_report("réglages de la recomp", 4, "réglages perdus pendant la migration");
        ++failures;
    }
    if (!ft_settings_set("language", "sv") || !ft_settings_set("moteur", "vulkan") ||
        !ft_settings_set("trial", "1")) {
        ft_unit_report("réglages de la recomp", 5, "écriture impossible");
        ++failures;
    }
    failures += check_contents(k_expected, 6);
    ft_settings_reload();
    failures += check_contents(k_expected, 7);
    if (SDL_strcmp(ft_settings_get("language", "auto"), "sv") != 0) {
        ft_unit_report("réglages de la recomp", 8, "langue perdue au rechargement");
        ++failures;
    }
    /* Les scénarios anciens et nouveaux continuent de régler les mêmes options. */
    if (!ft_render_option_set_by_name("eclairage", "dynamique") ||
        ft_render_option_get(FT_RENDER_OPTION_LIGHTING) != 1 ||
        !ft_render_option_set_by_name("lighting", "original") ||
        ft_render_option_get(FT_RENDER_OPTION_LIGHTING) != 0) {
        ft_unit_report("réglages de la recomp", 9, "compatibilité des scénarios perdue");
        ++failures;
    }
    ft_fs_write_file(FT_SETTINGS_FILE_NAME, "weather = pluie\nengine = logiciel\n", sizeof("weather = pluie\nengine = logiciel\n") - 1);
    ft_settings_reload();
    failures += check_contents("weather=rain\nengine=software\n", 13);
    if (!ft_settings_set("weather", "neige")) {
        ++failures;
    }
    failures += check_contents("weather=snow\nengine=software\n", 14);
    /* Un texte libre (nom de joueur) garde sa casse ; un choix fermé est rangé en minuscules. */
    if (!ft_settings_set("player1_name", "JeanDupont") || !ft_settings_set("weather", "STORM") ||
        SDL_strcmp(ft_settings_get("player1_name", ""), "JeanDupont") != 0 ||
        SDL_strcmp(ft_settings_get("weather", ""), "storm") != 0) {
        ft_unit_report("réglages de la recomp", 15, "casse des valeurs mal gardée");
        ++failures;
    }
    ft_settings_reload();
    if (SDL_strcmp(ft_settings_get("player1_name", ""), "JeanDupont") != 0) {
        ft_unit_report("réglages de la recomp", 16, "nom de joueur changé à la relecture");
        ++failures;
    }
    /* Un groupe de changements n'écrit le fichier qu'à sa fin, en une fois. */
    ft_settings_begin_changes();
    ft_settings_set("weather", "rain");
    ft_settings_set("player1_name", "Ana");
    failures += check_contents("weather=storm\nengine=software\nplayer1_name=JeanDupont\n", 17);
    if (!ft_settings_end_changes()) {
        ++failures;
    }
    failures += check_contents("weather=rain\nengine=software\nplayer1_name=Ana\n", 18);
    if (ft_fs_exists(FT_SETTINGS_FILE_NAME ".new")) {
        ft_unit_report("réglages de la recomp", 19, "fichier temporaire laissé");
        ++failures;
    }
    /* Un fichier existant vide reste vide : aucune remise à zéro des choix du joueur. */
    ft_fs_write_file(FT_SETTINGS_FILE_NAME, "", 0);
    ft_settings_reload();
    failures += check_contents("", 10);
    ft_fs_delete(FT_SETTINGS_FILE_NAME);
    /* L'échec de création (un dossier porte le nom du fichier) laisse les valeurs de secours utilisables. */
    SDL_snprintf(directory + strlen(directory), sizeof(directory) - strlen(directory), "/%s", FT_SETTINGS_FILE_NAME);
    SDL_CreateDirectory(directory);
    ft_settings_reload();
    if (SDL_strcmp(ft_settings_get("language", "auto"), "auto") != 0 ||
        ft_settings_set("language", "de") != 0 ||
        SDL_strcmp(ft_settings_get("language", "auto"), "de") != 0) {
        ft_unit_report("réglages de la recomp", 11, "échec d'écriture mal géré");
        ++failures;
    }
    SDL_RemovePath(directory);
    directory[strlen(directory) - strlen(FT_SETTINGS_FILE_NAME) - 1] = '\0';

    ft_settings_detach();
    ft_settings_reload();
    ft_settings_set("language", "fr");
    if (ft_fs_exists(FT_SETTINGS_FILE_NAME) ||
        SDL_strcmp(ft_settings_get("language", "auto"), "fr") != 0) {
        ft_unit_report("réglages de la recomp", 12, "le harnais a touché le fichier");
        ++failures;
    }
    ft_fs_mount(FT_FS_SOURCE_DIRECTORY, "");
    SDL_RemovePath(directory);
    return ft_unit_summary("réglages de la recomp", 20, failures);
}
