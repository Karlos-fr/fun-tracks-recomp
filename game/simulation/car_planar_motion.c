/* Audit 2026-10-17: reconstructed bodies 0x0040E5F0-0x0040EB5B inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/*
 * Updates planar car motion from forces, steering and surface orientation.
 *
 * Original object boundary remains unproven.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 * Preserve local declaration order and recorded floating-point constants.
 */
#include <math.h>
#include "game/simulation/car_planar_motion.h"
#include "game/application/race_session_loading.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/world_asset_loading.h"
#include "game/simulation/active_car_auxiliary_position.h"

/* Origine : 0x0040E5F0 UpdateCarPlanarMotion. */
void __cdecl ft_sim_update_car_planar_motion(FtSimCarBody *p, int32_t bypass_forces, double gravity_scale)
{
    /* Reused as sin(heading + 1.570798) after the yaw-rate update.
     * This reuse reproduces the original S+0x14 lifetime, not a type pun. */
    double target_rate;
    double drive;
    double response_limit;
    /* Keep side_cos before friction_step: affects the final x87 operand order. */
    double side_cos;
    double speed;
    double velocity_angle;
    double cos_heading;
    double sin_heading;
    double friction_step;
    double longitudinal_accel;
    double normal_factor;
    double lateral_speed;
    /* roll_tan before pitch_tan: decides which slope product is formed first. */
    double roll_tan;
    double pitch_tan;

    drive = p->drive_force;
    target_rate = p->heading_rad;
    if (bypass_forces == 0) {
        normal_factor = cos(p->slope_forward_rad) * cos(p->slope_side_rad);
        p->grip_force = p->grip_coefficient * p->mass_kg * normal_factor * 9.81;
        p->friction_force = p->friction_coefficient * p->mass_kg * normal_factor * 9.81;
        p->forward_speed_mps = cos(p->heading_rad) * p->velocity_x_mps +
            sin(p->heading_rad) * p->velocity_z_mps;

        if (p->is_sliding == 0) {
            target_rate = tan(p->steering_rad) / (p->front_axle_length_m + p->rear_axle_length_m) * p->forward_speed_mps;
            response_limit = p->grip_force / p->yaw_inertia * (1.0 / 24.0);
        } else {
            if (p->velocity_z_mps == 0.0 && p->velocity_x_mps == 0.0) {
                velocity_angle = 0.0;
            } else {
                velocity_angle = atan2(p->velocity_z_mps, p->velocity_x_mps);
            }
            speed = sqrt(p->velocity_z_mps * p->velocity_z_mps + p->velocity_x_mps * p->velocity_x_mps);
            target_rate = sin(target_rate - velocity_angle) * speed * 0.2;
            response_limit = p->grip_force / p->yaw_inertia * (1.0 / 36.0);
        }

        if (fabs(p->yaw_rate_rad - target_rate) <= response_limit) {
            p->yaw_rate_rad = target_rate;
        } else if (p->yaw_rate_rad < target_rate) {
            p->yaw_rate_rad += response_limit;
        } else {
            p->yaw_rate_rad -= response_limit;
        }
        p->is_drive_limited = 0;
        p->heading_rad += p->yaw_rate_rad * (1.0 / 72.0);

        if (p->is_sliding == 0) {
            if (p->grip_force <= drive) {
                drive = p->grip_force;
                p->is_drive_limited = 1;
            }
            longitudinal_accel = drive / p->mass_kg + sin(p->slope_forward_rad) * gravity_scale * 9.81;
            cos_heading = cos(p->heading_rad);
            side_cos = cos(p->heading_rad + 1.570798);
            /* The sideways slope component is grouped before the gravity scale:
             * MSVC 4.2 otherwise multiplies by gravity_scale first. */
            p->velocity_x_mps += (cos_heading * longitudinal_accel + (side_cos * sin(p->slope_side_rad)) * gravity_scale * 9.81) * (1.0 / 72.0);
            sin_heading = sin(p->heading_rad);
            target_rate = sin(p->heading_rad + 1.570798);
            p->velocity_z_mps += (sin_heading * longitudinal_accel + (target_rate * sin(p->slope_side_rad)) * gravity_scale * 9.81) * (1.0 / 72.0);
            lateral_speed = p->velocity_z_mps * target_rate + p->velocity_x_mps * side_cos;
            friction_step = p->friction_force / p->mass_kg * (1.0 / 72.0);
            p->lateral_speed_mps = lateral_speed;
            if (fabs(lateral_speed) < friction_step) friction_step = fabs(lateral_speed);
            if (lateral_speed < 0.0) friction_step = -friction_step;
            p->velocity_x_mps -= friction_step * side_cos;
            p->velocity_z_mps -= friction_step * target_rate;
        } else {
            double perpendicular;
            double slope_sin_z;
            double slope_sin_x;
            perpendicular = p->heading_rad + 1.570798;
            slope_sin_z = sin(p->slope_side_rad);
            slope_sin_x = sin(p->slope_forward_rad);
            cos_heading = cos(p->heading_rad);
            p->velocity_x_mps += (cos_heading * slope_sin_x * 9.81 + cos(perpendicular) * slope_sin_z * 9.81) * gravity_scale * (1.0 / 72.0);
            sin_heading = sin(p->heading_rad);
            p->velocity_z_mps += (sin_heading * slope_sin_x * 9.81 + sin(perpendicular) * slope_sin_z * 9.81) * gravity_scale * (1.0 / 72.0);
            friction_step = p->friction_force / p->mass_kg * (1.0 / 72.0);
            if (friction_step > speed) friction_step = speed;
            p->velocity_x_mps -= cos(velocity_angle) * friction_step;
            p->velocity_z_mps -= sin(velocity_angle) * friction_step;
        }
        pitch_tan = tan(p->slope_forward_rad);
        roll_tan = tan(p->slope_side_rad);
        p->position_x_m += cos(atan(cos_heading * pitch_tan + sin_heading * roll_tan)) * p->velocity_x_mps * (1.0 / 72.0);
        p->position_z_m += cos(atan(sin_heading * pitch_tan + cos_heading * roll_tan)) * p->velocity_z_mps * (1.0 / 72.0);
    } else {
        p->lateral_speed_mps = sin(p->heading_rad + 1.570798) * p->velocity_z_mps + cos(p->heading_rad + 1.570798) * p->velocity_x_mps;
        p->forward_speed_mps = cos(p->heading_rad) * p->velocity_x_mps + sin(p->heading_rad) * p->velocity_z_mps;
        p->grip_force = 0.0;
        p->friction_force = 0.0;
        p->is_drive_limited = 1;
        p->heading_rad += p->yaw_rate_rad * (1.0 / 72.0);
        p->position_x_m += cos(atan(tan(p->slope_forward_rad) * cos(p->heading_rad) + sin(p->heading_rad) * tan(p->slope_side_rad))) * p->velocity_x_mps * (1.0 / 72.0);
        p->position_z_m += cos(atan(tan(p->slope_forward_rad) * sin(p->heading_rad) + cos(p->heading_rad) * tan(p->slope_side_rad))) * p->velocity_z_mps * (1.0 / 72.0);
    }
}
