#include "base_types.h"
#include "renderer/resource_memory.h"
#include "renderer/graphics_dispatch.h"

/* The 44-byte lookup record uses four-byte packing in every view. */
#pragma pack(push, 4)
typedef struct FtResourceLookupRecord {
    uint32_t values[11];
} FtResourceLookupRecord;
#pragma pack(pop)

typedef struct FtRendererResourceRecord {
    FtAddress32 name_00;
    uint32_t fields_04_to_30[12];
    int32_t variant_34;
    FtAddress32 payload_38;
} FtRendererResourceRecord;

typedef struct FtStoredResourceLookupRecord {
    uint32_t values[24];
} FtStoredResourceLookupRecord;



extern FtAddress32 g_render_rgb_palette_for_quantized_index_table;
extern FtAddress32 g_render_quantized_rgb_palette_index_table;

#define FT_PALETTE_INITIALIZATION_PENDING \
    g_render_quantized_palette_initialization_pending
#define FT_RESOURCE_CONVERSION_PENDING \
    g_render_resource_conversion_pending
#define FT_RESOURCE_LOOKUP_CAPACITY \
    g_render_resource_lookup_table.capacity
#define FT_RESOURCE_LOOKUP_ENTRIES \
    g_render_resource_lookup_table.entries

/* Defined by resource_memory.c (0x004BACE8). */
extern int32_t g_render_quantized_palette_initialization_pending;
/* Defined by resource_memory.c (0x004BACEC). */
extern int32_t g_render_resource_conversion_pending;


/* MSVC 4.2 context preserves the original CMP operand order.
 * This unused inline declaration emits no code; original CU is unproven. */


/* Canonical routine moved to the renderer compilation unit. */


/* Origine : 0x0045E9B0 g_render_rgb_palette_for_quantized_index_table. */


/* 0x00463E00 is reconstructed in mesh_resource_preparation.c. */

/* Origine : 0x0051AB34 g_FtRgbPaletteForQuantizedIndexTable. */
FtAddress32 g_render_rgb_palette_for_quantized_index_table;

/* Origine : 0x0051FE48 g_FtQuantizedRgbPaletteIndexTable. */
FtAddress32 g_render_quantized_rgb_palette_index_table;
