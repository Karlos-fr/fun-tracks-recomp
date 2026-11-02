/**
 * @file ft_update.h
 * @brief Mise à jour du jeu : nouvelle version publiée sur GitHub, téléchargée puis installée à la
 *        place de la version en service.
 *
 * Origine : aucune ; ajout de la recomp. Les versions se publient dans le dépôt
 * Karlos-fr/fun-tracks-recomp-releases (docs/RELEASE.md) ; la plus récente, pré-versions comprises,
 * est lue par l'API de GitHub, avec ses notes. Sous Windows, son zip
 * (`FunTracks-X.Y.Z-alpha-windows-x64.zip`) est téléchargé dans le dossier `ft_update` à côté de l'exe,
 * décompressé par le `tar.exe` de Windows, puis effacé. À la sortie du jeu, chaque fichier
 * décompressé (sauf le fichier de réglages, gardé tel quel) prend la place du fichier en service, qui
 * est renommé (Windows ne permet pas d'écraser un exe ou une DLL qui tourne) ; `FunTracks.exe`
 * remplace l'exe en service, quel que soit son nom, puis se lance. Les fichiers renommés sont effacés
 * au lancement suivant. Ailleurs (Android : une application ne se remplace pas elle-même), rien
 * n'est vérifié.
 *
 * Tout le réseau tourne dans un fil à part : le jeu ne l'attend jamais.
 */
#ifndef FT_UPDATE_H
#define FT_UPDATE_H

#ifdef __cplusplus
extern "C" {
#endif

/** Étape de la mise à jour. */
typedef enum FtUpdateState {
    FT_UPDATE_IDLE,        /**< Rien de demandé, ou plateforme sans mise à jour. */
    FT_UPDATE_CHECKING,    /**< Lecture de la dernière version publiée. */
    FT_UPDATE_UP_TO_DATE,  /**< Pas de version plus récente (ou vérification impossible). */
    FT_UPDATE_AVAILABLE,   /**< Version plus récente publiée, avec son zip. */
    FT_UPDATE_DOWNLOADING, /**< Téléchargement et décompression de son zip. */
    FT_UPDATE_READY,       /**< Version prête : installée et lancée à la sortie du jeu. */
    FT_UPDATE_FAILED       /**< Téléchargement ou décompression manqués. */
} FtUpdateState;

/**
 * @brief Dit si la plateforme sait se mettre à jour (Windows).
 * @return 1 si oui, 0 sinon.
 */
int ft_update_is_supported(void);

/**
 * @brief Efface les restes de la mise à jour précédente (fichiers remplacés, dossier `ft_update`), puis
 *        lance la vérification dans un fil à part. Sans effet si la plateforme ne sait pas se mettre à
 *        jour ou si elle est déjà lancée.
 */
void ft_update_start_check(void);

/**
 * @brief Étape de la mise à jour.
 * @return Un FtUpdateState.
 */
FtUpdateState ft_update_state(void);

/**
 * @brief Version proposée, telle que publiée (par exemple `0.7.0-alpha`).
 * @return Le texte, vide tant qu'aucune version plus récente n'est connue.
 */
const char *ft_update_version(void);

/**
 * @brief Notes de la version proposée, telles que publiées sur GitHub (UTF-8, en Markdown, lignes
 *        séparées par `\n`).
 * @return Le texte, vide tant qu'aucune version plus récente n'est connue.
 */
const char *ft_update_notes(void);

/**
 * @brief Télécharge et décompresse le zip de la version proposée dans un fil à part
 *        (FT_UPDATE_AVAILABLE ou FT_UPDATE_FAILED seulement).
 */
void ft_update_start_download(void);

/**
 * @brief À la sortie du jeu : si une version est prête (FT_UPDATE_READY), ses fichiers prennent la place
 *        de ceux en service, et son exe se lance dans le même dossier de travail, avec la même ligne de
 *        commande.
 * @return 1 si le nouvel exe est lancé, 0 sinon.
 */
int ft_update_install_on_exit(void);

#ifdef __cplusplus
}
#endif

#endif /* FT_UPDATE_H */
