/* Original source file proven by its compiler constant pool (MSVC 4.2 keeps one
 * copy of a constant per object): pool 0x00479300-0x00479327 (0.0, 2.0, 1.0,
 * -0.25, 0.25); its 0.0 repeats in the next file at 0x00479328. */
#include "application/apply_script_player_transform_blend.h"

/*
 * Blends two script-player transform records toward a shared target position.
 *
 * Probable original compilation unit: 0x0040EB60-0x0040F8A0
 */

/* Origine : 0x0040EB60 ApplyScriptPlayerTransformBlend. */
/* Two packed records and three doubles, as passed by 0040EF90. The field
 * meanings remain partial; every double offset and expression follows ASM.
 * Keep the two sign calls for each step and the original product grouping. */
long ft_app_apply_script_player_transform_blend(
    unsigned char *first_record,
    unsigned char *second_record,
    double target_x,
    double target_z,
    double blend_angle)
{
    double first_step;
    double second_correction;
    double second_cos;
    double radius_product;
    double blend_sin;
    int first_gate;
    double delta_z;
    double delta_x;
    double projected_second_x;
    double projected_second_z;
    double projected_first_z;
    double blend_cos;
    double second_angle;
    double first_sin;
    double first_correction;
    double first_distance;
    double first_angle;
    double second_distance;
    double projected_first_x;
    double first_cos;
    double mass_sum;
    int quantized;
    double restitution;
    double impulse;

    radius_product = FT_DOUBLE_AT(first_record, 16) * FT_DOUBLE_AT(second_record, 16);
    delta_x = target_x - FT_DOUBLE_AT(first_record, 104);
    delta_z = target_z - FT_DOUBLE_AT(first_record, 112);
    if (delta_z == 0.0 && delta_x == 0.0) {
        first_angle = 0.0;
    } else {
        first_angle = atan2(delta_z, delta_x);
    }
    first_distance = sqrt(delta_x * delta_x + delta_z * delta_z);
    blend_cos = cos(blend_angle);
    blend_sin = sin(blend_angle);
    first_gate = ft_sim_compare_double_to_zero(delta_z * blend_cos - delta_x * blend_sin);

    delta_x = target_x - FT_DOUBLE_AT(second_record, 104);
    delta_z = target_z - FT_DOUBLE_AT(second_record, 112);
    if (delta_z == 0.0 && delta_x == 0.0) {
        second_angle = 0.0;
    } else {
        second_angle = atan2(delta_z, delta_x);
    }
    second_distance = sqrt(delta_x * delta_x + delta_z * delta_z);
    first_sin = sin(first_angle);
    projected_first_x = FT_DOUBLE_AT(first_record, 120) -
        FT_DOUBLE_AT(first_record, 48) * first_distance * first_sin;
    first_cos = cos(first_angle);
    projected_first_z = (FT_DOUBLE_AT(first_record, 48) * first_distance) * first_cos +
        FT_DOUBLE_AT(first_record, 128);
    delta_z = sin(second_angle);
    projected_second_x = FT_DOUBLE_AT(second_record, 120) -
        delta_z * FT_DOUBLE_AT(second_record, 48) * second_distance;
    second_cos = cos(second_angle);
    projected_second_z = second_cos * FT_DOUBLE_AT(second_record, 48) * second_distance +
        FT_DOUBLE_AT(second_record, 128);
    impulse = (projected_first_x - projected_second_x) * blend_sin;
    if (ft_sim_compare_double_to_zero((projected_first_z - projected_second_z) * blend_cos - impulse) != first_gate) {
        return 0;
    }

    impulse = (projected_second_x * blend_sin - projected_second_z * blend_cos) -
        (blend_sin * projected_first_x - blend_cos * projected_first_z);
    FT_DOUBLE_AT(first_record, 440) = fabs(impulse);
    FT_DOUBLE_AT(second_record, 440) = FT_DOUBLE_AT(first_record, 440);
    first_correction = cos(blend_angle - first_angle) / FT_DOUBLE_AT(first_record, 8) *
        FT_DOUBLE_AT(first_record, 0);
    first_correction *= first_distance;
    first_correction *= 2.0;
    second_correction = cos(blend_angle - second_angle) / FT_DOUBLE_AT(second_record, 8) *
        FT_DOUBLE_AT(second_record, 0);
    second_correction *= second_distance;
    second_correction *= 2.0;
    mass_sum = FT_DOUBLE_AT(second_record, 0) + FT_DOUBLE_AT(first_record, 0);
    restitution = 1.0 + radius_product;
    /* FCHS applies to the weighted impulse before restitution is multiplied. */
    first_step = (FT_DOUBLE_AT(second_record, 0) / mass_sum * impulse * -restitution) /
        ((blend_sin * first_sin + first_cos * blend_cos) * first_distance * first_correction +
            1.0);
    delta_z = (FT_DOUBLE_AT(first_record, 0) / mass_sum * impulse * -restitution) /
        ((delta_z * blend_sin + second_cos * blend_cos) * second_correction * second_distance +
            1.0);

    FT_DOUBLE_AT(first_record, 48) += first_step * first_correction;
    FT_DOUBLE_AT(first_record, 120) -= first_step * blend_sin;
    FT_DOUBLE_AT(first_record, 128) += first_step * blend_cos;
    quantized = ft_sim_compare_double_to_zero(first_step);
    FT_DOUBLE_AT(first_record, 104) += ((double)quantized * blend_sin) * -0.25;
    quantized = ft_sim_compare_double_to_zero(first_step);
    FT_DOUBLE_AT(first_record, 112) += ((double)quantized * blend_cos) * 0.25;
    FT_DOUBLE_AT(second_record, 48) -= delta_z * second_correction;
    FT_DOUBLE_AT(second_record, 120) += blend_sin * delta_z;
    FT_DOUBLE_AT(second_record, 128) -= delta_z * blend_cos;
    quantized = ft_sim_compare_double_to_zero(delta_z);
    FT_DOUBLE_AT(second_record, 104) += ((double)quantized * blend_sin) * 0.25;
    quantized = ft_sim_compare_double_to_zero(delta_z);
    FT_DOUBLE_AT(second_record, 112) += ((double)quantized * blend_cos) * -0.25;
    return 1;
}

