#define FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
/* Race frame input, keyboard controls and saves (0x00420EA0-0x0042267B).
 * Original file of ProcessRaceFrameInputAndState,
 * ProcessActiveCarKeyboardControls and SaveGhostCarRecording: no value
 * repeated between their pools (0x00479A20-0x00479A4F); UpdateRaceCars repeats
 * 1 (0x00479A28 here, 0x00479A60 there). The routines without constants after
 * it stay with it (no evidence either way).
 */
#include "application/process_race_frame_input_and_state.h"
extern long g_FtGraphicsModeSelection;
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "audio/cd_audio.h"
#define FT_FRAME_BUFFER_BYTES ((unsigned char *)(uintptr_t)g_FtFrameBuffer)

// FUNCTION: FUNWIN 0x00420EA0
/*
 * Processes one race/menu input frame.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ProcessRaceFrameInputAndState(void)
{
    long handled;
    long participant_offset;
    long cursor_key;
    FtRaceCarState20EA0 *car;
    long byte_index;
    long *participant_flag;
    long participant_index;

    handled = 0;

    /* Bloc 01: key 0x19 toggles pause and clears transient overlay state. */
    if (GetKeyboardKeyState(0x19) == 1) {
        handled = 1;
        if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != 0x19) {
            g_FtGamePaused ^= 1;
            if (g_FtGamePaused != 0 && g_FtObservedAbsoluteData_00563DBC == 1 && g_FtRaceModeByOffset552F10 == 2) {
                ClearDirectSoundOutputBufferForwarder();
            }
            ComputeFrameDelta();
            g_FtPauseMenuSelectionByOffset563C04 = 0;
            g_FtConfirmationPromptMode = 0;
            if (g_FtGamePaused == 0 && g_FtRaceRenderConfigurationGroup != 0) {
                for (byte_index = 0; byte_index < g_FtFrameWidth * g_FtFrameHeight; ++byte_index) {
                    FT_FRAME_BUFFER_BYTES[byte_index] = 0;
                }
            }
        }
        (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = 0x19;
    }

    /* Bloc 02: key 0x58 saves a framebuffer screenshot. */
    if (GetKeyboardKeyState(0x58) == 1) {
        handled = 1;
        if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != 0x58) {
            (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = 0x58;
            SaveIndexedFramebufferScreenshot();
        }
    }

    /* Bloc 03: key 0x4E increments graphics mode. */
    if (GetKeyboardKeyState(0x4e) == 1) {
        handled = 1;
        if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != 0x4e) {
            (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = 0x4e;
            g_FtGraphicsModeSelection++;
            if (g_FtGraphicsModeSelection > 2) {
                g_FtGraphicsModeSelection = 2;
            } else {
                ConfigureRaceGraphicsMode();
                SelectRaceRenderConfiguration();
                ApplyRaceRendererResourceSet();
            }
        }
    }

    /* Bloc 04: key 0x4A decrements graphics mode. */
    if (GetKeyboardKeyState(0x4a) == 1) {
        handled = 1;
        if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != 0x4a) {
            (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = 0x4a;
            g_FtGraphicsModeSelection--;
            if (g_FtGraphicsModeSelection < 0) {
                g_FtGraphicsModeSelection = 0;
            } else {
                ConfigureRaceGraphicsMode();
                SelectRaceRenderConfiguration();
                ApplyRaceRendererResourceSet();
            }
        }
    }

    /* Bloc 05: key 0x0D decrements view selection under double guard. */
    if (GetKeyboardKeyState(0x0d) == 1) {
        handled = 1;
        if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != 0x0d &&
                g_FtDynamicWorldObjectDistanceGateValue == (-1.0)) {
            (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = 0x0d;
            g_FtRaceRenderConfigurationGroup--;
            if (g_FtRaceRenderConfigurationGroup < 0) {
                g_FtRaceRenderConfigurationGroup = 0;
            } else {
                ConfigureRaceViewportsAndRasterizer();
                SelectRaceRenderConfiguration();
                ApplyRaceRendererResourceSet();
            }
            (*(long *)(g_FtObservedAbsoluteData_00563C64 + 0x8)) = g_FtRaceRenderConfigurationGroup;
        }
    }

    /* Bloc 06: key 0x0C increments view selection under double guard. */
    if (GetKeyboardKeyState(0x0c) == 1) {
        handled = 1;
        if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != 0x0c &&
                g_FtDynamicWorldObjectDistanceGateValue == (-1.0)) {
            (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = 0x0c;
            g_FtRaceRenderConfigurationGroup++;
            if (g_FtRaceRenderConfigurationGroup > 3) {
                g_FtRaceRenderConfigurationGroup = 3;
            } else {
                ConfigureRaceViewportsAndRasterizer();
                SelectRaceRenderConfiguration();
                ApplyRaceRendererResourceSet();
            }
            (*(long *)(g_FtObservedAbsoluteData_00563C64 + 0x8)) = g_FtRaceRenderConfigurationGroup;
        }
    }

    /* Bloc 07: key 1 toggles pause or accepts a modal prompt. */
    if (GetKeyboardKeyState(1) == 1) {
        handled = 1;
        if (g_FtConfirmationPromptMode == 0) {
            if ((*(long *)(g_FtObservedAbsoluteData_005285C4 + 0x4)) == 1) {
                g_FtMode7OutputFlag = 2;
                g_FtSimulationThresholdReached = 1;
            } else if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != 1) {
                g_FtGamePaused ^= 1;
                g_FtConfirmationPromptMode = 0;
                g_FtPauseMenuSelectionByOffset563C04 = 0;
                if (g_FtGamePaused != 0 && g_FtObservedAbsoluteData_00563DBC == 1 && g_FtRaceModeByOffset552F10 == 2) {
                    ClearDirectSoundOutputBufferForwarder();
                }
                ComputeFrameDelta();
                if (g_FtGamePaused == 0 && g_FtRaceRenderConfigurationGroup != 0) {
                    for (byte_index = 0; byte_index < g_FtFrameWidth * g_FtFrameHeight; ++byte_index) {
                        FT_FRAME_BUFFER_BYTES[byte_index] = 0;
                    }
                }
            }
        } else {
            g_FtConfirmationPromptMode = 0;
            (*(long *)(g_FtObservedAbsoluteData_005285C4 + 0x4)) = 0;
        }
        (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = 1;
    }

    /* Bloc 08: enter/confirm state machine. */
    if (GetKeyboardKeyState(0x1c) == 1 || GetKeyboardKeyState(0x9c) == 1) {
        handled = 1;
        if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != 0x1c) {
            (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = 0x1c;
            if (g_FtGamePaused == 1) {
                if (g_FtPauseMenuSelectionByOffset563C04 == 0) {
                    g_FtGamePaused = 0;
                    if (g_FtRaceRenderConfigurationGroup != 0) {
                        for (byte_index = 0; byte_index < g_FtFrameWidth * g_FtFrameHeight; ++byte_index) {
                            FT_FRAME_BUFFER_BYTES[byte_index] = 0;
                        }
                    }
                } else if (g_FtPauseMenuSelectionByOffset563C04 == 1) {
                    if (g_FtCdTrackSelectionByOffset527F6C != 0 || g_FtRaceParticipantCountByOffset552F28 > 0 ||
                            g_FtRaceStateFlagByOffset563DA8 != 0 || g_FtRaceStateFlagByOffset563DB4 != 0) {
                        g_FtConfirmationPromptMode = 2;
                        (*(long *)(g_FtObservedAbsoluteData_005285C4 + 0x4)) = 1;
                    }
                } else if (g_FtPauseMenuSelectionByOffset563C04 == 2) {
                    g_FtConfirmationPromptMode = 1;
                    (*(long *)(g_FtObservedAbsoluteData_005285C4 + 0x4)) = 1;
                }
            } else if (g_FtRaceSetupStateByOffset5530A8 == 8) {
                g_FtMode7OutputFlag = 0;
                g_FtSimulationThresholdReached = 1;
            } else if (g_FtRaceSetupStateByOffset5530A8 == 7 && g_FtSimulationThresholdReached == 0 &&
                       g_FtCdTrackSelectionByOffset527F6C == 0 && g_FtConfirmationPromptMode == 0) {
                if (g_FtMode7ConfirmEnabled == 1) {
                    if (g_FtRaceParticipantCountByOffset552F28 <= 0 || (*(long *)(void *)g_FtObservedAbsoluteData_0054F988) != 0) {
                        g_FtMode7OutputFlag = 0;
                        g_FtSimulationThresholdReached = 1;
                    } else if (g_FtRaceStateFlagByOffset563DA8 == 0) {
                        g_FtMode7OutputFlag = 1;
                        g_FtRaceStateFlagByOffset563DA8 = 1;
                        g_FtRaceParticipantCountByOffset552F28--;
                    }
                } else {
                    g_FtMode7OutputFlag = 0;
                    g_FtSimulationThresholdReached = 1;
                }
            } else if (g_FtRaceSetupStateByOffset5530A8 == 5 && g_FtSimulationThresholdReached == 0 &&
                       g_FtCdTrackSelectionByOffset527F6C == 0) {
                if (g_FtMode7ConfirmEnabled == 1) {
                    g_FtMode7OutputFlag = 1;
                    g_FtSimulationThresholdReached = 1;
                } else if (g_FtRaceModeByOffset55306C == 0) {
                    g_FtRaceSetupStateByOffset5530A8 = 6;
                } else {
                    g_FtRaceSetupStateByOffset5530A8 = 8;
                }
            } else if (g_FtRaceSetupStateByOffset5530A8 == 3 && g_FtCdTrackSelectionByOffset527F6C == 0) {
                car = (FtRaceCarState20EA0 *)(uintptr_t)g_FtCarStateBase;
                /* The mode guard is followed by a fresh car-base read in the ASM. */
                if (car->field_03a0 < 4 ||
                        (g_FtRaceModeByOffset55306C == 1 &&
                         ((FtRaceCarState20EA0 *)
                          ((unsigned char *)*(FtAddress32 *)&g_FtCarStateBase +
                           0x484c))->field_03a0 < 4)) {
                    (*(long *)(void *)g_FtObservedAbsoluteData_00553070) = 0;
                    (*(long *)(void *)g_FtObservedAbsoluteData_0054F9D0) = g_FtActiveCarCount - 1;
                    g_FtCarSoundReferenceVariant++;
                    g_FtRaceSetupStateByOffset5530A8 = 4;
                    (*(long *)(void *)g_FtObservedAbsoluteData_00563E08) = 0x13f;
                    if (g_FtCarSoundReferenceVariant > 3) {
                        g_FtCarSoundReferenceVariant = 0;
                    }
                    UpdateRaceParticipantRankings();
                    /* Curseur en octets distinct : stride prouve 0x484c.
                     * Le pointeur de champ conserve le LEA du code original. */
                    participant_offset = 0;
                    participant_index = 0;
                    if (g_FtActiveCarCount > 0) {
                        do {
                            car = (FtRaceCarState20EA0 *)(void *)((unsigned char *)g_FtCarStateBase + participant_offset);
                            participant_flag = &car->field_0528;
                            if (*participant_flag == 0) {
                                *participant_flag = 1;
                                car = (FtRaceCarState20EA0 *)(void *)((unsigned char *)g_FtCarStateBase + participant_offset);
                                car->field_03a0 = car->field_039c;
                            }
                            participant_offset += 0x484c;
                            participant_index++;
                        } while (participant_index < g_FtActiveCarCount);
                    }
                } else {
                    g_FtRaceSetupStateByOffset5530A8 = 6;
                }
            } else if (g_FtRaceSetupStateByOffset5530A8 == 1 && g_FtCdTrackSelectionByOffset527F6C == 0) {
                (*(long *)(void *)g_FtObservedAbsoluteData_00553070) = 0;
                g_FtRaceSetupStateByOffset5530A8 = 2;
                g_FtRaceParticipantProcessingCountByOffset553280 = 6;
                g_FtCarSoundReferenceVariant++;
                if (g_FtCarSoundReferenceVariant > 3) {
                    g_FtCarSoundReferenceVariant = 0;
                }
        }
        }
    }

    /* Bloc 09: key 0x0F cycles the state index. */
    if (GetKeyboardKeyState(0x0f) == 1) {
        handled = 1;
        if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != 0x0f) {
            (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = 0x0f;
            if (g_FtSimulationThresholdReached == 0) {
                g_FtCarSoundReferenceVariant++;
                if (g_FtCarSoundReferenceVariant > 3) {
                    g_FtCarSoundReferenceVariant = 0;
                }
            }
        }
    }

    /* Bloc 10: key 0x29 toggles observed display/debug flag. */
    if (GetKeyboardKeyState(0x29) == 1) {
        handled = 1;
        if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != 0x29) {
            (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = 0x29;
            (*(long *)(g_FtObservedAbsoluteData_0054F974 + 0x4)) ^= 1;
        }
    }

    /* Blocs 11-14: paused overlay cursor and CD track keys. */
    if (g_FtGamePaused == 1 && g_FtConfirmationPromptMode == 0) {
        cursor_key = 0xc8;
        if (GetKeyboardKeyState(cursor_key) == 1) {
            handled = 1;
            if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != cursor_key) {
                (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = cursor_key;
                g_FtPauseMenuSelectionByOffset563C04--;
                if (g_FtPauseMenuSelectionByOffset563C04 < 0) {
                    g_FtPauseMenuSelectionByOffset563C04 = 3;
                }
                if (g_FtRaceModeByOffset552F10 == 4) {
                    if (g_FtPauseMenuSelectionByOffset563C04 == 1) {
                        g_FtPauseMenuSelectionByOffset563C04 = 0;
                    }
                }
                if (g_FtPauseMenuSelectionByOffset563C04 == 1 &&
                        (g_FtRaceStateFlagByOffset563DA8 == 1 || g_FtRaceStateFlagByOffset563DB4 == 1 ||
                         g_FtRaceParticipantCountByOffset552F28 <= 0 || g_FtRaceSetupStateByOffset5530A8 > 5)) {
                    g_FtPauseMenuSelectionByOffset563C04 = 0;
                }
            }
        } else {
            cursor_key = 0xd0;
            if (GetKeyboardKeyState(cursor_key) == 1) {
                handled = 1;
                if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != cursor_key) {
                    (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = cursor_key;
                    g_FtPauseMenuSelectionByOffset563C04++;
                    if (g_FtPauseMenuSelectionByOffset563C04 > 3) {
                        g_FtPauseMenuSelectionByOffset563C04 = 0;
                    }
                    if (g_FtRaceModeByOffset552F10 == 4) {
                        if (g_FtPauseMenuSelectionByOffset563C04 == 1) {
                            g_FtPauseMenuSelectionByOffset563C04 = 2;
                        }
                    }
                    if (g_FtPauseMenuSelectionByOffset563C04 == 1 &&
                            (g_FtRaceStateFlagByOffset563DA8 == 1 || g_FtRaceStateFlagByOffset563DB4 == 1 ||
                             g_FtRaceParticipantCountByOffset552F28 <= 0 || g_FtRaceSetupStateByOffset5530A8 > 5)) {
                        g_FtPauseMenuSelectionByOffset563C04 = 2;
                    }
                }
            } else {
                cursor_key = 0xcb;
                if (GetKeyboardKeyState(cursor_key) == 1) {
                    handled = 1;
                    if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != cursor_key) {
                        (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = cursor_key;
                        if (g_FtPauseMenuSelectionByOffset563C04 == 3) {
                            UpdateCdAudioStatus();
                            if ((*(long *)&g_FtCdAudioStateStorage) == 1) {
                                ReadCdAudioDiscTrackInformation();
                                if ((*(long *)(g_FtFunWinBtzBuffer + 0xf7)) > -1) {
                                    (*(long *)(g_FtFunWinBtzBuffer + 0xf7))--;
                                }
                                if ((*(long *)(g_FtFunWinBtzBuffer + 0xf7)) == 0) {
                                    g_FtSelectedCdTrackNumberByOffset552E54 = ((const long *)((g_FtObservedAbsoluteData_00497CE8 + 108) + 0x144))[g_FtSelectedTrackIndex];
                                    if (g_FtSelectedCdTrackNumberByOffset552E54 > (*(long *)((unsigned char *)&g_FtCdAudioStateStorage + 0x124))) {
                                        g_FtSelectedCdTrackNumberByOffset552E54 = (*(long *)((unsigned char *)&g_FtCdAudioStateStorage + 0x124));
                                    }
                                } else if ((*(long *)(g_FtFunWinBtzBuffer + 0xf7)) == -1) {
                                    g_FtSelectedCdTrackNumberByOffset552E54 = (long)(GenerateUnitRandomFloat() *
                                        (*(long *)((unsigned char *)&g_FtCdAudioStateStorage + 0x124)) + 1.0);
                                } else {
                                    g_FtSelectedCdTrackNumberByOffset552E54 = (*(long *)(g_FtFunWinBtzBuffer + 0xf7));
                                }
                                PlayCdAudioTrack(g_FtSelectedCdTrackNumberByOffset552E54);
                            }
                        }
                    }
                } else {
                    cursor_key = 0xcd;
                    if (GetKeyboardKeyState(cursor_key) == 1) {
                        handled = 1;
                        if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != cursor_key) {
                            (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = cursor_key;
                            if (g_FtPauseMenuSelectionByOffset563C04 == 3) {
                                UpdateCdAudioStatus();
                                if ((*(long *)&g_FtCdAudioStateStorage) == 1) {
                                    ReadCdAudioDiscTrackInformation();
                                    if ((*(long *)(g_FtFunWinBtzBuffer + 0xf7)) < (*(long *)((unsigned char *)&g_FtCdAudioStateStorage + 0x124))) {
                                        (*(long *)(g_FtFunWinBtzBuffer + 0xf7))++;
                                    }
                                    if ((*(long *)(g_FtFunWinBtzBuffer + 0xf7)) == 0) {
                                        g_FtSelectedCdTrackNumberByOffset552E54 = ((const long *)((g_FtObservedAbsoluteData_00497CE8 + 108) + 0x144))[g_FtSelectedTrackIndex];
                                        if (g_FtSelectedCdTrackNumberByOffset552E54 > (*(long *)((unsigned char *)&g_FtCdAudioStateStorage + 0x124))) {
                                            g_FtSelectedCdTrackNumberByOffset552E54 = (*(long *)((unsigned char *)&g_FtCdAudioStateStorage + 0x124));
                                        }
                                    } else if ((*(long *)(g_FtFunWinBtzBuffer + 0xf7)) == -1) {
                                        g_FtSelectedCdTrackNumberByOffset552E54 = (long)(GenerateUnitRandomFloat() *
                                            (*(long *)((unsigned char *)&g_FtCdAudioStateStorage + 0x124)) + 1.0);
                                    } else {
                                        g_FtSelectedCdTrackNumberByOffset552E54 = (*(long *)(g_FtFunWinBtzBuffer + 0xf7));
                                    }
                                    PlayCdAudioTrack(g_FtSelectedCdTrackNumberByOffset552E54);
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    /* Bloc 15: state 7 two-choice option. */
    if (g_FtRaceSetupStateByOffset5530A8 == 7 && g_FtConfirmationPromptMode == 0 &&
            g_FtGamePaused == 0 && g_FtSimulationThresholdReached == 0 &&
            g_FtCdTrackSelectionByOffset527F6C == 0) {
        cursor_key = 0xc8;
        if (GetKeyboardKeyState(cursor_key) == 1) {
            handled = 1;
            if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != cursor_key) {
                (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = cursor_key;
                (*(long *)(void *)g_FtObservedAbsoluteData_0054F988)--;
                if ((*(long *)(void *)g_FtObservedAbsoluteData_0054F988) < 0) {
                    (*(long *)(void *)g_FtObservedAbsoluteData_0054F988) = 1;
                }
            }
        }
        cursor_key = 0xd0;
        if (GetKeyboardKeyState(cursor_key) == 1) {
            handled = 1;
            if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != cursor_key) {
                (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = cursor_key;
                (*(long *)(void *)g_FtObservedAbsoluteData_0054F988)++;
                if ((*(long *)(void *)g_FtObservedAbsoluteData_0054F988) > 1) {
                    (*(long *)(void *)g_FtObservedAbsoluteData_0054F988) = 0;
                }
            }
        }
    }

    /* Blocs 16-17: modal key mapping and accept action. */
    if ((*(long *)(g_FtObservedAbsoluteData_005285C4 + 0x4)) == 1) {
        if ((GetKeyboardKeyState(0x15) == 1 && (*(long *)(g_FtFunWinBtzBuffer + 0x593)) == 0) ||
            (GetKeyboardKeyState(0x24) == 1 && (*(long *)(g_FtFunWinBtzBuffer + 0x593)) == 1) ||
            (GetKeyboardKeyState(0x1f) == 1 && (*(long *)(g_FtFunWinBtzBuffer + 0x593)) == 2) ||
            (GetKeyboardKeyState(0x1f) == 1 && (*(long *)(g_FtFunWinBtzBuffer + 0x593)) == 3) ||
            (GetKeyboardKeyState(0x24) == 1 && (*(long *)(g_FtFunWinBtzBuffer + 0x593)) == 4) ||
            (GetKeyboardKeyState(0x18) == 1 && (*(long *)(g_FtFunWinBtzBuffer + 0x593)) == 5)) {
            if (g_FtObservedAbsoluteData_00552F18 > 1 && g_FtObservedAbsoluteData_00552F18 < 4) {
                g_FtObservedAbsoluteData_00563D8C = 1;
            }
            if (g_FtConfirmationPromptMode == 0) {
                if (g_FtRaceModeByOffset552F10 != 3) {
                    g_FtMode7OutputFlag = 1;
                    g_FtSimulationThresholdReached = 1;
                } else {
                    g_FtPendingMultiplayerEventCode = 0x65;
                    g_FtHostRestartNotificationAge = 1;
                }
                /* Keep the shared input flag after the mode-specific stores:
                 * MSVC 4.2 otherwise shares their constant with ESI. */
                handled = 1;
            } else if (g_FtConfirmationPromptMode == 2) {
                g_FtMode7OutputFlag = 1;
                if (g_FtRaceModeByOffset552F10 == 3) {
                    g_FtPendingMultiplayerEventCode = 0x65;
                }
                if (g_FtCdTrackSelectionByOffset527F6C == 0) {
                    g_FtRaceStateFlagByOffset563DB4 = 1;
                    g_FtRaceParticipantCountByOffset552F28--;
                } else if (g_FtRaceModeByOffset552F10 != 3) {
                    g_FtObservedAbsoluteData_00563D8C = 1;
                }
            } else if (g_FtConfirmationPromptMode == 1) {
                g_FtMode7OutputFlag = 0;
                if (g_FtRaceModeByOffset552F10 == 3) {
                    g_FtPendingMultiplayerEventCode = 100;
                } else if (g_FtRaceModeByOffset552F10 == 4) {
                    g_FtPendingMultiplayerEventCode = 0x66;
                    g_FtPendingMultiplayerParticipantIndex = 0;
                } else {
                    g_FtObservedAbsoluteData_00563D8C = 1;
                }
            }
        }

        /* Bloc 18: key 0x31 cancels/backtracks from modal state. */
        if (GetKeyboardKeyState(0x31) == 1 && (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != 0x31) {
            if (g_FtConfirmationPromptMode == 0) {
                if (g_FtRaceModeByOffset552F10 != 3) {
                    g_FtMode7OutputFlag = 2;
                    g_FtSimulationThresholdReached = 1;
                } else {
                    g_FtPendingMultiplayerEventCode = 100;
                    g_FtHostQuitNotificationAge = 1;
                }
                handled = 1;
            } else {
                g_FtConfirmationPromptMode = 0;
                (*(long *)(g_FtObservedAbsoluteData_005285C4 + 0x4)) = 0;
            }
        }
    }

    /* Bloc 19: no key means debounce is reset. */
    if (!handled) {
        (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = 0;
    }
}
#undef FT_FRAME_BUFFER_BYTES
#define FT_ACTIVE_PARTICIPANT21BC0 \
    (((FtActiveParticipantControl21BC0 *)(uintptr_t)g_FtRaceParticipantBase) + \
     g_FtActiveRaceParticipantIndex)
#define FT_ACTIVE_CAR21BC0 \
    ((FtActiveCarControl21BC0 *)(void *) \
        ((unsigned char *)(uintptr_t)g_FtCarStateBase + \
         g_FtActiveRaceParticipantIndex * 0x484c))
#define FT_HEADING_TABLE21BC0 \
    ((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_FtTrackRegionName + 0x20)))
#define FT_TABLE_DOUBLE21BC0(index_, offset_) \
    (*(double *)(void *)(FT_HEADING_TABLE21BC0 + ((index_) * 24) + (offset_)))

// FUNCTION: FUNWIN 0x00421BC0
/*
 * Processes active car keyboard controls.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ProcessActiveCarKeyboardControls(void)
{
    /* The original callees consume a byte key and return the sign in ST(0).
     * Keep these declarations local: the shared header still has the wider
     * keyboard view. Unnamed parameters preserve the exact CU neighbors. */
    double ClassifyDoubleSign(double);
    extern unsigned long GetKeyboardKeyState(unsigned char);
    FtActiveCarControl21BC0 *car;
    long *centering_value;
    long right_value;
    long left_value;
    long heading_index;
    double field_as_double;

    /* Les bases et l index sont recharges apres appels et ecritures. */
    right_value = 0;
    left_value = 0;

    if (FT_ACTIVE_PARTICIPANT21BC0->control_mode_08 == 0) {
        if (GetKeyboardKeyState(FT_ACTIVE_PARTICIPANT21BC0->key_1e) == 1) {
            left_value = 100;
        }

        if (GetKeyboardKeyState(FT_ACTIVE_PARTICIPANT21BC0->key_1f) == 1) {
            right_value = 100;
        }

        if (GetKeyboardKeyState(FT_ACTIVE_PARTICIPANT21BC0->key_1c) == 1) {
            FT_ACTIVE_PARTICIPANT21BC0->last_key_24 = FT_ACTIVE_PARTICIPANT21BC0->key_1c;
            car = FT_ACTIVE_CAR21BC0;
            heading_index = car->field_364;
            if (heading_index >= 0) {
                /* Form the triplet first to preserve the original table/index registers. */
                heading_index = heading_index + heading_index * 2;
                car->field_9a8 = *(double *)(void *)(FT_HEADING_TABLE21BC0 + heading_index * 8 + 4) - 1.5707963267949;
            } else {
                car->field_9a8 = FT_TABLE_DOUBLE21BC0(abs(heading_index), 0x10) - 1.5707963267949;
            }
            FT_ACTIVE_CAR21BC0->field_9a4 = 0x32;
            FT_ACTIVE_CAR21BC0->field_344 = -100;
        }

        if (GetKeyboardKeyState(FT_ACTIVE_PARTICIPANT21BC0->key_1d) == 1) {
            FT_ACTIVE_PARTICIPANT21BC0->last_key_24 = FT_ACTIVE_PARTICIPANT21BC0->key_1d;
            car = FT_ACTIVE_CAR21BC0;
            heading_index = car->field_364;
            if (heading_index >= 0) {
                car->field_9a8 = FT_TABLE_DOUBLE21BC0(heading_index, 4) - 1.5707963267949;
            } else {
                car->field_9a8 = FT_TABLE_DOUBLE21BC0(abs(heading_index), 0x10) - 1.5707963267949;
            }
            FT_ACTIVE_CAR21BC0->field_9a4 = -0x32;
            FT_ACTIVE_CAR21BC0->field_344 = 100;
        }

        if (GetKeyboardKeyState(FT_ACTIVE_PARTICIPANT21BC0->key_1c) == 0 &&
                GetKeyboardKeyState(FT_ACTIVE_PARTICIPANT21BC0->key_1d) == 0) {
            centering_value = &FT_ACTIVE_CAR21BC0->field_9a4;
            field_as_double = (double)*centering_value;
            *centering_value = (long)(field_as_double - ClassifyDoubleSign(field_as_double));
            FT_ACTIVE_CAR21BC0->field_344 = 0;
        }

        if (FT_ACTIVE_PARTICIPANT21BC0->field_18 == 1 && right_value == 0) {
            left_value = 100;
        }

        if (FT_ACTIVE_CAR21BC0->field_558 > 0) {
            FT_ACTIVE_CAR21BC0->field_344 = -FT_ACTIVE_CAR21BC0->field_344;
        }

        if (GetKeyboardKeyState(FT_ACTIVE_PARTICIPANT21BC0->key_22) == 1 &&
                FT_ACTIVE_CAR21BC0->field_354 == 0 && FT_ACTIVE_CAR21BC0->field_35c == 0 && FT_ACTIVE_CAR21BC0->field_358 == 0) {
            FT_ACTIVE_CAR21BC0->field_52c = 1;
        } else {
            FT_ACTIVE_CAR21BC0->field_52c = 0;
        }

        if (FT_ACTIVE_CAR21BC0->field_3a4 < 0.25 &&
                FT_ACTIVE_CAR21BC0->field_52c == 1 &&
                FT_ACTIVE_CAR21BC0->field_530 == 0 &&
                FT_ACTIVE_CAR21BC0->field_53c == 0) {
            FT_ACTIVE_CAR21BC0->field_52c = 2;
        }

        if (FT_ACTIVE_CAR21BC0->field_5a4 == 0 &&
                GetKeyboardKeyState(FT_ACTIVE_PARTICIPANT21BC0->key_23) == 1) {
            FT_ACTIVE_CAR21BC0->field_5a4 = 1;
        } else if (FT_ACTIVE_CAR21BC0->field_5a4 == 1 &&
                GetKeyboardKeyState(FT_ACTIVE_PARTICIPANT21BC0->key_23) == 0) {
            FT_ACTIVE_CAR21BC0->field_5a4 = 0;
        }

        UpdateActiveCarSimulation(left_value, right_value,
                                       FT_ACTIVE_CAR21BC0->field_344, FT_ACTIVE_CAR21BC0->field_52c);
    }

    if (GetKeyboardKeyState(FT_ACTIVE_PARTICIPANT21BC0->key_20) == 1) {
        if (FT_ACTIVE_PARTICIPANT21BC0->last_key_28 != FT_ACTIVE_PARTICIPANT21BC0->key_20 && FT_ACTIVE_PARTICIPANT21BC0->field_0c == 0) {
            FT_ACTIVE_PARTICIPANT21BC0->last_key_28 = FT_ACTIVE_PARTICIPANT21BC0->key_20;
            if (FT_ACTIVE_CAR21BC0->field_27c < 2) {
                FT_ACTIVE_CAR21BC0->field_27c++;
            }
        }
    }

    if (GetKeyboardKeyState(FT_ACTIVE_PARTICIPANT21BC0->key_21) == 1) {
        if (FT_ACTIVE_PARTICIPANT21BC0->last_key_28 != FT_ACTIVE_PARTICIPANT21BC0->key_21 && FT_ACTIVE_PARTICIPANT21BC0->field_0c == 0) {
            FT_ACTIVE_PARTICIPANT21BC0->last_key_28 = FT_ACTIVE_PARTICIPANT21BC0->key_21;
            if (FT_ACTIVE_CAR21BC0->field_27c > 0) {
                FT_ACTIVE_CAR21BC0->field_27c--;
            }
        }
    }

    if (GetKeyboardKeyState(FT_ACTIVE_PARTICIPANT21BC0->key_21) == 0 &&
            GetKeyboardKeyState(FT_ACTIVE_PARTICIPANT21BC0->key_20) == 0) {
        FT_ACTIVE_PARTICIPANT21BC0->last_key_28 = 0;
    }

    if (FT_ACTIVE_PARTICIPANT21BC0->field_0c == 1 && FT_ACTIVE_CAR21BC0->field_27c != 0) {
        UpdateCarDirectionState(g_FtActiveRaceParticipantIndex);
    }

    FT_ACTIVE_CAR21BC0->field_530 = FT_ACTIVE_CAR21BC0->field_52c;
}
#undef FT_ACTIVE_PARTICIPANT21BC0
#undef FT_ACTIVE_CAR21BC0
#undef FT_HEADING_TABLE21BC0
#undef FT_TABLE_DOUBLE21BC0
#define FT_GHOST_FRAME_CURSOR (*(long *)(g_FtTrackRegionName + 0x14))
#define FT_GHOST_BUFFER_FULL g_FtGhostRecordingBufferFull
#define FT_RACE_MODE g_FtCdTrackSelectionByOffset527F6C
#define FT_GHOST_TIME_SOURCE (*(long *)g_FtObservedAbsoluteData_00525E44)
#define FT_ACTIVE_CAR_COUNT_FOR_GHOST g_FtActiveCarCount
#define FT_NEXT_TRACK_RESULT (*(long *)g_FtObservedAbsoluteData_005A20E0)
#define FT_SELECTED_TRACK_FOR_GHOST g_FtSelectedTrackIndex
#define FT_PARTICIPANT_BASE_FOR_GHOST g_FtRaceParticipantBase
#define FT_TRACK_SCORE_BASE ((long *)g_FtObservedAbsoluteData_00563D00)
#define FT_CAMPAIGN_CODE (*(long *)(g_FtFunWinBtzBuffer + 243))
#define FT_RESULT_POSITION_BASE ((long *)(g_FtFunWinBtzBuffer + 307))
#define FT_POINTS_BY_PLACE ((const long *)(g_FtObservedInitializedBlock_004929F8 + 28))
#define FT_PRIMARY_CAR_STATE ((FtGhostRecordingCarPartial *)g_FtCarStateBase)
/* Every word copy reloads these globals in the original. */
#define FT_SAVE_FRAME_BYTES ((unsigned char *)(*(FtAddress32 *)&g_FtGhostFrameBuffer))
#define FT_SAVE_FRAME_INDEX (*(long *)&(*(long *)(g_FtTrackRegionName + 0x14)))

// FUNCTION: FUNWIN 0x004222B0
/*
 * Saves the active ghost recording buffer to a GST file when the race state is
 * eligible, then updates campaign score helper arrays before saving fun_win.btz.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void SaveGhostCarRecording(void)
{
    /* Captures before local advances preserve the measured copy scheduling. */
    char file_name[52];
    FtAddress32 arena;
    unsigned char *recording;
    long frame_offset;
    long cursor;
    long active_count;
    long *score_cursor;
    int source_index;
    short word;
    long remaining;
    unsigned char *destination;
    long score;
    unsigned char *participant;
    long car_state;

    if (FT_RACE_MODE == 2 && FT_GHOST_BUFFER_FULL == 0) {
        if ((double)FT_GHOST_TIME_SOURCE * 0.01 >
            (*(double *)(void *)((unsigned char *)FT_PRIMARY_CAR_STATE + 0x3A4))) {
            cursor = FT_GHOST_FRAME_CURSOR;
            if (cursor < FT_GHOST_FRAME_COUNT) {
                frame_offset = cursor * FT_GHOST_FRAME_SIZE;
                /* Fixed source frame; state_0c is deliberately untouched. */
                do {
                    source_index = FT_SAVE_FRAME_INDEX;
                    word = *(short *)(FT_SAVE_FRAME_BYTES + source_index * 14 -14);
                    frame_offset += FT_GHOST_FRAME_SIZE;
                    *(short *)(FT_SAVE_FRAME_BYTES + frame_offset -14) = word;
                    word = *(short *)(FT_SAVE_FRAME_BYTES + FT_SAVE_FRAME_INDEX * 14 -12);
                    *(short *)(FT_SAVE_FRAME_BYTES + frame_offset -12) = word;
                    word = *(short *)(FT_SAVE_FRAME_BYTES + FT_SAVE_FRAME_INDEX * 14 -10);
                    *(short *)(FT_SAVE_FRAME_BYTES + frame_offset -10) = word;
                    word = *(short *)(FT_SAVE_FRAME_BYTES + FT_SAVE_FRAME_INDEX * 14 -8);
                    *(short *)(FT_SAVE_FRAME_BYTES + frame_offset -8) = word;
                    word = *(short *)(FT_SAVE_FRAME_BYTES + FT_SAVE_FRAME_INDEX * 14 -6);
                    *(short *)(FT_SAVE_FRAME_BYTES + frame_offset -6) = word;
                    word = *(short *)(FT_SAVE_FRAME_BYTES + FT_SAVE_FRAME_INDEX * 14 -4);
                    *(short *)(FT_SAVE_FRAME_BYTES + frame_offset -4) = word;
                } while (frame_offset < 302400);
            }

            arena = CreateNamedMemoryArena(0);
            recording = (unsigned char *)(uintptr_t)AllocateFromMemoryArena(
                arena, 0x49D4C);
            *(short *)(void *)(recording + 0) =
                (short)*(long *)(uintptr_t)FT_PARTICIPANT_BASE_FOR_GHOST;
            *(short *)(void *)(recording + 2) = (short)FT_SELECTED_TRACK_FOR_GHOST;
            *(short *)(void *)(recording + 4) =
                (short)((double)(*(double *)(void *)((unsigned char *)FT_PRIMARY_CAR_STATE + 0x3A4)) *
                    100.0);
            sprintf((char *)(recording + 6),
                "%s",
                (char *)(uintptr_t)(FT_PARTICIPANT_BASE_FOR_GHOST + 0x3C));

            destination = recording + 10;
            frame_offset = 0;
            do {
                word = *(short *)(FT_SAVE_FRAME_BYTES + frame_offset);
                destination += FT_GHOST_FRAME_SIZE;
                *(short *)(destination - 14) = word;
                frame_offset += FT_GHOST_FRAME_SIZE;
                word = *(short *)(FT_SAVE_FRAME_BYTES + frame_offset -12);
                *(short *)(destination -12) = word;
                word = *(short *)(FT_SAVE_FRAME_BYTES + frame_offset -10);
                *(short *)(destination -10) = word;
                word = *(short *)(FT_SAVE_FRAME_BYTES + frame_offset -8);
                *(short *)(destination -8) = word;
                word = *(short *)(FT_SAVE_FRAME_BYTES + frame_offset -6);
                *(short *)(destination -6) = word;
                word = *(short *)(FT_SAVE_FRAME_BYTES + frame_offset -4);
                *(short *)(destination -4) = word;
                word = *(short *)(FT_SAVE_FRAME_BYTES + frame_offset -2);
                *(short *)(destination -2) = word;
            } while (frame_offset < 302400);

            sprintf(file_name, "GHOSTS\\%s.GST", g_FtTrackLevelName);
            if (WriteExactFileContents(file_name, recording, 0x49D4C) == 0) {
                DebugLog("Error while saving ghostcar!\n");
                exit(1);
            }
            ReleaseNamedMemoryArena(arena);
        }
    }

    if (FT_RACE_MODE == 0) {
        if (FT_NEXT_TRACK_RESULT > FT_SELECTED_TRACK_FOR_GHOST) {
            ++FT_CAMPAIGN_CODE;
            if (FT_CAMPAIGN_CODE > 6) {
                FT_CAMPAIGN_CODE = 6;
            }
            remaining = FT_ACTIVE_CAR_COUNT_FOR_GHOST;
            if (remaining > 0) {
                participant = (unsigned char *)FT_PRIMARY_CAR_STATE + 0x3A0;
                score_cursor = FT_TRACK_SCORE_BASE;
                /* This countdown starts after the cursors. Together with the
                 * compound score update, MSVC 4.2 keeps the original EAX
                 * capture and ECX loop counter without reloading the global. */
                cursor = remaining;
                do {
                    car_state = *(long *)participant;
                    participant += FT_CAR_STATE_STRIDE;
                    *score_cursor += FT_POINTS_BY_PLACE[car_state];
                    ++score_cursor;
                    --cursor;
                } while (cursor != 0);
            }
            active_count = FT_ACTIVE_CAR_COUNT_FOR_GHOST;
            if (active_count > 0) {
                /* The file buffer is released above; reuse its finished
                 * pointer for this independent car-state traversal. */
                recording = (unsigned char *)FT_PRIMARY_CAR_STATE + 0x3A0;
                score_cursor = FT_RESULT_POSITION_BASE;
                active_count = FT_ACTIVE_CAR_COUNT_FOR_GHOST;
                do {
                    car_state = *(long *)recording;
                    score = 6 - car_state;
                    recording += FT_CAR_STATE_STRIDE;
                    *score_cursor = score;
                    ++score_cursor;
                    --active_count;
                } while (active_count != 0);
            }
        }
    }

    SaveFunWinBtzState();
}
#undef FT_RACE_MODE
#undef FT_GHOST_TIME_SOURCE
#undef FT_ACTIVE_CAR_COUNT_FOR_GHOST
#undef FT_NEXT_TRACK_RESULT
#undef FT_SELECTED_TRACK_FOR_GHOST
#undef FT_PARTICIPANT_BASE_FOR_GHOST
#undef FT_TRACK_SCORE_BASE
#undef FT_CAMPAIGN_CODE
#undef FT_RESULT_POSITION_BASE
#undef FT_POINTS_BY_PLACE
#undef FT_PRIMARY_CAR_STATE
#undef FT_SAVE_FRAME_BYTES
#undef FT_SAVE_FRAME_INDEX
#undef FT_GHOST_FRAME_CURSOR
#undef FT_GHOST_BUFFER_FULL
#define FT_FUN_WIN_BTZ_SIZE 1431
#define FT_FUN_WIN_BTZ_SOURCE_STATE_OFFSET 263
#define FT_FUN_WIN_BTZ_GRAPHICS_MODE_OFFSET 267
#define FT_FUN_WIN_BTZ_SHUFFLE_TABLE_OFFSET 307
#define FT_FUN_WIN_BTZ_BUFFER ((void *)g_FtFunWinBtzBuffer)
#define FT_FUN_WIN_BTZ_FILE_NAME "fun_win.btz"
#define FT_CD_TRACK_SELECTION g_FtCdTrackSelectionByOffset527F6C
#define FT_RACE_MODE g_FtRaceModeByOffset552F10
#define FT_ACTIVE_CAR_COUNT g_FtActiveCarCount
#define FT_SESSION_SAVE_SOURCE_STATE \
    (*(long *)(void *)(g_FtObservedAbsoluteData_00563C64 + 8))
#define FT_GRAPHICS_MODE_SELECTION g_FtGraphicsModeSelection

// FUNCTION: FUNWIN 0x004225D0
/*
 * Shuffles the saved fun_win.btz participant table when the current race state
 * requires it, records the current persisted state fields, then writes the
 * 1431-byte fun_win.btz buffer.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void SaveFunWinBtzState(void)
{
    int first_value;
    int entry_count;
    int shuffle_step;
    int first_index;
    int second_index;

    if (FT_CD_TRACK_SELECTION != 0 &&
        (entry_count = FT_ACTIVE_CAR_COUNT) > 1 && FT_RACE_MODE == 2)
    {
        shuffle_step = 0;
        if (entry_count > 0)
        {
            do
            {
                ++shuffle_step;
                first_index = (int)(GenerateUnitRandomFloat() * entry_count);
                second_index = (int)(GenerateUnitRandomFloat() * FT_ACTIVE_CAR_COUNT);
                first_value = ((int *)(g_FtFunWinBtzBuffer + FT_FUN_WIN_BTZ_SHUFFLE_TABLE_OFFSET))[first_index];
                ((int *)(g_FtFunWinBtzBuffer + FT_FUN_WIN_BTZ_SHUFFLE_TABLE_OFFSET))[first_index] =
                    ((int *)(g_FtFunWinBtzBuffer + FT_FUN_WIN_BTZ_SHUFFLE_TABLE_OFFSET))[second_index];
                entry_count = FT_ACTIVE_CAR_COUNT;
                ((int *)(g_FtFunWinBtzBuffer + FT_FUN_WIN_BTZ_SHUFFLE_TABLE_OFFSET))[second_index] = first_value;
            } while (shuffle_step < entry_count);
        }
    }
    *(int *)(g_FtFunWinBtzBuffer + FT_FUN_WIN_BTZ_SOURCE_STATE_OFFSET) = FT_SESSION_SAVE_SOURCE_STATE;
    *(int *)(g_FtFunWinBtzBuffer + FT_FUN_WIN_BTZ_GRAPHICS_MODE_OFFSET) = FT_GRAPHICS_MODE_SELECTION;
    WriteExactFileContents(FT_FUN_WIN_BTZ_FILE_NAME,
                           FT_FUN_WIN_BTZ_BUFFER, FT_FUN_WIN_BTZ_SIZE);
}
#undef FT_FUN_WIN_BTZ_SIZE
#undef FT_FUN_WIN_BTZ_SOURCE_STATE_OFFSET
#undef FT_FUN_WIN_BTZ_GRAPHICS_MODE_OFFSET
#undef FT_FUN_WIN_BTZ_SHUFFLE_TABLE_OFFSET
#undef FT_FUN_WIN_BTZ_BUFFER
#undef FT_FUN_WIN_BTZ_FILE_NAME
#undef FT_CD_TRACK_SELECTION
#undef FT_RACE_MODE
#undef FT_ACTIVE_CAR_COUNT
#undef FT_SESSION_SAVE_SOURCE_STATE
#undef FT_GRAPHICS_MODE_SELECTION


/* Tracking declarations are read here so the 21 existing bodies keep their context. */
#undef FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
#include "application/race_session.h"
