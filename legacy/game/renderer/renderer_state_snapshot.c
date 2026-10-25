#include "base_types.h"

typedef struct FtRendererResourcePair {
    FtAddress32 first;
    FtAddress32 second;
} FtRendererResourcePair;


extern int16_t g_FtRendererMode4C4E58;
extern int32_t g_FtRendererSelectionBySlot4C4E88[79];
extern int32_t g_FtRendererCurrentEntryIndex4C50CC;
extern FtAddress32 g_FtRendererEntryBySlot4C5140[16];
extern FtAddress32 g_FtRendererCurrentObject4C5298;
extern int32_t g_FtRendererCurrentSlot4C529C;
extern FtAddress32 g_FtRendererSavedEntryBySlot4C52A0[16];
extern int32_t g_FtRendererSavedSelectionBySlot4C52E0[16];
extern FtAddress32 g_FtRendererSavedCurrentObject4C5320;
extern FtAddress32 g_FtRendererSavedResourceValue4C5324;
extern int32_t g_FtRendererSavedCurrentSlot4C5328;
extern int32_t g_FtRendererSavedCurrentEntryIndex4C532C;
extern int32_t g_FtRendererSavedSelectionIndex4C5330;
extern int16_t g_FtRendererSavedMode4C5334;
#define FT_RENDERER_RESOURCE_VALUE (*(FtAddress32 *)g_FtRendererResourcePairsEnd4C4E40)
#define FT_RENDERER_RESOURCE_SECOND (*(int32_t *)((unsigned char *)g_FtRendererResourcePairsEnd4C4E40 + 0x4))
#define FT_RENDERER_MODE g_FtRendererMode4C4E58
#define FT_RENDERER_SELECTION_BY_SLOT g_FtRendererSelectionBySlot4C4E88
#define FT_RENDERER_CURRENT_ENTRY_INDEX g_FtRendererCurrentEntryIndex4C50CC
#define FT_RENDERER_ENTRY_BY_SLOT g_FtRendererEntryBySlot4C5140
#define FT_RENDERER_CURRENT_OBJECT g_FtRendererCurrentObject4C5298
#define FT_RENDERER_CURRENT_SLOT g_FtRendererCurrentSlot4C529C
#define FT_RENDERER_SAVED_ENTRY_BY_SLOT g_FtRendererSavedEntryBySlot4C52A0
#define FT_RENDERER_SAVED_SELECTION_BY_SLOT \
    g_FtRendererSavedSelectionBySlot4C52E0
#define FT_RENDERER_SAVED_CURRENT_OBJECT g_FtRendererSavedCurrentObject4C5320
#define FT_RENDERER_SAVED_RESOURCE_VALUE g_FtRendererSavedResourceValue4C5324
#define FT_RENDERER_SAVED_CURRENT_SLOT g_FtRendererSavedCurrentSlot4C5328
#define FT_RENDERER_SAVED_CURRENT_ENTRY_INDEX \
    g_FtRendererSavedCurrentEntryIndex4C532C
#define FT_RENDERER_SAVED_SELECTION_INDEX \
    g_FtRendererSavedSelectionIndex4C5330
#define FT_RENDERER_SAVED_MODE g_FtRendererSavedMode4C5334


// GLOBAL: FUNWIN 0x004C4E58
int16_t g_FtRendererMode4C4E58;
// GLOBAL: FUNWIN 0x004C4E88
int32_t g_FtRendererSelectionBySlot4C4E88[79];
// GLOBAL: FUNWIN 0x004C50CC
int32_t g_FtRendererCurrentEntryIndex4C50CC;
// GLOBAL: FUNWIN 0x004C5140
FtAddress32 g_FtRendererEntryBySlot4C5140[16];
// GLOBAL: FUNWIN 0x004C5298
FtAddress32 g_FtRendererCurrentObject4C5298;
// GLOBAL: FUNWIN 0x004C529C
int32_t g_FtRendererCurrentSlot4C529C;
// GLOBAL: FUNWIN 0x004C52A0
FtAddress32 g_FtRendererSavedEntryBySlot4C52A0[16];
// GLOBAL: FUNWIN 0x004C52E0
int32_t g_FtRendererSavedSelectionBySlot4C52E0[16];
// GLOBAL: FUNWIN 0x004C5320
FtAddress32 g_FtRendererSavedCurrentObject4C5320;
// GLOBAL: FUNWIN 0x004C5324
FtAddress32 g_FtRendererSavedResourceValue4C5324;
// GLOBAL: FUNWIN 0x004C5328
int32_t g_FtRendererSavedCurrentSlot4C5328;
// GLOBAL: FUNWIN 0x004C532C
int32_t g_FtRendererSavedCurrentEntryIndex4C532C;
// GLOBAL: FUNWIN 0x004C5330
int32_t g_FtRendererSavedSelectionIndex4C5330;
// GLOBAL: FUNWIN 0x004C5334
int16_t g_FtRendererSavedMode4C5334;
