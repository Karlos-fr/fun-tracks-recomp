#include "reconstruction/absolute_symbols.h"

extern void InitializeRendererStateByOffset51FE30(void);
extern void InitializeRendererStateByOffset51FE98(void);
extern void InitializeRendererStateByOffset51FC20(void);
extern FtAddress32 AllocateMemoryIfNonzero(uint32_t size);
extern void InitializeRendererScratchBuffersByOffset51A9D8(void);
extern void InitializeRendererScratchBuffersByOffset51AA5C(void);
extern long CloseCdAudioDevice(void);
extern long StopCdAudioPlayback(void);
extern void InitializeDefaultRendererResourceDescriptor(void);

/* Keep the original bootstrap translation-unit layout while ownership lives
 * in the corresponding subsystem source files. */
#include "../platform/graphics_backend_slots.c"
#include "../renderer/software_renderer_slots.c"
#include "../application/graphics_mode_alias.c"
#include "../renderer/lft_font_glyph_resource_alias.c"
