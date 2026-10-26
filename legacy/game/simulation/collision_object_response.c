/* Collision object responses (0x004290A0-0x00429A31). Original file of
 * ft_sim_compute_collision_object_contact_response and its neighbours: no constant value
 * repeats between them (pool 0x00479E38-0x00479E6F). Its constant pool is
 * emitted by this source alone.
 * ft_sim_get_float_sign (0x00429A10, no referenced constant) joined this file on
 * 2026-10-22: it cannot share an object with the sign_math run 0x004462B0
 * (proven different files lie between). Its only caller is
 * ft_sim_compute_collision_object_contact_response. With the 0.0f literal written below,
 * it could not open the next file (its unreferenced 0.0f would come first
 * there, the original has 50.0 at 0x00479E70). A file of its own (0.0f at
 * 0x00479E6C) stays possible: the placement is the closest one consistent
 * with the evidence, not a proof.
 */
#include "simulation/collision_object_response.h"

/* Origine : 0x004CD808 g_FtSegmentIntersectionCoordinates. */
float g_sim_segment_intersection_coordinates[8];

/* Origine : 0x004CD828 g_FtSegmentIntersectionSecondCoordinates. */
float g_sim_segment_intersection_second_coordinates[8];

/* Origine : 0x0054F90C g_FtObservedAbsoluteData_0054F90C. */
/** Direction (radians, atan2 dz/dx) de la ligne de contact entre les deux points d'intersection
 * les plus éloignés ; écrite par ft_sim_compute_collision_object_orientation_response. */
float g_sim_collision_contact_angle;

/* Origine : 0x00563C0C g_FtObservedAbsoluteData_00563C0C. */
/** Point de contact : moyenne des intersections des contours des deux objets, X du monde. */
float g_sim_collision_contact_x;

/* Origine : 0x0058A460 g_FtObservedAbsoluteData_0058A460. */
/** Point de contact, Z du monde. */
float g_sim_collision_contact_z;

/* Origine : 0x004290A0 AccumulateSegmentIntersection2D. */
void ft_sim_accumulate_segment_intersection2d(
    double first_x1,
    double first_y1,
    double first_x2,
    double first_y2,
    double second_x1,
    double second_y1,
    double second_x2,
    double second_y2,
    FtSegmentIntersectionAccumulator *result)
{
    const double degenerate_offset = 0.1;
    double first_intercept;
    double second_intercept;
    double first_slope;
    double second_slope;
    double intersection_x;
    double intersection_y;
    double temporary;

    /* The literal maps to 00479E38. An extern changes the x87 load order. */
    if (first_x2 == first_x1) {
        first_x2 += degenerate_offset;
    }
    if (first_y2 == first_y1) {
        first_y2 += degenerate_offset;
    }
    if (second_x1 == second_x2) {
        second_x2 += degenerate_offset;
    }
    if (second_y2 == second_y1) {
        second_y2 += degenerate_offset;
    }

    if (first_y2 < first_y1) {
        temporary = first_x1;
        first_x1 = first_x2;
        first_x2 = temporary;
        temporary = first_y1;
        first_y1 = first_y2;
        first_y2 = temporary;
    }
    if (second_y2 < second_y1) {
        temporary = second_x1;
        second_x1 = second_x2;
        second_x2 = temporary;
        temporary = second_y1;
        second_y1 = second_y2;
        second_y2 = temporary;
    }

    first_slope = (first_y2 - first_y1) / (first_x2 - first_x1);
    second_slope = (second_y2 - second_y1) / (second_x2 - second_x1);
    if (second_slope == first_slope) {
        return;
    }

    /* Keep both intercepts separate from the result. This declaration order
     * preserves the measured MSVC 4.2 x87 comparisons. */
    first_intercept = first_y1 - first_slope * first_x1;
    second_intercept = second_y1 - second_slope * second_x1;
    intersection_x = (first_intercept - second_intercept) /
        (second_slope - first_slope);
    intersection_y = intersection_x * first_slope + first_intercept;

    if (intersection_y > first_y1) {
        if (intersection_y < first_y2) {
            if (intersection_y > second_y1) {
                if (intersection_y < second_y2) {
                    result->count += 1;
                    result->x_sum += (int32_t)intersection_x;
                    result->y_sum += (int32_t)intersection_y;
                }
            }
        }
    }
}

/* Origine : 0x00429280 ComputeWrappedClockwiseAngle. */
double ft_sim_compute_wrapped_clockwise_angle(double first, double second)
{
    double angle;

    angle = atan2(first, second) - 1.5707963267949;
    if (angle < 0.0) {
        angle += 6.2831853071796;
    }

    return 6.2831853071796 - angle;
}

/* Origine : 0x004292C0 ComputeCollisionObjectContactResponse. */
/*
 * Computes a collision/contact response between two object records.
 *
 * Parameters:
 *   object_a: first collision/contact object.
 *   object_b: second collision/contact object.
 * Returns: 1 when a response is applied, 0 when the sign tests reject it.
 */
int32_t ft_sim_compute_collision_object_contact_response(
    FtCollisionObjectContactPartial *object_a,
    FtCollisionObjectContactPartial *object_b)
{
    /* Narrow reads below retain the original float stores. Ordinary casts
     * alone let MSVC 4.2 reuse unrounded doubles and change the sign test. */
    float angle_a_14;
    float angle_b_18;
    double projection_a_1c;
    double projection_b_24;
    float local_34;
    float local_3c;
    float local_2c;
    float local_30;
    float local_38;
    float radius_40;
    double saved_a_44;
    double saved_sin_a_4c;
    double saved_a_54;
    double saved_b_5c;
    double temp_a;
    /* Float deltas keep the original extended x87 square/atan schedule.
     * After the sign tests, reuse them for the two sine products. */
    float delta_a;
    float delta_b;
    double radius_b;
    float sign_input_a;
    double temp_c;
    double temp_b;
    float sign_call_value;
    int32_t sign_b;
    int32_t sign_a;
    float sign_input_b;
    double sine_global;
    int32_t magnitude;
    double scratch_0c;
    double cosine_global;
    double correction_b;
    double squared_delta_a;
    double squared_delta_b;
    float correction_44;
    /* Bloc 01: first sign test from object_a. */
    delta_a = (double)g_sim_collision_contact_x - object_a->coordinate_a_00;
    delta_b = (double)g_sim_collision_contact_z - object_a->coordinate_b_08;
    angle_a_14 = (float)atan2(delta_b, delta_a);
    squared_delta_a = delta_a * delta_a;
    local_3c = (float)sqrt(squared_delta_a + delta_b * delta_b);
    scratch_0c = delta_b * cos((double)g_sim_collision_contact_angle);
    sign_input_a = (float)(scratch_0c -
        (sin((double)g_sim_collision_contact_angle) * delta_a));
    sign_call_value = sign_input_a;
    sign_a = ft_sim_get_float_sign(sign_call_value);

    /* Bloc 02: second object angle and radius preparation. */
    delta_a = (double)g_sim_collision_contact_x - object_b->coordinate_a_00;
    delta_b = (double)g_sim_collision_contact_z - object_b->coordinate_b_08;
    squared_delta_b = delta_b * delta_b;
    squared_delta_a = delta_a * delta_a;
    angle_b_18 = (float)atan2(delta_b, delta_a);
    radius_b = sqrt(squared_delta_a + squared_delta_b);
    radius_40 = (float)radius_b;

    /* Bloc 03: projection values around object_a. */
    saved_sin_a_4c = sin((double)angle_a_14);
    projection_a_1c = (double)local_3c;
    local_34 = (float)(object_a->response_a_10 -
        ((object_a->response_c_20 * saved_sin_a_4c) * projection_a_1c));
    saved_a_44 = cos((double)angle_a_14);

    /* Bloc 04: projection values around object_b. */
    local_38 = (float)(object_a->response_b_18 +
        ((saved_a_44 * object_a->response_c_20) * projection_a_1c));
    saved_a_54 = sin((double)angle_b_18);
    projection_b_24 = (double)(*(float *)&radius_40);
    local_2c = (float)(object_b->response_a_10 -
        ((object_b->response_c_20 * saved_a_54) * projection_b_24));
    saved_b_5c = cos((double)angle_b_18);

    /* Bloc 05: second sign test. */
    local_30 = (float)(object_b->response_b_18 +
        ((saved_b_5c * object_b->response_c_20) * projection_b_24));
    temp_c = (double)(*(float *)&local_34) -
        (double)(*(float *)&local_2c);
    temp_b = (double)(*(float *)&local_38) -
        (double)(*(float *)&local_30);
    sign_input_b = (float)(
        (cos((double)g_sim_collision_contact_angle) *
         temp_b) -
        (sin((double)g_sim_collision_contact_angle) * temp_c));
    sign_call_value = sign_input_b;
    sign_b = ft_sim_get_float_sign(sign_call_value);

    /* Bloc 06: signs must match. */
    if (sign_a != sign_b) {
        return 0;
    }

    /* Bloc 07: shared absolute correction magnitude. */
    sine_global = sin((double)g_sim_collision_contact_angle);
    cosine_global = cos((double)g_sim_collision_contact_angle);
    /* Preserve the signed x87 value for both ratios before taking abs(trunc). */
    temp_c =
        (((double)local_2c * sine_global) - ((double)local_30 * cosine_global)) -
        (((double)local_34 * sine_global) - ((double)local_38 * cosine_global));
    magnitude = abs((int32_t)temp_c);
    object_a->magnitude_30 = (float)magnitude;
    object_b->magnitude_30 = (float)magnitude;

    /* Bloc 08: angle complements and scaled terms. */
    temp_a = (double)(g_sim_collision_contact_angle - angle_a_14);
    temp_b = (double)(g_sim_collision_contact_angle - angle_b_18);
    temp_a = cos(temp_a);
    temp_b = cos(temp_b);
    temp_a = (temp_a / object_a->divisor_2c) * object_a->scale_28;
    temp_a = temp_a * projection_a_1c;
    temp_b = (temp_b / object_b->divisor_2c) * object_b->scale_28;
    temp_b = temp_b * projection_b_24;
    /* L24 now holds the float scale total; the double radius copy is dead. */
    *(float *)&projection_b_24 = (float)(object_b->scale_28 + object_a->scale_28);

    /* Bloc 09: separate float correction for object_a. */
    scratch_0c = sin((double)g_sim_collision_contact_angle);
    /* L1C similarly becomes the rounded double cosine. The qualified access,
     * casts and nested sine-product capture reproduce the two original FMUL
     * operand pairs; they add no conversion instructions or memory accesses. */
    (*(double *)&projection_a_1c) = cos((double)g_sim_collision_contact_angle);
    correction_44 = (float)(
        (((object_b->scale_28 / (*(float *)&projection_b_24)) * temp_c) * (-1.5)) /
        ((((delta_a = (float)(double)(saved_sin_a_4c * scratch_0c)) +
           ((float)saved_a_44) * (*(double *)&projection_a_1c)) *
          ((double)(*(float *)&local_3c) * temp_a)) + 1.0));

    /* Bloc 10: object_b has a separate, unrounded double correction. */
    delta_b = scratch_0c;
    delta_b *= saved_a_54;
    correction_b =
        (((object_a->scale_28 / (*(float *)&projection_b_24)) * temp_c) * (-1.5)) /
        (((delta_b + projection_a_1c * saved_b_5c) *
          ((double)radius_40 * temp_b)) + 1.0);
    object_a->response_c_20 = object_a->response_c_20 + temp_a * (*(float *)&correction_44);

    /* Bloc 11: object_a +0x10/+0x18 uses its float correction. */
    object_a->response_a_10 = object_a->response_a_10 -
        (sin((double)g_sim_collision_contact_angle) * correction_44);
    object_a->response_b_18 = object_a->response_b_18 +
        cos((double)g_sim_collision_contact_angle) * correction_44;

    /* Bloc 12: object_b uses its own double correction. */
    object_b->response_c_20 = object_b->response_c_20 - temp_b * correction_b;
    /* +2CD saves a double after the extended angular product has been formed.
     * Only the two linear responses reload this rounded snapshot. */
    scratch_0c = correction_b;
    object_b->response_a_10 = object_b->response_a_10 +
        (sin((double)g_sim_collision_contact_angle) * (*(double *)&scratch_0c));
    object_b->response_b_18 = object_b->response_b_18 -
        (cos((double)g_sim_collision_contact_angle) * (*(double *)&scratch_0c));
    return 1;
}

/* Origine : 0x004295E0 ComputeCollisionObjectOrientationResponse. */
/*
 * Tests segment pairs from two cyclic point lists, records accepted coordinates,
 * stores their average and writes the orientation of the farthest accepted pair.
 *
 * Parameters:
 *   first_points: first cyclic 2D point list, stride 8 bytes.
 *   first_count: number of points in first_points.
 *   second_points: second cyclic 2D point list, stride 8 bytes.
 *   second_count: number of points in second_points.
 * Returns: 1 when an orientation response is produced, otherwise 0.
 */
int ft_sim_compute_collision_object_orientation_response(
    FtPoint2f *first_points,
    int first_count,
    FtPoint2f *second_points,
    int second_count)
{
    /* This local and independent calculation order improves the measured
     * MSVC 4.2 allocation; keep the arithmetic and captured reads intact. */
    float local_14;
    float local_10;
    float local_1c;
    int intersection_count;
    float local_20;
    float local_24;
    /* Disjoint roles: integer sign, then the saved second-segment Y delta bits. */
    int32_t sign_or_delta_y;
    float local_2c;
    float first_current_x;
    float second_current_x;
    FtPoint2f *first_cursor;
    float second_current_y;
    int32_t first_next_index;
    float first_delta_x;
    int first_index;
    float first_delta_y;
    int best_outer_index;
    float product_b;
    float product_a;
    float first_next_x;
    float first_next_y;
    float first_current_y;
    int second_index;
    int32_t second_next_index;
    float local_6c;
    int best_inner_index;
    FtPoint2f *second_cursor;
    int output_byte_offset;
    int32_t outer_index;
    float denominator;
    int inner_index;
    int32_t outer_byte_offset;
    int32_t sign_b;
    int32_t last_outer;
    double delta_a;
    int inner_byte_offset;
    float delta_b;
    best_outer_index = 0;
    best_inner_index = 0;
    intersection_count = 0;

    if (first_count <= 0) {
        goto after_segment_scans;
    }

    first_cursor = first_points;
    first_next_index = 0;

first_segment_loop:
    ++first_next_index;
    first_index = first_next_index;
    if (first_next_index >= first_count) {
        first_next_index = 0;
    }

    first_current_x = first_cursor->x;
    first_current_y = first_cursor->y;
    first_next_x = first_points[first_next_index].x;
    first_next_y = first_points[first_next_index].y;
    second_index = 0;

    if (second_count <= second_index) {
        goto advance_first_segment;
    }

    first_delta_x = first_current_x - first_next_x;
    output_byte_offset = intersection_count << 2;
    second_cursor = second_points;
    first_delta_y = first_current_y - first_next_y;

second_segment_loop:
    ++second_index;
    second_next_index = second_index;
    if (second_index >= second_count) {
        second_next_index = 0;
    }

    second_current_x = second_cursor->x;
    second_current_y = second_cursor->y;

    local_6c = first_current_x - second_current_x;
    local_1c = first_current_y - second_current_y;
    local_14 = second_points[second_next_index].x;
    local_10 = second_points[second_next_index].y;
    local_24 = first_current_x - local_14;
    local_20 = first_current_y - local_10;

    sign_or_delta_y = (int32_t)ft_math_classify_sign(
        (double)(local_1c * first_delta_x - local_6c * first_delta_y));
    sign_b = (int32_t)ft_math_classify_sign(
        (double)(local_20 * first_delta_x - local_24 * first_delta_y));
    if (sign_b == sign_or_delta_y) {
        goto advance_second_segment;
    }

    local_2c = second_current_x - local_14;
    local_14 = second_current_y - local_10;
    /* Keep both cross-product terms live until their sign test. The double
     * capture stays on x87; it introduces no additional memory store. */
    delta_a = (second_current_x - first_current_x) * local_14;
    delta_b = (second_current_y - first_current_y) * local_2c;
    local_24 = second_current_x - first_next_x;
    local_20 = second_current_y - first_next_y;

    sign_or_delta_y = (int32_t)ft_math_classify_sign(
        (double)(delta_b - delta_a));
    sign_b = (int32_t)ft_math_classify_sign(
        (double)(local_20 * local_2c - local_24 * local_14));
    if (sign_b == sign_or_delta_y) {
        goto advance_second_segment;
    }

    sign_or_delta_y = *(int32_t *)&local_14;
    /* Preserve the word copies between the reused float slots. */
    *(int32_t *)&local_10 = *(int32_t *)&first_delta_x;
    /* These two narrow reads keep the saved delta load before the next copy. */
    product_a = *(float *)&sign_or_delta_y * local_10;
    *(int32_t *)&local_14 = *(volatile int32_t *)&local_2c;
    *(int32_t *)&local_2c = *(int32_t *)&first_delta_y;
    product_b = local_14 * local_2c;

    *(int32_t *)&local_24 = *(int32_t *)&product_a;
    *(int32_t *)&local_20 = *(int32_t *)&product_b;
    denominator = local_24 - local_20;
    if (denominator == 0.0f) {
        goto advance_second_segment;
    }

    /* Each numerator retains both factors of its first-segment delta term. */
    local_10 = (((local_1c * local_14) * local_10) - (first_current_x * product_b) +
                (second_current_x * product_a)) /
               denominator;
    /* +0287 tests the retained opposite denominator, not local_10. */
    denominator = local_20 - local_24;
    if (denominator == 0.0f) {
        goto advance_second_segment;
    }

    local_1c = (((local_6c * *(float *)&sign_or_delta_y) * local_2c) -
                (first_current_y * product_a) +
                (second_current_y * product_b)) /
               denominator;

    if (output_byte_offset >= 32) {
        return 0;
    }

    /* The loop already carries a byte offset, as in the original stores. */
    *(float *)((char *)g_sim_segment_intersection_second_coordinates + output_byte_offset) = local_10;
    *(float *)((char *)g_sim_segment_intersection_coordinates + output_byte_offset) = local_1c;
    output_byte_offset += 4;
    intersection_count++;

advance_second_segment:
    second_cursor++;
    if (second_index < second_count) {
        goto second_segment_loop;
    }

advance_first_segment:
    first_cursor++;
    /* This single DWORD read keeps the five original local homes distinct. */
    first_next_index = *(int *)&first_index;
    if (first_next_index < first_count) {
        goto first_segment_loop;
    }

after_segment_scans:
    if (intersection_count < 1) {
        return 0;
    }

    local_10 = 0.0f;
    local_1c = 0.0f;
    output_byte_offset = 0;
    while (output_byte_offset < intersection_count) {
        local_10 += g_sim_segment_intersection_second_coordinates[output_byte_offset];
        local_1c += (g_sim_segment_intersection_coordinates[output_byte_offset]);
        output_byte_offset++;
    }

    g_sim_collision_contact_x = local_10 / (float)intersection_count;
    g_sim_collision_contact_z = local_1c / (float)intersection_count;

    local_10 = 0.0f;
    outer_index = 0;
    outer_byte_offset = 0;
    last_outer = intersection_count - 2;
    if (0 > last_outer) {
        goto compute_angle;
    }

outer_pair_loop:
    inner_index = outer_index;
    if (outer_index > intersection_count - 1) {
        goto advance_outer_pair;
    }
    inner_byte_offset = outer_byte_offset;

inner_pair_loop:
    delta_a = *(float *)((char *)g_sim_segment_intersection_second_coordinates + outer_byte_offset) -
              *(float *)((char *)g_sim_segment_intersection_second_coordinates + inner_byte_offset);
    delta_b = *(float *)((char *)g_sim_segment_intersection_coordinates + outer_byte_offset) -
              *(float *)((char *)g_sim_segment_intersection_coordinates + inner_byte_offset);
    /* The segment scratch is dead here and carries the candidate distance. */
    local_14 = delta_a * delta_a + delta_b * delta_b;
    if (local_10 < local_14) {
        best_outer_index = outer_index;
        local_10 = local_14;
        best_inner_index = inner_index;
    }

    inner_byte_offset += 4;
    inner_index++;
    if (intersection_count - 1 >= inner_index) {
        goto inner_pair_loop;
    }

advance_outer_pair:
    outer_byte_offset += 4;
    outer_index++;
    if (outer_index <= last_outer) {
        goto outer_pair_loop;
    }

compute_angle:
    delta_b = g_sim_segment_intersection_coordinates[best_outer_index] -
              g_sim_segment_intersection_coordinates[best_inner_index];
    delta_a = g_sim_segment_intersection_second_coordinates[best_outer_index] -
              g_sim_segment_intersection_second_coordinates[best_inner_index];
    g_sim_collision_contact_angle = (float)atan2((double)delta_b, (double)delta_a);
    return 1;
}

/* Only caller: ft_sim_compute_collision_object_contact_response above. The comparisons
 * with 0.0f compile to integer tests on the float bits; the 0.0f constant the
 * compiler still emits is pooled with the one of
 * ft_sim_compute_collision_object_orientation_response (0x00479E68). */
/* Origine : 0x00429A10 GetFloatSign. */
int32_t ft_sim_get_float_sign(float value)
{
    if (value < 0.0f) {
        return -1;
    }
    if (value > 0.0f) {
        return 1;
    }
    return 0;
}
