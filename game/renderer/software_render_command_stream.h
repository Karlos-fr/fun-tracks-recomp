/**
 * @file software_render_command_stream.h
 * @brief Descripteur LI00 (construit en 0x004100B0, lu en 0x00410380).
 */
#ifndef FUNTRACKS_SOFTWARE_RENDER_COMMAND_STREAM_H
#define FUNTRACKS_SOFTWARE_RENDER_COMMAND_STREAM_H
#include "game/base_types.h"
#include "game/application/script_player_runtime.h"
/* Observed LI00 descriptor, built at 0x004100B0 and read at 0x00410380. */
typedef struct FtRenderCommandSourceRecord {
    const unsigned char *command_bytes; /* Contenu du bloc li00. */
    const unsigned char *pair_words;    /* Contenu du bloc li01 : couples de 16 bits signés. */
    int32_t pair_count;
} FtRenderCommandSourceRecord;
#endif
