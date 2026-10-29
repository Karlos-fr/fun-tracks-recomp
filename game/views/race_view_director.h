/**
 * @file race_view_director.h
 * @brief Recomp (docs/MULTIPLAYER_PLAN.md, étape 4) : réalisateur des vues d'une course à plusieurs
 *        joueurs du poste sur un même écran.
 *
 * Origine : aucune ; ajout de la recomp. À chaque image, il décide combien de vues tracer, où les poser
 * et quelle caméra donner à chacune :
 * - les joueurs proches sur le circuit (progression, puis distance réelle : un pont n'unit pas deux
 *   voitures l'une au-dessus de l'autre) partagent une vue, si une caméra peut cadrer lisiblement
 *   toutes leurs voitures (recul borné) ; trois voitures par vue, jusqu'à six si elles sont très
 *   serrées ;
 * - seuils différents pour se rejoindre et se séparer, et un court délai : pas de clignotement ;
 * - une voiture seule garde la caméra de poursuite du jeu (et son regard arrière) ; un groupe a une
 *   caméra qui recule et vise le centre de ses voitures, amortie ;
 * - dispositions : 1 vue plein écran ; 2 côte à côte ; 3 (2 en haut, 1 en bas) ; 4 (2 × 2) ; 5 (3 en
 *   haut, 2 en bas) ; 6 (3 × 2).
 * Un joueur arrêté (arrivé ou éliminé) quitte les groupes ; sa vue suit le joueur encore en course le
 * plus proche, ou disparaît quand tous les joueurs sont arrêtés. Tout dépend de l'état du jeu : les
 * parties rejouées par le harnais sont reproductibles.
 */
#ifndef FUNTRACKS_VIEWS_RACE_VIEW_DIRECTOR_H
#define FUNTRACKS_VIEWS_RACE_VIEW_DIRECTOR_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Plus grand nombre de vues (une par joueur). */
#define FT_RACE_VIEW_MAX 6

/** Caméra d'une vue, dans les conventions du rendu du jeu. */
typedef struct FtRaceViewCamera {
    double position[3];   /**< Position x, y, z dans le monde. */
    double pitch_tenth;   /**< Tangage, en dixièmes de degré. */
    double yaw_tenth;     /**< Cap, en dixièmes de degré. */
} FtRaceViewCamera;

/** Une vue de l'écran. */
typedef struct FtRaceView {
    double rect[4];           /**< Fenêtre dans l'écran : gauche, haut, largeur, hauteur (0 à 1). */
    int32_t car_count;        /**< Nombre de voitures de joueurs suivies. */
    int32_t cars[FT_RACE_VIEW_MAX]; /**< Leurs participants, du plus petit au plus grand. */
    int32_t primary_car;      /**< Voiture de référence : caméra, interface principale, décor. */
    int32_t is_own_camera;    /**< Non nul : caméra de poursuite du jeu de primary_car (voiture seule). */
    FtRaceViewCamera camera;  /**< Caméra (si is_own_camera est nul). */
} FtRaceView;

/**
 * @brief Repart de zéro pour une nouvelle course : une vue par joueur, tous séparés jusqu'au premier
 *        regroupement.
 */
void ft_race_view_director_reset(void);

/**
 * @brief Numéro de la course en cours pour le réalisateur : il change à chaque
 *        ft_race_view_director_reset (ce qui est gardé pour une course est alors à oublier).
 * @return Le numéro.
 */
uint32_t ft_race_view_director_generation(void);

/**
 * @brief Avance le réalisateur d'une image : groupes, dispositions et caméras.
 * @param frame_width Largeur de l'image du jeu, en pixels (pour le cadrage).
 * @param frame_height Hauteur de l'image du jeu, en pixels.
 */
void ft_race_view_director_update(int32_t frame_width, int32_t frame_height);

/**
 * @brief Vues de l'image en cours.
 * @param count Reçoit leur nombre (1 à FT_RACE_VIEW_MAX).
 * @return Les vues, dans l'ordre des fenêtres.
 */
const FtRaceView *ft_race_view_director_views(int32_t *count);

#ifdef __cplusplus
}
#endif

#endif /* FUNTRACKS_VIEWS_RACE_VIEW_DIRECTOR_H */
