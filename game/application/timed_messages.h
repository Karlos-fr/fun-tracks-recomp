/**
 * @file timed_messages.h
 * @brief Messages temporaires affichés en course (cinq places).
 */
#ifndef FT_APPLICATION_TIMED_MESSAGES_H
#define FT_APPLICATION_TIMED_MESSAGES_H

#include "game/base_types.h"

/** Affiche un message pendant lifetime images (cinq places au plus). Rend la place prise, ou -1
 *  si toutes sont occupées. */
int32_t ft_app_add_timed_message(const char *text, int32_t lifetime, int32_t display_parameter,
    int32_t target_index);
/** Vieillit les messages affichés et libère ceux qui ont expiré. */
void ft_app_update_timed_message_slot_lifetimes(void);
/** Dessine les messages affichés. */
void ft_app_render_timed_messages(void);

#endif
