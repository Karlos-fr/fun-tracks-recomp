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

/** Un réglage : sa clé et les mots de ses valeurs dans le fichier de réglages. */
typedef struct OptionInfo {
    const char *key;                /**< Clé dans fun_tracks_recomp.ini. */
    const char *values[MAX_VALUES]; /**< Mot de chaque valeur, la valeur 0 d'abord (par défaut). */
    int value_count;                /**< Nombre de valeurs. */
} OptionInfo;

/** Réglages, dans l'ordre de FtRenderOption. */
static const OptionInfo s_options[FT_RENDER_OPTION_COUNT] = {
    { "filtering", { "nearest", "smooth" }, 2 },
    { "mipmaps", { "no", "yes" }, 2 },
    { "anisotropy", { "no", "2", "4", "8", "16" }, 5 },
    { "sharpness", { "no", "low", "medium" }, 3 },
    { "antialiasing", { "no", "fxaa", "msaa4" }, 3 },
    { "smooth_interface", { "no", "yes" }, 2 },
    { "textures", { "original", "hd2", "hd4" }, 3 },
    { "lighting", { "original", "dynamic" }, 2 },
    { "shadows", { "original", "simple", "detailed" }, 3 },
    { "reflections", { "no", "yes", "full" }, 3 },
    { "relief", { "no", "yes" }, 2 },
    { "round_wheels", { "no", "yes" }, 2 },
    { "fps_counter", { "no", "yes" }, 2 },
    { "weather", { "original", "rain", "storm", "snow" }, 4 },
    { "weather_camera", { "no", "yes" }, 2 },
    { "rain_ripples", { "no", "yes" }, 2 },
    { "time_of_day", { "original", "day", "dusk", "night" }, 4 },
    { "sky", { "original", "yes" }, 2 },
    { "3dfx_effects", { "original", "3dfx" }, 2 },
    { "3dfx_scenery", { "original", "3dfx" }, 2 },
    { "3dfx_rain", { "original", "3dfx" }, 2 },
    { "3dfx_shadows", { "original", "3dfx" }, 2 },
    { "3dfx_colors", { "24bit", "16bit" }, 2 },
};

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
    int value;

    word = ft_settings_canonical_value(s_options[option].key, word);
    for (value = 0; value < s_options[option].value_count; ++value) {
        if (SDL_strcasecmp(word, s_options[option].values[value]) == 0) {
            return value;
        }
    }
    return -1;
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
        s_values[option] = value;
        ft_settings_set(s_options[option].key, s_options[option].values[value]);
    }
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
        return ft_render_option_get(FT_RENDER_OPTION_LIGHTING) != 0;
    case FT_RENDER_OPTION_RIPPLES:
        return ft_render_option_effective(FT_RENDER_OPTION_REFLECTIONS) != 0 &&
               (ft_render_option_get(FT_RENDER_OPTION_WEATHER) == 1 || ft_render_option_get(FT_RENDER_OPTION_WEATHER) == 2);
    case FT_RENDER_OPTION_TEXTURES:
        return ft_render_option_effective(FT_RENDER_OPTION_MIPMAPS) != 0 &&
               (ft_render_texture_pack_is_present(2) || ft_render_texture_pack_is_present(4));
    default:
        return option >= 0 && option < FT_RENDER_OPTION_COUNT;
    }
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
