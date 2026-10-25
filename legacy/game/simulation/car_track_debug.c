/* Car debug drawing: original code 0x00414BB0-0x00414D7C. Original source file
 * proven by its compiler constant pool 0x00479760-0x0047977F (0.0625, 100.0,
 * 160.0, 0.5): 100.0 and 0.5 are also in the pool of 0x00413420. The
 * constant-free 0x00414CE0 stays with it.
 */
#include "simulation/car_track_debug.h"

#define I32_AT(p,o) (*(int32_t *)((uint8_t *)(p)+(o)))
#define D64_AT(p,o) (*(double *)((uint8_t *)(p)+(o)))
/* Origine : 0x00414BB0 DrawCarDebugLinkedRecordMarkers. */
void ft_sim_draw_car_debug_linked_record_markers(int32_t car_index)
{
    int32_t list_offset;
    int32_t list_index;
    FtAddress32 *entries;
    uint8_t *record;
    int32_t entry_offset;
    int32_t car_offset;

    list_index = 0;
    if (list_index < g_FtRaceParticipantCountByOffset5287F8) {
        list_offset = 0;
        do {
            entries = (FtAddress32 *)(uint32_t)
                (*(FtAddress32 *)((uint8_t *)(uint32_t)g_FtWorkAllocationByOffset5C2DF4 + list_offset));
            record = (uint8_t *)(uint32_t)entries[0];
            if (record != 0) {
                entry_offset = 4;
                car_offset = car_index * 0x484c;
                do {
                    ft_track_draw_debug_pixel_no_op(
                        (int32_t)(((double)I32_AT(record,0x1a) -
                            D64_AT((uint8_t *)(uint32_t)g_car_state_base + car_offset,0x00)) *
                            0.0625 + 160.0),
                        (int32_t)(((double)I32_AT(record,0x1e) -
                            D64_AT((uint8_t *)(uint32_t)g_car_state_base + car_offset,0x10)) *
                            0.0625 + 100.0),
                        0x3f);
                    ft_track_draw_debug_pixel_no_op(
                        (int32_t)(((double)I32_AT(record,0x22) -
                            D64_AT((uint8_t *)(uint32_t)g_car_state_base + car_offset,0x00)) *
                            0.0625 + 160.0),
                        (int32_t)(((double)I32_AT(record,0x26) -
                            D64_AT((uint8_t *)(uint32_t)g_car_state_base + car_offset,0x10)) *
                            0.0625 + 100.0),
                        0);
                    entries = (FtAddress32 *)(uint32_t)
                        (*(FtAddress32 *)((uint8_t *)(uint32_t)g_FtWorkAllocationByOffset5C2DF4 + list_offset));
                    record = (uint8_t *)(uint32_t)*(FtAddress32 *)((uint8_t *)entries + entry_offset);
                    entry_offset += 4;
                } while (record != 0);
            }
            list_offset += 4;
            ++list_index;
        } while (list_index < g_FtRaceParticipantCountByOffset5287F8);
    }
    ft_track_draw_debug_pixel_no_op(160,100,-120);
}
#undef I32_AT
#undef D64_AT

#define FT_ACTIVE_CAR_COUNT g_sim_active_car_count
#define FT_ACTIVE_CAR_DEBUG_RECORDS g_FtWorkAllocationByOffset5C2DE8
/* Origine : 0x00414CE0 DrawActiveCarDebugBars. */
void ft_sim_draw_active_car_debug_bars(void)
{
    int32_t record_offset;
    int32_t row;
    int32_t car_index;

    car_index = 0;
    if (car_index < FT_ACTIVE_CAR_COUNT) {
        record_offset = 0;
        do {
            row = 0;
            while (row <
                   ((FtActiveCarDebugRecord *)(uintptr_t)(
                        FT_ACTIVE_CAR_DEBUG_RECORDS + record_offset))
                           ->bar_height_source_54 /
                       2) {
                ft_track_draw_debug_pixel_no_op(car_index, 50 - row, 0x3f);
                ++row;
            }
            record_offset += sizeof(FtActiveCarDebugRecord);
            ++car_index;
        } while (car_index < FT_ACTIVE_CAR_COUNT);
    }
}
#undef FT_ACTIVE_CAR_COUNT
#undef FT_ACTIVE_CAR_DEBUG_RECORDS

/* Origine : 0x00414D40 DrawDebugVectorEndpoints. */
void ft_sim_draw_debug_vector_endpoints(
    double horizontal_delta,
    int16_t y,
    int8_t color)
{
    ft_track_draw_debug_pixel_no_op(160, 180, -120);
    ft_track_draw_debug_pixel_no_op(
        160 + (int32_t)(
            horizontal_delta * 0.5),
        y,
        color);
}
