#ifndef FUNTRACKS_APPLICATION_UPDATE_AND_RENDER_MAIN_MENU_H
#define FUNTRACKS_APPLICATION_UPDATE_AND_RENDER_MAIN_MENU_H

#include "application/main_menu_runtime.h"

extern uint8_t g_FtObservedAbsoluteData_004BE710[4];
extern uint8_t g_FtObservedAbsoluteData_004BE718[4];
extern uint8_t g_FtObservedAbsoluteData_004BE720[8];
extern unsigned char g_FtObservedAbsoluteData_004BF580[1431];

void UpdateAndRenderMainMenu(void);
int32_t DrawSoftwareResourceAtPixelPosition(
    uint32_t resource,
    int32_t x,
    int32_t y);
int32_t DrawSoftwareResourceAtPixelPositionWithTransform(
    uint32_t resource,
    int32_t x,
    int32_t y,
    float scale,
    float angle);

#endif /* FUNTRACKS_APPLICATION_UPDATE_AND_RENDER_MAIN_MENU_H */
