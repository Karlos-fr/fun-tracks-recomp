/**
 * @file game_version.c
 * @brief Version de la recomp, fournie à la compilation par CMake.
 */
#include "game/game_version.h"

/**
 * @brief Donne la version de la recomp.
 * @return Chaîne statique « majeur.mineur.correctif » fixée par CMake (PROJECT_VERSION).
 */
const char *ft_game_version_string(void)
{
    return FT_VERSION_STRING;
}
