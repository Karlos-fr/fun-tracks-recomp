/* Original source file proven by its compiler constant pool (MSVC 4.2 keeps one
 * copy of a constant per object): pool 0x00479380-0x00479397 (0.04596, 0.0,
 * 1.0); 0.0 repeats the previous pool. */
#include "application/update_script_player_animation.h"
#include "reconstruction/global_data_links.h"

/* Origine : 0x004C4BD0 g_FtObservedAbsoluteData_004C4BD0. */
double g_script_player_animation_contact_z[8];

/* Origine : 0x004C4C10 g_FtObservedAbsoluteData_004C4C10. */
double g_script_player_animation_contact_x[8];

/* Origine : 0x0040F8A0 UpdateScriptPlayerAnimation. */
/* Intersect scaled animation segments with four outline edges, average the
 * contacts, select their widest span, and update the packed transform.
 *
 * Parameters: record owns the four outline points at +376; frame_points is
 * a sequence of four-double segments, with frame_count signed entries.
 * Returns: 1 after applying a contact span; 0 for fewer than two contacts
 * or an intersection list exceeding eight entries. */
long ft_app_update_script_player_animation(
    unsigned char *record, unsigned char *frame_points, long frame_count)
{
    unsigned char *frame_source;
    unsigned char *record_points;
    const long *edge;
    double frame_x0;
    double frame_z0;
    double frame_x1;
    double frame_z1;
    double frame_segment_x;
    double frame_segment_z;
    double record_x0;
    double record_z0;
    double record_x1;
    double record_z1;
    double record_segment_x;
    double record_segment_z;
    double point0_delta_x;
    double point0_delta_z;
    double point1_delta_x;
    double point1_delta_z;
    double product_a;
    double product_b;
    double denominator;
    double contact_x;
    double contact_z;
    double average_x;
    double average_z;
    double far_distance;
    double distance;
    double delta_x;
    double delta_z;
    double contact_angle;
    long first_gate;
    long second_gate;
    long contact_count;
    long frame_index;
    long index;
    long other;
    long far_first;
    long far_second;

    contact_count = 0;
    record_points = record + 376;
    frame_source = frame_points;
    for (frame_index = 0; frame_index < frame_count; ++frame_index) {
        frame_x0 = FT_DOUBLE_AT(frame_source, 0) * 0.04596;
        frame_z0 = FT_DOUBLE_AT(frame_source, 8) * 0.04596;
        frame_x1 = FT_DOUBLE_AT(frame_source, 16) * 0.04596;
        frame_z1 = FT_DOUBLE_AT(frame_source, 24) * 0.04596;
        frame_segment_x = frame_x0 - frame_x1;
        frame_segment_z = frame_z0 - frame_z1;
        /* The four outline edges are the second half of the index table. */
        for (edge = FT_SEGMENT_INDEX_TABLE + 8; edge < FT_SEGMENT_INDEX_TABLE + 16; edge += 2) {
            record_x0 = FT_DOUBLE_AT(record_points, edge[0] * 16);
            record_z0 = FT_DOUBLE_AT(record_points, edge[0] * 16 + 8);
            record_x1 = FT_DOUBLE_AT(record_points, edge[1] * 16);
            record_z1 = FT_DOUBLE_AT(record_points, edge[1] * 16 + 8);

            /* Both outline points on the same side of the frame segment? */
            point0_delta_x = frame_x0 - record_x0;
            point0_delta_z = frame_z0 - record_z0;
            point1_delta_x = frame_x0 - record_x1;
            point1_delta_z = frame_z0 - record_z1;
            first_gate = ft_sim_compare_double_to_zero(point0_delta_z * frame_segment_x -
                point0_delta_x * frame_segment_z);
            second_gate = ft_sim_compare_double_to_zero(point1_delta_z * frame_segment_x -
                point1_delta_x * frame_segment_z);
            if (second_gate == first_gate)
                continue;

            /* Both frame points on the same side of the outline edge? */
            record_segment_x = record_x0 - record_x1;
            record_segment_z = record_z0 - record_z1;
            denominator = (record_z0 - frame_z0) * record_segment_x -
                (record_x0 - frame_x0) * record_segment_z;
            point1_delta_x = record_x0 - frame_x1;
            point1_delta_z = record_z0 - frame_z1;
            first_gate = ft_sim_compare_double_to_zero(denominator);
            second_gate = ft_sim_compare_double_to_zero(point1_delta_z * record_segment_x -
                point1_delta_x * record_segment_z);
            if (first_gate == second_gate)
                continue;

            product_a = record_segment_z * frame_segment_x;
            product_b = record_segment_x * frame_segment_z;
            denominator = product_a - product_b;
            if (denominator == 0.0)
                continue;
            /* Explicit grouping: otherwise MSVC 4.2 reorders the three-factor products. */
            contact_x = ((point0_delta_z * record_segment_x) * frame_segment_x -
                frame_x0 * product_b + product_a * record_x0) / denominator;
            denominator = product_b - product_a;
            if (denominator == 0.0)
                continue;
            contact_z = ((point0_delta_x * record_segment_z) * frame_segment_z -
                frame_z0 * product_a + product_b * record_z0) / denominator;
            if (8 <= contact_count)
                return 0;
            FT_ANIMATION_INTERSECTION_X(contact_count) = contact_x;
            FT_ANIMATION_INTERSECTION_Z(contact_count) = contact_z;
            ++contact_count;
        }
        frame_source += 32;
    }
    if (contact_count <= 1)
        return 0;

    average_x = 0.0;
    average_z = 0.0;
    for (index = 0; index < contact_count; ++index) {
        average_x += FT_ANIMATION_INTERSECTION_X(index);
        average_z += FT_ANIMATION_INTERSECTION_Z(index);
    }
    far_distance = 0.0;
    average_x /= (double)contact_count;
    average_z /= (double)contact_count;
    /* The widest pair of contacts; the indices are only written when the
     * distance strictly increases. */
    for (index = 0; index <= contact_count - 2; ++index) {
        for (other = index; other <= contact_count - 1; ++other) {
            delta_x = FT_ANIMATION_INTERSECTION_X(index) - FT_ANIMATION_INTERSECTION_X(other);
            delta_z = FT_ANIMATION_INTERSECTION_Z(index) - FT_ANIMATION_INTERSECTION_Z(other);
            distance = delta_x * delta_x + delta_z * delta_z;
            if (distance > far_distance) {
                far_distance = distance;
                far_first = index;
                far_second = other;
            }
        }
    }

    delta_z = FT_ANIMATION_INTERSECTION_Z(far_first) - FT_ANIMATION_INTERSECTION_Z(far_second);
    if (delta_z == 0.0 &&
        FT_ANIMATION_INTERSECTION_X(far_first) - FT_ANIMATION_INTERSECTION_X(far_second) == 0.0) {
        contact_angle = 0.0;
    } else {
        contact_angle = atan2(delta_z,
            FT_ANIMATION_INTERSECTION_X(far_first) - FT_ANIMATION_INTERSECTION_X(far_second));
    }
    ft_app_apply_script_player_transform_delta(record, average_x, average_z, contact_angle);
    ft_sim_transform_car_planar_points(record, 1.0);
    return 1;
}

