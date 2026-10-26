/**
 * @file empty_render_submission.h
 * @brief Données globales définies par empty_render_submission.c.
 */
#ifndef FT_GAME_RENDERER_EMPTY_RENDER_SUBMISSION_H
#define FT_GAME_RENDERER_EMPTY_RENDER_SUBMISSION_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

extern uint8_t *g_render_command_write_cursor;
extern void **g_world_record_pool_base;

#ifdef __cplusplus
}
#endif

#endif
