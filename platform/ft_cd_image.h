/**
 * @file ft_cd_image.h
 * @brief Image du CD du jeu, lue seule : volume ISO 9660 d'un fichier `.iso`, ou d'une feuille `.cue`
 * et de ses `.bin` (dont la paire `game.ins` / `game.gog` des paquets GOG et Steam).
 *
 * Origine : aucune ; ajout de la recomp (docs/EDITIONS_PLAN.md, brique 1). Les paquets GOG et Steam
 * installent la version DOS du jeu et gardent le CD entier dans une image : les fichiers de la version
 * Windows (`Baltazar\data\Default.psq`, `test.pfm`...) n'y sont que là.
 */
#ifndef FT_CD_IMAGE_H
#define FT_CD_IMAGE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Cherche une image du CD dans un dossier et l'ouvre : `game.ins` (GOG, Steam), puis la
 *        première feuille `.cue`, puis le premier `.iso`. Une image déjà ouverte est fermée d'abord.
 * @param directory Dossier réel (chemin du système), ou "" pour le dossier courant.
 * @return true si une image contenant un volume ISO 9660 est ouverte.
 */
bool ft_cd_image_open_in(const char *directory);

/**
 * @brief Ouvre une image précise.
 * @param path Chemin réel d'un `.iso`, d'un `.bin` ou d'une feuille `.cue` (ou `.ins`).
 * @return true si l'image contient un volume ISO 9660 lisible.
 */
bool ft_cd_image_open(const char *path);

/** @brief Ferme l'image ouverte, s'il y en a une. */
void ft_cd_image_close(void);

/**
 * @brief Dit si une image est ouverte.
 * @return true si une image est ouverte.
 */
bool ft_cd_image_is_open(void);

/**
 * @brief Cherche un fichier dans le volume de l'image ; noms comparés sans la casse, sans le « ;1 »
 *        de version des noms ISO 9660.
 * @param game_path Chemin du jeu (« \ » ou « / »).
 * @param size Reçoit la taille du fichier (peut être NULL).
 * @return true si le fichier existe dans l'image.
 */
bool ft_cd_image_find(const char *game_path, uint32_t *size);

/** Une piste audio de la feuille `.cue` de l'image. */
typedef struct FtCdAudioTrack {
    char path[1024];  /**< Fichier réel de la piste. */
    bool is_raw;      /**< true : son brut du CD (PCM 16 bits stéréo à 44,1 kHz) dans un fichier binaire. */
    uint64_t offset;  /**< Son brut : premier octet de la piste dans le fichier. */
    uint64_t bytes;   /**< Son brut : taille de la piste ; 0 jusqu'à la fin du fichier. */
} FtCdAudioTrack;

/**
 * @brief Piste audio de la feuille `.cue` de l'image ouverte.
 * @param number Numéro de la piste (la 1 est celle des données).
 * @param track Reçoit la piste.
 * @return true si la feuille a cette piste et qu'elle est audio.
 */
bool ft_cd_image_audio_track(int number, FtCdAudioTrack *track);

/**
 * @brief Lit un fichier entier de l'image.
 * @param game_path Chemin du jeu.
 * @param size Reçoit la taille lue (peut être NULL).
 * @return Le contenu, alloué par SDL_malloc (au moins un octet), à libérer par SDL_free ; NULL si le
 *         fichier n'est pas dans l'image ou ne se lit pas en entier.
 */
void *ft_cd_image_load(const char *game_path, size_t *size);

/**
 * @brief Rappel d'une entrée listée par ft_cd_image_list().
 * @param name Nom de l'entrée, sans le « ;1 » de version ni le point final des noms sans extension.
 * @param context Valeur passée à ft_cd_image_list().
 * @return false pour arrêter la liste.
 */
typedef bool (*FtCdImageListFn)(const char *name, void *context);

/**
 * @brief Liste les fichiers ou les sous-dossiers d'un dossier de l'image, dans l'ordre du volume.
 * @param game_directory Chemin du jeu du dossier (« \ » ou « / »).
 * @param directories true : les sous-dossiers ; false : les fichiers.
 * @param callback Appelée une fois par entrée du genre voulu.
 * @param context Passé tel quel à callback.
 * @return true si le dossier existe dans l'image et a été lu.
 */
bool ft_cd_image_list(const char *game_directory, bool directories, FtCdImageListFn callback, void *context);

#ifdef __cplusplus
}
#endif

#endif /* FT_CD_IMAGE_H */
