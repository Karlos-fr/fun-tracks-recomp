#ifndef FUNTRACKS_SOFTWARE_RENDER_COMMAND_STREAM_H
#define FUNTRACKS_SOFTWARE_RENDER_COMMAND_STREAM_H
#include "base_types.h"
#include "application/script_player_runtime.h"
/* Observed LI00 descriptor, built at 0x004100B0 and read at 0x00410380. */
typedef struct FtRenderCommandSourceRecord {
    unsigned char *command_bytes;
    short *pair_words;
    int32_t pair_count;
} FtRenderCommandSourceRecord;
#endif
