/**
 * @file recomp_settings_test.c
 * @brief Banc d'essai : réécriture d'un réglage de fun_tracks_recomp.ini (platform/ft_settings),
 * dans un dossier temporaire : seule la ligne du réglage change ; un réglage absent est ajouté.
 */
#include "platform/ft_fs.h"
#include "platform/ft_settings.h"
#include "tests/units/unit_test.h"

#include <SDL3/SDL.h>
#include <string.h>

/** Contenu de départ : commentaires, fins de ligne Windows, un autre réglage. */
static const char k_initial[] = "# moteur d'affichage\r\nmoteur = 3d\r\n# langue du jeu\r\nlangue = de\r\n";
/** Contenu attendu après langue = sv puis essai = 1. */
static const char k_expected[] =
    "# moteur d'affichage\r\nmoteur = 3d\r\n# langue du jeu\r\nlangue = sv\r\nessai = 1\n";

/**
 * @brief Écrit k_initial dans un dossier temporaire, change « langue » et ajoute « essai », puis
 *        compare le fichier obtenu à k_expected.
 * @return Nombre d'échecs.
 */
int ft_unit_test_recomp_settings(void)
{
    char directory[512];
    const char *temporary = SDL_getenv("TEMP");
    size_t size = 0;
    char *text;
    int failures = 0;

    SDL_snprintf(directory, sizeof(directory), "%s/ft_settings_test_%u", temporary != NULL ? temporary : ".",
                 (unsigned)SDL_GetTicks());
    if (!SDL_CreateDirectory(directory) || !ft_fs_mount(FT_FS_SOURCE_DIRECTORY, directory)) {
        ft_unit_report("réglages de la recomp", 0, "dossier temporaire impossible : %s", directory);
        return ft_unit_summary("réglages de la recomp", 1, 1);
    }
    ft_fs_write_file(FT_SETTINGS_FILE_NAME, k_initial, sizeof(k_initial) - 1);
    if (SDL_strcmp(ft_settings_get("langue", "auto"), "de") != 0) {
        ft_unit_report("réglages de la recomp", 0, "langue lue : %s", ft_settings_get("langue", "auto"));
        ++failures;
    }
    ft_settings_set("langue", "sv");
    ft_settings_set("essai", "1");
    text = (char *)ft_fs_load_file(FT_SETTINGS_FILE_NAME, &size);
    if (text == NULL || size != sizeof(k_expected) - 1 || memcmp(text, k_expected, size) != 0) {
        ft_unit_report("réglages de la recomp", 1, "fichier obtenu : %.*s", (int)size, text != NULL ? text : "");
        ++failures;
    }
    if (SDL_strcmp(ft_settings_get("langue", "auto"), "sv") != 0) {
        ft_unit_report("réglages de la recomp", 2, "langue après changement : %s", ft_settings_get("langue", "auto"));
        ++failures;
    }
    ft_fs_free_file_contents(text);
    ft_fs_delete(FT_SETTINGS_FILE_NAME);
    ft_fs_mount(FT_FS_SOURCE_DIRECTORY, "");
    SDL_RemovePath(directory);
    return ft_unit_summary("réglages de la recomp", 3, failures);
}
