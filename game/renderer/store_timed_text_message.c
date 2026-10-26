/**
 * @file store_timed_text_message.c
 * @brief Places des textes temporaires des menus (0x004042F0-0x0040435F).
 *
 * Fichier d'origine établi par sa réserve de constantes, 0x00479138 (0,0), valeur dont les fichiers
 * précédent et suivant gardent leurs propres copies.
 */

#include <stdlib.h>
#include "game/renderer/store_timed_text_message.h"
#include <string.h>

/* Timed text overlay. */
#define FT_TIMED_TEXT_COUNTDOWNS g_app_timed_text_slot_countdowns
#define FT_TIMED_TEXT_BUFFERS g_gfx_timed_text_slot_buffers


/* Origine : 0x004BEB50 g_FtTimedTextSlotBuffers. */
char g_gfx_timed_text_slot_buffers[2560];
