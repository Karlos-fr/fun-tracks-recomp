/**
 * @file menu_demo_director.h
 * @brief Recomp (docs/MENU_DEMO_PLAN.md, étape 2) : réalisateur de la course de démo des menus.
 *
 * Il filme la course par plans de quelques secondes, coupés franc comme dans la démo d'origine :
 * caméras au bord de la piste qui suivent une voiture, poursuite, vue de face, vue plongeante.
 * Les plans ne dépendent que de la course : même suite d'images à chaque lancement.
 */
#ifndef FUNTRACKS_MENU_DEMO_DIRECTOR_H
#define FUNTRACKS_MENU_DEMO_DIRECTOR_H

#include "game/base_types.h"

/** Caméra choisie par le réalisateur, dans les unités du rendu du monde. */
typedef struct FtMenuDemoCamera {
    double position[3];        /**< Position x, y, z (y vers le bas). */
    double pitch_tenth_degree; /**< Inclinaison, en dixièmes de degré, comme les caméras du jeu. */
    double yaw_tenth_degree;   /**< Cap, en dixièmes de degré, comme les caméras du jeu. */
    int32_t observed_car;      /**< Voiture filmée. */
} FtMenuDemoCamera;

/** @brief Repart du premier plan (course de démo chargée). */
void ft_menu_demo_director_reset(void);

/**
 * @brief Avance le réalisateur au temps de la course et donne la caméra de l'image.
 * @param camera Reçoit la caméra.
 */
void ft_menu_demo_director_update(FtMenuDemoCamera *camera);

#endif
