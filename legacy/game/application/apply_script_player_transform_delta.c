/* Original source file proven by its compiler constant pool (MSVC 4.2 keeps one
 * copy of a constant per object): pool 0x00479338-0x0047937F (0.3, 0.0, 2.0,
 * 0.5, 0.1, -0.1, 1.0, -0.25, 0.25); 0.0 and 2.0 repeat the neighbouring pools. */
#include "application/apply_script_player_transform_delta.h"

/* Side of a point relative to a direction (sine, cosine). */
static __inline double ScriptDeltaSide(double x, double z, double sine, double cosine)
{
    return z * cosine - x * sine;
}

/* Origine : 0x0040F630 ApplyScriptPlayerTransformDelta. */
/* Pointer plus three doubles: caller0040F8A0 pushes/releases0x1C bytes.
 * Slot+1B8 receives the absolute projection impulse. Repeated products and
 * sign calls preserve the original x87 order and rounding points. */
long ft_app_apply_script_player_transform_delta(
    unsigned char *record,
    double target_x,
    double target_z,
    double blend_angle)
{
    double delta_z;
    double target_angle;
    double delta_x;
    double correction;
    double radius;
    double target_sin;
    double target_cos;
    double blend_cos;
    double blend_sin;
    double projected_a;
    double projected_b;
    double impulse;
    double distance;
    double step;
    long quantized_x;
    long first_gate;
    long quantized_z;

    radius = FT_DOUBLE_AT(record, 16) * 0.3;
    delta_x = target_x - FT_DOUBLE_AT(record, 104);
    delta_z = target_z - FT_DOUBLE_AT(record, 112);
    if (delta_z == 0.0 && delta_x == 0.0) {
        target_angle = 0.0;
    } else {
        target_angle = atan2(delta_z, delta_x);
    }
    distance = sqrt(delta_x * delta_x + delta_z * delta_z);
    blend_cos = cos(blend_angle);
    blend_sin = sin(blend_angle);
    first_gate = ft_sim_compare_double_to_zero(ScriptDeltaSide(delta_x, delta_z, blend_sin, blend_cos));

    target_sin = sin(target_angle);
    projected_a = FT_DOUBLE_AT(record, 120) -
        (FT_DOUBLE_AT(record, 48) * distance) * target_sin;
    target_cos = cos(target_angle);
    projected_b = ((FT_DOUBLE_AT(record, 48) * distance) * target_cos +
        FT_DOUBLE_AT(record, 128)) * blend_cos;
    projected_a *= blend_sin;
    if (first_gate != ft_sim_compare_double_to_zero(projected_b - projected_a)) {
        return 0;
    }

    impulse = -(projected_a - projected_b);
    correction = cos(blend_angle - target_angle) / FT_DOUBLE_AT(record, 8) *
        FT_DOUBLE_AT(record, 0);
    correction *= distance;
    FT_DOUBLE_AT(record, 440) = fabs(impulse);
    correction *= 2.0;
    correction *= 0.5;
    if (correction > 0.1) {
        correction = 0.1;
    }
    if (correction < -0.1) {
        correction = -0.1;
    }

    /* 0040F7D8-0040F7FC: radius weights the numerator; the directional
     * projection weights the denominator. Keep the negative factor grouped. */
    step = (-(1.0 + radius) * impulse) /
        ((blend_sin * target_sin + target_cos * blend_cos) * correction * distance +
            1.0);
    FT_DOUBLE_AT(record, 48) += step * correction;
    FT_DOUBLE_AT(record, 120) -= step * blend_sin;
    FT_DOUBLE_AT(record, 128) += step * blend_cos;
    quantized_x = ft_sim_compare_double_to_zero(step);
    FT_DOUBLE_AT(record, 104) += ((double)quantized_x * blend_sin) * -0.25;
    quantized_z = ft_sim_compare_double_to_zero(step);
    FT_DOUBLE_AT(record, 112) += ((double)quantized_z * blend_cos) * 0.25;
    return 1;
}

