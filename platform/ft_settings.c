/**
 * @file ft_settings.c
 * @brief Lecture du fichier de réglages de la recomp (fun_tracks_recomp.ini).
 *
 * Origine : aucune ; réglages ajoutés par la recomp (choix du moteur d'affichage, étape 7.5).
 */
#include "platform/ft_settings.h"

#include <SDL3/SDL.h>

#include "platform/ft_fs.h"

/** Nombre maximal de réglages gardés. */
#define MAX_SETTINGS 32
/** Longueur maximale d'un nom ou d'une valeur. */
#define MAX_TEXT 64

/** Un réglage lu : nom et valeur, en minuscules, sans blancs autour. */
typedef struct Setting {
    char name[MAX_TEXT];
    char value[MAX_TEXT];
} Setting;

/** Réglages lus. */
static Setting s_settings[MAX_SETTINGS];
/** Nombre de réglages lus. */
static int s_setting_count;
/** Non nul une fois le fichier lu (ou absent). */
static int s_is_loaded;

/** @brief Copie un morceau de texte sans les blancs autour, en minuscules. */
static void copy_trimmed(char *destination, const char *start, const char *end)
{
    size_t length = 0;

    while (start < end && (*start == ' ' || *start == '\t')) {
        ++start;
    }
    while (end > start && (end[-1] == ' ' || end[-1] == '\t' || end[-1] == '\r')) {
        --end;
    }
    while (start < end && length + 1 < MAX_TEXT) {
        destination[length++] = (char)SDL_tolower((unsigned char)*start++);
    }
    destination[length] = '\0';
}

/** @brief Premier caractère c entre start et end, ou NULL. */
static char *find_char(char *start, char *end, char c)
{
    while (start < end) {
        if (*start == c) {
            return start;
        }
        ++start;
    }
    return NULL;
}

/** @brief Lit le fichier de réglages, ligne par ligne. */
static void load_settings(void)
{
    size_t size = 0;
    /* Lu par ft_fs : à côté des données du jeu, sur toutes les plateformes. */
    char *text = (char *)ft_fs_load_file(FT_SETTINGS_FILE_NAME, &size);
    char *line;
    char *end;

    s_is_loaded = 1;
    if (text == NULL) {
        return;
    }
    line = text;
    end = text + size;
    while (line < end && s_setting_count < MAX_SETTINGS) {
        char *line_end = line;
        char *equal;
        char *comment;

        while (line_end < end && *line_end != '\n') {
            ++line_end;
        }
        comment = find_char(line, line_end, '#');
        equal = find_char(line, comment != NULL ? comment : line_end, '=');
        if (equal != NULL) {
            Setting *setting = &s_settings[s_setting_count];

            copy_trimmed(setting->name, line, equal);
            copy_trimmed(setting->value, equal + 1, comment != NULL ? comment : line_end);
            if (setting->name[0] != '\0') {
                ++s_setting_count;
            }
        }
        line = line_end + 1;
    }
    ft_fs_free_file_contents(text);
}

/**
 * @brief Valeur d'un réglage.
 * @param name Nom du réglage.
 * @param default_value Valeur rendue si le fichier ou le réglage manque.
 * @return La valeur lue (texte gardé jusqu'à la fin du programme) ou default_value.
 * @note Le fichier est lu au premier appel.
 */
const char *ft_settings_get(const char *name, const char *default_value)
{
    int index;

    if (!s_is_loaded) {
        load_settings();
    }
    for (index = 0; index < s_setting_count; ++index) {
        if (SDL_strcasecmp(s_settings[index].name, name) == 0) {
            return s_settings[index].value;
        }
    }
    return default_value;
}
