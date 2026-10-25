#ifndef FUNTRACKS_MENU_CANADA_RESOURCES_H
#define FUNTRACKS_MENU_CANADA_RESOURCES_H

#include "base_types.h"

#define FT_CANADA_TEXTURE_FILE_COUNT 8
#define FT_CANADA_TEXTURE_PATH_STRIDE 50
#define FT_CANADA_TEXTURE_MAX_FILE_SIZE 1048576
#define FT_CANADA_TEXTURE_PAGE_SIZE 65536
#define FT_CANADA_SHADOW_BLOCK_SIZE 65536
#define FT_CANADA_SHADE_ROW_SIZE 256

extern long MeasureLftTextWidth(const char *text, long font_slot);
extern long RenderLftText(const char *text, long font_slot, long x, long y);
extern void PresentSoftwareFramebuffer(void);
extern void GraphicsBackendDispatch30(FtAddress32 value);
extern long GetFileSizeByPath(const char *file_name);
extern long ReadExactFileSliceAtOffset(
    const char *file_name,
    void *destination,
    unsigned long byte_count,
    long offset);
extern long InitializeScriptPlayerFromLiChunks(
    void *first_chunk,
    const unsigned long *primary_lookup_table,
    const unsigned long *secondary_lookup_values);
extern long BuildTextureMipmaps(
    FtAddress32 state,
    long width,
    long height,
    long x,
    long y,
    long count,
    FtAddress32 table_a,
    FtAddress32 table_b,
    FtAddress32 palette);
extern long AllocateWorldSpatialObject(
    FtAddress32 owner_slot,
    FtAddress32 bounds,
    FtAddress32 user,
    unsigned long field_1e,
    unsigned long field_20,
    long radius,
    unsigned long field_24);
extern void *memset(void *destination, int value, unsigned long count);

extern FtAddress32 g_FtSoftwareFramebufferByOffset4BE840;
extern uint8_t g_FtObservedAbsoluteData_004BE5F4[28];
extern int32_t g_FtSystemFontHandles[8];
extern uint8_t g_FtObservedAbsoluteData_004BE5A8[12];
extern FtAddress32 g_FtCanadaTextureLoadBuffer;
extern FtAddress32 g_FtCanadaShadowWorkspaceAllocation;
extern int32_t g_FtRenderSequenceRecordTableByteSize;
extern FtAddress32 g_FtRenderSequenceRecordTable;
extern int32_t g_FtRenderSequenceRecordIndex;
extern int32_t g_FtRenderSequenceFrameIndex;
extern long g_FtObservedAbsoluteData_004BE734;
extern FtAddress32 g_FtCanadaTexturePageTableAnchor[30];
extern FtAddress32 g_FtCanadaShadowTables[3];
extern uint8_t g_FtObservedAbsoluteData_004BF570[12];
extern long g_FtMenuPlacementStateB;
extern long g_FtMenuCarPlacementFileSize;
extern long g_FtObservedAbsoluteData_004BE814;
extern uint8_t g_FtObservedAbsoluteData_004BE658[4];
extern FtAddress32 g_FtWorldDwordPool1000;
extern FtAddress32 g_FtActiveLevelShadowData;
extern FtAddress32 g_FtMainRenderStateAddress;
extern long g_FtDisplayModeIndexByOffset4BE730;
extern unsigned long g_FtDisplayDimensions[];
extern FtAddress32 g_FtMenuWorldObjectRecords;
extern char g_FtCanadaTextureFileNames[];
extern char g_FtCanadaShadowFileName[];

void InitializeMenuCanadaSceneResources(void);
void LoadMenuCarSceneResources(void);
long LoadCanadaTextureFilesIntoPageTable(void);
long LoadCanadaShadowDataAndBuildShadeTable(void);

#endif
