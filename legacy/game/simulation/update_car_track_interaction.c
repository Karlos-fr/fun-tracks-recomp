/* Car/track interaction update, bitmap font text and debug labels: original
 * code 0x004132C0-0x00414B9F. Original source file proven by the compiler
 * constant pool of 0x00413420 (0x00479568-0x0047975F, 63 doubles emitted in
 * this order, 100000.0 included); 100.0 and 0.5 repeat in the next file
 * (0x00479768, 0x00479778). The constant-free routines 0x004132C0,
 * 0x00413310, 0x00414AA0 and 0x00414B20 stay with it (no proof either way).
 */
#include <math.h>
#include "reconstruction/global_data_links.h"
#include "settings/game_settings.h"
#include <stdio.h>
#include <stdlib.h>
#include "simulation/update_car_track_interaction.h"

/* Origine : 0x004937A8 g_FtTrackInteractionConfiguration. */
int16_t g_track_interaction_configuration[92] = {
    1, 2, 3, 4, 6, 8, 0, 0, 50, 50, 0, 90,
    50, 0, 2, 50, 0, 2, 50, 0, 10, 60, 0, 130,
    40, 0, 2, 50, 0, 2, 50, 0, 5, 50, 0, 90,
    50, 0, 2, 50, 0, 2, 50, 0, 50, 40, 0, 2,
    50, 0, 2, 50, 0, 2, 50, 0, 5, 100, 0, 33,
    50, 0, 110, 50, 0, 2, 50, 0, 10, 60, 0, 190,
    0, 1, 2, 50, 0, 2, 50, 0, 15, 35, 0, 55,
    45, 0, 2, 50, 0, 2, 50, 0
};

/* Limites de vitesse des adversaires par géométrie de circuit (g_track_geometry_table_by_track) :
 * huit couples (segment de piste pair, vitesse en km/h) ; le dernier couple dont le segment
 * correspond l'emporte. 500 : pleine accélération ; -999 : couple inutilisé.
 * Origine : 0x00493860 g_FtObservedAbsoluteData_00493860. */
FtSimOpponentSpeedLimit g_sim_opponent_speed_limits[FT_SIM_SPEED_LIMIT_TRACK_COUNT][FT_SIM_SPEED_LIMITS_PER_TRACK] = {
    {{-84, 500}, {-118, 500}, {-999, 0}, {-999, 0}, {-999, 0}, {-999, 0}, {-999, 0}, {-999, 0}},
    {{104, 500}, {140, 110}, {142, 90}, {144, 90}, {146, 90}, {148, 110}, {-999, 0}, {-999, 0}},
    {{78, 500}, {-999, 0}, {-999, 0}, {-999, 0}, {-999, 0}, {-999, 0}, {-999, 0}, {-999, 0}},
    {{-180, 500}, {174, 500}, {90, 110}, {92, 80}, {94, 80}, {-999, 0}, {-999, 0}, {-999, 0}},
    {{48, 120}, {50, 90}, {-52, 90}, {-54, 130}, {-78, 500}, {-186, 500}, {100, 110}, {106, 110}},
    {{100, 500}, {-999, 0}, {-999, 0}, {-999, 0}, {-999, 0}, {-999, 0}, {-999, 0}, {-999, 0}},
    {{154, 100}, {192, 500}, {114, 100}, {116, 110}, {-999, 0}, {-999, 0}, {-999, 0}, {-999, 0}}
};

#define FT_TUNING_DEFAULTS \
    0.9, 0.8, 0.4, 0.6, 0.75, 0.5, 5.0, 0.6, 0.6

/* One record of nine doubles per vehicle (track loading reads the whole
 * record, race loading sets value 5). The original block holds eleven
 * records (0x00493940-0x00493C57), one more than the ten vehicles; the use
 * of the last one is not known. */
/* Origine : 0x00493940 g_FtVehicleTuningTable. */
double g_sim_vehicle_tuning_table[(10 + 1) * 9] = {
    FT_TUNING_DEFAULTS, FT_TUNING_DEFAULTS, FT_TUNING_DEFAULTS,
    FT_TUNING_DEFAULTS, FT_TUNING_DEFAULTS, FT_TUNING_DEFAULTS,
    FT_TUNING_DEFAULTS, FT_TUNING_DEFAULTS, FT_TUNING_DEFAULTS,
    FT_TUNING_DEFAULTS, FT_TUNING_DEFAULTS
};
/* Origine : 0x00525E58 g_FtIgnitionBitmapFontData. */
FtAddress32 g_sim_ignition_bitmap_font_data;

/* Origine : 0x004132C0 AverageIndexedTripletValueWithBias. */
/* Parameters: context selects the owner and three indices; the other
 * two ABI arguments are unused. Returns their signed sum divided by -3,
 * then increased by the owner bias. */
long ft_sim_average_indexed_triplet_value_with_bias(
    const FtIndexedTripletContext *context,
    unsigned long unused_1,
    unsigned long unused_2)
{
    const FtIndexedTripletOwner *owner;
    const FtTripletIndices *indices;
    const FtIndexedTripletValue *values;
    long first;
    long second;
    long third;

    (void)unused_1;
    (void)unused_2;

    /* Initialize the value base before the indices to preserve registers. */
    owner = (const FtIndexedTripletOwner *)(uintptr_t)
        context->owner_00;
    values = (const FtIndexedTripletValue *)(uintptr_t)
        (owner->values_04 + 8);
    indices = (const FtTripletIndices *)(uintptr_t)
        context->indices_04;
    first = values[indices->indices_04_0c[0]].value_04;
    second = values[indices->indices_04_0c[1]].value_04;
    first += second;
    third = values[indices->indices_04_0c[2]].value_04;
    first += third;
    return first / -3 + owner->bias_10;
}

/* Origine : 0x00413310 DrawBitmapFontTextTo8BitSurface. */
/* Draw nonzero glyph pixels, adding the palette bias modulo 256.
 * Parameters: x/y are the destination origin, text is NUL-terminated,
 * surface has stride bytes per row, font_data is the packed font atlas,
 * and color_bias is the palette offset. No clipping is performed.
 * Returns: nothing.
 */
void ft_sim_draw_bitmap_font_text_to_8bit_surface(
    long x,
    long y,
    const char *text,
    unsigned char *surface,
    long stride,
    const void *font_data,
    int color_bias)
{
    /* Declaration order preserves MSVC 4.2 register and compare ordering. */
    int bitmap_offset;
    int row_end;
    char character;
    const FtBitmapFontAtlasPartial *font;
    const unsigned char *glyph_pixels;
    int base_row_offset;
    signed char glyph_width;
    unsigned char pixel;
    short glyph_spacing;
    int column;
    int glyph_index;
    int row_offset;
    short glyph_height;

    font = (const FtBitmapFontAtlasPartial *)font_data;
    base_row_offset = stride * y;
    glyph_spacing = font->glyph_spacing;
    glyph_height = font->glyph_height;
    while ((character = *text) != '\0') {
        glyph_index = font->character_to_glyph[character];
        glyph_width = font->glyph_widths[glyph_index];
        glyph_pixels = font->bitmap_pixels +
            font->glyph_bitmap_offsets[glyph_index];
        row_end = base_row_offset + glyph_height * stride;
        row_offset = base_row_offset;
        bitmap_offset = 0;

        while (row_offset < row_end) {
            column = 0;
            while (column < glyph_width) {
                pixel = *(glyph_pixels + column + bitmap_offset);
                if (pixel != 0) {
                    surface[x + column + row_offset] =
                        (unsigned char)(color_bias + pixel);
                }
                ++column;
            }
            row_offset += stride;
            bitmap_offset += glyph_width;
        }

        x += glyph_width + glyph_spacing;
        ++text;
    }
}

#define FT_PTR(type, address) ((type *)(uintptr_t)(address))
/* The game's own (slightly off) value of pi, as stored in the constant pool. */
#define FT_PI 3.141596
#define FT_TWO_PI (FT_PI * 2.0)
#define FT_HALF_PI (FT_PI / 2.0)
#define FT_QUARTER_PI (FT_PI / 4.0)
#define FT_TRACK_CARS FT_PTR(FtSimCar, g_car_state_base)
#define FT_TRACK_WORK FT_PTR(FtTrackInteractionWorkRecord, g_FtWorkAllocationByOffset5C2DE8)
#define FT_BYTE_PTR(address) ((unsigned char *)(uintptr_t)(address))
#define FT_LONG_AT_BASE(base, offset) (*(long *)(void *)(FT_BYTE_PTR(base) + (offset)))
#define FT_SHORT_AT_BASE(base, offset) (*(short *)(void *)(FT_BYTE_PTR(base) + (offset)))
#define FT_DOUBLE_AT_BASE(base, offset) (*(double *)(void *)(FT_BYTE_PTR(base) + (offset)))
#define FT_ENVIRONMENT_TABLE FT_PTR(FtAddress32, g_FtWorkAllocationByOffset5C2DF4)
#define FT_ENVIRONMENT_PRIMARY_INDEX (*(short *)(void *)(g_FtObservedAbsoluteData_005C2F20))
#define FT_ENVIRONMENT_SECONDARY_INDEX (*(short *)(void *)(g_FtObservedAbsoluteData_005C2F20 + 2))
#define FT_ENVIRONMENT_DETAIL_TABLE (*(FtAddress32 *)(void *)(g_FtObservedAbsoluteData_005C2F20 + 8))
#define FT_TRACK_DIRECTIONS FT_PTR(FtSimTrackSegment, (*(FtAddress32 *)(g_track_region_name + 0x20)))
#define FT_PARTICIPANTS FT_PTR(FtSimRaceParticipant, g_race_participant_base)
#define FT_TRACK_INTERACTION_MODE \
    g_settings_race.difficulty

/* Origine : 0x00413420 UpdateCarTrackInteraction. */
/*
 * Updates the per-car track interaction state, road-side direction and active
 * control values used by the car simulation step.
 *
 * Parameters:
 *   car_index: signed car slot index; original reads the low byte.
 * Returns: nothing.
 */
void ft_sim_update_car_track_interaction(char car_index)
{
    /* Existing local declarations ordered by whole-unit MSVC 4.2 comparison. */
    FtSimCar *car;
    int car_offset;
    FtTrackInteractionEnvironmentEntry *environment;
    FtTrackInteractionRoadDetail *road_detail;
    FtSimTrackSegment *direction_record;
    long work_offset;
    long selected_direction;
    int signed_direction;
    long track_selector;
    long direction_index;
    FtTrackInteractionWorkRecord *work;
    long offset_seed;
    FtSimRaceParticipant *participant;
    short selected_side;
    long offset_scaled;
    long table_index;
    long participant_count;
    long input_index;
    double output;
    FtTrackInteractionRoadDetail *samples[6];
    long sample_index;
    long next_entry;
    FtAddress32 *detail_row;
    FtTrackInteractionRoadDetail *endpoint_a;
    FtTrackInteractionRoadDetail *endpoint_b;
    long current_x0;
    int current_x1;
    long current_y0;
    int current_y1;
    long next_x0;
    long next_x1;
    int next_y0;
    long next_y1;
    double dy1;
    double dy0;
    double nx0;
    double dx1;
    double dx0;
    double ny0;
    double nx1;
    double ny1;
    double distance_0;
    double distance_1;
    long crossing_sign;
    double ratio;
    long candidate;
    double heading_delta;
    double midpoint_x;
    double midpoint_y;
    double angle_a;
    double bearing;
    double angle_b;
    long selected_delta;
    long target_entry;
    double weight;
    long segment_count;
    double curve_factor;
    double heading_step;
    double segment_scale;
    double height_factor;
    double target_value;
    double control_scale;
    double control_value;
    double base_control;
    double special_value;
    long special_gate;
    long brake;
    double scaled_control;
    double interpolated_heading;
    double road_delta;
    long nearest_index;
    double avoidance_value;
    double avoidance_range;
    double nearest_distance;
    double correction_divisor;
    double timer_value;
    FtTrackInteractionWorkRecord *control_work;
    long reversed_side;

    g_ui_debug_integer_overlay_row_y = 0;

    input_index = (long)car_index;
    offset_seed = input_index;
    offset_scaled = offset_seed << 8;
    offset_scaled += offset_seed;
    offset_scaled = offset_seed + (offset_scaled + offset_scaled * 8) * 2;
    car_offset = offset_scaled << 2;
    participant_count = g_sim_track_segment_count;
    direction_index = FT_LONG_AT_BASE(g_car_state_base, 0x364 + car_offset);

    if (participant_count <= direction_index) {
        if (g_app_selected_track_index == 0) {
            long active_entry;

            active_entry = FT_LONG_AT_BASE(g_FtWorkAllocationByOffset5C2DE8, (((input_index << 5) - input_index) << 2) + 0x68);
            if (active_entry > 80) {
                direction_index = 94;
                if (active_entry < 94) {
                    goto direction_selected;
                }
            }
        }
        direction_index = FT_LONG_AT_BASE(g_FtWorkAllocationByOffset5C2DE8, (((input_index << 5) - input_index) << 2) + 0x68);
    }

direction_selected:
    /* 004134B1: a 32-bit flag (EDI) later narrowed into the short side. */
    reversed_side = 0;
    signed_direction = direction_index;
    if (direction_index < 0) {
        direction_index = -direction_index;
        reversed_side = 1;
    }
    selected_side = (short)reversed_side;

    environment = (FtTrackInteractionEnvironmentEntry *)(uintptr_t)
        FT_ENVIRONMENT_TABLE[direction_index];
    if (environment->detail_04 != 0) {
        road_detail = (FtTrackInteractionRoadDetail *)(uintptr_t)
            ((FtTrackInteractionEnvironmentEntry *)
                (uintptr_t)((FtAddress32 *)(uintptr_t)FT_ENVIRONMENT_DETAIL_TABLE)[direction_index])->detail_04;
        if (road_detail->kind_00 == 0) {
            /* 004134EC: each mode repeats the whole work-state test. */
            if (road_detail->mode_4a == 1) {
                work = (FtTrackInteractionWorkRecord *)(void *)(FT_BYTE_PTR(g_FtWorkAllocationByOffset5C2DE8) + (((input_index << 5) - input_index) << 2));
                if (work->field_66 == 0) {
                    direction_record = &FT_TRACK_DIRECTIONS[direction_index];
                    if (direction_record->forward_placement ==
                            direction_record->reverse_placement) {
                        if (work->field_58 < 0.0) {
                            selected_side = 1;
                        } else {
                            selected_side = 0;
                        }
                    } else {
                        selected_side = work->field_64;
                    }
                } else {
                    selected_side = work->field_64;
                }
            } else if (road_detail->mode_4a == 2) {
                work = (FtTrackInteractionWorkRecord *)(void *)(FT_BYTE_PTR(g_FtWorkAllocationByOffset5C2DE8) + (((input_index << 5) - input_index) << 2));
                if (work->field_66 == 0) {
                    direction_record = &FT_TRACK_DIRECTIONS[direction_index];
                    if (direction_record->forward_placement ==
                            direction_record->reverse_placement) {
                        if (work->field_58 > 0.0) {
                            selected_side = 1;
                        } else {
                            selected_side = 0;
                        }
                    } else {
                        selected_side = work->field_64;
                    }
                } else {
                    selected_side = work->field_64;
                }
            }
        }
    }

    /* 00413588: the counter is cleared before the track index is read. */
    selected_direction = 0;
    track_selector = g_app_selected_track_index;
    table_index = *(short *)(void *)(((uint8_t *)&g_track_geometry_table_by_track[0]) + track_selector * 2);
    /* 004135A1: the matching entry is handled inside the search loop. */
    for (; selected_direction < 4; selected_direction++) {
        if (g_track_interaction_configuration[
                table_index * 12 + selected_direction * 3 + 8] == direction_index) {
            short next_side;
            short next_step;

            work_offset = ((input_index << 5) - input_index) << 2;
            next_side = g_track_interaction_configuration[
                (selected_direction + g_app_selected_track_index * 4) * 3 + 10];
            FT_SHORT_AT_BASE(g_FtWorkAllocationByOffset5C2DE8, work_offset + 0x66) = next_side;
            FT_DOUBLE_AT_BASE(g_FtWorkAllocationByOffset5C2DE8, work_offset + 0x6c) =
                rand() * (1.0 / 32768.0);
            table_index = *(short *)(void *)(((uint8_t *)&g_track_geometry_table_by_track[0]) + g_app_selected_track_index * 2);

            next_step = g_track_interaction_configuration[
                (selected_direction + table_index * 4) * 3 + 9];
            if (0 == next_step) {
                FT_SHORT_AT_BASE(g_FtWorkAllocationByOffset5C2DE8, work_offset + 0x64) = 0;
            } else if (next_step == 100) {
                FT_SHORT_AT_BASE(g_FtWorkAllocationByOffset5C2DE8, work_offset + 0x64) = 1;
            } else {
                FT_TRACK_WORK[input_index].field_64 = 1;
                if (next_step * (FT_TRACK_WORK[input_index].field_20 * 0.7 + 0.3) *
                        FT_TRACK_WORK[input_index].randomized_6c * 0.01 <= 0.125) {
                    FT_TRACK_WORK[input_index].field_64 = 0;
                }
            }
            break;
        }
    }

    /* The lookup mutates the two owner indices; reload them after every call. */
    for (sample_index = 0; sample_index < 6; sample_index++) {
        next_entry = g_track_interaction_configuration[sample_index] + direction_index;
        if (next_entry >= g_sim_track_segment_count) {
            next_entry -= g_sim_track_segment_count;
        }
        if (g_sim_track_segment_count - 3 <= next_entry) {
            next_entry = g_sim_track_segment_count - 1;
        }

        environment = (FtTrackInteractionEnvironmentEntry *)(uintptr_t)
            FT_ENVIRONMENT_TABLE[direction_index];
        if (environment->detail_04 == 0) {
            ft_track_find_next_valid_track_grid_entry((short)next_entry,
                FT_SHORT_AT_BASE(g_FtWorkAllocationByOffset5C2DE8,
                    (((input_index << 5) - input_index) << 2) + 0x64), 1);
        } else {
            ft_track_find_next_valid_track_grid_entry((short)next_entry, selected_side, 1);
        }
        samples[sample_index] = (FtTrackInteractionRoadDetail *)(uintptr_t)
            FT_PTR(FtAddress32, FT_ENVIRONMENT_TABLE[
                FT_ENVIRONMENT_PRIMARY_INDEX])[FT_ENVIRONMENT_SECONDARY_INDEX];
    }

    /* 00413722: the road endpoints depend on the two separate mode gates. */
    detail_row = FT_PTR(FtAddress32,
        FT_PTR(FtAddress32, FT_ENVIRONMENT_DETAIL_TABLE)[direction_index]);
    road_detail = FT_PTR(FtTrackInteractionRoadDetail, detail_row[selected_side]);
    current_y0 = road_detail->field_0a;
    current_x0 = road_detail->field_02;
    current_x1 = road_detail->field_0e;
    current_y1 = road_detail->field_16;
    next_x0 = samples[0]->field_02;
    next_y0 = samples[0]->field_0a;
    next_x1 = samples[0]->field_0e;
    next_y1 = samples[0]->field_16;

    if (road_detail->mode_4a == 1) {
        endpoint_a = FT_PTR(FtTrackInteractionRoadDetail, detail_row[1]);
        endpoint_b = FT_PTR(FtTrackInteractionRoadDetail, detail_row[0]);
        current_x0 = endpoint_a->field_02;
        current_y0 = endpoint_a->field_0a;
        current_x1 = endpoint_b->field_0e;
        current_y1 = endpoint_b->field_16;
    } else if (2 == road_detail->mode_4a) {
        endpoint_a = FT_PTR(FtTrackInteractionRoadDetail, detail_row[0]);
        endpoint_b = FT_PTR(FtTrackInteractionRoadDetail, detail_row[1]);
        /* 00413796: y0 before x0, so only the x1/y1 tail is shared. */
        current_y0 = endpoint_a->field_0a;
        current_x0 = endpoint_a->field_02;
        current_x1 = endpoint_b->field_0e;
        current_y1 = endpoint_b->field_16;
    }

    next_entry = 1 + direction_index;
    if (next_entry >= g_sim_track_segment_count) {
        next_entry -= (g_sim_track_segment_count);
    }
    if (samples[0]->mode_4a == 1) {
        detail_row = FT_PTR(FtAddress32,
            FT_PTR(FtAddress32, FT_ENVIRONMENT_DETAIL_TABLE)[next_entry]);
        endpoint_a = FT_PTR(FtTrackInteractionRoadDetail, detail_row[1]);
        endpoint_b = FT_PTR(FtTrackInteractionRoadDetail, detail_row[0]);
        next_x0 = endpoint_a->field_02;
        next_y0 = endpoint_a->field_0a;
        next_x1 = endpoint_b->field_0e;
        next_y1 = endpoint_b->field_16;
    } else if (samples[0]->mode_4a == 2) {
        detail_row = FT_PTR(FtAddress32,
            FT_PTR(FtAddress32, FT_ENVIRONMENT_DETAIL_TABLE)[next_entry]);
        endpoint_a = FT_PTR(FtTrackInteractionRoadDetail, detail_row[0]);
        endpoint_b = FT_PTR(FtTrackInteractionRoadDetail, detail_row[1]);
        next_y0 = endpoint_a->field_0a;
        next_x0 = endpoint_a->field_02;
        next_x1 = endpoint_b->field_0e;
        next_y1 = endpoint_b->field_16;
    }

    /* 0041381B: sums of corresponding endpoint distances, not segment lengths. */
    car = (FtSimCar *)(void *)(FT_BYTE_PTR(g_car_state_base) + car_offset);
    ny0 = (double)next_y0 - car->position_z;
    nx0 = (double)next_x0 - car->position_x;
    dy0 = (double)current_y0 - car->position_z;
    ny1 = (double)next_y1 - car->position_z;
    dx0 = (double)current_x0 - car->position_x;
    nx1 = (double)next_x1 - car->position_x;
    dy1 = (double)current_y1 - car->position_z;
    dx1 = (double)current_x1 - car->position_x;
    distance_0 = sqrt(ny0 * ny0 + nx0 * nx0);
    distance_0 = sqrt(dy0 * dy0 + dx0 * dx0) + distance_0;
    distance_1 = sqrt(ny1 * ny1 + nx1 * nx1);
    ratio = distance_0 / (sqrt(dy1 * dy1 + dx1 * dx1) + distance_1);
    if (ratio < 1.0) {
        ratio = -1.0 / ratio;
    }
    work_offset = ((input_index << 5) - input_index) << 2;
    FT_DOUBLE_AT_BASE(g_FtWorkAllocationByOffset5C2DE8, work_offset + 0x58) = ratio;

    heading_delta = samples[0]->field_2e - road_detail->field_2e;
    if (heading_delta < -FT_PI) {
        heading_delta += FT_TWO_PI;
    }
    if (heading_delta > FT_PI) {
        heading_delta -= FT_TWO_PI;
    }

    /* 004139BD: after an accepted crossing, candidate is decremented while
     * the midpoint still belongs to the previously tested sample. */
    car = (FtSimCar *)(void *)(FT_BYTE_PTR(g_car_state_base) + car_offset);
    /* Reload after the work-state store: original 00413987 also reloads the owner. */
    /* 00413987: the original walks the four current contact slots but never
     * uses the result; MSVC 4.2 keeps only the empty counted loop. */
    next_entry = 0;
    for (sample_index = 0; sample_index < 4; sample_index++) {
        if (car->wheel_surface_codes[sample_index] != 0) {
            next_entry++;
        }
    }
    crossing_sign = 0;
    for (candidate = 5; candidate > 0; candidate--) {
        endpoint_a = samples[candidate];
        current_x0 = endpoint_a->field_02;
        midpoint_x = (double)(current_x0 + (endpoint_a->field_0e - current_x0) / 2);
        current_y0 = endpoint_a->field_0a;
        midpoint_y = (double)(current_y0 + (endpoint_a->field_16 - current_y0) / 2);
        bearing = atan2(midpoint_y - car->position_z, midpoint_x - car->position_x);

        for (sample_index = 0; sample_index <= candidate; sample_index++) {
            angle_a = atan2(midpoint_y - samples[sample_index]->field_1e,
                midpoint_x - samples[sample_index]->field_1a) - bearing;
            angle_b = atan2(midpoint_y - samples[sample_index]->field_26,
                midpoint_x - samples[sample_index]->field_22) - bearing;
            if (angle_a < -FT_PI) {
                angle_a += FT_TWO_PI;
            }
            if (angle_a > FT_PI) {
                angle_a -= FT_TWO_PI;
            }
            if (angle_b < -FT_PI) {
                angle_b += FT_TWO_PI;
            }
            if (angle_b > FT_PI) {
                angle_b -= FT_TWO_PI;
            }
            if (angle_a * angle_b >= 0.0) {
                goto crossing_found;
            }
        }
        break;

crossing_found:
        crossing_sign = -1;
        if (angle_a >= 0.0) {
            crossing_sign = 1;
        }
    }

    selected_delta = g_track_interaction_configuration[candidate];
    target_entry = direction_index + selected_delta;
    if (g_sim_track_segment_count <= target_entry) {
        target_entry -= g_sim_track_segment_count;
    }
    weight = (8.0 - g_car_motion_slot_weights[
        road_detail->field_01]) * 0.125;
    if (weight < 0.0) {
        weight = 0.0;
    }

    curve_factor = 0.0;
    segment_count = candidate + 1;
    if (segment_count > 5) {
        segment_count = 5;
    }
    if (segment_count > 0) {
        segment_scale = (FT_DOUBLE_AT_BASE(g_FtWorkAllocationByOffset5C2DE8, work_offset + 0x38) * 0.4 + 0.6) /
            (double)segment_count;
        for (sample_index = 0; sample_index < segment_count; sample_index++) {
            heading_step = fabs((double)samples[sample_index]->field_2e -
                samples[sample_index + 1]->field_2e);
            if (heading_step > FT_PI) {
                heading_step = fabs(heading_step - FT_TWO_PI);
            }
            curve_factor += ((heading_step * heading_step) * segment_scale) * 1.6;
        }
    }
    curve_factor = (weight + 0.8) * curve_factor + 1.0;

    /* 00413C45: the divisor is evaluated before the selected height. */
    environment = FT_PTR(FtTrackInteractionEnvironmentEntry,
        FT_ENVIRONMENT_TABLE[target_entry]);
    if (FT_PTR(FtAddress32, environment)[selected_side] == 0) {
        height_factor = (double)(FT_PTR(FtTrackInteractionRoadDetail, FT_PTR(FtAddress32,
                FT_PTR(FtAddress32, FT_ENVIRONMENT_DETAIL_TABLE)[direction_index])[selected_side])->field_06 -
            FT_PTR(FtTrackInteractionRoadDetail, FT_PTR(FtAddress32,
                FT_PTR(FtAddress32, FT_ENVIRONMENT_DETAIL_TABLE)[target_entry])[0])->field_06) /
            ((double)selected_delta * 40.0);
    } else {
        height_factor = (double)(FT_PTR(FtTrackInteractionRoadDetail, FT_PTR(FtAddress32,
                FT_PTR(FtAddress32, FT_ENVIRONMENT_DETAIL_TABLE)[direction_index])[selected_side])->field_06 -
            FT_PTR(FtTrackInteractionRoadDetail, FT_PTR(FtAddress32,
                FT_PTR(FtAddress32, FT_ENVIRONMENT_DETAIL_TABLE)[target_entry])[selected_side])->field_06) /
            ((double)selected_delta * 40.0);
    }
    height_factor = height_factor * (FT_DOUBLE_AT_BASE(g_FtWorkAllocationByOffset5C2DE8, work_offset + 0x40));
    height_factor *= 1.1;
    height_factor = 1.0 + height_factor;
    if (height_factor < 1.0) {
        height_factor = 1.0;
    }
    if (height_factor > 1.0) {
        height_factor = sqrt(height_factor);
    }

    /* Original ESP+48 changes from road weight to curve_factor - 1 here. */
    weight = curve_factor - 1.0;
    control_work = (FtTrackInteractionWorkRecord *)(void *)(FT_BYTE_PTR(g_FtWorkAllocationByOffset5C2DE8) + work_offset);
    base_control = ((1.0 + control_work->field_00) * 0.5 + 0.3) *
        height_factor;
    base_control /= control_work->field_10 / (double)(candidate * 3 + 6) * 6.0 +
        1.0;
    base_control /= weight * 0.4 + 1.0;
    target_value = control_work->field_18 * 60.0 + 120.0;
    control_value = target_value - FT_DOUBLE_AT_BASE(car, 0x118);
    if (control_value < 0.0) {
        control_value = 0.0;
    }
    /* 00413DAF: control_value / target_value is formed before the field product. */
    control_scale = control_work->field_18 * (control_value / target_value) * 1.5 +
        1.0;
    control_value = (base_control * control_scale + (control_scale - 1.0) *
        0.25) * 100.0;
    if (control_value > 100.0) {
        control_value = 100.0;
    }

    /* 00413E03: eight independent overrides, so the last matching pair wins.
     * This is an address view of the existing owner, not new table storage. */
    table_index = *(short *)(void *)(((uint8_t *)&g_track_geometry_table_by_track[0]) +
        g_app_selected_track_index * 2);
    selected_direction = signed_direction & 0xFFFFFFFE;
    special_value = -1.0;
    /* The row start stays in each displacement: index the table directly. */
    if (g_sim_opponent_speed_limits[table_index][0].segment_index == selected_direction) special_value = g_sim_opponent_speed_limits[table_index][0].speed_limit_kmh;
    if (g_sim_opponent_speed_limits[table_index][1].segment_index == selected_direction) special_value = g_sim_opponent_speed_limits[table_index][1].speed_limit_kmh;
    if (g_sim_opponent_speed_limits[table_index][2].segment_index == selected_direction) special_value = g_sim_opponent_speed_limits[table_index][2].speed_limit_kmh;
    if (g_sim_opponent_speed_limits[table_index][3].segment_index == selected_direction) special_value = g_sim_opponent_speed_limits[table_index][3].speed_limit_kmh;
    if (g_sim_opponent_speed_limits[table_index][4].segment_index == selected_direction) special_value = g_sim_opponent_speed_limits[table_index][4].speed_limit_kmh;
    if (g_sim_opponent_speed_limits[table_index][5].segment_index == selected_direction) special_value = g_sim_opponent_speed_limits[table_index][5].speed_limit_kmh;
    if (g_sim_opponent_speed_limits[table_index][6].segment_index == selected_direction) special_value = g_sim_opponent_speed_limits[table_index][6].speed_limit_kmh;
    if (g_sim_opponent_speed_limits[table_index][7].segment_index == selected_direction) special_value = g_sim_opponent_speed_limits[table_index][7].speed_limit_kmh;

    brake = 0;
    if (special_value != -1.0 && special_value != 500.0) {
        if (special_value * (1.0 / 3.6) <
                FT_DOUBLE_AT_BASE(g_car_motion_base, input_index * 464 + 0x98)) {
            brake = (long)((FT_DOUBLE_AT_BASE(car, 0x118) -
                special_value) * 0.5);
        }
        if (50 < brake) brake = 50;
        if (0 > brake) brake = 0;
    }
    special_gate = 0;
    if (special_value == 500.0) {
        control_value = 100.0;
        if (FT_TRACK_INTERACTION_MODE < 1) {
            special_gate = 1;
        }
    }
    scaled_control = control_value * 1.5;
    if (scaled_control > 100.0) {
        scaled_control = 100.0;
    }

    /* 00414014: keep the two different angle-normalization orders. */
    bearing = atan2(midpoint_y - car->position_z, midpoint_x - car->position_x);
    angle_a = FT_DOUBLE_AT_BASE(car, 0x100) -
        FT_DOUBLE_AT_BASE(car, 0xF8);
    if (angle_a < -FT_PI) angle_a += FT_TWO_PI;
    if (angle_a > FT_PI) angle_a -= FT_TWO_PI;
    interpolated_heading = angle_a * 0.15 +
        FT_DOUBLE_AT_BASE(car, 0xF8);
    if (interpolated_heading < -FT_PI) interpolated_heading += FT_TWO_PI;
    if (interpolated_heading > FT_PI) interpolated_heading -= FT_TWO_PI;
    angle_a = fabs(FT_DOUBLE_AT_BASE(car, 0xF8) -
        FT_DOUBLE_AT_BASE(car, 0x100));
    if (angle_a > FT_PI) angle_a = -(angle_a - FT_TWO_PI);
    if (angle_a > FT_QUARTER_PI) {
        interpolated_heading = FT_DOUBLE_AT_BASE(car, 0xF8);
    }
    bearing = bearing - (interpolated_heading);
    if (bearing > FT_PI) bearing -= FT_TWO_PI;
    if (bearing < -FT_PI) bearing += FT_TWO_PI;
    road_delta = (double)road_detail->field_2e - interpolated_heading;
    if (road_delta < -FT_PI) road_delta += FT_TWO_PI;
    if (road_delta > FT_PI) road_delta -= FT_TWO_PI;

    output = (weight * 0.25 + 1.0) * bearing * 75.0;
    participant = &FT_PARTICIPANTS[input_index];
    if (participant->vehicle_model == 5 || participant->vehicle_model == 8) {
        output *= 1.2;
    }
    if (1 == FT_TRACK_INTERACTION_MODE) output *= 0.9;
    if (FT_TRACK_INTERACTION_MODE == 2) output *= 0.8;
    if (FT_TRACK_INTERACTION_MODE == 3) output *= 0.75;
    if (output > 100.0) {
        output = 100.0;
    } else if (output < -100.0) {
        output = -100.0;
    }

    /* 0041427A: nearest other car, using the live active-count bound. */
    nearest_distance = 100000.0;
    nearest_index = -1;
    for (sample_index = 0; sample_index < g_sim_active_car_count; sample_index++) {
        if (sample_index != input_index) {
            dy0 = car->position_z - FT_TRACK_CARS[sample_index].position_z;
            dx0 = car->position_x - FT_TRACK_CARS[sample_index].position_x;
            distance_0 = sqrt(dy0 * dy0 + dx0 * dx0);
            if (distance_0 < nearest_distance) {
                nearest_index = sample_index;
                nearest_distance = distance_0;
            }
        }
    }
    if (nearest_index != -1) {
        angle_a = atan2(
            FT_DOUBLE_AT_BASE(g_car_state_base, nearest_index * FT_TRACK_INTERACTION_CAR_STRIDE + 0x50) -
                FT_DOUBLE_AT_BASE(car, 0x70),
            FT_DOUBLE_AT_BASE(g_car_state_base, nearest_index * FT_TRACK_INTERACTION_CAR_STRIDE + 0x48) -
                FT_DOUBLE_AT_BASE(car, 0x68));
        angle_a = angle_a - interpolated_heading + FT_HALF_PI;
        while (angle_a < -FT_PI) angle_a += FT_TWO_PI;
        while (angle_a > FT_PI) angle_a -= FT_TWO_PI;
        if (angle_a > (FT_HALF_PI - 0.3) && angle_a < (FT_HALF_PI + 0.3)) {
            avoidance_range = control_work->field_28 * 800.0;
            if (avoidance_range > nearest_distance) {
                angle_a -= FT_HALF_PI;
                if (angle_a < -FT_PI) angle_a += FT_TWO_PI;
                if (angle_a < 0.0) {
                    angle_a = angle_a * (-3.0) - FT_HALF_PI;
                } else {
                    angle_a = angle_a * (-3.0) + FT_HALF_PI;
                }
                avoidance_value = (avoidance_range - nearest_distance) *
                    (angle_a * (-40.0)) / avoidance_range;
                if (avoidance_value > 100.0) {
                    avoidance_value = 100.0;
                } else if (avoidance_value < -100.0) {
                    avoidance_value = -100.0;
                }
                /* 0041449B: both tests read the nearest record through one address. */
                if ((FT_TRACK_WORK[nearest_index].field_58 < -1.9 &&
                        avoidance_value < 0.0) ||
                    (FT_TRACK_WORK[nearest_index].field_58 > 1.9 &&
                        avoidance_value > 0.0)) {
                    avoidance_value = -avoidance_value;
                }
                output = (avoidance_value - output) / curve_factor + output;
            }
        }
    }

    /* 004144ED: the two sign corrections are separate repeated blocks. */
    if (crossing_sign == -1 && candidate > 2 && curve_factor < 2.0 &&
        fabs(heading_delta) < 0.3) {
        avoidance_value = weight * 50.0;
        if (avoidance_value > 50.0) avoidance_value = 50.0;
        if (control_work->field_58 < 0.0) {
            correction_divisor = 2.5;
        } else {
            correction_divisor = control_work->field_58 * 2.5;
        }
        output = (avoidance_value - output) / correction_divisor + output;
    } else if (crossing_sign == 1 && candidate > 2 && curve_factor < 2.0 &&
        fabs(heading_delta) < 0.3) {
        avoidance_value = weight * (-50.0);
        if (avoidance_value < -50.0) avoidance_value = -50.0;
        if (control_work->field_58 > 0.0) {
            correction_divisor = 2.5;
        } else {
            correction_divisor = control_work->field_58 * (-2.5);
        }
        output = (avoidance_value - output) / correction_divisor + output;
    }
    if (FT_LONG_AT_BASE(g_car_state_base, car_offset + 0x558) != 0 &&
        (double)FT_LONG_AT_BASE(g_car_state_base, car_offset + 0x558) <
            (double)FT_TRACK_INTERACTION_MODE * (-9.0) + 32.4) {
        output = -output;
    }
    control_work->output_74 = output;

    /* 0041467C: the stuck timer advances directly from one combined test.
     * Reload the work owner at each access, as in the original. */
#define FT_CURRENT_WORK \
    ((FtTrackInteractionWorkRecord *)(FT_BYTE_PTR(g_FtWorkAllocationByOffset5C2DE8) + work_offset))
    if (fabs(road_delta) > 1.4 ||
        (FT_DOUBLE_AT_BASE(g_car_motion_base, input_index * 464 + 0x98) < (25.0 / 3.6) &&
            car->is_airborne == 0) ||
        ((double)FT_CURRENT_WORK->field_60 > 43.199999999999996 &&
            ((g_app_selected_track_index == 1 && direction_index > 84 &&
                direction_index < 95 && FT_CURRENT_WORK->field_58 < 0.0) ||
            (g_app_selected_track_index == 4 && signed_direction > 61 &&
                signed_direction < 65) ||
            (g_app_selected_track_index == 5 && direction_index >= 146 &&
                148 >= direction_index)))) {
        FT_CURRENT_WORK->field_60 += g_sim_active_car_count;
    } else {
        FT_CURRENT_WORK->field_60 = 0;
    }
    if ((double)FT_CURRENT_WORK->field_60 >= 151.2) FT_CURRENT_WORK->field_60 = 0;
    timer_value = (double)FT_CURRENT_WORK->field_60;
    if (timer_value > 43.199999999999996 && timer_value < 97.19999999999999) {
        if (timer_value < 53.99999999999999) {
            FT_CURRENT_WORK->output_74 = 0.0;
        } else {
            if (FT_CURRENT_WORK->output_74 < 0.0 && FT_CURRENT_WORK->output_74 > -70.0) {
                FT_CURRENT_WORK->output_74 = -70.0;
            } else if (FT_CURRENT_WORK->output_74 >= 0.0 && FT_CURRENT_WORK->output_74 < 70.0) {
                FT_CURRENT_WORK->output_74 = 70.0;
            }
            if (g_app_selected_track_index == 1 && direction_index > 84 &&
                direction_index < 95 && FT_CURRENT_WORK->field_58 < 0.0) {
                FT_CURRENT_WORK->output_74 = -100.0;
            } else if (g_app_selected_track_index == 4 && signed_direction > 61 && signed_direction < 65) {
                FT_CURRENT_WORK->output_74 = -100.0;
            } else if (g_app_selected_track_index == 5 && direction_index >= 146 && direction_index <= 148) {
                FT_CURRENT_WORK->output_74 = -100.0;
            }
        }
        /* Every command path calls directly; MSVC merges the call tails. */
        ft_sim_update_active_car_simulation(0, (long)scaled_control,
            (long)-FT_CURRENT_WORK->output_74, 0);
    } else {
        if (timer_value > 97.19999999999999 && timer_value < 107.99999999999999) {
            FT_CURRENT_WORK->output_74 = 0.0;
        }
        if (car->is_airborne != 0) FT_CURRENT_WORK->output_74 = 0.0;
        if (car->turbo_charge == 100.0 && car->is_airborne == 0 && brake == 0 &&
            ((FT_CURRENT_WORK->field_20 * 0.13 + 1.07 > curve_factor &&
                selected_delta > 3 && fabs(FT_CURRENT_WORK->output_74) <
                    FT_CURRENT_WORK->field_20 * 5.0 + 3.0) || special_gate) &&
            !(g_app_selected_track_index == 4 && direction_index > 40 && direction_index < 54) &&
            !(g_app_selected_track_index == 0 &&
                ((signed_direction < -156 && signed_direction > -162) ||
                (signed_direction < 102 && 90 < signed_direction)))) {
            ft_sim_update_active_car_simulation((long)control_value, 0,
                (long)FT_CURRENT_WORK->output_74, 1);
        } else if (brake == 0) {
            ft_sim_update_active_car_simulation((long)control_value, 0,
                (long)FT_CURRENT_WORK->output_74, 0);
        } else {
            ft_sim_update_active_car_simulation(0, brake, (long)FT_CURRENT_WORK->output_74, 0);
        }
    }
#undef FT_CURRENT_WORK
    FT_LONG_AT_BASE(g_FtWorkAllocationByOffset5C2DE8, work_offset + 0x54) = (long)control_value;
    FT_LONG_AT_BASE(g_FtWorkAllocationByOffset5C2DE8, work_offset + 0x68) = direction_index;
}
#undef FT_PTR
#undef FT_PI
#undef FT_TWO_PI
#undef FT_HALF_PI
#undef FT_QUARTER_PI
#undef FT_TRACK_CARS
#undef FT_TRACK_WORK
#undef FT_BYTE_PTR
#undef FT_LONG_AT_BASE
#undef FT_SHORT_AT_BASE
#undef FT_DOUBLE_AT_BASE
#undef FT_ENVIRONMENT_TABLE
#undef FT_ENVIRONMENT_PRIMARY_INDEX
#undef FT_ENVIRONMENT_SECONDARY_INDEX
#undef FT_ENVIRONMENT_DETAIL_TABLE
#undef FT_TRACK_DIRECTIONS
#undef FT_PARTICIPANTS
#undef FT_TRACK_INTERACTION_MODE

#define FT_DEBUG_INTEGER_OVERLAY_ROW_Y g_ui_debug_integer_overlay_row_y
#define FT_MINI_FONT_HANDLE g_app_system_font_handles[6]
/* Origine : 0x00414AA0 DrawDebugIntegerLabelAndAdvanceRow. */
void ft_sim_draw_debug_integer_label_and_advance_row(
    const char *label,
    int32_t value)
{
    char formatted_value[52];

    sprintf(formatted_value, "%d", value);
    ft_render_lft_text(
        label,
        FT_MINI_FONT_HANDLE,
        220,
        FT_DEBUG_INTEGER_OVERLAY_ROW_Y);
    ft_render_lft_text(
        formatted_value,
        FT_MINI_FONT_HANDLE,
        260,
        FT_DEBUG_INTEGER_OVERLAY_ROW_Y);

    FT_DEBUG_INTEGER_OVERLAY_ROW_Y += 8;
    if (FT_DEBUG_INTEGER_OVERLAY_ROW_Y > 190) {
        FT_DEBUG_INTEGER_OVERLAY_ROW_Y = 0;
    }
}
/* Origine : 0x00414B20 DrawDebugFloatLabelAndAdvanceRow. */
void ft_sim_draw_debug_float_label_and_advance_row(
    const char *label,
    double value)
{
    char formatted_value[52];

    sprintf(formatted_value, "%f", value);
    ft_render_lft_text(
        label,
        FT_MINI_FONT_HANDLE,
        220,
        FT_DEBUG_INTEGER_OVERLAY_ROW_Y);
    ft_render_lft_text(
        formatted_value,
        FT_MINI_FONT_HANDLE,
        260,
        FT_DEBUG_INTEGER_OVERLAY_ROW_Y);

    FT_DEBUG_INTEGER_OVERLAY_ROW_Y += 8;
    if (FT_DEBUG_INTEGER_OVERLAY_ROW_Y > 190) {
        FT_DEBUG_INTEGER_OVERLAY_ROW_Y = 0;
    }
}
#undef FT_DECIMAL_INTEGER_FORMAT
#undef FT_FLOAT_FORMAT
#undef FT_DEBUG_INTEGER_OVERLAY_ROW_Y
#undef FT_MINI_FONT_HANDLE

