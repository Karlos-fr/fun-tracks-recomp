/**
 * @file main.c
 * @brief Point d'entrée du programme.
 *
 * Deviendra le point d'entrée de la couche plateforme (étape 5 du plan) : création de la
 * fenêtre, puis appel de ft_game_run_frame() à chaque image.
 */
#include <stdio.h>

#include "game/game_version.h"

/**
 * @brief Programme de démonstration : écrit la version du jeu.
 * @return 0.
 */
int main(void)
{
    printf("Fun Tracks recomp %s\n", ft_game_version_string());
    return 0;
}
