#ifndef FUNTRACKS_SOFTWARE_RENDER_COMMAND_STREAM_H
#define FUNTRACKS_SOFTWARE_RENDER_COMMAND_STREAM_H
#include "base_types.h"
/* Observed LI00 descriptor, built at 0x004100B0 and read at 0x00410380. */
typedef struct FtRenderCommandSourceRecord {
    unsigned char *command_bytes;
    short *pair_words;
    long pair_count;
} FtRenderCommandSourceRecord;
unsigned long ft_app_build_software_render_command_stream_by_index(long command_index);
#endif
