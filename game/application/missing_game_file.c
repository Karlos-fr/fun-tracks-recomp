/**
 * @file missing_game_file.c
 * @brief Fichier du jeu introuvable : message qui le nomme, puis arrêt du jeu, au lieu d'un
 *        plantage plus loin (issue 10).
 *
 * Origine : aucune ; ajout de la recomp.
 */
#include "game/application/missing_game_file.h"

#include <stdlib.h>
#include <SDL3/SDL.h>
#include "game/text/ft_language.h"
#include "platform/ft_fs.h"
#include "tests/harness/ft_harness.h"

/** Message, dans l'ordre des langues du jeu (FtLanguage) : en-tête, puis conseil. */
static const char *const k_messages[FT_LANGUAGE_COUNT][2] = {
    { "A file of the original game cannot be found:",
      "Copy all the files of the game CD, or its image (.cue, .iso), into the game folder." },
    { "Eine Datei des Originalspiels wurde nicht gefunden:",
      "Kopieren Sie alle Dateien der Spiel-CD oder ihr Abbild (.cue, .iso) in den Spielordner." },
    { "Impossibile trovare un file del gioco originale:",
      "Copia tutti i file del CD del gioco, o la sua immagine (.cue, .iso), nella cartella del gioco." },
    { "No se encuentra un archivo del juego original:",
      "Copia todos los archivos del CD del juego, o su imagen (.cue, .iso), en la carpeta del juego." },
    { "En fil från originalspelet hittades inte:",
      "Kopiera alla filer från spelets cd, eller dess avbild (.cue, .iso), till spelmappen." },
    { "Un fichier du jeu d'origine est introuvable :",
      "Copiez tous les fichiers du CD du jeu, ou son image (.cue, .iso), dans le dossier du jeu." },
};

/**
 * @brief Nomme un fichier du jeu introuvable, puis arrête le jeu (voir missing_game_file.h).
 * @param game_path Chemin du jeu du fichier.
 */
void ft_app_report_missing_game_file(const char *game_path)
{
    char real_path[1024];
    char message[2048];
    char *folder = NULL;
    const char *const *text;
    int language;
    size_t index;

    /* Chemin complet : racine des données (dossier courant par défaut) et casse retrouvée. */
    ft_fs_get_real_path(game_path, real_path, sizeof(real_path));
    if (real_path[0] != '/' && SDL_strchr(real_path, ':') == NULL) {
        folder = SDL_GetCurrentDirectory();
    }
#ifdef SDL_PLATFORM_WINDOWS
    for (index = 0; real_path[index] != '\0'; ++index) {
        if (real_path[index] == '/') {
            real_path[index] = '\\';
        }
    }
#else
    (void)index;
#endif
    language = ft_language_current();
    text = k_messages[language >= 0 && language < FT_LANGUAGE_COUNT ? language : FT_LANGUAGE_ENGLISH];
    SDL_snprintf(message, sizeof(message), "%s\n\n    %s%s\n\n%s", text[0], folder != NULL ? folder : "",
                 real_path, text[1]);
    SDL_free(folder);
    SDL_Log("%s", message);
    /* Sous le harnais, personne pour fermer le message : le journal suffit. */
    if (!ft_harness_is_active()) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Fun Tracks", message, NULL);
    }
    exit(1);
}
