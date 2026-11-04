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
#define FT_SETTINGS_MAX_COUNT 256
/** Longueur maximale d'un nom ou d'une valeur. */
#define FT_SETTINGS_TEXT_CAPACITY 64

/** Un réglage lu : nom en minuscules et valeur, sans blancs autour. Les valeurs des réglages de la
 *  recomp (choix fermés) sont en minuscules ; les autres (noms des joueurs...) gardent leur casse. */
typedef struct FtSetting {
    char name[FT_SETTINGS_TEXT_CAPACITY];  /**< Clé canonique du réglage. */
    char value[FT_SETTINGS_TEXT_CAPACITY]; /**< Valeur lue ou choisie pour la session. */
} FtSetting;

/** Réglages lus. */
static FtSetting s_settings[FT_SETTINGS_MAX_COUNT];
/** Nombre de réglages lus. */
static int s_setting_count;
/** Réglages changés depuis la dernière écriture du fichier (ft_settings_begin_changes). */
static unsigned char s_is_pending[FT_SETTINGS_MAX_COUNT];
/** Profondeur des groupes de changements ouverts ; le fichier est écrit quand elle revient à 0. */
static int s_change_depth;
/** Non nul une fois le fichier lu (ou absent). */
static int s_is_loaded;
/** Non nul : le fichier n'est ni lu ni écrit (harnais). */
static int s_is_detached;

/** Une clé actuelle, son ancien nom et sa valeur au premier lancement. */
typedef struct FtSettingDefault {
    const char *name;          /**< Clé anglaise. */
    const char *legacy_name;   /**< Ancienne clé, ou NULL si elle ne change pas. */
    const char *value;         /**< Valeur par défaut, indépendante de la langue du jeu. */
} FtSettingDefault;

/** Toutes les options persistantes de la recomp ; les valeurs existantes sont conservées. */
static const FtSettingDefault s_defaults[] = {
    { "engine", "moteur", "software" },
    { "aspect_ratio", "format", "wide" },
    { "language", "langue", "auto" },
    { "menu_demo", "demo", "yes" },
    { "gamepad_keyboard", "manette_clavier", "1" },
    { "filtering", "filtrage", "nearest" },
    { "mipmaps", NULL, "no" },
    { "anisotropy", "anisotrope", "no" },
    { "sharpness", "nettete", "no" },
    { "antialiasing", "anticrenelage", "no" },
    { "smooth_interface", "lissage_interface", "no" },
    { "texture_pack", "textures", "none" },
    { "weather", "meteo", "original" },
    { "weather_camera", "meteo_camera", "no" },
    { "lighting", "eclairage", "original" },
    { "shadows", "ombres", "original" },
    { "reflections", "reflets", "no" },
    { "rain_ripples", "impacts_pluie", "no" },
    { "relief", NULL, "no" },
    { "round_wheels", "roues_rondes", "no" },
    { "time_of_day", "moment", "original" },
    { "sky", "ciel", "original" },
    { "light_balance", NULL, "soft" },
    { "sun_height", NULL, "original" },
    { "sun_direction", NULL, "original" },
    { "moon_phase", NULL, "original" },
    { "soft_shadows", NULL, "no" },
    { "film_look", NULL, "no" },
    { "bloom", NULL, "no" },
    { "god_rays", NULL, "no" },
    { "ambient_occlusion", NULL, "no" },
    { "clouds", NULL, "original" },
    { "rain_amount", NULL, "original" },
    { "wind", NULL, "no" },
    { "frame_rate", NULL, "max" },
    { "fps_counter", "compteur_fps", "no" },
    { "menu_size", NULL, "normal" },
    { "suspension", NULL, "no" },
    { "smooth_surfaces", NULL, "no" },
    { "rounded_shapes", NULL, "no" },
    { "camera_shake", NULL, "no" },
    { "check_updates", NULL, "yes" },
    { "3dfx_effects", NULL, "original" },
    { "3dfx_scenery", NULL, "original" },
    { "3dfx_rain", NULL, "original" },
    { "3dfx_shadows", NULL, "original" },
    { "3dfx_colors", NULL, "24bit" },
    { "network_port", NULL, "17970" },
    { "network_address", NULL, "" },
};

/**
 * @brief Retrouve la clé anglaise d'un réglage, en acceptant les anciens noms.
 * @param name Clé lue ou demandée.
 * @return Clé canonique, ou name pour une clé inconnue.
 */
const char *ft_settings_canonical_name(const char *name)
{
    size_t index;

    for (index = 0; index < SDL_arraysize(s_defaults); ++index) {
        const FtSettingDefault *setting = &s_defaults[index];

        if (SDL_strcasecmp(name, setting->name) == 0 ||
            (setting->legacy_name != NULL && SDL_strcasecmp(name, setting->legacy_name) == 0)) {
            return setting->name;
        }
    }
    return name;
}

/** Une valeur historique et son équivalent anglais, pour les clés connues seulement. */
typedef struct FtSettingValueAlias {
    const char *legacy; /**< Valeur historique. */
    const char *english; /**< Valeur anglaise. */
} FtSettingValueAlias;

/** Traductions des valeurs historiques communes aux réglages de la recomp. */
static const FtSettingValueAlias s_value_aliases[] = {
    { "logiciel", "software" },
    { "large", "wide" },
    { "oui", "yes" },
    { "non", "no" },
    { "net", "nearest" },
    { "lisse", "smooth" },
    { "origine", "original" },
    { "faible", "low" },
    { "moyenne", "medium" },
    { "pluie", "rain" },
    { "orage", "storm" },
    { "neige", "snow" },
    { "dynamique", "dynamic" },
    { "simples", "simple" },
    { "detaillees", "detailed" },
    { "complets", "full" },
    { "jour", "day" },
    { "crepuscule", "dusk" },
    { "nuit", "night" },
};

/**
 * @brief Traduit une valeur historique d'un réglage connu en anglais.
 * @param name Clé actuelle ou ancienne du réglage.
 * @param value Valeur lue ou demandée.
 * @return Valeur anglaise, ou value si elle ne nécessite pas de traduction.
 */
const char *ft_settings_canonical_value(const char *name, const char *value)
{
    size_t index;
    const char *canonical = ft_settings_canonical_name(name);
    int is_known = 0;

    for (index = 0; index < SDL_arraysize(s_defaults); ++index) {
        if (SDL_strcasecmp(canonical, s_defaults[index].name) == 0) {
            is_known = 1;
            break;
        }
    }
    if (is_known) {
        for (index = 0; index < SDL_arraysize(s_value_aliases); ++index) {
            if (SDL_strcasecmp(value, s_value_aliases[index].legacy) == 0) {
                return s_value_aliases[index].english;
            }
        }
    }
    return value;
}

/** @brief Détache les réglages de leur fichier (voir ft_settings.h). */
void ft_settings_detach(void)
{
    s_is_detached = 1;
    s_is_loaded = 1;
    s_setting_count = 0;
}

/**
 * @brief Copie un morceau de texte sans les blancs autour, en minuscules ou tel quel.
 * @param destination Reçoit le texte.
 * @param start Début du morceau.
 * @param end Fin du morceau (exclue).
 * @param is_lowered Non nul : en minuscules (clés, choix fermés).
 */
static void copy_text(char *destination, const char *start, const char *end, int is_lowered)
{
    size_t length = 0;

    while (start < end && (*start == ' ' || *start == '\t')) {
        ++start;
    }
    while (end > start && (end[-1] == ' ' || end[-1] == '\t' || end[-1] == '\r')) {
        --end;
    }
    while (start < end && length + 1 < FT_SETTINGS_TEXT_CAPACITY) {
        unsigned char c = (unsigned char)*start++;

        destination[length++] = (char)(is_lowered ? SDL_tolower(c) : c);
    }
    destination[length] = '\0';
}

/**
 * @brief Dit si une clé est un réglage de la recomp (s_defaults) : ses valeurs sont des choix fermés,
 *        rangés en minuscules ; les valeurs des autres clés (noms des joueurs...) gardent leur casse.
 * @param name Clé canonique.
 * @return Non nul pour un réglage de la recomp.
 */
static int is_recomp_setting(const char *name)
{
    size_t index;

    for (index = 0; index < SDL_arraysize(s_defaults); ++index) {
        if (SDL_strcasecmp(name, s_defaults[index].name) == 0) {
            return 1;
        }
    }
    return 0;
}

/**
 * @brief Range la valeur d'un réglage en mémoire.
 * @param setting Réglage (nom déjà rangé).
 * @param value Valeur.
 */
static void store_value(FtSetting *setting, const char *value)
{
    copy_text(setting->value, value, value + SDL_strlen(value), is_recomp_setting(setting->name));
}

/**
 * @brief Cherche un caractère dans une portion de texte.
 * @param start Début du texte.
 * @param end Fin du texte.
 * @param c Caractère recherché.
 * @return Première occurrence, ou NULL.
 */
static const char *find_char(const char *start, const char *end, char c)
{
    while (start < end) {
        if (*start == c) {
            return start;
        }
        ++start;
    }
    return NULL;
}

/** Bornes d'une ligne, de sa clé et de sa valeur ; les blancs et commentaires restent à part. */
typedef struct FtSettingLine {
    const char *next;        /**< Ligne suivante ou fin du fichier. */
    const char *name_start;  /**< Premier caractère de la clé. */
    const char *name_end;    /**< Fin de la clé, sans les blancs. */
    const char *value_start; /**< Premier caractère de la valeur. */
    const char *value_end;   /**< Fin de la valeur, sans les blancs ni le commentaire. */
    char name[FT_SETTINGS_TEXT_CAPACITY];     /**< Clé en minuscules, vide pour une ligne sans réglage. */
} FtSettingLine;

/**
 * @brief Sépare une ligne en gardant les bornes exactes de son texte.
 * @param line Début de la ligne.
 * @param end Fin du fichier.
 * @return Bornes de la ligne et de son éventuel réglage.
 */
static FtSettingLine parse_line(const char *line, const char *end)
{
    FtSettingLine parsed = {0};
    const char *line_end = line;
    const char *comment;
    const char *equal;

    while (line_end < end && *line_end != '\n') {
        ++line_end;
    }
    parsed.next = line_end < end ? line_end + 1 : line_end;
    comment = find_char(line, line_end, '#');
    equal = find_char(line, comment != NULL ? comment : line_end, '=');
    if (equal == NULL) {
        return parsed;
    }
    parsed.name_start = line;
    parsed.name_end = equal;
    parsed.value_start = equal + 1;
    parsed.value_end = comment != NULL ? comment : line_end;
    while (parsed.name_start < parsed.name_end &&
           (*parsed.name_start == ' ' || *parsed.name_start == '\t')) {
        ++parsed.name_start;
    }
    while (parsed.name_end > parsed.name_start &&
           (parsed.name_end[-1] == ' ' || parsed.name_end[-1] == '\t')) {
        --parsed.name_end;
    }
    while (parsed.value_start < parsed.value_end &&
           (*parsed.value_start == ' ' || *parsed.value_start == '\t')) {
        ++parsed.value_start;
    }
    while (parsed.value_end > parsed.value_start &&
           (parsed.value_end[-1] == ' ' || parsed.value_end[-1] == '\t' ||
            parsed.value_end[-1] == '\r')) {
        --parsed.value_end;
    }
    copy_text(parsed.name, parsed.name_start, parsed.name_end, 1);
    return parsed;
}

/**
 * @brief Réécrit les anciennes clés et les valeurs des réglages changés (s_is_pending) ; garde le reste
 *        du texte, commentaires compris. Le fichier est remplacé sans risquer l'ancien.
 * @param text Contenu lu, ou NULL pour un fichier absent.
 * @param size Taille du contenu.
 * @return 1 si le fichier entier a été écrit (ou n'avait pas à changer), 0 sinon.
 */
static int rewrite_settings(const char *text, size_t size)
{
    const char *start = text != NULL ? text : "";
    const char *end = start + size;
    const char *line;
    size_t capacity = size + 1;
    size_t length = 0;
    size_t changed_length = 0;
    char *output;
    unsigned char is_found[FT_SETTINGS_MAX_COUNT] = { 0 };
    int index;
    int is_written;

    for (index = 0; index < s_setting_count; ++index) {
        if (s_is_pending[index]) {
            changed_length += SDL_strlen(s_settings[index].value);
            capacity += SDL_strlen(s_settings[index].name) + SDL_strlen(s_settings[index].value) + 4;
        }
    }
    /* Majoration avant allocation, y compris pour les clés répétées dans un fichier manuel. */
    for (line = start; line < end;) {
        FtSettingLine parsed = parse_line(line, end);

        if (parsed.name[0] != '\0') {
            capacity += SDL_strlen(ft_settings_canonical_name(parsed.name)) + FT_SETTINGS_TEXT_CAPACITY +
                        changed_length;
        }
        line = parsed.next;
    }
    output = (char *)SDL_malloc(capacity);
    if (output == NULL) {
        return 0;
    }
    for (line = start; line < end;) {
        FtSettingLine parsed = parse_line(line, end);
        const char *remaining = line;

        if (parsed.name[0] != '\0') {
            const char *canonical = ft_settings_canonical_name(parsed.name);
            char word[FT_SETTINGS_TEXT_CAPACITY];
            const char *translated;
            size_t prefix = (size_t)(parsed.name_start - line);

            SDL_memcpy(output + length, line, prefix);
            length += prefix;
            /* Une clé inconnue garde sa casse et son orthographe. */
            if (canonical != parsed.name) {
                length += SDL_strlcpy(output + length, canonical, capacity - length);
            } else {
                size_t key_length = (size_t)(parsed.name_end - parsed.name_start);
                SDL_memcpy(output + length, parsed.name_start, key_length);
                length += key_length;
            }
            output[length++] = '=';
            copy_text(word, parsed.value_start, parsed.value_end, 0);
            translated = ft_settings_canonical_value(canonical, word);
            for (index = 0; index < s_setting_count; ++index) {
                if (s_is_pending[index] && SDL_strcasecmp(canonical, s_settings[index].name) == 0) {
                    break;
                }
            }
            if (index < s_setting_count) {
                length += SDL_strlcpy(output + length, s_settings[index].value, capacity - length);
                is_found[index] = 1;
            } else if (translated != word) {
                length += SDL_strlcpy(output + length, translated, capacity - length);
            } else {
                size_t value_length = (size_t)(parsed.value_end - parsed.value_start);
                SDL_memcpy(output + length, parsed.value_start, value_length);
                length += value_length;
            }
            remaining = parsed.value_end;
        }
        SDL_memcpy(output + length, remaining, (size_t)(parsed.next - remaining));
        length += (size_t)(parsed.next - remaining);
        line = parsed.next;
    }
    for (index = 0; index < s_setting_count; ++index) {
        if (s_is_pending[index] && !is_found[index]) {
            if (length > 0 && output[length - 1] != '\n') {
                output[length++] = '\n';
            }
            length += (size_t)SDL_snprintf(output + length, capacity - length, "%s=%s\n", s_settings[index].name,
                                           s_settings[index].value);
        }
    }
    if (text != NULL && length == size && SDL_memcmp(text, output, size) == 0) {
        SDL_free(output);
        return 1;
    }
    is_written = ft_fs_replace_file(FT_SETTINGS_FILE_NAME, output, length);
    SDL_free(output);
    return is_written;
}

/** @brief Crée le fichier absent avec toutes les valeurs par défaut. */
static void create_default_settings(void)
{
    FtFsFile *file;
    size_t index;

    /* Un fichier présent mais illisible ne doit jamais être remplacé par les valeurs par défaut. */
    if (ft_fs_exists(FT_SETTINGS_FILE_NAME)) {
        return;
    }
    file = ft_fs_open_write(FT_SETTINGS_FILE_NAME);
    if (file == NULL) {
        return;
    }
    ft_fs_print(file, "# Réglages de Fun Tracks recomp. Clés et valeurs en anglais.\n");
    for (index = 0; index < SDL_arraysize(s_defaults); ++index) {
        ft_fs_print(file, "%s=%s\n", s_defaults[index].name, s_defaults[index].value);
    }
    ft_fs_close(file);
}

/** @brief Lit le fichier de réglages, ligne par ligne. */
static void load_settings(void)
{
    size_t size = 0;
    /* Lu par ft_fs : à côté des données du jeu, sur toutes les plateformes. */
    char *text = ft_fs_exists(FT_SETTINGS_FILE_NAME) ? (char *)ft_fs_load_file(FT_SETTINGS_FILE_NAME, &size) : NULL;
    const char *line;
    const char *end;

    s_is_loaded = 1;
    if (text == NULL) {
        create_default_settings();
        text = (char *)ft_fs_load_file(FT_SETTINGS_FILE_NAME, &size);
        if (text == NULL) {
            return;
        }
    }
    line = text;
    end = text + size;
    while (line < end) {
        FtSettingLine parsed = parse_line(line, end);
        const char *canonical = ft_settings_canonical_name(parsed.name);

        if (parsed.name[0] != '\0' && s_setting_count < FT_SETTINGS_MAX_COUNT) {
            FtSetting *setting = &s_settings[s_setting_count++];
            char word[FT_SETTINGS_TEXT_CAPACITY];
            const char *translated;

            copy_text(setting->name, canonical, canonical + SDL_strlen(canonical), 1);
            copy_text(word, parsed.value_start, parsed.value_end, 0);
            translated = ft_settings_canonical_value(canonical, word);
            store_value(setting, translated);
        }
        line = parsed.next;
    }
    rewrite_settings(text, size);
    ft_fs_free_file_contents(text);
}

/** @brief Relit le fichier de réglages (voir ft_settings.h). */
void ft_settings_reload(void)
{
    if (!s_is_detached) {
        s_setting_count = 0;
        load_settings();
    }
}

/**
 * @brief Valeur d'un réglage.
 * @param name Nom du réglage.
 * @param default_value Valeur rendue si le fichier ou le réglage manque.
 * @return La valeur lue (gardée jusqu'au prochain rechargement) ou default_value.
 * @note Le fichier est lu au premier appel.
 */
const char *ft_settings_get(const char *name, const char *default_value)
{
    int index;

    name = ft_settings_canonical_name(name);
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
 * @brief Écrit dans le fichier les réglages changés : leurs lignes sont remplacées (ou ajoutées à la
 *        fin) ; les autres lignes et les commentaires sont gardés.
 * @return 1 si le fichier est écrit, 0 sinon (les valeurs restent changées pour cette partie).
 */
static int save_pending(void)
{
    size_t size = 0;
    char *text;
    int is_written;

    if (s_is_detached) {
        SDL_memset(s_is_pending, 0, sizeof(s_is_pending));
        return 0;
    }
    text = ft_fs_exists(FT_SETTINGS_FILE_NAME) ? (char *)ft_fs_load_file(FT_SETTINGS_FILE_NAME, &size) : NULL;
    is_written = rewrite_settings(text, size);
    ft_fs_free_file_contents(text);
    SDL_memset(s_is_pending, 0, sizeof(s_is_pending));
    return is_written;
}

/** @brief Ouvre un groupe de changements écrits ensemble (voir ft_settings.h). */
void ft_settings_begin_changes(void)
{
    ++s_change_depth;
}

/** @brief Ferme un groupe de changements et écrit le fichier une fois (voir ft_settings.h). */
int ft_settings_end_changes(void)
{
    int index;

    if (s_change_depth > 0 && --s_change_depth > 0) {
        return 1;
    }
    for (index = 0; index < s_setting_count; ++index) {
        if (s_is_pending[index]) {
            return save_pending();
        }
    }
    return 1;
}

/**
 * @brief Change un réglage et l'écrit dans le fichier, tout de suite ou à la fin du groupe de
 *        changements ouvert (ft_settings_begin_changes).
 * @param name Nom du réglage.
 * @param value Nouvelle valeur.
 * @return 1 si le fichier est écrit (ou le sera avec le groupe), 0 sinon (la valeur reste changée pour
 *         cette partie).
 */
int ft_settings_set(const char *name, const char *value)
{
    int index;

    name = ft_settings_canonical_name(name);
    value = ft_settings_canonical_value(name, value);

    if (!s_is_loaded) {
        load_settings();
    }
    for (index = 0; index < s_setting_count; ++index) {
        if (SDL_strcasecmp(s_settings[index].name, name) == 0) {
            break;
        }
    }
    if (index == s_setting_count && s_setting_count < FT_SETTINGS_MAX_COUNT) {
        copy_text(s_settings[index].name, name, name + SDL_strlen(name), 1);
        ++s_setting_count;
    }
    if (index == s_setting_count) {
        return 0;
    }
    store_value(&s_settings[index], value);
    s_is_pending[index] = 1;
    if (s_is_detached) {
        s_is_pending[index] = 0;
        return 0;
    }
    return s_change_depth > 0 ? 1 : save_pending();
}
