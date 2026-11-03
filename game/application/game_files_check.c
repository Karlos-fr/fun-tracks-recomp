/**
 * @file game_files_check.c
 * @brief Contrôle, au lancement, que le dossier du jeu contient les fichiers d'origine lus avant le
 *        premier menu ; sinon, message qui les nomme au lieu d'un plantage (issue 10).
 *
 * Origine : aucune ; ajout de la recomp.
 */
#include "game/application/game_files_check.h"

#include <SDL3/SDL.h>
#include "game/text/ft_language.h"
#include "platform/ft_fs.h"

/** Fichiers d'origine lus avant le premier menu : palettes et images du système, polices, course
 *  animée du fond des menus et sa voiture. Leur absence faisait planter le jeu sans explication. */
static const char *const k_required_files[] = {
    "LEVELS\\JAPAN\\JAPAN.COL",
    "SYS.COL",
    "N_sysgfx.pic",
    "N_sysg_2.pic",
    "fonts\\mini.lft",
    "fonts\\small.lft",
    "Baltazar\\data\\red_dark.lft",
    "Baltazar\\data\\red_lite.lft",
    "Baltazar\\data\\bluedark.lft",
    "Baltazar\\data\\bluelite.lft",
    "Baltazar\\data\\red_grey.lft",
    "Baltazar\\data\\bluegrey.lft",
    "Baltazar\\data\\Default.psq",
    "Baltazar\\data\\test.pfm",
    "Baltazar\\data\\Menucar.plc",
    "Baltazar\\data\\Menucar.msh",
    "Baltazar\\data\\Menucar.tex",
};

/** Message, dans l'ordre des langues du jeu (FtLanguage) : en-tête, conseil, libellé du dossier. */
static const char *const k_messages[FT_LANGUAGE_COUNT][3] = {
    { "Some files of the original game are missing from the game folder:",
      "Copy the whole content of your Fun Tracks installation folder into this folder.",
      "Game folder:" },
    { "Im Spielordner fehlen Dateien des Originalspiels:",
      "Kopieren Sie den gesamten Inhalt Ihres Fun-Tracks-Installationsordners in diesen Ordner.",
      "Spielordner:" },
    { "Nella cartella del gioco mancano alcuni file del gioco originale:",
      "Copia tutto il contenuto della cartella di installazione di Fun Tracks in questa cartella.",
      "Cartella del gioco:" },
    { "Faltan archivos del juego original en la carpeta del juego:",
      "Copia todo el contenido de la carpeta de instalación de Fun Tracks en esta carpeta.",
      "Carpeta del juego:" },
    { "Filer från originalspelet saknas i spelmappen:",
      "Kopiera hela innehållet i installationsmappen för Fun Tracks till den här mappen.",
      "Spelmapp:" },
    { "Des fichiers du jeu d'origine manquent dans le dossier du jeu :",
      "Copiez tout le contenu du dossier d'installation de Fun Tracks dans ce dossier.",
      "Dossier du jeu :" },
};

/**
 * @brief Contrôle les fichiers d'origine lus avant le premier menu (voir game_files_check.h).
 * @return 1 si tous sont là, 0 s'il en manque.
 */
int ft_app_check_game_files(void)
{
    char missing[1024] = "";
    char message[2048];
    char *folder;
    const char *const *text;
    int language;
    size_t index;

    for (index = 0; index < SDL_arraysize(k_required_files); ++index) {
        if (!ft_fs_exists(k_required_files[index])) {
            SDL_strlcat(missing, "    ", sizeof(missing));
            SDL_strlcat(missing, k_required_files[index], sizeof(missing));
            SDL_strlcat(missing, "\n", sizeof(missing));
        }
    }
    if (missing[0] == '\0') {
        return 1;
    }
    language = ft_language_current();
    text = k_messages[language >= 0 && language < FT_LANGUAGE_COUNT ? language : FT_LANGUAGE_ENGLISH];
    folder = SDL_GetCurrentDirectory();
    SDL_snprintf(message, sizeof(message), "%s\n\n%s\n%s\n\n%s\n%s", text[0], missing, text[1], text[2],
                 folder != NULL ? folder : "?");
    SDL_free(folder);
    SDL_Log("%s", message);
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Fun Tracks", message, NULL);
    return 0;
}
