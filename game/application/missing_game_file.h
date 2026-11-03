/**
 * @file missing_game_file.h
 * @brief Fichier du jeu introuvable : message qui le nomme, puis arrêt du jeu, au lieu d'un
 *        plantage plus loin (issue 10).
 *
 * Origine : aucune ; ajout de la recomp. Le jeu de 1997 quittait sans un mot (exit, message dans
 * son journal de débogage) ou lisait la mémoire au hasard quand un fichier manquait.
 */
#ifndef FUNTRACKS_MISSING_GAME_FILE_H
#define FUNTRACKS_MISSING_GAME_FILE_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Nomme un fichier du jeu introuvable dans un message, dans la langue du jeu (dans le
 *        journal seulement sous le harnais), puis arrête le jeu. Fonction des fichiers manquants
 *        de ft_fs (ft_fs_set_missing_file_handler).
 * @param game_path Chemin du jeu du fichier.
 */
void ft_app_report_missing_game_file(const char *game_path);

#ifdef __cplusplus
}
#endif

#endif /* FUNTRACKS_MISSING_GAME_FILE_H */
