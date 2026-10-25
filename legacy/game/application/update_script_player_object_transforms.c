/* Original source file proven by its compiler constant pool (MSVC 4.2 keeps one
 * copy of a constant per object): pool 0x00479328-0x00479337 (0.0, 1.0);
 * 0.0 is also at 0x00479300 and 0x00479340, in the neighbouring files. */
#include "application/update_script_player_object_transforms.h"

/* Origine : 0x00492198 g_FtCanadaTextureFileNames. */
/* Eight texture paths of 50 characters. */
char g_app_canada_texture_file_names[8 * 50] =
    "baltazar\\data\\TEXTURES\\CANADA.TEX"
    "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "baltazar\\data\\TEXTURES\\CARS.TEX"
    "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "baltazar\\data\\TEXTURES\\DIVSPR.TEX"
    "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "baltazar\\data\\TEXTURES\\LIGHT.TEX"
    "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "baltazar\\data\\TEXTURES\\SMOKE.TEX"
    "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "baltazar\\data\\TEXTURES\\DARKSMOK.TEX"
    "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "baltazar\\data\\TEXTURES\\BOOM.TEX"
    "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "baltazar\\data\\TEXTURES\\EXSMOKE.TEX"
    "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0";
/* Origine : 0x00492328 g_FtCanadaShadowFileName. */
char g_app_canada_shadow_file_name[25] = "levels\\canada\\canada.SHD";
// GLOBAL: FUNWIN 0x00492348
uint8_t g_FtObservedInitializedBlock_00492348[88] = {
    205, 204, 204, 204, 204, 204, 244, 63, 0, 0, 0, 0, 0, 0, 240, 63,
    205, 204, 204, 204, 204, 204, 244, 63, 154, 153, 153, 153, 153, 153, 241, 63,
    154, 153, 153, 153, 153, 153, 241, 63, 51, 51, 51, 51, 51, 51, 243, 63,
    41, 92, 143, 194, 245, 40, 240, 63, 51, 51, 51, 51, 51, 51, 243, 63,
    0, 0, 0, 0, 0, 0, 248, 63, 0, 0, 0, 0, 0, 0, 240, 63,
    51, 51, 51, 51, 51, 51, 247, 63
};
// GLOBAL: FUNWIN 0x004923A0
uint8_t g_FtObservedAbsoluteData_004923A0[8] = { 205, 204, 204, 204, 204, 204, 244, 63 };
/* Origine : 0x004923A8 g_FtVehicleInitialMotionValues. */
int32_t g_app_vehicle_initial_motion_values[12] = {
    500, 570, 750, 570, 600, 1000, 1000, 500, 1000, 600, 500, 900
};
// GLOBAL: FUNWIN 0x004923D8
int32_t g_FtVehicleEffectMotionCoefficients[11] = {
    110, 250, 125, 280, 220, 210, 370, 200, 190, 375, 380
};
// GLOBAL: FUNWIN 0x00492404
long g_FtObservedAbsoluteData_00492404 = 145;
/* Origine : 0x00492408 g_FtDriveResponseThresholds. */
double g_app_drive_response_thresholds[11] = {
    20.0, 40.0, 40.0, 40.0, 40.0, 130.0,
    40.0, 40.0, 130.0, 40.0, 40.0
};
/* Origine : 0x00492460 g_FtDriveResponseModeOneThreshold. */
double g_app_drive_response_mode_one_threshold = 40.0;
/* Origine : 0x00492468 g_FtDriveResponseDivisors. */
double g_app_drive_response_divisors[11] = {
    90.0, 90.0, 90.0, 80.0, 80.0, 205.0,
    90.0, 80.0, 205.0, 80.0, 80.0
};
/* Origine : 0x004924C0 g_FtDriveResponseModeOneDivisor. */
double g_app_drive_response_mode_one_divisor = 90.0;
/* Origine : 0x004924C8 g_FtDriveResponseStepCounts. */
long g_app_drive_response_step_counts[11] = {
    14, 6, 16, 11, 9, 7, 10, 8, 9, 5, 5
};
// GLOBAL: FUNWIN 0x004924F8
uint8_t g_FtObservedInitializedBlock_004924F8[1152] = {
    154, 153, 153, 153, 153, 153, 225, 63, 154, 153, 153, 153, 153, 153, 217, 63,
    51, 51, 51, 51, 51, 51, 227, 63, 154, 153, 153, 153, 153, 153, 217, 63,
    205, 204, 204, 204, 204, 204, 220, 63, 154, 153, 153, 153, 153, 153, 217, 63,
    154, 153, 153, 153, 153, 153, 217, 63, 0, 0, 0, 0, 0, 0, 224, 63,
    154, 153, 153, 153, 153, 153, 225, 63, 154, 153, 153, 153, 153, 153, 217, 63,
    154, 153, 153, 153, 153, 153, 217, 63, 154, 153, 153, 153, 153, 153, 217, 63,
    0, 0, 0, 0, 30, 0, 0, 0, 30, 0, 0, 0, 30, 0, 0, 0,
    60, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 206, 255, 255, 255,
    0, 0, 0, 0, 30, 0, 0, 0, 50, 0, 0, 0, 60, 0, 0, 0,
    90, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 206, 255, 255, 255,
    0, 0, 0, 0, 15, 0, 0, 0, 80, 0, 0, 0, 50, 0, 0, 0,
    131, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 222, 255, 255, 255,
    0, 0, 0, 0, 30, 0, 0, 0, 30, 0, 0, 0, 30, 0, 0, 0,
    60, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 206, 255, 255, 255,
    0, 0, 0, 0, 20, 0, 0, 0, 50, 0, 0, 0, 45, 0, 0, 0,
    100, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 206, 255, 255, 255,
    0, 0, 0, 0, 5, 0, 0, 0, 90, 0, 0, 0, 50, 0, 0, 0,
    135, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 226, 255, 255, 255,
    0, 0, 0, 0, 30, 0, 0, 0, 30, 0, 0, 0, 30, 0, 0, 0,
    60, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 206, 255, 255, 255,
    0, 0, 0, 0, 35, 0, 0, 0, 50, 0, 0, 0, 50, 0, 0, 0,
    85, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 206, 255, 255, 255,
    0, 0, 0, 0, 20, 0, 0, 0, 80, 0, 0, 0, 40, 0, 0, 0,
    122, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 226, 255, 255, 255,
    0, 0, 0, 0, 30, 0, 0, 0, 30, 0, 0, 0, 30, 0, 0, 0,
    60, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 206, 255, 255, 255,
    0, 0, 0, 0, 15, 0, 0, 0, 60, 0, 0, 0, 50, 0, 0, 0,
    105, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 206, 255, 255, 255,
    0, 0, 0, 0, 5, 0, 0, 0, 100, 0, 0, 0, 50, 0, 0, 0,
    130, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 216, 255, 255, 255,
    0, 0, 0, 0, 30, 0, 0, 0, 30, 0, 0, 0, 30, 0, 0, 0,
    60, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 206, 255, 255, 255,
    0, 0, 0, 0, 25, 0, 0, 0, 50, 0, 0, 0, 50, 0, 0, 0,
    95, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 206, 255, 255, 255,
    0, 0, 0, 0, 5, 0, 0, 0, 90, 0, 0, 0, 50, 0, 0, 0,
    131, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 219, 255, 255, 255,
    0, 0, 0, 0, 30, 0, 0, 0, 30, 0, 0, 0, 30, 0, 0, 0,
    60, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 206, 255, 255, 255,
    0, 0, 0, 0, 95, 0, 0, 0, 50, 0, 0, 0, 80, 0, 0, 0,
    90, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 206, 255, 255, 255,
    0, 0, 0, 0, 60, 0, 0, 0, 90, 0, 0, 0, 60, 0, 0, 0,
    129, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 221, 255, 255, 255,
    0, 0, 0, 0, 30, 0, 0, 0, 30, 0, 0, 0, 30, 0, 0, 0,
    60, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 206, 255, 255, 255,
    0, 0, 0, 0, 80, 0, 0, 0, 60, 0, 0, 0, 60, 0, 0, 0,
    100, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 206, 255, 255, 255,
    0, 0, 0, 0, 30, 0, 0, 0, 90, 0, 0, 0, 60, 0, 0, 0,
    136, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 221, 255, 255, 255,
    0, 0, 0, 0, 30, 0, 0, 0, 30, 0, 0, 0, 30, 0, 0, 0,
    60, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 206, 255, 255, 255,
    0, 0, 0, 0, 20, 0, 0, 0, 60, 0, 0, 0, 40, 0, 0, 0,
    100, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 206, 255, 255, 255,
    0, 0, 0, 0, 10, 0, 0, 0, 100, 0, 0, 0, 50, 0, 0, 0,
    126, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 221, 255, 255, 255,
    0, 0, 0, 0, 30, 0, 0, 0, 30, 0, 0, 0, 30, 0, 0, 0,
    60, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 206, 255, 255, 255,
    0, 0, 0, 0, 110, 0, 0, 0, 50, 0, 0, 0, 85, 0, 0, 0,
    95, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 206, 255, 255, 255,
    0, 0, 0, 0, 60, 0, 0, 0, 80, 0, 0, 0, 50, 0, 0, 0,
    124, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 216, 255, 255, 255,
    0, 0, 0, 0, 10, 0, 0, 0, 30, 0, 0, 0, 20, 0, 0, 0,
    50, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 206, 255, 255, 255,
    0, 0, 0, 0, 30, 0, 0, 0, 50, 0, 0, 0, 50, 0, 0, 0,
    105, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 206, 255, 255, 255,
    0, 0, 0, 0, 5, 0, 0, 0, 90, 0, 0, 0, 50, 0, 0, 0,
    137, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 226, 255, 255, 255,
    0, 0, 0, 0, 10, 0, 0, 0, 30, 0, 0, 0, 20, 0, 0, 0,
    50, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 206, 255, 255, 255,
    0, 0, 0, 0, 60, 0, 0, 0, 70, 0, 0, 0, 80, 0, 0, 0,
    110, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 206, 255, 255, 255,
    0, 0, 0, 0, 50, 0, 0, 0, 90, 0, 0, 0, 90, 0, 0, 0,
    140, 0, 0, 0, 0, 0, 0, 0, 199, 0, 0, 0, 231, 255, 255, 255
};
// GLOBAL: FUNWIN 0x00492978
char g_FtObservedAbsoluteData_00492978[128] =
    "\000\000\000\000"
    "\036\000\000\000"
    "\036\000\000\000"
    "\036\000\000\000"
    "<\000\000\000\000\000\000\000"
    "\307\000\000\000"
    "\316\377\377\377\000\000\000\000"
    "F\000\000\000"
    "<\000\000\000"
    "2\000\000\000"
    "d\000\000\000\000\000\000\000"
    "\307\000\000\000"
    "\316\377\377\377\000\000\000\000"
    "\036\000\000\000"
    "Z\000\000\000"
    "<\000\000\000"
    "\207\000\000\000\000\000\000\000"
    "\307\000\000\000"
    "\330\377\377\377\000\000\000\000\000\000"
    "\360?ffffff\362?\315\314\314\314\314\314\364?\315\314\314\314\314\314\364?";
// GLOBAL: FUNWIN 0x004929F8
uint8_t g_FtObservedInitializedBlock_004929F8[232] = {
    0, 0, 0, 0, 0, 0, 240, 63, 102, 102, 102, 102, 102, 102, 242, 63,
    205, 204, 204, 204, 204, 204, 244, 63, 205, 204, 204, 204, 204, 204, 244, 63,
    10, 0, 0, 0, 7, 0, 0, 0, 5, 0, 0, 0, 3, 0, 0, 0,
    2, 0, 0, 0, 1, 0, 0, 0, 3, 0, 0, 0, 7, 0, 0, 0,
    12, 0, 0, 0, 18, 0, 0, 0, 25, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 5, 0, 0, 0, 11, 0, 0, 0, 18, 0, 0, 0,
    26, 0, 0, 0, 35, 0, 0, 0, 43, 0, 0, 0, 0, 0, 0, 0,
    7, 0, 0, 0, 16, 0, 0, 0, 24, 0, 0, 0, 32, 0, 0, 0,
    41, 0, 0, 0, 50, 0, 0, 0, 59, 0, 0, 0, 10, 0, 0, 0,
    20, 0, 0, 0, 30, 0, 0, 0, 40, 0, 0, 0, 50, 0, 0, 0,
    60, 0, 0, 0, 70, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0,
    1, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0,
    3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0,
    1, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0,
    3, 0, 0, 0, 0, 0, 0, 0
};
/* Origine : 0x00492AE0 g_FtScriptPlayerArenaName. */
char g_script_player_arena_name[14] = "Script Player";
// GLOBAL: FUNWIN 0x004C4B50
uint8_t g_FtObservedAbsoluteData_004C4B50[64];

// GLOBAL: FUNWIN 0x004C4B90
uint8_t g_FtObservedAbsoluteData_004C4B90[64];

/* Origine : 0x0040EF90 UpdateScriptPlayerObjectTransforms. */
/*
 * Finds crossing points between the planar command outlines of two packed
 * script-player transform records, stores the averaged contact span into both
 * records, runs the transform blend, then refreshes the planar point cache.
 *
 * Parameters:
 *   first_record: first packed transform record updated in place.
 *   second_record: second packed transform record updated in place.
 * Returns: 1 when at least one valid contact span was applied; otherwise 0.
 */
long ft_app_update_script_player_object_transforms(
    unsigned char *first_record,
    unsigned char *second_record)
{
    unsigned char *first_points;
    double current_relative_x;
    const long *outer_indices;
    const long *inner_indices;
    double dx;
    double dz;
    double first_x0;
    double radius_sum;
    double first_z0;
    double first_z1;
    double first_x1;
    double second_x0;
    double second_x1;
    double first_segment_x;
    double second_segment_z;
    double second_z1;
    double first_segment_z;
    double second_z0;
    double end_relative_z;
    double current_relative_z;
    long outer;
    int inner;
    unsigned char *second_points;
    double end_relative_x;
    double product_a;
    double product_b;
    double contact_z;
    double average_x;
    double contact_x;
    long contact_offset;
    double average_z;
    long second_gate;
    double contact_angle;
    double denominator;
    double distance;
    int first_gate;
    double far_distance;
    double second_segment_x;
    long contact_count;
    long far_a;
    int far_b;

    first_points = first_record + 312;
    second_points = second_record + 312;

    FT_DWORD_AT(first_record, 440) = 0;
    FT_DWORD_AT(first_record, 444) = 0;
    FT_DWORD_AT(second_record, 440) = 0;
    FT_DWORD_AT(second_record, 444) = 0;
    FT_DWORD_AT(first_record, 448) = 0;
    FT_DWORD_AT(first_record, 456) = 0;
    FT_DWORD_AT(first_record, 452) = 0;
    FT_DWORD_AT(first_record, 460) = 0;
    FT_DWORD_AT(second_record, 448) = 0;
    FT_DWORD_AT(second_record, 456) = 0;
    FT_DWORD_AT(second_record, 452) = 0;
    FT_DWORD_AT(second_record, 460) = 0;

    dx = FT_DOUBLE_AT(first_record, 104) - FT_DOUBLE_AT(second_record, 104);
    dz = FT_DOUBLE_AT(first_record, 112) - FT_DOUBLE_AT(second_record, 112);
    /* Squared distance first, then the squared radius stored before FCOMP. */
    dx = dx * dx + dz * dz;
    radius_sum = FT_DOUBLE_AT(second_record, 304) + FT_DOUBLE_AT(first_record, 304);
    radius_sum *= radius_sum;
    if (!(radius_sum >= dx)) {
        return 0;
    }

    contact_count = 0;
    outer_indices = FT_SEGMENT_INDEX_TABLE;
    do {
        long outer_end;
        long outer_start;

        outer_start = outer_indices[0];
        first_x0 = FT_DOUBLE_AT(first_points, outer_start * 16);
        first_z0 = FT_DOUBLE_AT(first_points, outer_start * 16 + 8);
        outer_end = outer_indices[1];
        first_x1 = FT_DOUBLE_AT(first_points, 16 * outer_end);
        first_z1 = FT_DOUBLE_AT(first_points, outer_end * 16 + 8);
        first_segment_x = first_x0 - first_x1;
        inner_indices = FT_SEGMENT_INDEX_TABLE;
        first_segment_z = first_z0 - first_z1;
        contact_offset = contact_count * 8;
        do {
            long inner_end;
            long inner_start;

            inner_start = inner_indices[0];
            inner_end = inner_indices[1];
            second_x0 = FT_DOUBLE_AT(second_points, inner_start * 16);
            second_z0 = FT_DOUBLE_AT(second_points, inner_start * 16 + 8);
            second_x1 = FT_DOUBLE_AT(second_points, 16 * inner_end);
            second_z1 = FT_DOUBLE_AT(second_points, inner_end * 16 + 8);

            current_relative_x = first_x0 - second_x0;
            current_relative_z = first_z0 - second_z0;
            end_relative_x = first_x0 - second_x1;
            end_relative_z = first_z0 - second_z1;
            first_gate = ft_sim_compare_double_to_zero(
                current_relative_z * first_segment_x -
                current_relative_x * first_segment_z);
            second_gate = ft_sim_compare_double_to_zero(
                end_relative_z * first_segment_x -
                end_relative_x * first_segment_z);
            if (second_gate == first_gate) goto advance_second_pair;

            second_segment_x = second_x0 - second_x1;
            second_segment_z = second_z0 - second_z1;
            denominator = (second_z0 - first_z0) * second_segment_x -
                (second_x0 - first_x0) * second_segment_z;
            end_relative_z = second_z0 - first_z1;
            end_relative_x = second_x0 - first_x1;
            first_gate = ft_sim_compare_double_to_zero(denominator);
            second_gate = ft_sim_compare_double_to_zero(
                end_relative_z * second_segment_x -
                end_relative_x * second_segment_z);
            if (second_gate == first_gate) goto advance_second_pair;

            /* Intersection point of the two segments, with the segment
             * differences written out as in the textbook formula: MSVC 4.2
             * then copies them into its own temporaries like the original. */
            product_a = (second_z0 - second_z1) * (first_x0 - first_x1);
            product_b = (first_z0 - first_z1) * (second_x0 - second_x1);
            denominator = product_a - product_b;
            if (denominator == 0.0) goto advance_second_pair;
            contact_x = (current_relative_z * (first_x0 - first_x1) * (second_x0 - second_x1) -
                first_x0 * ((first_z0 - first_z1) * (second_x0 - second_x1)) + second_x0 * ((second_z0 - second_z1) * (first_x0 - first_x1))) / denominator;
            denominator = product_b - product_a;
            if (0.0 == denominator) goto advance_second_pair;
            contact_z = ((current_relative_x * (first_z0 - first_z1) * (second_z0 - second_z1) -
                first_z0 * ((second_z0 - second_z1) * (first_x0 - first_x1))) + second_z0 * ((first_z0 - first_z1) * (second_x0 - second_x1))) / denominator;
            if (contact_offset >= 64) return 0;
            FT_DOUBLE_AT(g_FtObservedAbsoluteData_004C4B90, contact_offset) = contact_x;
            FT_DOUBLE_AT(g_FtObservedAbsoluteData_004C4B50, contact_offset) = contact_z;
            contact_offset += 8;
            ++contact_count;

advance_second_pair:
            inner_indices += 2;
        } while (inner_indices < FT_SEGMENT_INDEX_TABLE + 8);
        outer_indices += 2;
    } while (outer_indices < FT_SEGMENT_INDEX_TABLE + 8);

    if (contact_count < 1) {
        return 0;
    }

    contact_z = 0.0;
    contact_x = 0.0;
    for (outer = 0; outer < contact_count; outer++) {
        contact_x += FT_INTERSECTION_X(outer);
        contact_z += FT_INTERSECTION_Z(outer);
    }
    average_x = contact_x / (double)contact_count;
    average_z = contact_z / (double)contact_count;

    /* Original writes pair indices only when the strict maximum increases. */
    far_distance = 0.0;
    for (outer = 0; outer <= contact_count - 2; outer++) {
        for (inner = outer; inner <= contact_count - 1; inner++) {
            dz = FT_INTERSECTION_Z(outer) - FT_INTERSECTION_Z(inner);
            dx = FT_INTERSECTION_X(outer) - FT_INTERSECTION_X(inner);
            distance = dx * dx + dz * dz;
            if (distance > far_distance) {
                far_a = outer;
                far_distance = distance;
                far_b = inner;
            }
        }
    }

    dz = FT_INTERSECTION_Z(far_a) - FT_INTERSECTION_Z(far_b);
    if (0.0 == dz) {
        if (0.0 == FT_INTERSECTION_X(far_a) - FT_INTERSECTION_X(far_b)) {
            contact_angle = 0.0;
            goto store_contact;
        }
    }
    contact_angle = atan2(dz,
        FT_INTERSECTION_X(far_a) - FT_INTERSECTION_X(far_b));
store_contact:

    /* +452 and +460 are high words of these two doubles. */
    FT_DOUBLE_AT(first_record, 448) = average_x;
    FT_DOUBLE_AT(first_record, 456) = average_z;
    FT_DOUBLE_AT(second_record, 448) = average_x;
    FT_DOUBLE_AT(second_record, 456) = average_z;

    ft_app_apply_script_player_transform_blend(
        first_record,
        second_record,
        average_x,
        average_z,
        contact_angle);
    ft_sim_transform_car_planar_points(first_record, 1.0);
    ft_sim_transform_car_planar_points(second_record, 1.0);
    return 1;
}

