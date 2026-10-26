/**
 * @file timed_message_slots.c
 * @brief Places des messages temporaires ; les routines sont dans timed_messages.c.
 */
#include "game/application/race_presentation.h"
#include "game/application/timed_message_slots.h"

/* Origine : 0x00552F24 g_FtTimedMessageSlotsAddress. */
uint8_t *g_app_timed_message_slots_address;
