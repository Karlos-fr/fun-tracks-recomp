/* Insert-CD and loading screens, graphics mode selection
 * (0x00418270-0x004185D3). Original file of UpdateInsertCdLoadingScreen: its
 * constant pool 0x00479800-0x00479817 (0.45, 0.5, 0.55) repeats 0.45 and 0.5
 * of RunGameFrame (0x004797F0, 0x004797F8), so the two routines were compiled
 * in different files. The routines without constants after it stay with it (no
 * evidence either way).
 */
#include "application/update_insert_cd_loading_screen.h"
extern long g_FtGraphicsModeSelection;
#include "audio/cd_audio.h"

/* Defined by game_lifecycle_graphics.c (0x00495970); row 5 is French. */
extern char g_FtInsertCdPromptTextByLanguage[6][2][50];

// FUNCTION: FUNWIN 0x00418270
void UpdateInsertCdLoadingScreen(void)
{
    char text[52];
    int32_t i;

    g_FtActiveColorLookupTableByOffset5C80A8 = g_FtColorLookupTableByOffset525E64;
    ((FtTextSlot *)(void *)((unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0 - 0x50))[g_FtSystemFontHandles[6]].centered_54 = 1;

    sprintf(text, g_FtInsertCdPromptTextByLanguage[5][0]);
    RenderLftText(text, g_FtSystemFontHandles[6],
        (int32_t)((double)g_FtFrameWidth * 0.5),
        (int32_t)((double)g_FtFrameHeight * 0.45));

    sprintf(text, g_FtInsertCdPromptTextByLanguage[5][1]);
    RenderLftText(text, g_FtSystemFontHandles[6],
        (int32_t)((double)g_FtFrameWidth * 0.5),
        (int32_t)((double)g_FtFrameHeight * 0.55));

    ((FtTextSlot *)(void *)((unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0 - 0x50))[g_FtSystemFontHandles[6]].centered_54 = 0;
    PresentFrameImpl();
    PollDirectInputEvents();

    if (GetKeyboardKeyState(0x1c) == 1) {
        FinalizeGameInitialization();
    }
    if (GetKeyboardKeyState(1) == 1) {
        g_FtApplicationLifecyclePhase = 2;
        g_FtGameInitializationReady = 0;
        g_FtGameLifecycleState = 0;
    }

    if (g_FtGameInitializationReady == 1) {
        i = 0;
        while (i < g_FtFrameWidth * g_FtFrameHeight) {
            (*(uint8_t **)(void *)&g_FtFrameBuffer)[i] = 0;
            ++i;
        }

        ((FtTextSlot *)(void *)((unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0 - 0x50))[g_FtSystemFontHandles[6]].centered_54 = 1;
        sprintf(text, "LOADING");
        RenderLftText(text, g_FtSystemFontHandles[6],
            (int32_t)((double)g_FtFrameWidth * 0.5),
            (int32_t)((double)g_FtFrameHeight * 0.5));
        ((FtTextSlot *)(void *)((unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0 - 0x50))[g_FtSystemFontHandles[6]].centered_54 = 0;
        PresentFrameImpl();
    }
}

/* Storage remains in finalize_game_initialization.c. */
extern long g_FtGameStateByOffset4949C0;

/* Storage remains in finalize_game_initialization.c. */
extern long g_FtGameInitializationReady;
// FUNCTION: FUNWIN 0x00418450
long FinalizeGameInitialization(void)
{
    long byte_offset;

    UpdateCdAudioStatus();
    if ((*(long *)&g_FtCdAudioStateStorage) == 1) {
        ReadCdAudioDiscTrackInformation();
    }

    byte_offset = 8;
    do {
        g_FtGameStateByOffset4949C0 =
            *(long *)((char *)((long *)((unsigned char *)&g_FtCdAudioStateStorage + 0x380)) + byte_offset);
        byte_offset += 4;
    } while (byte_offset < 16);

    g_FtGameInitializationReady = 1;
    g_FtGameLifecycleState = 1;
    return 1;
}

// FUNCTION: FUNWIN 0x00418490
int32_t ApplySelectedGraphicsMode(void)
{
    int32_t mode;

    mode = g_FtGraphicsModeSelection;
    if (mode == 0) {
        g_FtGraphicsWidth = 320;
        g_FtGraphicsHeight = 200;
        g_FtGraphicsColorDepth = 8;
        g_FtGraphicsOptionByOffset4BA6E4 = 1;
        if (GraphicsBackendDispatch08() != 0) {
            goto done;
        }
        sprintf((g_FtGraphicsErrorBufferAnchor), "Cannot use this graphics mode.\n");
        g_FtInitializationStatusByOffset54F970 = 1;
        return 0;
    }

    if (mode == 1) {
        g_FtGraphicsWidth = 640;
        g_FtGraphicsHeight = 480;
        g_FtGraphicsColorDepth = 8;
        g_FtGraphicsOptionByOffset4BA6E4 = 1;
        if (GraphicsBackendDispatch08() != 0) {
            goto done;
        }
        sprintf((g_FtGraphicsErrorBufferAnchor), "Cannot use this graphics mode.\n");
        g_FtInitializationStatusByOffset54F970 = 1;
        return 0;
    }

    if (mode == 2) {
        g_FtGraphicsWidth = 800;
        g_FtGraphicsHeight = 600;
        g_FtGraphicsColorDepth = 8;
        g_FtGraphicsOptionByOffset4BA6E4 = 1;
        if (GraphicsBackendDispatch08() != 0) {
            goto done;
        }
        sprintf((g_FtGraphicsErrorBufferAnchor), "Cannot use this graphics mode.\n");
        g_FtInitializationStatusByOffset54F970 = 1;
        return 0;
    }
done:
    return 0;
}

// FUNCTION: FUNWIN 0x004185a0
int32_t ConfigureDefault320x200RenderTarget(void)
{
    g_FtFrameWidth = 320u;
    g_FtFrameHeight = 200u;
    return ConfigureSoftwareRenderTarget(g_FtFrameBuffer, 320u, 320u, 200u, 8u);
}
