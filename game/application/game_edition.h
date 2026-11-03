/**
 * @file game_edition.h
 * @brief Éditions du jeu (Fun Tracks, Ignition, Bleifuss Fun ; installation, image du CD, GOG, Steam) :
 * les autres noms des fichiers d'une édition à l'autre, donnés à ft_fs, et la reconnaissance de
 * l'édition présente (docs/EDITIONS_PLAN.md, briques 2 et 3).
 *
 * Origine : aucune ; ajout de la recomp. Les éditions ne diffèrent que par quelques noms : la recomp
 * demande le nom de l'édition française (celle de son FUN_WIN.EXE d'origine), et ft_fs essaie ensuite
 * les noms des autres éditions. Les contenus localisés sous un même nom ne demandent rien.
 */
#ifndef FUNTRACKS_GAME_EDITION_H
#define FUNTRACKS_GAME_EDITION_H

#ifdef __cplusplus
extern "C" {
#endif

/** Une édition connue (table générée par tools/gen_edition_table.py, game_edition_table.c). */
typedef struct FtGameEditionInfo {
    const char *name;          /**< Nom de l'édition : « Fun Tracks », « Bleifuss Fun », « Ignition ». */
    const char *witness;       /**< Fichier témoin (chemin du jeu). */
    long witness_size;         /**< Sa taille dans cette édition. */
    const char *settings_file; /**< Fichier des réglages et records de l'exécutable Windows d'origine. */
} FtGameEditionInfo;

/** Éditions connues (game_edition_table.c). */
extern const FtGameEditionInfo g_game_editions[];
/** Nombre d'éditions connues. */
extern const int g_game_edition_count;

/** Forme sous laquelle les données du jeu sont installées. */
typedef enum FtGamePackaging {
    FT_GAME_PACKAGING_INSTALLED, /**< Dossier installé depuis le CD (version Windows). */
    FT_GAME_PACKAGING_CD_IMAGE,  /**< Image du CD dans le dossier du jeu (.cue, .iso). */
    FT_GAME_PACKAGING_GOG,       /**< Paquet GOG : version DOS, CD dans game.gog. */
    FT_GAME_PACKAGING_STEAM      /**< Paquet Steam : version DOS, CD dans game.gog. */
} FtGamePackaging;

/**
 * @brief Autre nom d'un fichier du jeu dans d'autres éditions (FtFsAliasFn).
 * @param game_path Chemin du jeu demandé (« \ » ou « / », casse indifférente).
 * @param index Rang de la variante, à partir de 0.
 * @return Le chemin de la variante, ou NULL après la dernière (et pour un fichier sans variante).
 */
const char *ft_game_edition_alias(const char *game_path, int index);

/** @brief Donne les variantes des éditions à ft_fs (au démarrage, avant toute lecture). */
void ft_game_edition_install(void);

/**
 * @brief Reconnaît l'édition présente (fichier témoin, forme d'installation), l'écrit dans le journal et
 *        choisit le fichier des réglages ; à appeler une fois le dossier du jeu en place.
 */
void ft_game_edition_detect(void);

/**
 * @brief Édition reconnue.
 * @return L'édition, ou NULL pour une édition inconnue (la recomp marche quand même, avec les variantes).
 */
const FtGameEditionInfo *ft_game_edition(void);

/**
 * @brief Forme d'installation reconnue.
 * @return Un FtGamePackaging.
 */
FtGamePackaging ft_game_edition_packaging(void);

/**
 * @brief Fichier des réglages et records : celui de l'exécutable Windows de l'édition (fun_win.btz,
 *        ign_win.btz) ; fun_win.btz pour une édition inconnue. ft_fs prend l'autre nom s'il est le seul
 *        présent.
 * @return Le chemin du jeu du fichier.
 */
const char *ft_game_edition_settings_file(void);

#ifdef __cplusplus
}
#endif

#endif /* FUNTRACKS_GAME_EDITION_H */
