/**
 * @file settings_file.h
 * @brief Réglages du jeu, meilleurs temps et choix des menus : le fichier fun_win.btz.
 *
 * Le fichier fait 1 431 octets, entiers petit-boutistes sans alignement (des entiers à des
 * adresses impaires). La structure FtSettings garde cette disposition en mémoire (le jeu en copie
 * des parties entières), mais le fichier est lu et écrit champ par champ
 * (ft_settings_decode, ft_settings_encode).
 *
 * Origine : FUN_WIN.EXE 0x004BF580 (copie des menus) et 0x005C2170 (copie de la course) ; champs
 * établis d'après les menus d'options, l'initialisation des réglages (0x004047E0) et la lecture du
 * fichier au départ de la course (0x00418C70), vérifiés sur le fichier d'origine de l'installeur.
 */
#ifndef FT_SETTINGS_FILE_H
#define FT_SETTINGS_FILE_H

#include <stddef.h>
#include <stdint.h>

/** Nombre de voitures d'une course, joueurs compris. */
#define FT_SETTINGS_PARTICIPANT_COUNT_MAX 8
/** Nombre de circuits. */
#define FT_SETTINGS_TRACK_COUNT 7
/** Lignes d'un tableau de meilleurs temps. */
#define FT_SETTINGS_RECORD_COUNT 5
/** Longueur d'un nom de participant, zéro final compris. */
#define FT_SETTINGS_NAME_LENGTH 15
/** Longueur des initiales d'un meilleur temps (trois lettres), zéro final compris. */
#define FT_SETTINGS_RECORD_NAME_LENGTH 4
/** Actions réglables au clavier par joueur. */
#define FT_SETTINGS_KEY_ACTION_COUNT 8
/** Valeurs de choix retenues pour les pages de menu. */
#define FT_SETTINGS_MENU_OPTION_COUNT 25

#pragma pack(push, 1)

/** Un tableau de meilleurs temps : cinq initiales et cinq temps, du meilleur au moins bon. */
typedef struct FtSettingsRecordTable {
    char names[FT_SETTINGS_RECORD_COUNT][FT_SETTINGS_RECORD_NAME_LENGTH]; /**< Trois lettres. */
    double times_s[FT_SETTINGS_RECORD_COUNT];                            /**< En secondes. */
} FtSettingsRecordTable;

/** Meilleurs temps d'un circuit : course entière et tour le plus rapide. */
typedef struct FtSettingsTrackRecords {
    FtSettingsRecordTable race; /**< Temps total de la course. */
    FtSettingsRecordTable lap;  /**< Meilleur tour. */
} FtSettingsTrackRecords;

/**
 * Réglages et état des menus, tels que fun_win.btz les enregistre.
 *
 * Index de participant : 0 et 1 sont les joueurs (1 seulement en écran partagé), 2 à 7 les
 * voitures de l'ordinateur. Les champs « jamais lus » ne sont lus ni écrits par le jeu, hors
 * lecture et écriture du fichier entier ; leur valeur d'origine est notée.
 */
typedef struct FtSettings {
    int32_t version;               /**< +0x000, FT_SETTINGS_FILE_VERSION. */
    int32_t is_two_players;        /**< +0x004, 1 en écran partagé à deux joueurs. */
    int32_t game_mode;             /**< +0x008, 0 championnat, 1 course unique, 2 temps limite, 3 poursuite. */
    int32_t difficulty;            /**< +0x00C, 0 novice, 1 amateur, 2 pro, 3 miroir. */
    int32_t is_ghost_car_enabled;  /**< +0x010, voiture fantôme. */
    int32_t has_obstacles;         /**< +0x014, obstacles sur la piste. */
    int32_t unused_after_obstacles; /**< +0x018, jamais lu (1 dans le fichier d'origine). */
    int32_t participant_cars[FT_SETTINGS_PARTICIPANT_COUNT_MAX]; /**< +0x01C, voiture de chacun. */
    int32_t unused_after_cars;     /**< +0x03C, jamais lu (0). */
    int32_t player_cars[2];        /**< +0x040, voiture choisie par chaque joueur (0 à 10). */
    int32_t participant_gearboxes[FT_SETTINGS_PARTICIPANT_COUNT_MAX]; /**< +0x048, 0 manuelle, 1 automatique ; [0] est le choix du joueur 1. */
    int32_t player2_gearbox;       /**< +0x068, choix du joueur 2 dans son menu. */
    char participant_names[FT_SETTINGS_PARTICIPANT_COUNT_MAX][FT_SETTINGS_NAME_LENGTH]; /**< +0x06C, [0] nom du joueur 1. */
    char player2_name[FT_SETTINGS_NAME_LENGTH]; /**< +0x0E4, nom saisi par le joueur 2. */
    int32_t track_index;           /**< +0x0F3, circuit (0 à 6) ; en championnat, rang de la course. */
    int32_t cd_track;              /**< +0x0F7, musique : -1 au hasard, 0 piste du circuit, n piste n. */
    int32_t is_cd_music_enabled;   /**< +0x0FB, musique du CD. */
    int32_t sfx_volume;            /**< +0x0FF, volume des effets, 0 à 10. */
    int32_t screen_size;           /**< +0x103, 0 minuscule, 1 petit, 2 moyen, 3 plein écran. */
    int32_t view_size_index;       /**< +0x107, 3 - screen_size : rang de la taille de vue. */
    int32_t resolution;            /**< +0x10B, 0 320×200, 1 640×480, 2 800×600. */
    int32_t has_perspective_polygons; /**< +0x10F, polygones corrigés en perspective. */
    int32_t has_skid_marks;        /**< +0x113, traces de pneus. */
    int32_t has_smoke;             /**< +0x117, fumée. */
    int32_t unused_after_smoke[2]; /**< +0x11B, jamais lus (2 et 2). */
    int32_t player_controls[2];    /**< +0x123, 1997 : 0 clavier, 1 manette, 2 pédales, 3 manette de jeu ;
                                     recomp : 0 clavier, 1 manette (ft_local_players_sync_game_controls). */
    int32_t player_auto_accelerate[2]; /**< +0x12B, accélération automatique. */
    int32_t participant_order[FT_SETTINGS_PARTICIPANT_COUNT_MAX]; /**< +0x133, ordre des participants (0 à 7 au départ). */
    int32_t participant_count;     /**< +0x153, voitures en course (6, ou 1 ou 2 en temps limite). */
    int32_t unused_after_participant_count; /**< +0x157, jamais lu (0). */
    int32_t is_mip_mapping_enabled; /**< +0x15B, textures réduites selon la distance. */
    int32_t participant_controls[FT_SETTINGS_PARTICIPANT_COUNT_MAX]; /**< +0x15F, 0 joueur sur ce poste, 1 ordinateur, 2 joueur hors du mode réseau 2. */
    uint8_t key_bindings[2][FT_SETTINGS_KEY_ACTION_COUNT]; /**< +0x17F, codes DirectInput : gauche, droite, accélérer, freiner, rapport +, rapport -, turbo, rétroviseur. */
    int32_t unused_after_key_bindings[2]; /**< +0x18F, jamais lus (0). */
    int32_t network_mode;          /**< +0x197, mode de connexion multijoueur (2 dans le fichier d'origine). */
    char unused_texts[2][FT_SETTINGS_NAME_LENGTH]; /**< +0x19B, jamais lus (« G1 » et « 12 » par défaut). */
    uint8_t unused_after_texts[6]; /**< +0x1B9, jamais lus (0). */
    FtSettingsTrackRecords track_records[FT_SETTINGS_TRACK_COUNT]; /**< +0x1BF, meilleurs temps. */
    int32_t menu_option_values[FT_SETTINGS_MENU_OPTION_COUNT]; /**< +0x507, choix courant de chaque page de menu. */
    int32_t unused_after_menu_values[5]; /**< +0x56B, jamais lus (0). */
    int32_t records_view_track;    /**< +0x57F, circuit affiché par la page des meilleurs temps. */
    int32_t records_view_kind;     /**< +0x583, 0 temps total, 1 meilleur tour. */
    int32_t unlocked_bonus_car_count; /**< +0x587, voitures bonus débloquées : 4 - ce nombre des 11 voitures restent cachées. */
    int32_t is_last_bonus_car_unlocked; /**< +0x58B, 1 : une voiture cachée de moins (posé en gagnant le dernier circuit en miroir). */
    int32_t cleared_on_menu_reset; /**< +0x58F, remis à 0 par l'initialisation des menus, jamais lu. */
    int32_t language;              /**< +0x593, 0 anglais, 1 allemand, 2 italien, 3 espagnol, 4 suédois, 5 français. */
} FtSettings;

#pragma pack(pop)

/* Disposition d'origine : vérifiée à la compilation. */
typedef char FtSettingsSizeCheck[sizeof(FtSettings) == 1431 ? 1 : -1];
typedef char FtSettingsRecordsOffsetCheck[offsetof(FtSettings, track_records) == 0x1BF ? 1 : -1];
typedef char FtSettingsLanguageOffsetCheck[offsetof(FtSettings, language) == 0x593 ? 1 : -1];
typedef char FtSettingsKeysOffsetCheck[offsetof(FtSettings, key_bindings) == 0x17F ? 1 : -1];

#ifdef __cplusplus
extern "C" {
#endif

/** Taille du fichier fun_win.btz. */
#define FT_SETTINGS_FILE_SIZE 1431

/**
 * @brief Lit les réglages d'un fichier fun_win.btz chargé.
 * Comme le jeu d'origine, un fichier plus court ne remplace que ses premiers octets (le reste de
 * settings est gardé) ; au-delà de 1 431 octets, la suite est ignorée (l'original débordait).
 * @param data Octets du fichier.
 * @param size Taille du fichier.
 * @param settings Réglages mis à jour.
 */
void ft_settings_decode(const void *data, size_t size, FtSettings *settings);

/**
 * @brief Écrit les réglages dans la disposition du fichier.
 * @param settings Réglages.
 * @param out FT_SETTINGS_FILE_SIZE octets.
 */
void ft_settings_encode(const FtSettings *settings, uint8_t *out);

#ifdef __cplusplus
}
#endif

#endif /* FT_SETTINGS_FILE_H */
