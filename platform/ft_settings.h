/**
 * @file ft_settings.h
 * @brief Réglages de la recomp, lus dans le fichier fun_tracks_recomp.ini du dossier du jeu.
 *
 * Origine : aucune ; ajout de la recomp.
 *
 * Réglages propres à la recomp, absents du jeu de 1997 (le jeu garde ses propres options dans ses
 * fichiers de sauvegarde). Une ligne par réglage, « clé=valeur », clés et valeurs en anglais
 * (liste : docs/SETTINGS.md) ; « # » commence un commentaire ; noms et valeurs sans différence
 * entre majuscules et minuscules. Exemple :
 *
 *     # moteur d'affichage : software (image de 1997) ou 3d (WebGPU)
 *     engine=3d
 *
 * Le fichier absent est créé au premier accès avec toutes les valeurs par défaut. Les anciennes
 * clés et valeurs françaises sont traduites en anglais à la lecture ; les commentaires sont gardés.
 */
#ifndef FT_SETTINGS_H
#define FT_SETTINGS_H

#ifdef __cplusplus
extern "C" {
#endif

/** Nom du fichier de réglages, cherché dans le dossier courant (celui du jeu). */
#define FT_SETTINGS_FILE_NAME "fun_tracks_recomp.ini"

/**
 * @brief Retrouve la clé anglaise d'un réglage, en acceptant les anciens noms.
 * @param name Clé lue ou demandée.
 * @return Clé canonique, ou name pour une clé inconnue.
 */
const char *ft_settings_canonical_name(const char *name);

/**
 * @brief Traduit une valeur historique d'un réglage connu en anglais.
 * @param name Clé actuelle ou ancienne du réglage.
 * @param value Valeur lue ou demandée.
 * @return Valeur anglaise, ou value si elle ne nécessite pas de traduction.
 */
const char *ft_settings_canonical_value(const char *name, const char *value);

/**
 * @brief Relit le fichier (le crée s'il manque), par exemple après qu'un banc d'essai l'a changé.
 * @note Sans effet lorsque les réglages sont détachés du fichier (harnais).
 */
void ft_settings_reload(void);

/**
 * @brief Valeur d'un réglage.
 * @param name Nom du réglage.
 * @param default_value Valeur rendue si le fichier ou le réglage manque.
 * @return La valeur lue (gardée jusqu'au prochain rechargement) ou default_value.
 * @note Le fichier est lu au premier appel.
 */
const char *ft_settings_get(const char *name, const char *default_value);

/**
 * @brief Change un réglage et l'écrit dans le fichier : la ligne du réglage est remplacée (ou
 *        ajoutée à la fin) ; les autres lignes et les commentaires sont gardés. Dans un groupe de
 *        changements (ft_settings_begin_changes), l'écriture attend la fin du groupe. Le fichier est
 *        remplacé d'un coup : une écriture qui échoue laisse l'ancien intact.
 * @param name Nom du réglage.
 * @param value Nouvelle valeur.
 * @return 1 si le fichier est écrit (ou le sera avec le groupe), 0 sinon (la valeur reste changée pour
 *         cette partie).
 */
int ft_settings_set(const char *name, const char *value);

/**
 * @brief Ouvre un groupe de changements : les ft_settings_set suivants ne changent que la mémoire,
 *        jusqu'à ft_settings_end_changes, qui écrit le fichier une seule fois. Les groupes s'emboîtent.
 */
void ft_settings_begin_changes(void);

/**
 * @brief Ferme un groupe de changements ; à la fin du dernier, écrit les réglages changés en une fois.
 * @return 1 si le fichier est écrit (ou n'avait pas à l'être), 0 sinon.
 */
int ft_settings_end_changes(void);

/**
 * @brief Détache les réglages de leur fichier (harnais) : il n'est ni lu ni écrit ; chaque réglage
 *        vaut sa valeur par défaut jusqu'à ce qu'il soit changé pour la partie.
 */
void ft_settings_detach(void);

#ifdef __cplusplus
}
#endif

#endif /* FT_SETTINGS_H */
