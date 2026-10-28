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
/** Non nul : le fichier n'est ni lu ni écrit (harnais). */
static int s_is_detached;

/** @brief Détache les réglages de leur fichier (voir ft_settings.h). */
void ft_settings_detach(void)
{
    s_is_detached = 1;
    s_is_loaded = 1;
    s_setting_count = 0;
}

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

/**
 * @brief Change un réglage et l'écrit dans le fichier : la ligne du réglage est remplacée (ou
 *        ajoutée à la fin) ; les autres lignes et les commentaires sont gardés.
 * @param name Nom du réglage.
 * @param value Nouvelle valeur.
 * @return 1 si le fichier est écrit, 0 sinon (la valeur reste changée pour cette partie).
 */
int ft_settings_set(const char *name, const char *value)
{
    size_t size = 0;
    char *text;
    char *output;
    size_t output_length = 0;
    size_t capacity;
    const char *line;
    const char *end;
    int is_written = 0;
    int index;
    long written;

    if (!s_is_loaded) {
        load_settings();
    }
    for (index = 0; index < s_setting_count; ++index) {
        if (SDL_strcasecmp(s_settings[index].name, name) == 0) {
            break;
        }
    }
    if (index == s_setting_count && s_setting_count < MAX_SETTINGS) {
        copy_trimmed(s_settings[index].name, name, name + SDL_strlen(name));
        ++s_setting_count;
    }
    if (index < s_setting_count) {
        copy_trimmed(s_settings[index].value, value, value + SDL_strlen(value));
    }

    if (s_is_detached) {
        return 0;
    }
    /* Le fichier est réécrit ligne par ligne : seule la ligne du réglage change. */
    text = (char *)ft_fs_load_file(FT_SETTINGS_FILE_NAME, &size);
    capacity = size + SDL_strlen(name) + SDL_strlen(value) + 8;
    output = (char *)SDL_malloc(capacity);
    if (output == NULL) {
        ft_fs_free_file_contents(text);
        return 0;
    }
    line = text;
    end = text != NULL ? text + size : NULL;
    while (line != NULL && line < end) {
        const char *line_end = line;
        const char *next;
        char line_name[MAX_TEXT];
        char *comment;
        char *equal;

        while (line_end < end && *line_end != '\n') {
            ++line_end;
        }
        next = line_end < end ? line_end + 1 : line_end;
        comment = find_char((char *)line, (char *)line_end, '#');
        equal = find_char((char *)line, comment != NULL ? comment : (char *)line_end, '=');
        line_name[0] = '\0';
        if (equal != NULL) {
            copy_trimmed(line_name, line, equal);
        }
        if (!is_written && line_name[0] != '\0' && SDL_strcasecmp(line_name, name) == 0) {
            int has_carriage_return = line_end > line && line_end[-1] == '\r';

            output_length += (size_t)SDL_snprintf(output + output_length, capacity - output_length,
                                                  "%s = %s%s", name, value, has_carriage_return ? "\r" : "");
            if (line_end < end) {
                output[output_length++] = '\n';
            }
            is_written = 1;
        } else {
            SDL_memcpy(output + output_length, line, (size_t)(next - line));
            output_length += (size_t)(next - line);
        }
        line = next;
    }
    if (!is_written) {
        if (output_length > 0 && output[output_length - 1] != '\n') {
            output[output_length++] = '\n';
        }
        output_length += (size_t)SDL_snprintf(output + output_length, capacity - output_length, "%s = %s\n",
                                              name, value);
    }
    written = ft_fs_write_file(FT_SETTINGS_FILE_NAME, output, output_length);
    SDL_free(output);
    ft_fs_free_file_contents(text);
    return written == (long)output_length;
}
