/**
 * @file game_version.h
 * @brief Version de la recomp, exposée par le cœur du jeu.
 */
#ifndef FT_GAME_VERSION_H
#define FT_GAME_VERSION_H

/**
 * @brief Donne la version de la recomp.
 * @return Chaîne statique « majeur.mineur.correctif » fixée par CMake (PROJECT_VERSION).
 */
const char *ft_game_version_string(void);

#endif /* FT_GAME_VERSION_H */
