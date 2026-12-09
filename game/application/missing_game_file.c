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
 * Conseil quand un dossier porte le nom du fichier (issue 17) : le contenu d'un pack de textures, dont
 * les dossiers reprennent les noms des fichiers du jeu, décompressé à la racine au lieu de packs\.
 */
static const char *const k_folder_advice[FT_LANGUAGE_COUNT] = {
    "A folder has this name, so the game file cannot be there. It probably comes from a texture pack "
    "unzipped in the wrong place: delete that folder, copy the original file back, and put the pack "
    "in the packs folder (unzip the pack's zip as it is into the game folder).",
    "Ein Ordner hat diesen Namen, daher kann die Spieldatei nicht dort liegen. Er stammt "
    "wahrscheinlich aus einem falsch entpackten Texturpaket: Ordner löschen, Originaldatei zurück"
    "kopieren und das Paket in den Ordner packs legen (sein Zip unverändert in den Spielordner "
    "entpacken).",
    "Una cartella ha questo nome, quindi il file del gioco non può esserci. Viene probabilmente da un "
    "pacchetto di texture estratto nel posto sbagliato: elimina la cartella, ricopia il file originale "
    "e metti il pacchetto nella cartella packs (estrai il suo zip così com'è nella cartella del gioco).",
    "Una carpeta tiene este nombre, así que el archivo del juego no puede estar allí. Viene "
    "probablemente de un pack de texturas descomprimido en el lugar equivocado: borra esa carpeta, "
    "vuelve a copiar el archivo original y pon el pack en la carpeta packs (descomprime su zip tal "
    "cual en la carpeta del juego).",
    "En mapp har detta namn, så spelfilen kan inte ligga där. Den kommer troligen från ett "
    "texturpaket som packats upp på fel ställe: ta bort mappen, kopiera tillbaka originalfilen och "
    "lägg paketet i mappen packs (packa upp dess zip som den är i spelmappen).",
    "Un dossier porte ce nom : le fichier du jeu ne peut pas s'y trouver. Il vient sans doute d'un pack "
    "de textures décompressé au mauvais endroit : supprimez ce dossier, recopiez le fichier d'origine "
    "et placez le pack dans le dossier packs (décompressez son zip tel quel dans le dossier du jeu).",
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
    const char *advice;
    SDL_PathInfo info;
    bool folder_in_the_way;
    int language;
    size_t index;

    /* Chemin complet : racine des données (dossier courant par défaut) et casse retrouvée. */
    ft_fs_get_real_path(game_path, real_path, sizeof(real_path));
    folder_in_the_way = SDL_GetPathInfo(real_path, &info) && info.type == SDL_PATHTYPE_DIRECTORY;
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
    if (language < 0 || language >= FT_LANGUAGE_COUNT) {
        language = FT_LANGUAGE_ENGLISH;
    }
    text = k_messages[language];
    advice = folder_in_the_way ? k_folder_advice[language] : text[1];
    SDL_snprintf(message, sizeof(message), "%s\n\n    %s%s\n\n%s", text[0], folder != NULL ? folder : "",
                 real_path, advice);
    SDL_free(folder);
    SDL_Log("%s", message);
    /* Sous le harnais, personne pour fermer le message : le journal suffit. */
    if (!ft_harness_is_active()) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Fun Tracks", message, NULL);
    }
    exit(1);
}
