/* Race render configuration, renderer resources, race timing reset and game audio assets (0x0041F390-0x0041FE4F). */
#ifndef FT_RACE_RENDER_AND_AUDIO_SETUP_H
#define FT_RACE_RENDER_AND_AUDIO_SETUP_H

#include "application/race_session.h"

void SelectRaceRenderConfiguration(void);
void ApplyRaceRendererResourceSet(void);
void ResetRaceTimingState(void);
void InitializeGameAudioAssets(void);

#endif /* FT_RACE_RENDER_AND_AUDIO_SETUP_H */
