/**
 * @file empty_render_submission.c
 * @brief Liste des commandes de rendu du monde et curseur d'écriture.
 */
#include "game/base_types.h"
#include "game/renderer/empty_render_submission.h"

/* Origine : 0x005C538C g_FtWorldRecordPoolBase. */
void **g_world_record_pool_base;
/* Origine : 0x005C53D0 g_FtRenderCommandWriteCursor. */
uint8_t *g_render_command_write_cursor;
