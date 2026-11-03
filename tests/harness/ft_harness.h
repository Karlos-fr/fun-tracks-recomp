/**
 * @file ft_harness.h
 * @brief Harnais de comparaison intégré au jeu : horloge déterministe, touches scriptées, trace des
 * images.
 *
 * Actif quand la variable d'environnement FT_HARNESS_SCRIPT donne un scénario (format décrit dans
 * tests/harness/README.md) ; la trace et les images vont dans le dossier FT_HARNESS_OUTPUT (dossier
 * courant par défaut). Les crochets sont les mêmes que ceux du pilote de l'oracle
 * (tests/harness/oracle_driver.py), qui produit une trace au même format pour l'exécutable de 1997.
 */
#ifndef FT_HARNESS_H
#define FT_HARNESS_H

#include <stdbool.h>
#include <stddef.h>

/* L'interface n'emploie pas <stdint.h> : le code importé définit ses propres int32_t (en long),
 * incompatibles avec ceux de la CRT pour un compilateur strict (clang). */

/** Nombre maximal de voitures d'une course. */
#define FT_HARNESS_CAR_COUNT_MAX 8

/** Position d'une voiture dans le monde (unités du monde), telle que la simulation la garde. */
typedef struct FtHarnessCarPosition {
    double x; /**< Enregistrement d'origine +0x00. */
    double y; /**< Enregistrement d'origine +0x08. */
    double z; /**< Enregistrement d'origine +0x10. */
} FtHarnessCarPosition;

/** État de la course relevé à chaque image de la trace. */
typedef struct FtHarnessRaceState {
    double race_seconds; /**< Temps de course affiché, en secondes. */
    int car_count;       /**< Voitures relevées : 0 hors course, sinon 1 à FT_HARNESS_CAR_COUNT_MAX. */
    FtHarnessCarPosition cars[FT_HARNESS_CAR_COUNT_MAX]; /**< Positions, joueur en premier. */
} FtHarnessRaceState;

/**
 * @brief Dit si le harnais pilote le jeu ; lit le scénario au premier appel.
 * @return true quand FT_HARNESS_SCRIPT est défini. Un scénario illisible arrête le jeu.
 */
bool ft_harness_is_active(void);

/**
 * @brief Dit si le scénario confie la voiture du joueur à l'IA du jeu (commande « autopilot ») :
 *        elle suit la piste comme les adversaires ; caméra et interface restent celles du joueur.
 * @return false hors harnais.
 */
bool ft_harness_is_autopilot(void);

/**
 * @brief Dit si le scénario ouvre les circuits et voitures bonus (commande « unlock ») : une partie
 *        sans sauvegarde peut alors choisir Cape Thor et Tokyo Bullet.
 * @return false hors harnais.
 */
bool ft_harness_is_unlocked(void);

/**
 * @brief Nombre de joueurs du poste imposé par le scénario (commande « players », recomp
 *        seulement) : à plus d'un, la course se joue à plusieurs sur un même écran ; les joueurs 1 et 2
 *        conduisent au clavier, les suivants avec les manettes simulées 0 à 3 (commande « pad »).
 * @return Le nombre de joueurs, ou 0 si le scénario ne l'impose pas (et hors harnais).
 */
int ft_harness_player_count(void);

/**
 * @brief Dit si l'image copiée en dernier est une image demandée par le scénario (commande « image ») :
 *        le moteur WebGPU capture alors aussi l'écran (banc d'essai du rendu 3D, tests/render).
 * @return false hors harnais.
 */
bool ft_harness_is_image_frame(void);

/** Nombre maximal de commandes « option » d'un scénario. */
#define FT_HARNESS_OPTION_COUNT_MAX 48

/**
 * @brief Nombre de réglages du rendu donnés par le scénario (commande « option <clé> <valeur> »,
 *        clés et valeurs de fun_tracks_recomp.ini, docs/GRAPHICS_PLAN.md).
 * @return 0 hors harnais.
 */
int ft_harness_option_count(void);

/**
 * @brief Réglage du rendu de rang index donné par le scénario.
 * @param index De 0 à ft_harness_option_count() - 1.
 * @param key Reçoit la clé.
 * @param value Reçoit la valeur.
 */
void ft_harness_option_at(int index, const char **key, const char **value);

/**
 * @brief Langue imposée au jeu par le scénario (commande « language », « fr » sinon) : les
 *        parties du harnais ne dépendent pas de la langue du système.
 * @return Code de la langue (« en », « de », « it », « es », « sv », « fr »), NULL hors harnais.
 */
const char *ft_harness_language_code(void);

/** Session réseau demandée par le scénario. */
typedef enum FtHarnessNetSession {
    FT_HARNESS_NET_NONE = 0, /**< Aucune. */
    FT_HARNESS_NET_HOST,     /**< « host [nom] » : créer une partie. */
    FT_HARNESS_NET_JOIN      /**< « join <adresse> [nom] » : rejoindre une partie. */
} FtHarnessNetSession;

/**
 * @brief Session réseau demandée par le scénario (commandes « host » et « join », recomp seulement) :
 *        le jeu l'ouvre au choix MULTI JOUEURS → RÉSEAU, à la place du salon.
 * @param address Reçoit l'adresse de l'hôte (FT_HARNESS_NET_JOIN), vide sinon.
 * @param name Reçoit le nom du joueur, vide s'il n'est pas donné.
 * @return FT_HARNESS_NET_NONE hors harnais ou sans commande.
 */
FtHarnessNetSession ft_harness_net_session(const char **address, const char **name);

/**
 * @brief Simulateur de liaison demandé par le scénario (commandes « net_delay <ms> » et
 *        « net_loss <%> », recomp seulement), pour essayer une partie par Internet sur un PC.
 * @param delay_ms Reçoit le retard en millisecondes (0 : aucun).
 * @param loss_percent Reçoit les pertes en pour cent (0 : aucune).
 */
void ft_harness_net_link(int *delay_ms, int *loss_percent);

/**
 * @brief Remplace l'horloge du jeu : chaque appel avance d'un tick.
 * @return Temps en millisecondes, tick × FT_HARNESS_TICK_MILLISECONDS.
 * @note Au tick de fin du scénario, écrit la trace et termine le processus.
 */
long ft_harness_read_clock_ms(void);

/**
 * @brief Lit l'horloge du harnais sans l'avancer (sortie son virtuelle de ft_audio).
 * @return Temps du dernier tick lu par le jeu, en millisecondes (0 avant la première lecture).
 */
long ft_harness_peek_clock_ms(void);

/**
 * @brief Donne la prochaine touche du scénario due au tick courant.
 * @param key_code Code DirectInput (DIK_*) de la touche.
 * @param is_pressed true pour un appui, false pour un relâchement.
 * @param timestamp_ms Horodatage de l'événement (horloge du harnais).
 * @param sequence Numéro d'ordre de l'événement, à partir de 1.
 * @return false quand aucune touche n'est due.
 */
/**
 * @brief Prochaine commande de manette simulée due au tick courant (commande « pad » du scénario,
 *        recomp seulement).
 * @param gamepad Reçoit le rang de la manette simulée (0 à 7).
 * @param control Reçoit la commande, au format de ft_input_control_format (« button:A »,
 *        « axis:LEFTX- »).
 * @param control_size Taille de control.
 * @param value Reçoit sa valeur, de 0 à 1.
 * @return false quand aucune commande de manette n'est due.
 */
bool ft_harness_pop_pad_event(int *gamepad, char *control, size_t control_size, float *value);

/**
 * @brief Prochaine touche du scénario due à l'heure de l'horloge virtuelle.
 * @param key_code Reçoit la touche (FtKey).
 * @param is_pressed Reçoit true pour un appui.
 * @param timestamp_ms Reçoit l'heure de l'événement, en millisecondes.
 * @param sequence Reçoit le numéro de l'événement.
 * @return false quand aucune touche n'est due.
 */
bool ft_harness_pop_key_event(int *key_code, bool *is_pressed, unsigned int *timestamp_ms,
                              unsigned int *sequence);

/**
 * @brief Retient la palette envoyée à l'écran.
 * @param rgb 256 couleurs, 3 octets (rouge, vert, bleu) chacune.
 */
void ft_harness_record_palette(const unsigned char *rgb);

/**
 * @brief Ajoute à la trace une image copiée vers l'écran, et l'enregistre si le scénario le demande.
 * @param pixels Premier pixel (indices de palette).
 * @param pitch Octets d'une ligne à la suivante.
 * @param width Largeur en pixels.
 * @param height Hauteur en pixels.
 */
void ft_harness_capture_frame(const unsigned char *pixels, int pitch, int width, int height);

/**
 * @brief Relève l'état de la course ; fourni par le jeu (tests/harness/harness_probe.c).
 * @param state Rempli entièrement ; car_count vaut 0 hors course.
 */
void ft_harness_probe_read_race_state(FtHarnessRaceState *state);

/**
 * @brief Branche le harnais au démarrage, si un scénario est donné : ses sources remplacent celles
 *        du système ; fourni par le jeu (tests/harness/harness_install.c).
 */
void ft_harness_install(void);

#endif /* FT_HARNESS_H */
