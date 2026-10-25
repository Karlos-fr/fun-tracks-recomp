#ifndef FUNTRACKS_RENDERER_CONFIGURE_CURRENT_DISPLAY_MODE_H
#define FUNTRACKS_RENDERER_CONFIGURE_CURRENT_DISPLAY_MODE_H

#include "renderer/display_menu_runtime.h"

extern long g_FtSoundCardWarningAcknowledged;
extern FtSoundRequestPartial g_FtNonPositionalSoundRequest;
extern FtSoundInitializationConfigPartial g_FtMenuSoundInitializationField00;
extern double g_FtPreviousScaledApplicationClock;

void ConfigureCurrentDisplayMode(void);
void InitializeMenuSoundAndWarnIfUnavailable(void);
long StartNonPositionalSound(
    unsigned long block_index,
    unsigned long resource_index,
    unsigned long attenuated_value,
    unsigned long field_14);
long PresentSoftwareFramebuffer(void);
double UpdateAndReadClampedApplicationTimeDelta(void);
long ProcessSoundQueueIfFlag4BE874Set(void);

#endif /* FUNTRACKS_RENDERER_CONFIGURE_CURRENT_DISPLAY_MODE_H */
