/*
 * Timed text message slots (0x004042F0-0x0040435F).
 *
 * Original file proven by its constant pool, 0x00479138 (0.0), a value the
 * preceding and the next files keep in their own copies.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */

#include <stdlib.h>
#include "renderer/store_timed_text_message.h"
#include <string.h>

/* Timed text overlay. */
#define FT_TIMED_TEXT_COUNTDOWNS g_app_timed_text_slot_countdowns
#define FT_TIMED_TEXT_BUFFERS g_gfx_timed_text_slot_buffers

/* Owned data, in original address order. */

/* Origine : 0x004BEB50 g_FtTimedTextSlotBuffers. */
char g_gfx_timed_text_slot_buffers[2560];

/* Origine : 0x004042F0 StoreTimedTextMessage. */
void ft_gfx_store_timed_text_message(const char *text, double countdown)
{
    int32_t slot_index;

    slot_index = 0;
    do {
        if (FT_TIMED_TEXT_COUNTDOWNS[slot_index] == 0.0 ||
            slot_index == 9) {
            FT_TIMED_TEXT_COUNTDOWNS[slot_index] = countdown;
            strcpy(FT_TIMED_TEXT_BUFFERS + slot_index * 256, text);
            return;
        }
        slot_index++;
    } while (slot_index < 10);
}
