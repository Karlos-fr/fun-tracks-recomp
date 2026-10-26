#include "game/data/absolute_symbols.h"
#include "render/software/software_sample_rasterization.h"
#include "render/software/software_lookup_rasterization.h"
#include "game/audio/cd_audio.h"
#include "render/software/resource_memory.h"


/* Keep the original bootstrap translation-unit layout while ownership lives
 * in the corresponding subsystem source files. */
#include "game/application/graphics_mode_alias.c"
#include "game/renderer/lft_font_glyph_resource_alias.c"
