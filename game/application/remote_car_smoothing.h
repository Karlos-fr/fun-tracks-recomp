/**
 * @file remote_car_smoothing.h
 * @brief Recomp (docs/NETWORK_PLAN.md, étape 4) : lissage de l'affichage des voitures distantes.
 *
 * Origine : aucune ; ajout de la recomp. En réseau, l'état d'une voiture distante est recopié tel
 * quel à chaque paquet reçu (code de 1997), et avancé par sa vitesse entre deux paquets : sur
 * Internet, un paquet en retard ou perdu se voit comme un saut. L'affichage garde, pour chaque
 * voiture distante, un décalage : une correction de sa position (un pas d'image très différent des
 * pas d'avant) y passe en entier, puis s'efface en une dizaine d'images. La simulation n'est pas
 * touchée : la position décalée ne sert qu'à placer les objets de la voiture à l'écran, et la
 * position simulée est rétablie à l'identique aussitôt après.
 */
#ifndef FUNTRACKS_APPLICATION_REMOTE_CAR_SMOOTHING_H
#define FUNTRACKS_APPLICATION_REMOTE_CAR_SMOOTHING_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Oublie l'état du lissage (départ d'une course). */
void ft_remote_smoothing_reset(void);

/**
 * @brief Avant de placer les objets d'une voiture : pour une voiture distante, avance le lissage et
 *        remplace sa position par la position affichée.
 * @param car_index Voiture.
 */
void ft_remote_smoothing_begin_car(int32_t car_index);

/**
 * @brief Après avoir placé les objets d'une voiture : rétablit la position simulée.
 * @param car_index Voiture.
 */
void ft_remote_smoothing_end_car(int32_t car_index);

#ifdef __cplusplus
}
#endif

#endif /* FUNTRACKS_APPLICATION_REMOTE_CAR_SMOOTHING_H */
