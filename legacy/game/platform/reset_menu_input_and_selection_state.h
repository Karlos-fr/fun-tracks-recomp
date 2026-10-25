#ifndef FUNTRACKS_PLATFORM_RESET_MENU_INPUT_AND_SELECTION_STATE_H
#define FUNTRACKS_PLATFORM_RESET_MENU_INPUT_AND_SELECTION_STATE_H

#include "platform/input_mode_switch.h"

void SetInputCounterAndRateBOnCode6(long unused, unsigned char code);
void ReinitializeRuntimeSubsystemsForModeChange(
    long unused,
    unsigned char code);
void ResetInputDefaultsPreservingSelectedFieldsOnCode6(
    unsigned long unused,
    unsigned char code);
void DeleteBundledGhostFilesOnCode6(
    unsigned long unused,
    unsigned char code);
void ResetMenuInputAndSelectionState(void);

#endif /* FUNTRACKS_PLATFORM_RESET_MENU_INPUT_AND_SELECTION_STATE_H */
