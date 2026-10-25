#include "reconstruction/absolute_symbols.h"

typedef struct FtRendererResourcePair {
    FtAddress32 first;
    FtAddress32 second;
} FtRendererResourcePair;

extern double ft_app_read_renderer_frame_delta(void);
extern int32_t ft_app_update_and_render_script_player(void);
extern int32_t ft_app_move_renderer_selection(int32_t direction);
extern void ft_app_snapshot_renderer_state(void);
extern int32_t ft_app_process_sound_queue_if_enabled(void);
extern void ft_render_initialize_state_record_with128_byte_buffer(void *state);

extern FtRendererResourcePair g_FtRendererResourcePairs4C4CB0[50];
extern FtRendererResourcePair g_FtRendererResourcePairsEnd4C4E40[1];
extern int16_t g_FtRendererMode4C4E58;
extern int32_t g_FtRendererUpdateActiveByOffset4C4E80;
extern int32_t g_FtRendererSelectionBySlot4C4E88[79];
extern int32_t g_FtRendererCurrentEntryIndex4C50CC;
extern uint8_t g_FtObservedAbsoluteData_004C4E48[8];
extern FtAddress32 g_FtRendererDefaultEntryByOffset4C50D8;
extern FtAddress32 g_FtRendererResourcePairAllocation4C5108[1];
extern int32_t g_FtRendererAbortRequestedByOffset4C5134;
extern uint8_t g_FtObservedAbsoluteData_004C5138[4];
extern uint8_t g_FtObservedAbsoluteData_004C5180[8];
extern int32_t g_FtRendererStringLengthByOffset4C513C;
extern FtAddress32 g_FtRendererEntryBySlot4C5140[16];
extern FtAddress32 g_FtRendererCurrentObject4C5298;
extern int32_t g_FtRendererCurrentSlot4C529C;
extern uint8_t g_FtObservedAbsoluteData_004C5336[4];
#define FT_RENDERER_RESOURCE_PAIRS g_FtRendererResourcePairs4C4CB0
#define FT_RENDERER_RESOURCE_STATE g_FtRendererResourcePairsEnd4C4E40[0]
#define FT_RENDERER_MODE g_FtRendererMode4C4E58
#define FT_INPUT_COUNTER g_FtInputCounterByOffset4C4E5C
#define FT_RENDERER_UPDATE_ACTIVE g_FtRendererUpdateActiveByOffset4C4E80
#define FT_RENDERER_SELECTION_BY_SLOT g_FtRendererSelectionBySlot4C4E88
#define FT_RENDERER_CURRENT_ENTRY_INDEX g_FtRendererCurrentEntryIndex4C50CC
#define FT_RENDERER_FRAME_FRACTION \
    (*(double *)(void *)g_FtObservedAbsoluteData_004C4E48)
#define FT_RENDERER_DEFAULT_ENTRY g_FtRendererDefaultEntryByOffset4C50D8
#define FT_RENDERER_RESOURCE_PAIR_ALLOCATION \
    g_FtRendererResourcePairAllocation4C5108[0]
#define FT_RENDERER_ABORT_REQUESTED g_FtRendererAbortRequestedByOffset4C5134
#define FT_RENDERER_FRAME_INDEX \
    (*(long *)(void *)g_FtObservedAbsoluteData_004C5138)
#define FT_RENDERER_FRAME_DELTA \
    (*(double *)(void *)g_FtObservedAbsoluteData_004C5180)
#define FT_RENDERER_STRING_LENGTH g_FtRendererStringLengthByOffset4C513C
#define FT_RENDERER_ENTRY_BY_SLOT g_FtRendererEntryBySlot4C5140
#define FT_RENDERER_CURRENT_OBJECT g_FtRendererCurrentObject4C5298
#define FT_RENDERER_CURRENT_SLOT g_FtRendererCurrentSlot4C529C
#define FT_RENDERER_SAVED_BYTE_COUNT \
    (*(long *)(void *)g_FtObservedAbsoluteData_004C5336)
#define FT_RENDERER_STATE_51FC20 g_FtRendererStateByOffset51FC20
#define FT_RENDERER_STATE_51FE30 (*(int32_t *)&g_FtRendererStateByOffset51FE30.free_slot_hint)
#define FT_RENDERER_STATE_51FE98 (*(int32_t *)&g_FtRendererStateByOffset51FE98.free_slot_hint)







/* Canonical routine moved to the renderer compilation unit. */





// GLOBAL: FUNWIN 0x004c4e80
int32_t g_FtRendererUpdateActiveByOffset4C4E80;
// GLOBAL: FUNWIN 0x004c50d8
FtAddress32 g_FtRendererDefaultEntryByOffset4C50D8;
// GLOBAL: FUNWIN 0x004c5134
int32_t g_FtRendererAbortRequestedByOffset4C5134;
// GLOBAL: FUNWIN 0x004c513c
int32_t g_FtRendererStringLengthByOffset4C513C;

// GLOBAL: FUNWIN 0x0051FC20
uint32_t g_FtRendererStateByOffset51FC20[4];
