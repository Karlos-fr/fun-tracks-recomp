/*
 * Display mode, menu sound, framebuffer present and application clock (0x00403AE0-0x00403E4F).
 *
 * Original file proven by its constant pool, 0x00479108-0x0047912F
 * (1.0, 0.036, 0.0, 0.01, 10.8): 1.0 is also kept by the preceding file and 0.0
 * by the next one. 00403E40 uses no constant and stays with the preceding routines.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */

#include <stdlib.h>
#include "renderer/configure_current_display_mode.h"
#include "renderer/update_frontend_sequence_frame.h"
#include <string.h>

/* Display and sound state. */
#define FT_DISPLAY_DIMENSIONS g_FtDisplayDimensions
#define FT_GRAPHICS_WIDTH g_FtGraphicsWidth
#define FT_GRAPHICS_HEIGHT g_FtGraphicsHeight
#define FT_GRAPHICS_DEPTH g_FtGraphicsColorDepth
#define FT_GRAPHICS_OPTION g_FtGraphicsOptionByOffset4BA6E4
#define FT_SKIP_DISPLAY_MODE_PREPASS g_FtSkipDisplayModePrepassOnce
#define FT_MAIN_RENDER_STATE_ADDRESS g_FtMainRenderStateAddress
#define FT_ACTIVE_PALETTE_BUFFER_ADDRESS g_FtActivePaletteBufferAddress
#define FT_DISPLAY_MODE_INDEX g_FtDisplayModeIndexByOffset4BE730
#define FT_SOFTWARE_FRAMEBUFFER g_FtSoftwareFramebufferByOffset4BE840
#define FT_GRAPHICS_SURFACE_STATE_ADDRESS \
    ((FtAddress32)(unsigned long)g_FtGraphicsSurfaceStateByOffset50E688)
#define FT_MENU_SOUND_CONFIG (&g_FtMenuSoundInitializationField00)
#define FT_SOUND_WARNING_ACKNOWLEDGED g_FtSoundCardWarningAcknowledged
#define FT_MINI_FONT_ALIGNMENT \
    (*(long *)((unsigned char *)&(*(unsigned long *)((unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0 + 0x4)) + \
        (unsigned long)g_FtSystemFontHandles[6] * FT_LFT_FONT_SLOT_STRIDE))
#define FT_SOUND_QUEUE_ENABLED g_FtSoundQueueEnabledByOffset4BE874
#define FT_NON_POSITIONAL_SOUND_REQUEST g_FtNonPositionalSoundRequest

/* Owned data, in original address order. */

// GLOBAL: FUNWIN 0x004BE638
FtSoundRequestPartial g_FtNonPositionalSoundRequest;

/* Sound configuration passed to InitializeSoundSystem by the menu; the
 * block keeps the name of its first word. */
// GLOBAL: FUNWIN 0x004BE808
FtSoundInitializationConfigPartial g_FtMenuSoundInitializationField00;

// GLOBAL: FUNWIN 0x004BF568
double g_FtPreviousScaledApplicationClock;

// FUNCTION: FUNWIN 0x00403AE0
void ConfigureCurrentDisplayMode(void)
{
    unsigned long mode_index;
    long skip_prepass;
    FtDisplayMenuRenderStatePartial *render_state;

    skip_prepass = FT_SKIP_DISPLAY_MODE_PREPASS;
    if (skip_prepass == 0) {
        (void)GraphicsBackendDispatch30(FT_ACTIVE_PALETTE_BUFFER_ADDRESS);
        (void)ProcessSoundQueueIfFlag4BE874Set();
        (void)GraphicsBackendDispatch1C(FT_GRAPHICS_SURFACE_STATE_ADDRESS);
        (void)GraphicsBackendDispatch20(FT_GRAPHICS_SURFACE_STATE_ADDRESS);
    }

    FT_GRAPHICS_DEPTH = 8;
    mode_index = FT_DISPLAY_MODE_INDEX;
    FT_GRAPHICS_OPTION = 1;
    FT_GRAPHICS_WIDTH = FT_DISPLAY_DIMENSIONS[mode_index].width;
    FT_GRAPHICS_HEIGHT = FT_DISPLAY_DIMENSIONS[mode_index].height;
    (void)GraphicsBackendDispatch08();

    mode_index = FT_DISPLAY_MODE_INDEX;
    render_state = (FtDisplayMenuRenderStatePartial *)(unsigned long)
        FT_MAIN_RENDER_STATE_ADDRESS;
    render_state->viewport_center_x_9c =
        ((long)FT_DISPLAY_DIMENSIONS[mode_index].width) / 2;
    render_state = (FtDisplayMenuRenderStatePartial *)(unsigned long)
        FT_MAIN_RENDER_STATE_ADDRESS;
    render_state->projection_scale_30 = 1.0;
    FT_SKIP_DISPLAY_MODE_PREPASS = 0;
}

// FUNCTION: FUNWIN 0x00403B90
void InitializeMenuSoundAndWarnIfUnavailable(void)
{
    char warning_line[100];
    long initialization_result;
    long warning_acknowledged;

    g_FtMenuSoundInitializationField00.field_00 = 5;
    g_FtMenuSoundInitializationField00.field_04 = 100;
    g_FtMenuSoundInitializationField00.field_08 = 2;

    initialization_result = InitializeSoundSystem(FT_MENU_SOUND_CONFIG);
    if (initialization_result == 2) {
        warning_acknowledged = FT_SOUND_WARNING_ACKNOWLEDGED;
        if (warning_acknowledged == 0) {
            memset(
                (void *)(unsigned long)g_FtSoftwareFramebufferByOffset4BE840,
                0,
                FT_MENU_FRAMEBUFFER_BYTE_COUNT);

            FT_MINI_FONT_ALIGNMENT = 1;
            sprintf(warning_line, "CARTE SON NON TROUVgE. CONSULTEZ VOTRE MANUEL SVP.");
            RenderLftText(warning_line, g_FtSystemFontHandles[6], 160, 90);
            sprintf(warning_line, "APPUYEZ SUR ENTRgE POUR CONTINUER.");
            RenderLftText(warning_line, g_FtSystemFontHandles[6], 160, 110);
            FT_MINI_FONT_ALIGNMENT = 0;

            (void)PresentSoftwareFramebuffer();
            PollDirectInputEvents();
            PollDirectInputEvents();
            PollDirectInputEvents();
            if (GetKeyboardKeyState(FT_ENTER_KEY_CODE) != 1) {
                do {
                    PollDirectInputEvents();
                } while (GetKeyboardKeyState(FT_ENTER_KEY_CODE) != 1);
            }
            FT_SOUND_WARNING_ACKNOWLEDGED = 1;
            return;
        }
    }

    if (initialization_result == 0) {
        g_FtMenuSoundAvailable = 0;
        g_FtSoundQueueEnabledByOffset4BE874 = 0;
        return;
    }

    if (initialization_result == 1) {
        g_FtMenuSoundAvailable = 1;
        g_FtSoundQueueEnabledByOffset4BE874 = 1;
        (void)LoadSoundResourceBankDirectory("baltazar\\data\\sound\\", 0);
        g_FtMenuSoundOutputLevel = 0xffff;
        (void)SetSoundOutputLevel(0xffff);
    }
}

// FUNCTION: FUNWIN 0x00403D10
long StartNonPositionalSound(
    unsigned long block_index,
    unsigned long resource_index,
    unsigned long attenuated_value,
    unsigned long field_14)
{
    if (FT_SOUND_QUEUE_ENABLED == 0) {
        return -1;
    }

    FT_NON_POSITIONAL_SOUND_REQUEST.lookup_key_00 = 0;
    FT_NON_POSITIONAL_SOUND_REQUEST.lookup_key_04 = block_index;
    FT_NON_POSITIONAL_SOUND_REQUEST.lookup_key_08 = resource_index;
    FT_NON_POSITIONAL_SOUND_REQUEST.field_0c = 0;
    FT_NON_POSITIONAL_SOUND_REQUEST.attenuated_field_10 = attenuated_value;
    FT_NON_POSITIONAL_SOUND_REQUEST.field_14 = field_14;
    FT_NON_POSITIONAL_SOUND_REQUEST.field_18 = 0;
    FT_NON_POSITIONAL_SOUND_REQUEST.field_1c = 0;

    return StartSoundVoice(&FT_NON_POSITIONAL_SOUND_REQUEST);
}

// FUNCTION: FUNWIN 0x00403D70
long PresentSoftwareFramebuffer(void)
{
    unsigned long mode_index;
    unsigned long width;
    unsigned long height;

    (void)ProcessSoundQueueIfFlag4BE874Set();
    mode_index = FT_DISPLAY_MODE_INDEX;
    width = FT_DISPLAY_DIMENSIONS[mode_index].width;
    height = FT_DISPLAY_DIMENSIONS[mode_index].height;
    (void)GraphicsBackendDispatch18(
        FT_SOFTWARE_FRAMEBUFFER,
        width,
        0,
        0,
        width,
        height,
        FT_GRAPHICS_SURFACE_STATE_ADDRESS,
        0,
        0);
    return GraphicsBackendDispatch20(FT_GRAPHICS_SURFACE_STATE_ADDRESS);
}

// FUNCTION: FUNWIN 0x00403DC0
/*
 * Parameters: none.
 * Returns: elapsed scaled clock units, with zero replaced by 0.01 and
 * values above the original maximum limited to that maximum.
 */
double UpdateAndReadClampedApplicationTimeDelta(void)
{
    double scaled_clock;
    double delta;

    scaled_clock = (double)g_FtApplicationClockMilliseconds * 0.036;
    delta = scaled_clock - g_FtPreviousScaledApplicationClock;
    g_FtPreviousScaledApplicationClock = scaled_clock;

    if (delta == 0.0) {
        delta = 0.01;
    } else if (delta > 10.799999999999999) {
        delta = 10.799999999999999;
    }
    return delta;
}

// FUNCTION: FUNWIN 0x00403E40
long ProcessSoundQueueIfFlag4BE874Set(void)
{
    long enabled;

    enabled = FT_SOUND_QUEUE_ENABLED;
    if (enabled != 0) {
        return ProcessSoundQueue();
    }
    return enabled;
}
