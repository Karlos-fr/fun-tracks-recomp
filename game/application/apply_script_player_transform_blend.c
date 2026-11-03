/**
 * @file apply_script_player_transform_blend.c
 * @brief Impulsion de choc entre deux voitures.
 *
 * Fichier d'origine établi par sa réserve de constantes (MSVC 4.2 garde une copie de chaque
 * constante par fichier) : 0x00479300-0x00479327 (0,0, 2,0, 1,0, -0,25, 0,25) ;
 * son 0,0 se répète dans le fichier suivant, en 0x00479328.
 */
#include "game/application/apply_script_player_transform_blend.h"
#include "platform/ft_math.h"

/*
 * Impulsion de choc entre deux voitures au point de contact (vitesses et rotation).
 *
 * Probable original compilation unit: 0x0040EB60-0x0040F8A0
 */

/* Origine : 0x0040EB60 ApplyScriptPlayerTransformBlend. */
/* Applique aux deux voitures l'impulsion du choc au point (target_x, target_z), selon l'angle
 * du contact ; écrit l'intensité dans contact_impulse. Renvoie 0 si les voitures s'éloignent.
 * Garder les deux appels de signe par pas et le groupement des produits de l'original. */
/**
 * @brief Applique aux deux voitures l'impulsion du choc au point (target_x, target_z), selon l'angle du
 *        contact (voir apply_script_player_transform_blend.h).
 */
int32_t ft_app_apply_car_pair_contact_impulse(
    FtCarContactBody *first_record,
    FtCarContactBody *second_record,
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

    radius_product = first_record->elasticity * second_record->elasticity;
    delta_x = target_x - first_record->position_x;
    delta_z = target_z - first_record->position_z;
    if (delta_z == 0.0 && delta_x == 0.0) {
        first_angle = 0.0;
    } else {
        first_angle = ft_atan2(delta_z, delta_x);
    }
    first_distance = sqrt(delta_x * delta_x + delta_z * delta_z);
    blend_cos = ft_cos(blend_angle);
    blend_sin = ft_sin(blend_angle);
    first_gate = ft_sim_compare_double_to_zero(delta_z * blend_cos - delta_x * blend_sin);

    delta_x = target_x - second_record->position_x;
    delta_z = target_z - second_record->position_z;
    if (delta_z == 0.0 && delta_x == 0.0) {
        second_angle = 0.0;
    } else {
        second_angle = ft_atan2(delta_z, delta_x);
    }
    second_distance = sqrt(delta_x * delta_x + delta_z * delta_z);
    first_sin = ft_sin(first_angle);
    projected_first_x = first_record->velocity_x -
        first_record->angular_velocity * first_distance * first_sin;
    first_cos = ft_cos(first_angle);
    projected_first_z = (first_record->angular_velocity * first_distance) * first_cos +
        first_record->velocity_z;
    delta_z = ft_sin(second_angle);
    projected_second_x = second_record->velocity_x -
        delta_z * second_record->angular_velocity * second_distance;
    second_cos = ft_cos(second_angle);
    projected_second_z = second_cos * second_record->angular_velocity * second_distance +
        second_record->velocity_z;
    impulse = (projected_first_x - projected_second_x) * blend_sin;
    if (ft_sim_compare_double_to_zero((projected_first_z - projected_second_z) * blend_cos - impulse) != first_gate) {
        return 0;
    }

    impulse = (projected_second_x * blend_sin - projected_second_z * blend_cos) -
        (blend_sin * projected_first_x - blend_cos * projected_first_z);
    first_record->contact_impulse = fabs(impulse);
    second_record->contact_impulse = first_record->contact_impulse;
    first_correction = ft_cos(blend_angle - first_angle) / first_record->inertia *
        first_record->mass;
    first_correction *= first_distance;
    first_correction *= 2.0;
    second_correction = ft_cos(blend_angle - second_angle) / second_record->inertia *
        second_record->mass;
    second_correction *= second_distance;
    second_correction *= 2.0;
    mass_sum = second_record->mass + first_record->mass;
    restitution = 1.0 + radius_product;
    /* Le changement de signe porte sur l'impulsion pondérée, avant la restitution. */
    first_step = (second_record->mass / mass_sum * impulse * -restitution) /
        ((blend_sin * first_sin + first_cos * blend_cos) * first_distance * first_correction +
            1.0);
    delta_z = (first_record->mass / mass_sum * impulse * -restitution) /
        ((delta_z * blend_sin + second_cos * blend_cos) * second_correction * second_distance +
            1.0);

    first_record->angular_velocity += first_step * first_correction;
    first_record->velocity_x -= first_step * blend_sin;
    first_record->velocity_z += first_step * blend_cos;
    quantized = ft_sim_compare_double_to_zero(first_step);
    first_record->position_x += ((double)quantized * blend_sin) * -0.25;
    quantized = ft_sim_compare_double_to_zero(first_step);
    first_record->position_z += ((double)quantized * blend_cos) * 0.25;
    second_record->angular_velocity -= delta_z * second_correction;
    second_record->velocity_x += blend_sin * delta_z;
    second_record->velocity_z -= delta_z * blend_cos;
    quantized = ft_sim_compare_double_to_zero(delta_z);
    second_record->position_x += ((double)quantized * blend_sin) * 0.25;
    quantized = ft_sim_compare_double_to_zero(delta_z);
    second_record->position_z += ((double)quantized * blend_cos) * -0.25;
    return 1;
}

