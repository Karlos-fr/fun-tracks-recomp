#include "base_types.h"

/* Cases du dorsal graphique, nulles au départ ; celles que le jeu n'appelle jamais (0x00, 0x10,
 * 0x14, 0x24, 0x28, 0x2C) sont retirées avec DirectDraw (étape 6). */
/* Origine : 0x0050EB6C g_FtGraphicsBackendInitialize. */
FtCodePtr32 g_graphics_backend_initialize;
/* Origine : 0x0050EB70 g_FtGraphicsBackendSlot08ByOffset. */
FtCodePtr32 g_graphics_backend_slot08_by_offset;
/* Origine : 0x0050EB74 g_FtGraphicsBackendSlot0CByOffset. */
FtCodePtr32 g_graphics_backend_slot0c_by_offset;
/* Origine : 0x0050EB80 g_FtGraphicsBackendSlot18ByOffset. */
FtCodePtr32 g_graphics_backend_slot18_by_offset;
/* Origine : 0x0050EB84 g_FtGraphicsBackendSlot1CByOffset. */
FtCodePtr32 g_graphics_backend_slot1c_by_offset;
/* Origine : 0x0050EB88 g_FtGraphicsBackendSlot20ByOffset. */
FtCodePtr32 g_graphics_backend_slot20_by_offset;
/* Origine : 0x0050EB98 g_FtGraphicsBackendPaletteOrUpload. */
FtCodePtr32 g_graphics_backend_palette_or_upload;
/* Origine : 0x0050EB9C g_FtGraphicsBackendRestoreSurfaces. */
FtCodePtr32 g_graphics_backend_restore_surfaces;
