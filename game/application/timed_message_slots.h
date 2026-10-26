/**
 * @file timed_message_slots.h
 * @brief Places des messages temporaires.
 */
/**
 * @file timed_message_slots.h
 * @brief Données globales définies par timed_message_slots.c.
 */
#ifndef FT_GAME_APPLICATION_TIMED_MESSAGE_SLOTS_H
#define FT_GAME_APPLICATION_TIMED_MESSAGE_SLOTS_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Places des messages temporaires (FtTimedMessageSlot[5]). */
extern uint8_t *g_app_timed_message_slots_address;

#ifdef __cplusplus
}
#endif

#endif
