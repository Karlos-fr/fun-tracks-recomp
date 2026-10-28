/**
 * @file ft_settings.h
 * @brief Réglages de la recomp, lus dans le fichier fun_tracks_recomp.ini du dossier du jeu.
 *
 * Réglages propres à la recomp, absents du jeu de 1997 (le jeu garde ses propres options dans ses
 * fichiers de sauvegarde). Une ligne par réglage, « nom = valeur » ; « # » commence un
 * commentaire ; noms et valeurs sans différence entre majuscules et minuscules. Exemple :
 *
 *     # moteur d'affichage : origine (image de 1997) ou 3d (WebGPU)
 *     moteur = 3d
 */
#ifndef FT_SETTINGS_H
#define FT_SETTINGS_H

#ifdef __cplusplus
extern "C" {
#endif

/** Nom du fichier de réglages, cherché dans le dossier courant (celui du jeu). */
#define FT_SETTINGS_FILE_NAME "fun_tracks_recomp.ini"

/**
 * @brief Valeur d'un réglage.
 * @param name Nom du réglage.
 * @param default_value Valeur rendue si le fichier ou le réglage manque.
 * @return La valeur lue (texte gardé jusqu'à la fin du programme) ou default_value.
 * @note Le fichier est lu au premier appel.
 */
const char *ft_settings_get(const char *name, const char *default_value);

/**
 * @brief Change un réglage et l'écrit dans le fichier : la ligne du réglage est remplacée (ou
 *        ajoutée à la fin) ; les autres lignes et les commentaires sont gardés.
 * @param name Nom du réglage.
 * @param value Nouvelle valeur.
 * @return 1 si le fichier est écrit, 0 sinon (la valeur reste changée pour cette partie).
 */
int ft_settings_set(const char *name, const char *value);

/**
 * @brief Détache les réglages de leur fichier (harnais) : il n'est ni lu ni écrit ; chaque réglage
 *        vaut sa valeur par défaut jusqu'à ce qu'il soit changé pour la partie.
 */
void ft_settings_detach(void);

#ifdef __cplusplus
}
#endif

#endif /* FT_SETTINGS_H */
