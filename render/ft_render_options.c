/**
 * @file ft_render_options.c
 * @brief Réglages des améliorations du rendu 3D : clés et valeurs du fichier de réglages (voir
 * ft_render_options.h).
 *
 * Origine : aucune ; ajout de la recomp (docs/GRAPHICS_PLAN.md).
 */
#include "render/ft_render_options.h"

#include "platform/ft_settings.h"
#include "render/ft_render_texture_pack.h"

#include <SDL3/SDL.h>

/** Plus grand nombre de valeurs d'un réglage. */
#define MAX_VALUES 8

/** Un réglage : sa clé et les mots de ses valeurs dans le fichier de réglages. Un curseur
 *  (docs/ATMOSPHERE_PLAN.md) range un nombre, multiple de son pas ; ses mots sont des noms acceptés à
 *  la lecture (anciennes valeurs), chacun pour une position. */
typedef struct OptionInfo {
    const char *key;                /**< Clé dans fun_tracks_recomp.ini. */
    const char *values[MAX_VALUES]; /**< Mot de chaque valeur, la valeur 0 d'abord (par défaut). */
    int value_count;                /**< Nombre de valeurs (positions d'un curseur). */
    int step;                       /**< Curseur : écart entre deux positions ; 0 pour une liste. */
    int word_positions[MAX_VALUES]; /**< Curseur : position nommée par chaque mot. */
} OptionInfo;

/** Réglages, dans l'ordre de FtRenderOption. */
static const OptionInfo s_options[FT_RENDER_OPTION_COUNT] = {
    { "filtering", { "nearest", "smooth" }, 2, 0, { 0 } },
    { "mipmaps", { "no", "yes" }, 2, 0, { 0 } },
    { "anisotropy", { "no", "2", "4", "8", "16" }, 5, 0, { 0 } },
    { "sharpness", { "no", "low", "medium" }, 3, 0, { 0 } },
    { "antialiasing", { "no", "fxaa", "msaa4" }, 3, 0, { 0 } },
    { "smooth_interface", { "no", "yes" }, 2, 0, { 0 } },
    { "textures", { "original", "hd2", "hd4" }, 3, 0, { 0 } },
    { "lighting", { "original", "dynamic" }, 2, 0, { 0 } },
    { "shadows", { "original", "simple", "detailed" }, 3, 0, { 0 } },
    { "reflections", { "no", "yes", "full" }, 3, 0, { 0 } },
    { "relief", { "no", "yes", "strong" }, 11, 10, { 0, 4, 10 } },
    { "round_wheels", { "no", "yes" }, 2, 0, { 0 } },
    { "frame_rate", { "36", "60", "120", "144", "max" }, 5, 0, { 0 } },
    { "fps_counter", { "no", "yes" }, 2, 0, { 0 } },
    { "menu_size", { "normal", "large", "larger" }, 3, 0, { 0 } },
    { "suspension", { "no", "yes" }, 2, 0, { 0 } },
    { "weather", { "original", "rain", "storm", "snow" }, 4, 0, { 0 } },
    { "weather_camera", { "no", "yes" }, 2, 0, { 0 } },
    { "rain_ripples", { "no", "yes" }, 2, 0, { 0 } },
    { "time_of_day", { "original", "day", "dusk", "night" }, 4, 0, { 0 } },
    { "sky", { "original", "yes" }, 2, 0, { 0 } },
    { "light_balance", { "soft", "realistic" }, 2, 0, { 0 } },
    { "sun_height", { "original" }, 18, 5, { 0 } },
    { "sun_direction", { "original" }, 24, 15, { 0 } },
    { "moon_phase", { "original" }, 11, 10, { 0 } },
    { "soft_shadows", { "no" }, 11, 10, { 0 } },
    { "film_look", { "no", "yes" }, 2, 0, { 0 } },
    { "bloom", { "no" }, 11, 10, { 0 } },
    { "god_rays", { "no" }, 11, 10, { 0 } },
    { "ambient_occlusion", { "no" }, 11, 10, { 0 } },
    { "clouds", { "original" }, 11, 10, { 0 } },
    { "rain_amount", { "original" }, 11, 10, { 0 } },
    { "wind", { "no" }, 11, 10, { 0 } },
    { "3dfx_effects", { "original", "3dfx" }, 2, 0, { 0 } },
    { "3dfx_scenery", { "original", "3dfx" }, 2, 0, { 0 } },
    { "3dfx_rain", { "original", "3dfx" }, 2, 0, { 0 } },
    { "3dfx_shadows", { "original", "3dfx" }, 2, 0, { 0 } },
    { "3dfx_colors", { "24bit", "16bit" }, 2, 0, { 0 } },
};

/** Atlas du patch 3dfx présents (ft_render_options_set_3dfx_atlases) ; présents tant que rien n'est dit. */
static int s_has_effect_atlases = 1;
static int s_has_scenery_atlases = 1;

/** Valeur en service de chaque réglage ; s_values[0] vaut -1 tant que le fichier n'est pas lu. */
static int s_values[FT_RENDER_OPTION_COUNT] = { -1 };

/**
 * @brief Rang d'un mot parmi les valeurs d'un réglage.
 * @param option Un FtRenderOption.
 * @param word Mot lu (fichier de réglages ou harnais).
 * @return Rang de la valeur, ou -1 si le mot n'en est pas une.
 */
static int find_value(int option, const char *word)
{
    const OptionInfo *info = &s_options[option];
    int value;

    word = ft_settings_canonical_value(info->key, word);
    if (info->step > 0) {
        char *end = NULL;
        long number = SDL_strtol(word, &end, 10);

        for (value = 0; value < MAX_VALUES && info->values[value] != NULL; ++value) {
            if (SDL_strcasecmp(word, info->values[value]) == 0) {
                return info->word_positions[value];
            }
        }
        if (end == word || *end != 0 || number < 0) {
            return -1;
        }
        /* Position la plus proche, dans les bornes. */
        value = (int)((number + info->step / 2) / info->step);
        return value < info->value_count ? value : info->value_count - 1;
    }
    for (value = 0; value < info->value_count; ++value) {
        if (SDL_strcasecmp(word, info->values[value]) == 0) {
            return value;
        }
    }
    return -1;
}

/**
 * @brief Mot rangé dans le fichier de réglages pour une valeur : celui de la liste, ou le nombre d'un
 *        curseur.
 * @param option Un FtRenderOption.
 * @param value Rang de la valeur.
 * @param buffer Reçoit le nombre d'un curseur.
 * @param size Taille de buffer.
 * @return Le mot.
 */
static const char *value_word(int option, int value, char *buffer, size_t size)
{
    if (s_options[option].step > 0) {
        SDL_snprintf(buffer, size, "%d", value * s_options[option].step);
        return buffer;
    }
    return s_options[option].values[value];
}

/** @brief Lit tous les réglages dans le fichier de réglages au premier appel ; un mot inconnu donne 0. */
static void load_values(void)
{
    int option;

    if (s_values[0] >= 0) {
        return;
    }
    for (option = 0; option < FT_RENDER_OPTION_COUNT; ++option) {
        int value = find_value(option, ft_settings_get(s_options[option].key, s_options[option].values[0]));

        s_values[option] = value >= 0 ? value : 0;
    }
}

/** @brief Valeur d'un réglage (voir ft_render_options.h). */
int ft_render_option_get(int option)
{
    if (option < 0 || option >= FT_RENDER_OPTION_COUNT) {
        return 0;
    }
    load_values();
    return s_values[option];
}

/** @brief Change un réglage et l'écrit (voir ft_render_options.h). */
void ft_render_option_set(int option, int value)
{
    if (option < 0 || option >= FT_RENDER_OPTION_COUNT) {
        return;
    }
    load_values();
    if (value < 0 || value >= s_options[option].value_count) {
        value = 0;
    }
    if (s_values[option] != value) {
        char number[16];

        s_values[option] = value;
        ft_settings_set(s_options[option].key, value_word(option, value, number, sizeof(number)));
    }
}

/** @brief Pas d'un curseur (voir ft_render_options.h). */
int ft_render_option_slider_step(int option)
{
    return option >= 0 && option < FT_RENDER_OPTION_COUNT ? s_options[option].step : 0;
}

/** @brief Dit si un réglage a un effet (voir ft_render_options.h). */
int ft_render_option_is_available(int option)
{
    switch (option) {
    case FT_RENDER_OPTION_MIPMAPS:
    case FT_RENDER_OPTION_SHARPNESS:
        return ft_render_option_get(FT_RENDER_OPTION_FILTERING) != 0;
    case FT_RENDER_OPTION_ANISOTROPY:
        return ft_render_option_effective(FT_RENDER_OPTION_MIPMAPS) != 0;
    case FT_RENDER_OPTION_LENS:
        return ft_render_option_get(FT_RENDER_OPTION_WEATHER) != 0;
    case FT_RENDER_OPTION_SHADOWS:
    case FT_RENDER_OPTION_REFLECTIONS:
    case FT_RENDER_OPTION_RELIEF:
    case FT_RENDER_OPTION_TIME_OF_DAY:
    case FT_RENDER_OPTION_SKY:
    case FT_RENDER_OPTION_LIGHT_BALANCE:
    case FT_RENDER_OPTION_SUN_HEIGHT:
    case FT_RENDER_OPTION_SUN_DIRECTION:
    case FT_RENDER_OPTION_FILM_LOOK:
    case FT_RENDER_OPTION_AMBIENT_OCCLUSION:
        return ft_render_option_get(FT_RENDER_OPTION_LIGHTING) != 0;
    case FT_RENDER_OPTION_RIPPLES:
        return ft_render_option_effective(FT_RENDER_OPTION_REFLECTIONS) != 0 &&
               (ft_render_option_get(FT_RENDER_OPTION_WEATHER) == 1 || ft_render_option_get(FT_RENDER_OPTION_WEATHER) == 2);
    case FT_RENDER_OPTION_SOFT_SHADOWS:
        return ft_render_option_effective(FT_RENDER_OPTION_SHADOWS) != 0;
    case FT_RENDER_OPTION_BLOOM:
        return ft_render_option_effective(FT_RENDER_OPTION_FILM_LOOK) != 0;
    case FT_RENDER_OPTION_GOD_RAYS:
    case FT_RENDER_OPTION_MOON_PHASE:
    case FT_RENDER_OPTION_CLOUDS:
        return ft_render_option_effective(FT_RENDER_OPTION_SKY) != 0;
    case FT_RENDER_OPTION_RAIN_AMOUNT:
        return ft_render_option_get(FT_RENDER_OPTION_WEATHER) == 1 || ft_render_option_get(FT_RENDER_OPTION_WEATHER) == 2;
    case FT_RENDER_OPTION_WIND:
        return ft_render_option_get(FT_RENDER_OPTION_WEATHER) != 0 || ft_render_option_effective(FT_RENDER_OPTION_SKY) != 0;
    case FT_RENDER_OPTION_3DFX_EFFECTS:
        return s_has_effect_atlases;
    case FT_RENDER_OPTION_3DFX_SCENERY:
        return s_has_scenery_atlases;
    case FT_RENDER_OPTION_TEXTURES:
        return ft_render_option_effective(FT_RENDER_OPTION_MIPMAPS) != 0 &&
               (ft_render_texture_pack_is_present(2) || ft_render_texture_pack_is_present(4));
    default:
        return option >= 0 && option < FT_RENDER_OPTION_COUNT;
    }
}

/** @brief Atlas du patch 3dfx présents (voir ft_render_options.h). */
void ft_render_options_set_3dfx_atlases(int has_effect_atlases, int has_scenery_atlases)
{
    s_has_effect_atlases = has_effect_atlases != 0;
    s_has_scenery_atlases = has_scenery_atlases != 0;
}

/** @brief Valeur d'un réglage qui a un effet (voir ft_render_options.h). */
int ft_render_option_effective(int option)
{
    return ft_render_option_is_available(option) ? ft_render_option_get(option) : 0;
}

/** @brief Agrandissement des textures HD en service (voir ft_render_options.h). */
int ft_render_option_texture_scale(void)
{
    int scale = 2 * ft_render_option_effective(FT_RENDER_OPTION_TEXTURES);

    return scale > 0 && ft_render_texture_pack_is_present(scale) ? scale : 0;
}

/** @brief Nombre de valeurs d'un réglage (voir ft_render_options.h). */
int ft_render_option_value_count(int option)
{
    return option >= 0 && option < FT_RENDER_OPTION_COUNT ? s_options[option].value_count : 0;
}

/** @brief Change un réglage d'après sa clé et sa valeur (voir ft_render_options.h). */
int ft_render_option_set_by_name(const char *key, const char *value)
{
    int option;

    for (option = 0; option < FT_RENDER_OPTION_COUNT; ++option) {
        if (SDL_strcasecmp(ft_settings_canonical_name(key), s_options[option].key) == 0) {
            int index = find_value(option, value);

            if (index < 0) {
                return 0;
            }
            ft_render_option_set(option, index);
            return 1;
        }
    }
    return 0;
}
