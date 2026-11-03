/**
 * @file apply_script_player_transform_delta.c
 * @brief Impulsion de choc d'une voiture contre le bord de piste.
 *
 * Fichier d'origine établi par sa réserve de constantes (MSVC 4.2 garde une copie de chaque
 * constante par fichier) : 0x00479338-0x0047937F (0,3, 0,0, 2,0, 0,5, 0,1,
 * -0,1, 1,0, -0,25, 0,25) ; 0,0 et 2,0 répètent les réserves voisines.
 */
#include "game/application/apply_script_player_transform_delta.h"
#include "platform/ft_math.h"

/**
 * @brief Côté d'un point par rapport à une direction donnée par son sinus et son cosinus.
 * @param x Abscisse du point.
 * @param z Profondeur du point.
 * @param sine Sinus de la direction.
 * @param cosine Cosinus de la direction.
 * @return Valeur positive d'un côté, négative de l'autre, nulle sur la droite.
 */
static __inline double compute_delta_side(double x, double z, double sine, double cosine)
{
    return z * cosine - x * sine;
}

/* Origine : 0x0040F630 ApplyScriptPlayerTransformDelta. */
/* Impulsion de choc d'une voiture contre le bord de piste au point (target_x, target_z) ;
 * contact_impulse reçoit son intensité. Les produits répétés et les appels de signe gardent
 * l'ordre x87 et les arrondis de l'original. */
/**
 * @brief Impulsion de choc d'une voiture contre le bord de piste au point (target_x, target_z)
 *        (voir apply_script_player_transform_delta.h).
 */
int32_t ft_app_apply_car_barrier_contact_impulse(
    FtCarContactBody *record,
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
    int32_t quantized_x;
    int32_t first_gate;
    int32_t quantized_z;

    radius = record->elasticity * 0.3;
    delta_x = target_x - record->position_x;
    delta_z = target_z - record->position_z;
    if (delta_z == 0.0 && delta_x == 0.0) {
        target_angle = 0.0;
    } else {
        target_angle = ft_atan2(delta_z, delta_x);
    }
    distance = sqrt(delta_x * delta_x + delta_z * delta_z);
    blend_cos = ft_cos(blend_angle);
    blend_sin = ft_sin(blend_angle);
    first_gate = ft_sim_compare_double_to_zero(compute_delta_side(delta_x, delta_z, blend_sin, blend_cos));

    target_sin = ft_sin(target_angle);
    projected_a = record->velocity_x -
        (record->angular_velocity * distance) * target_sin;
    target_cos = ft_cos(target_angle);
    projected_b = ((record->angular_velocity * distance) * target_cos +
        record->velocity_z) * blend_cos;
    projected_a *= blend_sin;
    if (first_gate != ft_sim_compare_double_to_zero(projected_b - projected_a)) {
        return 0;
    }

    impulse = -(projected_a - projected_b);
    correction = ft_cos(blend_angle - target_angle) / record->inertia *
        record->mass;
    correction *= distance;
    record->contact_impulse = fabs(impulse);
    correction *= 2.0;
    correction *= 0.5;
    if (correction > 0.1) {
        correction = 0.1;
    }
    if (correction < -0.1) {
        correction = -0.1;
    }

    /* 0040F7D8-0040F7FC : le rayon pondère le numérateur, la projection sur la
     * direction pondère le dénominateur. */
    step = (-(1.0 + radius) * impulse) /
        ((blend_sin * target_sin + target_cos * blend_cos) * correction * distance +
            1.0);
    record->angular_velocity += step * correction;
    record->velocity_x -= step * blend_sin;
    record->velocity_z += step * blend_cos;
    quantized_x = ft_sim_compare_double_to_zero(step);
    record->position_x += ((double)quantized_x * blend_sin) * -0.25;
    quantized_z = ft_sim_compare_double_to_zero(step);
    record->position_z += ((double)quantized_z * blend_cos) * 0.25;
    return 1;
}

