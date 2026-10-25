/*
 * Front-end sequence frame, menu scene setup and shutdown (0x00402970-0x00403AD1).
 *
 * Original file proven by its constant pool, 0x00479058-0x00479107 (1.0 ... 10.0):
 * the next file keeps its own copy of 1.0 at 0x00479108. 004038C0 and 00403AD0
 * use no constant and stay with the preceding routines.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */

#include <stdlib.h>
#include "renderer/software_render_parameters.h"
#include <string.h>

/* Compiled as C++ for operator new and delete (0x004695E0, 0x004695F0,
 * called by the original routines); every name keeps C linkage. */
extern "C" {

#include "renderer/update_frontend_sequence_frame.h"
#include "renderer/configure_current_display_mode.h"
#include "renderer/initialize_menu_resources_and_state.h"
#include "renderer/apply_animated_menu_framebuffer_ripple.h"
#include "audio/cd_audio.h"
#include "application/menu_text_tables.h"

/* Field accessors over the observed data blocks. */
#define FT_LONG_IN(block, offset) (*(long *)(void *)((block) + (offset)))
#define FT_WORD_IN(block, offset) (*(short *)(void *)((block) + (offset)))
#define FT_ADDRESS_IN(block, offset) (*(FtAddress32 *)(void *)((block) + (offset)))
#define FT_DOUBLE_IN(block, offset) (*(double *)(void *)((block) + (offset)))

/* Menu scene views used by InitializeMenuSceneResources. */
#define g_FtAlias_g_FtObservedAbsoluteData_004BE5F4_004BE600 \
    (*(FtAddress32 *)(void *)(g_FtObservedAbsoluteData_004BE5F4 + 12))
#define g_FtAlias_g_FtObservedAbsoluteData_004BE5F4_004BE60C \
    (*(FtAddress32 *)(void *)(g_FtObservedAbsoluteData_004BE5F4 + 24))
#define g_FtAlias_g_FtObservedAbsoluteData_004BE5A8_004BE5B0 \
    (*(FtAddress32 *)(void *)(g_FtObservedAbsoluteData_004BE5A8 + 8))
#define g_FtAlias_g_FtObservedAbsoluteData_004BE86C_004BE870 \
    (*(FtAddress32 *)(void *)((unsigned char *)g_FtObservedAbsoluteData_004BE86C + 4))

/* Front-end sequence state. The scalar double view of 0x004BE850 keeps the
 * original FPU operand order; literal doubles emit the proven .rdata pool. */
#define FT_FRONTEND_TIME_STEP FT_DOUBLE_IN(g_FtObservedAbsoluteData_004BE578, 0)
#define FT_FRONTEND_DECODER_TIME FT_DOUBLE_IN(g_FtObservedAbsoluteData_004BE560, 0)
#define FT_FRONTEND_DECODER_FRAME FT_LONG_IN(g_FtObservedAbsoluteData_004BE560, 12)
#define FT_FRONTEND_PALETTE_A FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE578, 8)
#define FT_FRONTEND_VOICE FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE578, 12)
#define FT_FRONTEND_COUNTER_A FT_LONG_IN(g_FtObservedAbsoluteData_004BE578, 16)
#define FT_FRONTEND_COUNTER_B FT_LONG_IN(g_FtObservedAbsoluteData_004BE594, 0)
#define FT_FRONTEND_TIMER_B FT_DOUBLE_IN(g_FtObservedAbsoluteData_004BE594, 4)
#define FT_FRONTEND_RESULT FT_LONG_IN(g_FtObservedAbsoluteData_004BE594, 12)
#define FT_FRONTEND_TIMER_C FT_DOUBLE_IN(g_FtObservedAbsoluteData_004BE5A8, 0)
#define FT_FRONTEND_PALETTE_B FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE5A8, 8)
#define FT_FRONTEND_DECODER FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE5B8, 0)
#define FT_FRONTEND_PALETTE_C FT_ADDRESS_IN((g_FtObservedAbsoluteData_004BE5B8 + 16), 0)
#define FT_FRONTEND_PALETTE_MODE FT_WORD_IN((g_FtObservedAbsoluteData_004BE5B8 + 16), 4)
#define FT_FRONTEND_INPUT_STATE FT_LONG_IN(g_FtObservedAbsoluteData_004BE5F4, 8)
#define FT_FRONTEND_RUNNING FT_LONG_IN(g_FtObservedAbsoluteData_004BE5F4, 12)
#define FT_FRONTEND_AUDIO_WAIT FT_LONG_IN(g_FtObservedAbsoluteData_004BE5F4, 20)
#define FT_FRONTEND_SELECTED_TRACK FT_LONG_IN(g_FtObservedAbsoluteData_004BE62C, 0)
#define FT_FRONTEND_CHEAT_COUNT FT_LONG_IN(g_FtObservedAbsoluteData_004BE634, 0)
#define FT_FRONTEND_FILE_STATE FT_LONG_IN(g_FtObservedAbsoluteData_004BE710, 0)
#define FT_FRONTEND_FILE_REQUEST FT_LONG_IN(g_FtObservedAbsoluteData_004BE718, 0)
#define FT_FRONTEND_PALETTE_DEST FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE720, 0)
#define FT_FRONTEND_FLASH_COUNTER FT_LONG_IN(g_FtObservedAbsoluteData_004BE720, 4)
#define FT_FRONTEND_FRAME_COUNT FT_LONG_IN(g_FtObservedAbsoluteData_004BE72C, 0)
#define FT_FRONTEND_TARGET_C FT_ADDRESS_IN((g_FtObservedDataBlock_00404A40_004BE768 + 24), 0)
#define FT_FRONTEND_TARGET_D FT_ADDRESS_IN((g_FtObservedDataBlock_00404A40_004BE768 + 24), 4)
#define FT_FRONTEND_TARGET_E FT_ADDRESS_IN((g_FtObservedDataBlock_00404A40_004BE768 + 24), 8)
#define FT_FRONTEND_TARGET_F FT_ADDRESS_IN((g_FtObservedDataBlock_00404A40_004BE768 + 64), 20)
#define FT_FRONTEND_FILE_WRITTEN FT_LONG_IN(g_FtObservedAbsoluteData_004BE820, 8)
/* Double view of owner 0x004BE844 + 12; no separate storage is defined here.
 * A scalar declaration preserves the original FPU operand order. */
#define FT_FRONTEND_TIMER_A (*(double *)(g_FtObservedAbsoluteData_004BE844 + 0xc))
#define FT_FRONTEND_TIMER_F g_FtInputRateBField4BE8A0
#define FT_FRONTEND_TIMER_G g_FtInputRateAField4BE8C0
#define FT_FRONTEND_INPUT_FRAME FT_LONG_IN(g_FtObservedAbsoluteData_004BE878, 0)
#define FT_FRONTEND_TIMER_D FT_LONG_IN(g_FtObservedAbsoluteData_004BE878, 4)
#define FT_FRONTEND_RESOURCES ((FtAddress32 *)(void *)(g_FtObservedAbsoluteData_004BE878 + 8))
#define FT_FRONTEND_SOUND_A FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE8B0, 0)
#define FT_FRONTEND_SOUND_B FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE8B0, 4)
#define FT_FRONTEND_SOUND_BUFFER FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE8B0, 8)
#define FT_FRONTEND_CD_STATE FT_LONG_IN(g_FtObservedAbsoluteData_004BE8B0, 12)
#define FT_FRONTEND_FILE_BUFFER ((void *)g_FtObservedAbsoluteData_004BF580)
#define FT_FRONTEND_CHEAT_LATCH FT_LONG_IN(g_FtObservedAbsoluteData_004BF550, 0)
#define FT_FRONTEND_CHEAT_FLASH FT_LONG_IN(g_FtObservedAbsoluteData_004BF550, 4)
#define FT_FRONTEND_CHEAT_TIMEOUT FT_LONG_IN(g_FtObservedAbsoluteData_004BF550, 20)
#define FT_FRONTEND_CD_CONFIG FT_LONG_IN((g_FtObservedAbsoluteData_004BF580 + 243), 4)
#define FT_FRONTEND_CD_ENABLED FT_LONG_IN((g_FtObservedAbsoluteData_004BF580 + 243), 8)
#define FT_FRONTEND_VOLUME FT_LONG_IN((g_FtObservedAbsoluteData_004BF580 + 243), 12)
#define FT_FRONTEND_PALETTE_PHASE FT_LONG_IN(g_FtObservedAbsoluteData_0047DC40, 0)
#define FT_FRONTEND_CD_OVERRIDE FT_LONG_IN(g_FtObservedAbsoluteData_0047DC60, 0)
#define FT_FRONTEND_PAD_RECORD ((unsigned char *)(void *)(g_FtObservedAbsoluteData_004BA9E8 + 16))

/* Shutdown resources, released in the original fixed order. */
#define g_ShutdownState g_FtSoundQueueEnabledByOffset4BE874
#define g_GraphicsResource0 FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE844, 4)
#define g_GraphicsResource1 FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BF550, 12)
#define g_GraphicsResource2 FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BF550, 8)
#define g_GraphicsResource3 FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE820, 4)
#define g_GraphicsResource4 FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE844, 0)
#define g_GraphicsResource5 FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE800, 0)
#define g_GraphicsResourceGroupA \
    ((unsigned long *)(void *)(g_FtObservedAbsoluteData_004BE614 + 4))
#define g_GraphicsResourceGroupB \
    ((unsigned long *)(void *)g_FtOpaqueZeroFillRegion_004BE7D0)
#define g_OwnedAllocation00 g_FtActivePaletteBufferAddress
#define g_OwnedAllocation01 FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE578, 8)
#define g_OwnedAllocation02 FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE720, 0)
#define g_OwnedAllocation03 g_FtSoftwareFramebufferByOffset4BE840
#define g_OwnedAllocation04 g_FtSoftwareRenderSharedWorkspace
#define g_OwnedAllocation05 FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE8B0, 8)
#define g_OwnedAllocation06 FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE614, 0)
#define g_OwnedAllocation07 FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE5F4, 4)
#define g_OwnedAllocation08 g_FtRenderSequenceRecordTable
#define g_OwnedAllocation09 g_FtCanadaTextureLoadBuffer
#define g_OwnedAllocation10 g_FtCanadaShadowWorkspaceAllocation
#define g_OwnedAllocation11 FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE5F4, 16)
#define g_OwnedAllocation12 FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE5F4, 0)
#define g_OwnedAllocation13 FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE658, 0)
#define g_OwnedAllocation14 FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE844, 8)
#define g_OwnedAllocation15 FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE820, 0)
#define g_OwnedAllocation16 FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BEB48, 0)
#define g_OwnedAllocation17 FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BF550, 16)
#define g_OwnedAllocation18 FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE8A8, 0)
#define g_OwnedAllocation19 FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE86C, 4)

/* Owned data, in original address order. */

// GLOBAL: FUNWIN 0x0047E920
char g_FtMenuTablePath[23] = "baltazar\\data\\menu.tab";

// GLOBAL: FUNWIN 0x0047E938
char g_FtString0047E938[23] = "baltazar\\data\\menu.col";

/* The 352-byte menu world-object block is allocated by the C++ dynamic
 * initializer of this global: MSVC emits $E2 (0x00402970, jmp $E1) and $E1
 * (0x00402980, operator new and store) and registers $E2 in .CRT$XCU, the
 * single entry the original holds at 0x0047C004 between __xc_a and __xc_z. */
// GLOBAL: FUNWIN 0x004BE570
FtAddress32 g_FtMenuWorldObjectRecords = (FtAddress32)(uintptr_t)operator new(352);

extern long g_FtMenuSoundOutputLevel;

extern uint8_t g_FtObservedAbsoluteData_004BE594[16];

extern uint8_t g_FtObservedAbsoluteData_004BE5A8[12];

extern uint8_t g_FtObservedAbsoluteData_004BE5B8[36];


extern uint8_t g_FtObservedAbsoluteData_004BE5E0[16];

extern long g_FtMenuSoundAvailable;

extern uint8_t g_FtObservedAbsoluteData_004BE5F4[28];

extern uint8_t g_FtObservedAbsoluteData_004BE62C[4];

extern uint8_t g_FtObservedAbsoluteData_004BE634[4];

extern uint8_t g_FtObservedAbsoluteData_004BE658[4];

extern long g_FtSkipDisplayModePrepassOnce;

extern uint8_t g_FtObservedAbsoluteData_004BE72C[4];

extern FtAddress32 g_FtMainRenderStateAddress;

extern uint8_t g_FtObservedAbsoluteData_004BE820[12];

extern uint8_t g_FtObservedAbsoluteData_004BE830[16];

extern uint8_t g_FtObservedAbsoluteData_004BE86C[8];

extern int32_t g_FtSoundQueueEnabledByOffset4BE874;

extern uint8_t g_FtObservedAbsoluteData_004BE878[32];

extern double g_FtInputRateBField4BE8A0;


extern uint8_t g_FtObservedAbsoluteData_004BE8A8[4];

extern FtAddress32 g_FtActivePaletteBufferAddress;

extern double g_FtFrameDeltaTime;

extern uint8_t g_FtObservedAbsoluteData_004BEB48[4];

extern uint8_t g_FtObservedAbsoluteData_004BF550[24];

// FUNCTION: FUNWIN 0x004029A0
/*
 * Allocates menu scene buffers, loads menu color/table resources, initializes
 * the software framebuffer, draws the initial menu label, then starts menu
 * input/sound/resource state.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void InitializeMenuSceneResources(void)
{
    FtAddress32 render_target;
    long text_width;
    FtAddress32 entry_offset;

    g_FtAlias_g_FtObservedAbsoluteData_004BE5F4_004BE600 = 0;
    g_FtDisplayModeIndexByOffset4BE730 = 0;

    FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE614, 0) =
        (FtAddress32)(uintptr_t)operator new(0x300);
    ReadExactFileSliceAtOffset(
        g_FtString0047E938,
        (void *)(uintptr_t)FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE614, 0),
        0x300,
        8);
    g_FtAlias_g_FtObservedAbsoluteData_004BE5A8_004BE5B0 =
        FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE614, 0);

    g_FtSoftwareFramebufferByOffset4BE840 =
        (FtAddress32)(uintptr_t)operator new(0xfb41);
    render_target = InitializeWorldMemoryPools();
    g_FtSkipDisplayModePrepassOnce = 1;
    g_FtMainRenderStateAddress = render_target;
    ConfigureCurrentDisplayMode();
    GraphicsBackendDispatch30(g_FtAlias_g_FtObservedAbsoluteData_004BE5A8_004BE5B0);

    if (*(FtAddress32 *)(uintptr_t)g_FtObservedAbsoluteData_0047DC60 != 0) {
        FtAddress32 cursor;

        g_FtAlias_g_FtObservedAbsoluteData_004BE5F4_004BE60C = 5;
        cursor = (FtAddress32)((unsigned char *)&(*(unsigned long *)((unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0 + 0x4)) + 8);
        do {
            *(FtAddress32 *)(uintptr_t)cursor = 1;
            cursor += 0x640;
            *(FtAddress32 *)(uintptr_t)(cursor - 0x63c) = 0;
        } while (cursor < (FtAddress32)((unsigned char *)&(*(unsigned long *)((unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0 + 0x4)) + 16008));
    }

    g_FtAlias_g_FtObservedAbsoluteData_004BE86C_004BE870 =
        (FtAddress32)(uintptr_t)operator new(0x1ffff);
    FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE86C, 0) =
        (g_FtAlias_g_FtObservedAbsoluteData_004BE86C_004BE870 + 0xffff) &
        0xffff0000;
    ReadExactFileSliceAtOffset(
        g_FtMenuTablePath,
        (void *)(uintptr_t)FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE86C, 0),
        0x10000,
        0);
    g_FtActiveLevelShadowData = FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE86C, 0);
    g_FtActiveColorLookupTableByOffset5C80A8 = FT_ADDRESS_IN(g_FtObservedAbsoluteData_004BE86C, 0);

    entry_offset = g_FtDisplayModeIndexByOffset4BE730 << 3;
    ConfigureSoftwareRenderTarget(
        g_FtSoftwareFramebufferByOffset4BE840,
        g_FtDisplayDimensions[g_FtDisplayModeIndexByOffset4BE730].width,
        g_FtDisplayDimensions[g_FtDisplayModeIndexByOffset4BE730].width,
        g_FtDisplayDimensions[g_FtDisplayModeIndexByOffset4BE730].height,
        8);

    render_target = g_FtSoftwareFramebufferByOffset4BE840;
    for (entry_offset = 0; entry_offset < 0xfa00; entry_offset += 4) {
        *(FtAddress32 *)(uintptr_t)(render_target + entry_offset) = 0;
    }

    text_width = MeasureLftTextWidth(
        (const char *)(uintptr_t)*(FtAddress32 *)(uintptr_t)(
            (FtAddress32)(uintptr_t)((FtAddress32 *)((unsigned char *)&g_FtMenuTextsByLanguage + 0xb8)) +
            ((g_FtAlias_g_FtObservedAbsoluteData_004BE5F4_004BE60C +
              g_FtAlias_g_FtObservedAbsoluteData_004BE5F4_004BE60C * 4) +
             (g_FtAlias_g_FtObservedAbsoluteData_004BE5F4_004BE60C +
              g_FtAlias_g_FtObservedAbsoluteData_004BE5F4_004BE60C * 4) * 4) * 8),
        g_FtSystemFontHandles[7]);
    RenderLftText(
        (const char *)(uintptr_t)*(FtAddress32 *)(uintptr_t)(
            (FtAddress32)(uintptr_t)((FtAddress32 *)((unsigned char *)&g_FtMenuTextsByLanguage + 0xb8)) +
            ((g_FtAlias_g_FtObservedAbsoluteData_004BE5F4_004BE60C +
              g_FtAlias_g_FtObservedAbsoluteData_004BE5F4_004BE60C * 4) +
             (g_FtAlias_g_FtObservedAbsoluteData_004BE5F4_004BE60C +
              g_FtAlias_g_FtObservedAbsoluteData_004BE5F4_004BE60C * 4) * 4) * 8),
        g_FtSystemFontHandles[7],
        160 - text_width / 2,
        94);

    PresentSoftwareFramebuffer();
    InitializeWorldSpatialIndex(0x7d0, 0x7d0, 0xb);
    *(FtAddress32 *)(uintptr_t)(g_FtMainRenderStateAddress + 0x3c) = 0;
    g_FtSoftwareRenderParameters.workspace_a = g_FtSoftwareFramebufferByOffset4BE840;

    entry_offset = g_FtDisplayModeIndexByOffset4BE730 << 3;
    InitializeSoftwareRasterizer(
        g_FtDisplayDimensions[g_FtDisplayModeIndexByOffset4BE730].width,
        g_FtDisplayDimensions[g_FtDisplayModeIndexByOffset4BE730].height,
        0);
    InitializeMenuSoundAndWarnIfUnavailable();
    PollDirectInputEvents();
    InitializeMenuResourcesAndState();
}

/*
 * ABI bridge contract:
 *   EAX = width, EBX = height, ESI = context. The caller cleans the stack;
 *   EBX and ESI are preserved. The wrapper ignores the kernel result and
 *   returns 1.
 */
// ABI BRIDGE: FUNWIN 0x00402b90
// FUNCTION: FUNWIN 0x00402b90
int InitializeSoftwareRasterizer(
    unsigned long width,
    unsigned long height,
    FtAddress32 context)
{
#if defined(_MSC_VER) && defined(_M_IX86)
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov eax, width
        mov ebx, height
        mov esi, context
        call InitializeSoftwareRasterizerRegisterKernel
        mov edi, edi
    }
#else
    InitializeSoftwareRasterizerRegisterKernel(width, height, context);
#endif
    return 1;
}

// FUNCTION: FUNWIN 0x00402BB0
/*
 * Advances the front-end sequence one frame: polls input, advances transition
 * timers, updates media, prepares the palette and presents the frame.
 *
 * Parameters: none.
 * Returns: current front-end result code.
 * The existing shared-exit labels preserve the individually proven body.
 */
long UpdateFrontendSequenceFrame(void)
{
    unsigned char *input_record;
    long record_offset;
    long tick_index;
    short axis_value;
    long converted_value;
    long palette_blend;
    long random_track;
    FtAddress32 voice;
    FtAddress32 *resource_cursor;
    double overlay_position;

    if (FT_FRONTEND_RUNNING != 0) {
        goto finish;
    }

    RestoreGraphicsSurfaces();
    g_FtFrameDeltaTime = UpdateAndReadClampedApplicationTimeDelta();
    PollJoystickInputState();
    FT_FRONTEND_INPUT_FRAME = 0;

    if ((long)g_FtFrameDeltaTime >= 0) {
        do {
            if ((long)g_FtFrameDeltaTime == FT_FRONTEND_INPUT_FRAME) {
                FT_FRONTEND_TIME_STEP = g_FtFrameDeltaTime - (double)FT_FRONTEND_INPUT_FRAME;
            } else {
                FT_FRONTEND_TIME_STEP = 1.0;
            }

            record_offset = 0;
            input_record = FT_FRONTEND_PAD_RECORD;
            do {
                if (input_record == FT_FRONTEND_PAD_RECORD) {
                    if ((*(FtAddress32 *)(g_FtObservedDataBlock_00404A40_004BE768 + 0x14)) == g_FtRendererSavedCurrentObject4C5320) goto next_input_record;
                }
                if (input_record == FT_FRONTEND_PAD_RECORD + 68) {
                    if ((*(FtAddress32 *)(g_FtObservedDataBlock_00404A40_004BE768 + 0x10)) == g_FtRendererSavedCurrentObject4C5320) goto next_input_record;
                }
                if (*(long *)(void *)(input_record - 16) == 0 ||
                    *(long *)(void *)(input_record - 12) == 0) {
                    goto next_input_record;
                }

                if (input_record[16] != 0) {
                    if (*(long *)(void *)(g_FtObservedAbsoluteData_004BE830 + record_offset) == 0) {
                        ((unsigned char *)(uintptr_t)g_FtInputStateByteTableBase)[28] = 1;
                        *(long *)(void *)(g_FtObservedAbsoluteData_004BE830 + record_offset) = 1;
                    }
                } else {
                    *(long *)(void *)(g_FtObservedAbsoluteData_004BE830 + record_offset) = 0;
                }
                if (input_record[17] != 0) {
                    if (*(long *)(void *)(g_FtObservedAbsoluteData_004BE830 + record_offset + 8) == 0) {
                        ((unsigned char *)(uintptr_t)g_FtInputStateByteTableBase)[1] = 1;
                        *(long *)(void *)(g_FtObservedAbsoluteData_004BE830 + record_offset + 8) = 1;
                    }
                } else {
                    *(long *)(void *)(g_FtObservedAbsoluteData_004BE830 + record_offset + 8) = 0;
                }

                axis_value = *(short *)(void *)input_record;
                converted_value = abs((int)axis_value);
                if (converted_value > 25) {
                    if (*(long *)(void *)(g_FtObservedAbsoluteData_004BE5E0 + record_offset) == 0) {
                        if (axis_value < 0) {
                            ((unsigned char *)(uintptr_t)g_FtInputStateByteTableBase)[203] = 1;
                            *(long *)(void *)(g_FtObservedAbsoluteData_004BE5E0 + record_offset) = 1;
                        } else {
                            ((unsigned char *)(uintptr_t)g_FtInputStateByteTableBase)[205] = 1;
                            *(long *)(void *)(g_FtObservedAbsoluteData_004BE5E0 + record_offset) = 1;
                        }
                    }
                } else {
                    *(long *)(void *)(g_FtObservedAbsoluteData_004BE5E0 + record_offset) = 0;
                }

                axis_value = *(short *)(void *)(input_record + 2);
                converted_value = abs((int)axis_value);
                if (converted_value > 25) {
                    if (*(long *)(void *)(g_FtObservedAbsoluteData_004BE5E0 + record_offset + 8) == 0) {
                        if (axis_value < 0) {
                            ((unsigned char *)(uintptr_t)g_FtInputStateByteTableBase)[200] = 1;
                            *(long *)(void *)(g_FtObservedAbsoluteData_004BE5E0 + record_offset + 8) = 1;
                        } else {
                            ((unsigned char *)(uintptr_t)g_FtInputStateByteTableBase)[208] = 1;
                            *(long *)(void *)(g_FtObservedAbsoluteData_004BE5E0 + record_offset + 8) = 1;
                        }
                    }
                } else {
                    *(long *)(void *)(g_FtObservedAbsoluteData_004BE5E0 + record_offset + 8) = 0;
                }
next_input_record:
                record_offset += 4;
                input_record += 68;
            } while (input_record < FT_FRONTEND_PAD_RECORD + 136);

            PollDirectInputEvents();
            NoOpAfterDirectInputPoll();

            /* Literal doubles emit the original contiguous .rdata block at
             * 0x00479058; extern byte-array casts change FPU scheduling. */
            if (FT_FRONTEND_TIMER_A != 0.0) {
                FT_FRONTEND_TIMER_A = FT_FRONTEND_TIME_STEP + FT_FRONTEND_TIMER_A;
                if (FT_FRONTEND_TIMER_A <= 28.8) goto decoder_finished;
                if (!(FT_FRONTEND_TIMER_A < 1278.0)) goto decoder_finished;
                {
                    FT_FRONTEND_DECODER_TIME = FT_FRONTEND_TIME_STEP + FT_FRONTEND_DECODER_TIME;
                    if (FT_FRONTEND_DECODER_TIME >= 2.393103448275862) {
                        while (FT_FRONTEND_DECODER_TIME >= 2.393103448275862) {
                            FT_FRONTEND_DECODER_TIME = FT_FRONTEND_DECODER_TIME - 2.393103448275862;
                        }
                        ProcessSoundQueueIfFlag4BE874Set();
                        if (DecodeNextCdpFrame((void *)g_FtObservedAbsoluteData_004BE5B8) == 0) {
                            FT_FRONTEND_DECODER_FRAME = FT_FRONTEND_DECODER_FRAME + 1;
                            if (FT_FRONTEND_DECODER_FRAME == 6) {
                                FT_FRONTEND_TIMER_A = 1278.0;
                            } else {
                                FT_FRONTEND_DECODER = FT_FRONTEND_RESOURCES[FT_FRONTEND_DECODER_FRAME];
                                InitializeCdpDecoderFromFileData((void *)g_FtObservedAbsoluteData_004BE5B8);
                            }
                        }
                        if (FT_FRONTEND_PALETTE_MODE == 2) {
                            UploadCdpPalette((void *)g_FtObservedAbsoluteData_004BE5B8);
                        }
                    }
                }
decoder_finished:
                if (FT_FRONTEND_TIMER_A > 1312.56) {
                    SetInputCounterByOffset4C4E5C(0);
                }
                if (FT_FRONTEND_TIMER_A >= 1335.6) {
                    FT_FRONTEND_TIMER_A = 0.0;
                    GraphicsBackendDispatch30(FT_FRONTEND_PALETTE_B);
                    voice = ResolveSoundVoiceHandle(FT_FRONTEND_SOUND_A);
                    FT_FRONTEND_VOICE = voice;
                    if (voice != 0) {
                        ((long *)(uintptr_t)voice)[4] = 0;
                    }
                    voice = ResolveSoundVoiceHandle(FT_FRONTEND_SOUND_B);
                    FT_FRONTEND_VOICE = voice;
                    if (voice != 0) {
                        ((long *)(uintptr_t)voice)[4] = 0;
                    }
                    ClearDirectSoundOutputBufferForwarder();
                    ReleaseSoundResourceAllocationByIndex(0, 0, 3);
                    FT_FRONTEND_TIMER_B = 1079.9;
                }
            }

            if (FT_FRONTEND_TIMER_A == 0.0 &&
                FT_FRONTEND_TARGET_F != g_FtRendererSavedCurrentObject4C5320 &&
                FT_FRONTEND_TARGET_E != g_FtRendererSavedCurrentObject4C5320) {
                FT_FRONTEND_TIMER_B = FT_FRONTEND_TIMER_B + FT_FRONTEND_TIME_STEP;
                if (FT_FRONTEND_TIMER_B >= 3780.0) {
                    FT_FRONTEND_TIMER_B = 1080.0;
                }
                if (FT_FRONTEND_TIMER_B >= 1080.0) {
                    converted_value = (long)(FT_FRONTEND_TIMER_B - 1080.0);
                    if (converted_value % 168 == 0 && converted_value / 168 < 16) {
                        g_FtCheatStateDirtyFlagByOffset4BE58C = 1;
                    }
                }
            }

            if (FT_FRONTEND_TIMER_C != 0.0) {
                FT_FRONTEND_TIMER_C = FT_FRONTEND_TIMER_C + FT_FRONTEND_TIME_STEP;
                if (FT_FRONTEND_TIMER_C >= 28.8) {
                    FT_FRONTEND_TIMER_C = 0.0;
                }
            }
            if (FT_FRONTEND_TIMER_G != 0.0) {
                FT_FRONTEND_TIMER_G = FT_FRONTEND_TIMER_G + FT_FRONTEND_TIME_STEP;
                if (FT_FRONTEND_TIMER_G >= 28.8) {
                    ResetMenuInputAndSelectionState();
                    WriteExactFileContents("fun_win.btz", FT_FRONTEND_FILE_BUFFER, 1431);
                    FT_FRONTEND_FILE_WRITTEN = 1;
                    FT_FRONTEND_RESULT = 3;
                }
            }
            if (FT_FRONTEND_TIMER_F != 0.0) {
                FT_FRONTEND_TIMER_F = FT_FRONTEND_TIME_STEP + FT_FRONTEND_TIMER_F;
                if (FT_FRONTEND_TIMER_F >= 28.8) {
                    if (FT_FRONTEND_FILE_STATE == 2) {
                        ResetMenuInputAndSelectionState();
                    }
                    if (FT_FRONTEND_FILE_STATE != 2 && FT_FRONTEND_FILE_REQUEST < 1) {
                        FT_FRONTEND_FILE_REQUEST = 1;
                    }
                    if (FT_FRONTEND_FILE_REQUEST == 1) {
                        ProcessMultiplayerSyncStage2((void *)g_FtObservedAbsoluteData_004BE710, FT_FRONTEND_FILE_BUFFER);
                    }
                    WriteExactFileContents("fun_win.btz", FT_FRONTEND_FILE_BUFFER, 1431);
                    FT_FRONTEND_CD_OVERRIDE = 0;
                    FT_FRONTEND_FILE_WRITTEN = 1;
                    FT_FRONTEND_RESULT = 2;
                }
            }

            if (FT_FRONTEND_TIMER_D > 0) {
                FT_FRONTEND_TIMER_D += 27;
            }
            if ((*(FtAddress32 *)(g_FtObservedDataBlock_00404A40_004BE768 + 0x10)) == g_FtRendererSavedCurrentObject4C5320 ||
                (*(FtAddress32 *)(g_FtObservedDataBlock_00404A40_004BE768 + 0x14)) == g_FtRendererSavedCurrentObject4C5320) {
                if ((double)FT_FRONTEND_TIMER_D >= 160.0 &&
                    (double)FT_FRONTEND_TIMER_D < 187.0) {
                    FT_FRONTEND_CHEAT_FLASH = 1;
                } else if (FT_FRONTEND_TIMER_D >= 400) {
                    FT_FRONTEND_TIMER_D = 0;
                    FT_FRONTEND_INPUT_STATE = 0;
                }
            } else {
                FT_FRONTEND_TIMER_D = 0;
                FT_FRONTEND_INPUT_STATE = 0;
            }
            if (FT_FRONTEND_COUNTER_B > 0) FT_FRONTEND_COUNTER_B += 27;
            if (FT_FRONTEND_COUNTER_B >= 600) FT_FRONTEND_COUNTER_B = 0;
            if (FT_FRONTEND_COUNTER_A > 0) FT_FRONTEND_COUNTER_A += 27;
            if (FT_FRONTEND_COUNTER_A >= 600) FT_FRONTEND_COUNTER_A = 0;
            if (FT_FRONTEND_FLASH_COUNTER > 0) FT_FRONTEND_FLASH_COUNTER += 27;
            if (FT_FRONTEND_TARGET_C == g_FtRendererSavedCurrentObject4C5320) {
                if ((double)FT_FRONTEND_FLASH_COUNTER >= 200.0 &&
                    (double)FT_FRONTEND_FLASH_COUNTER < 227.0) {
                    g_FtCheatSelectionRefreshFlagByOffset4BE728 = 1;
                } else if (FT_FRONTEND_FLASH_COUNTER >= 400) {
                    FT_FRONTEND_FLASH_COUNTER = 0;
                }
            } else {
                FT_FRONTEND_FLASH_COUNTER = 0;
            }

            if (FT_FRONTEND_CD_ENABLED != 0 &&
                (FT_FRONTEND_TIMER_A == 0.0 || FT_FRONTEND_TIMER_A >= 1278.0) &&
                FT_FRONTEND_TARGET_F != g_FtRendererSavedCurrentObject4C5320) {
                FT_FRONTEND_AUDIO_WAIT += 27;
                if (FT_FRONTEND_AUDIO_WAIT > 2000) {
                    FT_FRONTEND_AUDIO_WAIT = 0;
                    if (IsCdAudioPlaying() == 0) {
                        ClearDirectSoundOutputBufferForwarder();
                        UpdateCdAudioStatus();
                        if ((*(long *)&g_FtCdAudioStateStorage) == 1) {
                            ReadCdAudioDiscTrackInformation();
                            if (FT_FRONTEND_CD_CONFIG == -1) {
                                random_track = rand();
                                PlayCdAudioTrack((random_track * (*(long *)((unsigned char *)&g_FtCdAudioStateStorage + 0x124))) / 32768 + 1);
                            } else if (FT_FRONTEND_CD_CONFIG == 0) {
                                PlayCdAudioTrack(7);
                            } else {
                                PlayCdAudioTrack(FT_FRONTEND_CD_CONFIG);
                            }
                        }
                    }
                }
            }
            if (FT_FRONTEND_CHEAT_TIMEOUT != 0) {
                FT_FRONTEND_CHEAT_TIMEOUT += 27;
                if ((double)FT_FRONTEND_CHEAT_TIMEOUT > 1100.0) {
                    g_FtCheatStateDirtyFlagByOffset4BE58C = 1;
                    FT_FRONTEND_CHEAT_TIMEOUT = 0;
                }
            }
            if (FT_FRONTEND_FILE_WRITTEN != 0) goto finish;
            if (FT_FRONTEND_RUNNING != 0) goto finish;

            FT_FRONTEND_INPUT_FRAME = FT_FRONTEND_INPUT_FRAME + 1;
        } while (FT_FRONTEND_INPUT_FRAME <= (long)g_FtFrameDeltaTime);
    }

    if (FT_FRONTEND_TIMER_A != 0.0) {
        if (FT_FRONTEND_TIMER_A >= 28.8 && FT_FRONTEND_TIMER_A < 57.6) {
            palette_blend = (long)((FT_FRONTEND_TIMER_A - 28.8) * 9.375);
            BlendRgbPaletteBytes(FT_FRONTEND_PALETTE_A, FT_FRONTEND_PALETTE_C,
                FT_FRONTEND_PALETTE_DEST, palette_blend);
            GraphicsBackendDispatch30(FT_FRONTEND_PALETTE_DEST);
        } else if (FT_FRONTEND_TIMER_A >= 1249.2 && FT_FRONTEND_TIMER_A < 1278.0) {
            palette_blend = (long)((FT_FRONTEND_TIMER_A - 1249.2) * 9.375);
            BlendRgbPaletteBytes(FT_FRONTEND_PALETTE_C, FT_FRONTEND_PALETTE_A,
                FT_FRONTEND_PALETTE_DEST, palette_blend);
            GraphicsBackendDispatch30(FT_FRONTEND_PALETTE_DEST);
        }
        if (FT_FRONTEND_TIMER_A < 28.8) {
            palette_blend = (long)(FT_FRONTEND_TIMER_A * 9.375);
            BlendRgbPaletteBytes(g_FtActivePaletteBufferAddress, FT_FRONTEND_PALETTE_A,
                FT_FRONTEND_PALETTE_DEST, palette_blend);
            GraphicsBackendDispatch30(FT_FRONTEND_PALETTE_DEST);
        } else if (FT_FRONTEND_TIMER_A >= 1306.8) {
            palette_blend = (long)((FT_FRONTEND_TIMER_A - 1306.8) * 9.375);
            BlendRgbPaletteBytes(FT_FRONTEND_PALETTE_A, FT_FRONTEND_PALETTE_B,
                FT_FRONTEND_PALETTE_DEST, palette_blend);
            GraphicsBackendDispatch30(FT_FRONTEND_PALETTE_DEST);
        } else {
            if (FT_FRONTEND_PALETTE_PHASE != 0) {
                FT_FRONTEND_PALETTE_PHASE = 0;
                {
                    unsigned long *pixels = (unsigned long *)(uintptr_t)FT_FRONTEND_SOUND_BUFFER;
                    for (tick_index = 16000; tick_index != 0; --tick_index) *pixels++ = 0;
                }
                {
                    unsigned long *pixels = (unsigned long *)(uintptr_t)g_FtSoftwareFramebufferByOffset4BE840;
                    for (tick_index = 16000; tick_index != 0; --tick_index) *pixels++ = 0;
                }
                FT_FRONTEND_SOUND_A = (FtAddress32)StartNonPositionalSound(0, 3, 65000, 22050);
                FT_FRONTEND_SOUND_B = (FtAddress32)StartNonPositionalSound(0, 3, 65000, 22050);
            }
        }
    }

    if (FT_FRONTEND_CD_STATE != FT_FRONTEND_CD_ENABLED) {
        FT_FRONTEND_CD_STATE = FT_FRONTEND_CD_ENABLED;
        SetCdAudioOutputForLevel((long)((double)FT_FRONTEND_CD_STATE * 25.5));
    }
    if (FT_FRONTEND_CD_ENABLED != 0 &&
        (FT_FRONTEND_TIMER_A == 0.0 || FT_FRONTEND_TIMER_A > 1278.0) &&
        FT_FRONTEND_TARGET_F != g_FtRendererSavedCurrentObject4C5320 &&
        FT_FRONTEND_SELECTED_TRACK != FT_FRONTEND_CD_CONFIG) {
        FT_FRONTEND_SELECTED_TRACK = FT_FRONTEND_CD_CONFIG;
        ClearDirectSoundOutputBufferForwarder();
        UpdateCdAudioStatus();
        if ((*(long *)&g_FtCdAudioStateStorage) == 1) {
            ReadCdAudioDiscTrackInformation();
            if (FT_FRONTEND_CD_CONFIG == -1) {
                random_track = rand();
                PlayCdAudioTrack((random_track * (*(long *)((unsigned char *)&g_FtCdAudioStateStorage + 0x124))) / 32768 + 1);
            } else if (FT_FRONTEND_CD_CONFIG == 0) {
                PlayCdAudioTrack(7);
            } else {
                PlayCdAudioTrack(FT_FRONTEND_CD_CONFIG);
            }
        }
    }

    converted_value = FT_FRONTEND_VOLUME * 6553;
    if (converted_value != g_FtMenuSoundOutputLevel) {
        g_FtMenuSoundOutputLevel = converted_value;
        if (converted_value == 0) {
            g_FtSoundQueueEnabledByOffset4BE874 = 0;
        } else if (g_FtMenuSoundAvailable != 0) {
            g_FtSoundQueueEnabledByOffset4BE874 = 1;
        }
        if (g_FtSoundQueueEnabledByOffset4BE874 != 0 && g_FtMenuSoundAvailable != 0) {
            SetSoundOutputLevel(converted_value);
        }
    }

    if (FT_FRONTEND_TARGET_F == g_FtRendererSavedCurrentObject4C5320) {
        if (FT_FRONTEND_CD_OVERRIDE == 0) {
            ((unsigned char *)(uintptr_t)g_FtInputStateByteTableBase)[28] = 1;
        }
        ((unsigned char *)(uintptr_t)g_FtInputStateByteTableBase)[28] = 1;
    }
    if (FT_FRONTEND_TIMER_A >= 1278.0 && FT_FRONTEND_CHEAT_LATCH != 0) {
        FT_FRONTEND_CHEAT_LATCH = 0;
        resource_cursor = FT_FRONTEND_RESOURCES;
        do {
            operator delete((void *)(uintptr_t)*resource_cursor);
            ++resource_cursor;
        } while (resource_cursor < FT_FRONTEND_RESOURCES + 6);
        InitializeMenuCanadaSceneResources();
        GraphicsBackendDispatch30(FT_FRONTEND_PALETTE_A);
    }

    if (AdvanceScriptPlayerFrame() == -1) {
        SetInputCounterAndRateAOnCode6(0, 6);
finish:
        /* Keep the shared early epilogue before the remaining frame work. */
        return FT_FRONTEND_RESULT;
    }
    if (FT_FRONTEND_TARGET_D == g_FtRendererSavedCurrentObject4C5320) {
        if (FT_FRONTEND_CHEAT_COUNT != 0) {
            ((long *)(uintptr_t)g_FtRendererSavedCurrentObject4C5320)[5] = FT_FRONTEND_CHEAT_COUNT - 1;
            ((unsigned char *)(uintptr_t)g_FtInputStateByteTableBase)[28] = 1;
            AdvanceScriptPlayerFrame();
            FT_FRONTEND_CHEAT_COUNT = 0;
        } else {
            ((unsigned char *)(uintptr_t)g_FtInputStateByteTableBase)[1] = 1;
        }
    }

    if (FT_FRONTEND_TIMER_C != 0.0) {
        overlay_position = FT_FRONTEND_TIMER_C * 1.7361111111111112 - 10.0;
        if (overlay_position < 0.0) overlay_position = 0.0;
        ApplyAnimatedMenuFramebufferRipple(overlay_position);
    }
    if (FT_FRONTEND_TIMER_G != 0.0) {
        overlay_position = (28.8 - FT_FRONTEND_TIMER_G) *
            1.7361111111111112 - 10.0;
        if (overlay_position < 0.0) overlay_position = 0.0;
        ApplyAnimatedMenuFramebufferRipple(overlay_position);
    }
    if (FT_FRONTEND_TIMER_F != 0.0) {
        overlay_position = (28.8 - FT_FRONTEND_TIMER_F) *
            1.7361111111111112 - 10.0;
        if (overlay_position < 0.0) overlay_position = 0.0;
        ApplyAnimatedMenuFramebufferRipple(overlay_position);
    }
    DrawTimedTextMessages();
    PresentSoftwareFramebuffer();
    FT_FRONTEND_FRAME_COUNT = FT_FRONTEND_FRAME_COUNT + 1;
    return FT_FRONTEND_RESULT;
}

// FUNCTION: FUNWIN 0x004038C0
/*
 * Stops audio and renderer subsystems, releases renderer handles, then frees
 * owned shutdown allocations in the original fixed order.
 *
 * Parameters: none.
 * Returns: 1 after all release calls have been issued.
 */
int ShutdownGameRuntimeResources(void)
{
    unsigned long *resource;

    ClearDirectSoundOutputBufferForwarder();
    StopCdAudioPlayback();
    GraphicsBackendDispatch30((unsigned long)g_FtGraphicsBackendConfigBlock);
    ReleaseRendererResourcePairTable();
    ShutdownSoundSystem();
    g_ShutdownState = 0;
    ReleaseScriptPlayerMemoryArena();
    ShutdownWorldMemoryPools();

    if (g_GraphicsResource0 != 0) SoftwareRendererDispatch20(0, g_GraphicsResource0);
    if (g_GraphicsResource1 != 0) SoftwareRendererDispatch20(0, g_GraphicsResource1);
    if (g_GraphicsResource2 != 0) SoftwareRendererDispatch20(0, g_GraphicsResource2);
    if (g_GraphicsResource3 != 0) SoftwareRendererDispatch20(0, g_GraphicsResource3);
    if (g_GraphicsResource4 != 0) SoftwareRendererDispatch20(0, g_GraphicsResource4);
    if (g_GraphicsResource5 != 0) SoftwareRendererDispatch20(0, g_GraphicsResource5);

    resource = g_GraphicsResourceGroupA;
    do {
        if (*resource != 0) SoftwareRendererDispatch20(0, *resource);
        ++resource;
    } while (resource < g_GraphicsResourceGroupA + 5);

    resource = g_GraphicsResourceGroupB;
    do {
        if (*resource != 0) SoftwareRendererDispatch20(0, *resource);
        ++resource;
    } while (resource < g_GraphicsResourceGroupB + 12);

    operator delete((void *)g_OwnedAllocation00);
    operator delete((void *)g_OwnedAllocation01);
    operator delete((void *)g_OwnedAllocation02);
    operator delete((void *)g_OwnedAllocation03);
    operator delete((void *)g_OwnedAllocation04);
    operator delete((void *)g_OwnedAllocation05);
    operator delete((void *)g_OwnedAllocation06);
    operator delete((void *)g_OwnedAllocation07);
    operator delete((void *)g_OwnedAllocation08);
    operator delete((void *)g_OwnedAllocation09);
    operator delete((void *)g_OwnedAllocation10);
    operator delete((void *)g_OwnedAllocation11);
    operator delete((void *)g_OwnedAllocation12);
    operator delete((void *)g_OwnedAllocation13);
    operator delete((void *)g_OwnedAllocation14);
    operator delete((void *)g_OwnedAllocation15);
    operator delete((void *)g_OwnedAllocation16);
    operator delete((void *)g_OwnedAllocation17);
    operator delete((void *)g_OwnedAllocation18);
    operator delete((void *)g_OwnedAllocation19);

    return 1;
}

// FUNCTION: FUNWIN 0x00403AD0
void NoOpAfterDirectInputPoll(void)
{
}

} /* extern "C" */
