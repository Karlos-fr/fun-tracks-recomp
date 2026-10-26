#include "reconstruction/absolute_symbols.h"
#include "renderer/software_sample_rasterization.h"
#include "renderer/software_lookup_rasterization.h"
#include "audio/cd_audio.h"
#include "renderer/resource_memory.h"


/* Keep the original bootstrap translation-unit layout while ownership lives
 * in the corresponding subsystem source files. */
#include "../platform/graphics_backend_slots.c"
#include "../renderer/software_renderer_slots.c"
#include "../application/graphics_mode_alias.c"
#include "../renderer/lft_font_glyph_resource_alias.c"
