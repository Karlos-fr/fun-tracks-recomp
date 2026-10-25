/* Existing 3DS shared storage; bodies live in renderer/resource_memory.c.
 * Original data contribution boundary and layout remain unproven.
 */
#include "renderer/resource_memory.h"

/* Origine : 0x0051AB48 g_Ft3dsParseResultValues. */
uint32_t g_fmt_ds_parse_result_values[219];
/* Origine : 0x0051FB7C g_Ft3dsPrimaryListInsertCursor. */
FtAddress32 g_fmt_ds_primary_list_insert_cursor;
/* Origine : 0x0051FB84 g_Ft3dsSecondaryListInsertCursor. */
FtAddress32 g_fmt_ds_secondary_list_insert_cursor;
/* Origine : 0x0051FC30 g_Ft3dsParserScratchValues. */
uint32_t g_fmt_ds_parser_scratch_values[22];
/* Origine : 0x0051FE2C g_Ft3dsChunkEnd. */
FtAddress32 g_fmt_ds_chunk_end;
/* Origine : 0x0051FE50 g_Ft3dsParserResourceScratch. */
Ft3dsResourceScratch g_fmt_ds_parser_resource_scratch;
/* Origine : 0x00520394 g_Ft3dsPrimaryListHead. */
FtAddress32 g_fmt_ds_primary_list_head;
/* Origine : 0x00520398 g_Ft3dsSecondaryListHead. */
FtAddress32 g_fmt_ds_secondary_list_head;
