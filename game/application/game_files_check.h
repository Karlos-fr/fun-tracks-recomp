/**
 * @file game_files_check.h
 * @brief Contrôle, au lancement, que le dossier du jeu contient les fichiers d'origine lus avant le
 *        premier menu ; sinon, message qui les nomme au lieu d'un plantage (issue 10).
 *
 * Origine : aucune ; ajout de la recomp. Le jeu de 1997 ne contrôlait que LEVELS\JAPAN\JAPAN.COL
 * et quittait sans un mot s'il manquait (ft_app_initialize_game_core).
 */
#ifndef FUNTRACKS_GAME_FILES_CHECK_H
#define FUNTRACKS_GAME_FILES_CHECK_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Contrôle les fichiers d'origine lus avant le premier menu ; s'il en manque, les nomme dans
 *        un message, dans la langue du jeu, avec le dossier où ils sont cherchés.
 * @return 1 si tous sont là, 0 s'il en manque (le jeu doit alors s'arrêter).
 */
int ft_app_check_game_files(void);

#ifdef __cplusplus
}
#endif

#endif /* FUNTRACKS_GAME_FILES_CHECK_H */
