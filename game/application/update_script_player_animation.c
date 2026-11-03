/**
 * @file update_script_player_animation.c
 * @brief Choc d'une voiture contre le bord de piste : points de contact.
 *
 * Fichier d'origine établi par sa réserve de constantes (MSVC 4.2 garde une copie de chaque
 * constante par fichier) : 0x00479380-0x00479397 (0,04596, 0,0, 1,0) ;
 * 0,0 répète la réserve précédente.
 */
#include "game/application/update_script_player_animation.h"
#include "platform/ft_math.h"
#include "game/data/global_data_links.h"
#include "game/application/update_script_player_object_transforms.h"

/* Origine : 0x004C4BD0 g_FtObservedAbsoluteData_004C4BD0. */
double g_app_car_barrier_contact_z[8];

/* Origine : 0x004C4C10 g_FtObservedAbsoluteData_004C4C10. */
double g_app_car_barrier_contact_x[8];

/* Origine : 0x0040F8A0 UpdateScriptPlayerAnimation. */
/* Croise les segments du bord de piste proches (mis à l'échelle) avec le contour réduit de
 * la voiture, fait la moyenne des contacts, prend leur plus grand écart pour l'angle et
 * applique l'impulsion du choc contre le bord.
 *
 * Parameters: record, mouvement de la voiture ; frame_points, frame_count segments du bord.
 * Returns: 1 after applying a contact span; 0 for fewer than two contacts
 * or an intersection list exceeding eight entries. */
/**
 * @brief Croise les segments du bord de piste proches (mis à l'échelle) avec le contour réduit de la
 *        voiture, fait la moyenne des contacts, prend leur plus grand écart pour l'angle et applique
 *        l'impulsion du choc contre le bord (voir update_script_player_animation.h).
 */
int32_t ft_app_resolve_car_barrier_contact(
    FtCarContactBody *record, const FtCarBarrierSegment *frame_points, int32_t frame_count)
{
    const FtCarBarrierSegment *frame_source;
    const FtSimPlanarPoint *record_points;
    const int32_t *edge;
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
    int32_t first_gate;
    int32_t second_gate;
    int32_t contact_count;
    int32_t frame_index;
    int32_t index;
    int32_t other;
    int32_t far_first;
    int32_t far_second;

    contact_count = 0;
    record_points = record->scaled_outline;
    frame_source = frame_points;
    for (frame_index = 0; frame_index < frame_count; ++frame_index) {
        frame_x0 = frame_source->start_x * 0.04596;
        frame_z0 = frame_source->start_z * 0.04596;
        frame_x1 = frame_source->end_x * 0.04596;
        frame_z1 = frame_source->end_z * 0.04596;
        frame_segment_x = frame_x0 - frame_x1;
        frame_segment_z = frame_z0 - frame_z1;
        /* Les quatre bords du contour sont la seconde moitié de la table des indices. */
        for (edge = FT_CAR_OUTLINE_EDGES + 8; edge < FT_CAR_OUTLINE_EDGES + 16; edge += 2) {
            record_x0 = record_points[edge[0]].x;
            record_z0 = record_points[edge[0]].z;
            record_x1 = record_points[edge[1]].x;
            record_z1 = record_points[edge[1]].z;

            /* Les deux points du contour sont-ils du même côté du segment du bord ? */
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

            /* Les deux points du bord sont-ils du même côté du bord du contour ? */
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
            FT_CAR_BARRIER_CONTACT_X(contact_count) = contact_x;
            FT_CAR_BARRIER_CONTACT_Z(contact_count) = contact_z;
            ++contact_count;
        }
        ++frame_source;
    }
    if (contact_count <= 1)
        return 0;

    average_x = 0.0;
    average_z = 0.0;
    for (index = 0; index < contact_count; ++index) {
        average_x += FT_CAR_BARRIER_CONTACT_X(index);
        average_z += FT_CAR_BARRIER_CONTACT_Z(index);
    }
    far_distance = 0.0;
    average_x /= (double)contact_count;
    average_z /= (double)contact_count;
    /* La paire de contacts la plus écartée ; les indices ne s'écrivent que si l'écart augmente
     * strictement. */
    for (index = 0; index <= contact_count - 2; ++index) {
        for (other = index; other <= contact_count - 1; ++other) {
            delta_x = FT_CAR_BARRIER_CONTACT_X(index) - FT_CAR_BARRIER_CONTACT_X(other);
            delta_z = FT_CAR_BARRIER_CONTACT_Z(index) - FT_CAR_BARRIER_CONTACT_Z(other);
            distance = delta_x * delta_x + delta_z * delta_z;
            if (distance > far_distance) {
                far_distance = distance;
                far_first = index;
                far_second = other;
            }
        }
    }

    delta_z = FT_CAR_BARRIER_CONTACT_Z(far_first) - FT_CAR_BARRIER_CONTACT_Z(far_second);
    if (delta_z == 0.0 &&
        FT_CAR_BARRIER_CONTACT_X(far_first) - FT_CAR_BARRIER_CONTACT_X(far_second) == 0.0) {
        contact_angle = 0.0;
    } else {
        contact_angle = ft_atan2(delta_z,
            FT_CAR_BARRIER_CONTACT_X(far_first) - FT_CAR_BARRIER_CONTACT_X(far_second));
    }
    ft_app_apply_car_barrier_contact_impulse(record, average_x, average_z, contact_angle);
    ft_sim_transform_car_planar_points((FtSimCarBody *)record, 1.0);
    return 1;
}

