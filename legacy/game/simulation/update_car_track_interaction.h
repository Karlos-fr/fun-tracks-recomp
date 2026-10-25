#ifndef FUNTRACKS_UPDATE_CAR_TRACK_INTERACTION_H
#define FUNTRACKS_UPDATE_CAR_TRACK_INTERACTION_H
/* Shared car/track records and declarations live in car_track_debug.h. */
#include "simulation/car_track_debug.h"

long AverageIndexedTripletValueWithBias(
    const FtIndexedTripletContext *context,
    unsigned long unused_1,
    unsigned long unused_2);
void DrawBitmapFontTextTo8BitSurface(
    long x,
    long y,
    const char *text,
    unsigned char *surface,
    long stride,
    const void *font_data,
    int color_bias);
void UpdateCarTrackInteraction(char car_index);
void DrawDebugIntegerLabelAndAdvanceRow(
    const char *label,
    int32_t value);
void DrawDebugFloatLabelAndAdvanceRow(
    const char *label,
    double value);
#endif
