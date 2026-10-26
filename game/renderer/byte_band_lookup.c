/**
 * @file byte_band_lookup.c
 * @brief Table des bandes d'octets ; la routine est dans race_session_state.c.
 */
#include "game/renderer/byte_band_lookup.h"

/* Origine : 0x00553080 g_FtByteBandLookupBase. */
uint8_t *g_gfx_byte_band_lookup_base;
/* Origine : 0x005530E8 g_FtByteBandLookupArenaIndex. */
int32_t g_gfx_byte_band_lookup_arena_index;
