/**
 * @file update_notice.h
 * @brief Recomp : proposition de la nouvelle version publiée, dans les menus (platform/ft_update.h).
 *
 * Origine : aucune ; ajout de la recomp. Au premier passage dans les menus, si la ligne MISES A JOUR
 * des options graphiques est en service (réglage `check_updates`), la dernière version publiée est
 * lue en arrière-plan. Une version plus récente fait paraître un panneau par-dessus les menus :
 * INSTALLER ET RELANCER la télécharge, puis le jeu se ferme, l'installe et se relance ; PLUS TARD
 * (ou Échap) referme le panneau jusqu'au lancement suivant. Les notes de la version, telles que
 * publiées sur GitHub, défilent au-dessus des choix (haut, bas).
 */
#ifndef FUNTRACKS_UPDATE_NOTICE_H
#define FUNTRACKS_UPDATE_NOTICE_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Lance la vérification au premier appel, puis avance et dessine le panneau quand une version
 *        plus récente est proposée ; il prend alors les touches des menus. À appeler à chaque image des
 *        menus, après la page.
 */
void ft_update_notice_update(void);

/**
 * @brief Dit si la vérification au lancement est en service (réglage `check_updates`, ligne MISES A
 *        JOUR des options graphiques).
 * @return 1 si oui, 0 sinon.
 */
int ft_update_notice_is_check_enabled(void);

/**
 * @brief Dit si le panneau est à l'écran.
 * @return 1 si oui, 0 sinon.
 */
int ft_update_notice_is_open(void);

#ifdef __cplusplus
}
#endif

#endif /* FUNTRACKS_UPDATE_NOTICE_H */
