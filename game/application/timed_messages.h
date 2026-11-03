/**
 * @file timed_messages.h
 * @brief Messages temporaires affichés en course (cinq places).
 */
#ifndef FT_APPLICATION_TIMED_MESSAGES_H
#define FT_APPLICATION_TIMED_MESSAGES_H

#include "game/base_types.h"

/**
 * @brief Affiche un message pendant un nombre d'images (cinq places au plus).
 * @param text Texte du message.
 * @param lifetime Durée d'affichage, en images.
 * @param display_parameter Paramètre d'affichage, gardé dans la place mais jamais lu.
 * @param target_index Voiture visée, gardée dans la place mais jamais lue.
 * @return La place prise, ou -1 si toutes sont occupées.
 */
int32_t ft_app_add_timed_message(const char *text, int32_t lifetime, int32_t display_parameter,
    int32_t target_index);
/** Vieillit les messages affichés et libère ceux qui ont expiré. */
void ft_app_update_timed_message_slot_lifetimes(void);
/** Dessine les messages affichés. */
void ft_app_render_timed_messages(void);

#endif
