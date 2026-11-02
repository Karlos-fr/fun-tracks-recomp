/**
 * @file local_players.h
 * @brief Recomp (docs/MULTIPLAYER_PLAN.md, étape 2) : joueurs d'un même poste, leurs appareils et leurs
 *        commandes.
 *
 * Origine : aucune ; ajout de la recomp. Jusqu'à 6 joueurs ; chacun a un appareil (moitié du clavier
 * ou manette, ft_input_devices), une commande par action, un nom, une voiture, une boîte et
 * l'accélération automatique. La conduite des voitures humaines lit les actions de leur joueur, plus
 * jamais des touches.
 *
 * En solo, le joueur 1 n'a pas à rejoindre la partie : le clavier (ses touches du jeu d'origine) et
 * toutes les manettes le conduisent. À plusieurs, chaque appareil conduit son seul joueur.
 *
 * Les joueurs sont gardés dans fun_tracks_recomp.ini (clés `playerN_*`, docs/SETTINGS.md). Les touches
 * du clavier des joueurs 1 et 2 vivent aussi dans fun_win.btz (pages des touches du jeu d'origine) :
 * elles sont relues de là et recopiées là.
 */
#ifndef FUNTRACKS_PLAYERS_LOCAL_PLAYERS_H
#define FUNTRACKS_PLAYERS_LOCAL_PLAYERS_H

#include "platform/input/ft_input_devices.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Plus grand nombre de joueurs sur un même poste. */
#define FT_LOCAL_PLAYER_MAX 6
/** Longueur d'un nom de joueur, zéro compris (comme les noms de fun_win.btz). */
#define FT_LOCAL_PLAYER_NAME_LENGTH 15

/** Actions d'un joueur ; les huit premières dans l'ordre des touches du jeu (FtRaceKey). */
typedef enum FtPlayerAction {
    FT_PLAYER_ACTION_LEFT,       /**< Tourner à gauche. */
    FT_PLAYER_ACTION_RIGHT,      /**< Tourner à droite. */
    FT_PLAYER_ACTION_ACCELERATE, /**< Accélérer. */
    FT_PLAYER_ACTION_BRAKE,      /**< Freiner, reculer. */
    FT_PLAYER_ACTION_GEAR_UP,    /**< Rapport supérieur (boîte manuelle). */
    FT_PLAYER_ACTION_GEAR_DOWN,  /**< Rapport inférieur. */
    FT_PLAYER_ACTION_TURBO,      /**< Turbo. */
    FT_PLAYER_ACTION_REAR_VIEW,  /**< Regard arrière. */
    FT_PLAYER_ACTION_PAUSE,      /**< Pause (menu de pause). */
    FT_PLAYER_ACTION_HEADLIGHTS, /**< Allumer ou éteindre les phares de sa voiture. */
    FT_PLAYER_ACTION_COUNT
} FtPlayerAction;

/** Commandes d'une action : deux au plus (par exemple gâchette droite ou bouton A pour accélérer). */
#define FT_PLAYER_ACTION_CONTROLS 2

/** Un joueur du poste. */
typedef struct FtLocalPlayer {
    int is_joined;          /**< Non nul : place prise pour la prochaine course. */
    int device;             /**< Place de son appareil (ft_input_devices), -1 : aucun. */
    char device_identity[FT_INPUT_DEVICE_TEXT_CAPACITY]; /**< Identité de son appareil, gardée débranché. */
    FtInputControl controls[FT_PLAYER_ACTION_COUNT][FT_PLAYER_ACTION_CONTROLS]; /**< Commandes de chaque action. */
    char name[FT_LOCAL_PLAYER_NAME_LENGTH]; /**< Nom affiché. */
    int car;                /**< Voiture choisie (rang dans la liste des voitures des menus). */
    int gearbox;            /**< 0 manuelle, 1 automatique. */
    int auto_accelerate;    /**< Non nul : accélération automatique. */
    int race_car;           /**< Voiture conduite en course (rang du participant), -1 hors course. */
} FtLocalPlayer;

/**
 * @brief Lit les joueurs dans fun_tracks_recomp.ini (au premier appel des fonctions ci-dessous) ; les
 *        commandes absentes prennent celles de leur appareil.
 */
void ft_local_players_load(void);

/**
 * @brief Écrit un joueur dans fun_tracks_recomp.ini ; les touches du clavier des joueurs 1 et 2 vont
 *        aussi dans les réglages du jeu (fun_win.btz).
 * @param player Rang du joueur (0 à FT_LOCAL_PLAYER_MAX - 1).
 */
void ft_local_players_save(int player);

/**
 * @brief Un joueur du poste.
 * @param player Rang du joueur.
 * @return Le joueur, ou NULL hors bornes.
 */
FtLocalPlayer *ft_local_player(int player);

/**
 * @brief Commandes par défaut d'un appareil pour toutes les actions.
 * @param device Place de l'appareil (moitié du clavier ou manette).
 * @param controls Reçoit les commandes.
 */
void ft_local_players_default_controls(int device, FtInputControl controls[FT_PLAYER_ACTION_COUNT][FT_PLAYER_ACTION_CONTROLS]);

/**
 * @brief Donne un appareil à un joueur, avec les commandes par défaut de cet appareil.
 * @param player Rang du joueur.
 * @param device Place de l'appareil.
 */
void ft_local_players_set_device(int player, int device);

/**
 * @brief Nombre de joueurs de la prochaine course : 1 en solo ; le nombre de places prises à plusieurs.
 * @return De 1 à FT_LOCAL_PLAYER_MAX.
 */
int ft_local_players_count(void);

/**
 * @brief Passe en solo (le joueur 1, tous les appareils) ou à plusieurs (chaque joueur son appareil).
 * @param count Nombre de joueurs : 1 pour le solo ; à plusieurs, les places 0 à count - 1 sont prises.
 */
void ft_local_players_set_count(int count);

/**
 * @brief Valeur d'une action d'un joueur, de 0 à 1 : la plus forte de ses commandes. En solo, le
 *        joueur 1 lit aussi chaque manette avec ses commandes par défaut.
 * @param player Rang du joueur.
 * @param action Action.
 * @return Valeur de 0 à 1.
 */
float ft_local_player_action_value(int player, FtPlayerAction action);

/**
 * @brief Valeur d'une action d'un joueur sur ses manettes seulement : sa manette ; en solo, le joueur 1
 *        lit aussi toutes les manettes avec leurs commandes par défaut. La conduite au clavier garde les
 *        touches du participant (jeu d'origine, inversées en miroir).
 * @param player Rang du joueur.
 * @param action Action.
 * @return Valeur de 0 à 1.
 */
float ft_local_player_gamepad_action_value(int player, FtPlayerAction action);

/**
 * @brief Joueur qui vient de mettre la course en pause : celui dont la manette tient sa commande de
 *        pause, sinon le premier joueur au clavier (Échap et P sont des touches du clavier commun),
 *        sinon le joueur 1.
 * @param count Nombre de joueurs de la course.
 * @return Rang du joueur.
 */
int ft_local_players_find_pausing_player(int count);

/**
 * @brief Dit si un joueur conduit au clavier (une moitié du clavier pour appareil).
 * @param player Rang du joueur.
 * @return 1 si oui, 0 sinon.
 */
int ft_local_player_reads_keyboard(int player);

/**
 * @brief Dit si une action d'un joueur est tenue.
 * @param player Rang du joueur.
 * @param action Action.
 * @return 1 si tenue, 0 sinon.
 */
int ft_local_player_action_held(int player, FtPlayerAction action);

/**
 * @brief Joueur qui conduit une voiture de la course.
 * @param car Rang du participant.
 * @return Rang du joueur, ou -1 pour une voiture du jeu ou d'un autre poste.
 */
int ft_local_player_of_car(int car);

/**
 * @brief Note la voiture conduite par chaque joueur pour la course qui commence : les joueurs sont
 *        les premiers participants (joueur n : participant n).
 * @param count Nombre de joueurs humains de la course.
 */
void ft_local_players_assign_race_cars(int count);

/**
 * @brief Relit les touches du clavier des joueurs 1 et 2 dans les réglages du jeu (pages des touches
 *        d'origine) : appelé quand le jeu enregistre ses réglages.
 */
void ft_local_players_import_game_keys(void);

/**
 * @brief Recomp (issue 11) : ligne COMMANDES des options des joueurs 1 et 2 (g_settings_menu.
 *        player_controls : 0 clavier, 1 manette) et appareil du joueur (page JOUEURS) tenus d'accord.
 *        Les modes joystick de 1997 (1 à 3, dans un ancien fichier) deviennent la manette.
 * @param is_opening 1 à l'ouverture des menus : l'appareil du joueur donne la ligne, sauf un ancien
 *        mode joystick qui choisit une manette ; 0 ensuite : un nouveau choix de la ligne change
 *        l'appareil (moitié du clavier du joueur, ou première manette branchée et libre ; sans
 *        manette, la ligne revient au clavier).
 * @return 1 si une ligne a changé (à redessiner), 0 sinon.
 */
int ft_local_players_sync_game_controls(int is_opening);

#ifdef __cplusplus
}
#endif

#endif /* FUNTRACKS_PLAYERS_LOCAL_PLAYERS_H */
