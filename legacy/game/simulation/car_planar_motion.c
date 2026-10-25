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
#include "simulation/car_planar_motion.h"

/* Origine : 0x0040E5F0 UpdateCarPlanarMotion. */
void __cdecl ft_sim_update_car_planar_motion(FtPlanarMotionState *p, long bypass_forces, double gravity_scale)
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

    drive = p->drive_force_d8;
    target_rate = p->heading_28;
    if (bypass_forces == 0) {
        normal_factor = cos(p->slope_x_b4) * cos(p->slope_z_bc);
        p->grip_force_e0 = p->grip_c4 * p->mass_00 * normal_factor * 9.81;
        p->friction_force_e8 = p->friction_cc * p->mass_00 * normal_factor * 9.81;
        p->forward_speed_98 = cos(p->heading_28) * p->velocity_x_78 +
            sin(p->heading_28) * p->velocity_z_80;

        if (p->sliding_d4 == 0) {
            target_rate = tan(p->steering_ac) / (p->axle_a_18 + p->axle_b_20) * p->forward_speed_98;
            response_limit = p->grip_force_e0 / p->turn_divisor_08 * (1.0 / 24.0);
        } else {
            if (p->velocity_z_80 == 0.0 && p->velocity_x_78 == 0.0) {
                velocity_angle = 0.0;
            } else {
                velocity_angle = atan2(p->velocity_z_80, p->velocity_x_78);
            }
            speed = sqrt(p->velocity_z_80 * p->velocity_z_80 + p->velocity_x_78 * p->velocity_x_78);
            target_rate = sin(target_rate - velocity_angle) * speed * 0.2;
            response_limit = p->grip_force_e0 / p->turn_divisor_08 * (1.0 / 36.0);
        }

        if (fabs(p->yaw_rate_30 - target_rate) <= response_limit) {
            p->yaw_rate_30 = target_rate;
        } else if (p->yaw_rate_30 < target_rate) {
            p->yaw_rate_30 += response_limit;
        } else {
            p->yaw_rate_30 -= response_limit;
        }
        p->limited_a8 = 0;
        p->heading_28 += p->yaw_rate_30 * (1.0 / 72.0);

        if (p->sliding_d4 == 0) {
            if (p->grip_force_e0 <= drive) {
                drive = p->grip_force_e0;
                p->limited_a8 = 1;
            }
            longitudinal_accel = drive / p->mass_00 + sin(p->slope_x_b4) * gravity_scale * 9.81;
            cos_heading = cos(p->heading_28);
            side_cos = cos(p->heading_28 + 1.570798);
            /* The sideways slope component is grouped before the gravity scale:
             * MSVC 4.2 otherwise multiplies by gravity_scale first. */
            p->velocity_x_78 += (cos_heading * longitudinal_accel + (side_cos * sin(p->slope_z_bc)) * gravity_scale * 9.81) * (1.0 / 72.0);
            sin_heading = sin(p->heading_28);
            target_rate = sin(p->heading_28 + 1.570798);
            p->velocity_z_80 += (sin_heading * longitudinal_accel + (target_rate * sin(p->slope_z_bc)) * gravity_scale * 9.81) * (1.0 / 72.0);
            lateral_speed = p->velocity_z_80 * target_rate + p->velocity_x_78 * side_cos;
            friction_step = p->friction_force_e8 / p->mass_00 * (1.0 / 72.0);
            p->lateral_speed_a0 = lateral_speed;
            if (fabs(lateral_speed) < friction_step) friction_step = fabs(lateral_speed);
            if (lateral_speed < 0.0) friction_step = -friction_step;
            p->velocity_x_78 -= friction_step * side_cos;
            p->velocity_z_80 -= friction_step * target_rate;
        } else {
            double perpendicular;
            double slope_sin_z;
            double slope_sin_x;
            perpendicular = p->heading_28 + 1.570798;
            slope_sin_z = sin(p->slope_z_bc);
            slope_sin_x = sin(p->slope_x_b4);
            cos_heading = cos(p->heading_28);
            p->velocity_x_78 += (cos_heading * slope_sin_x * 9.81 + cos(perpendicular) * slope_sin_z * 9.81) * gravity_scale * (1.0 / 72.0);
            sin_heading = sin(p->heading_28);
            p->velocity_z_80 += (sin_heading * slope_sin_x * 9.81 + sin(perpendicular) * slope_sin_z * 9.81) * gravity_scale * (1.0 / 72.0);
            friction_step = p->friction_force_e8 / p->mass_00 * (1.0 / 72.0);
            if (friction_step > speed) friction_step = speed;
            p->velocity_x_78 -= cos(velocity_angle) * friction_step;
            p->velocity_z_80 -= sin(velocity_angle) * friction_step;
        }
        pitch_tan = tan(p->slope_x_b4);
        roll_tan = tan(p->slope_z_bc);
        p->position_x_68 += cos(atan(cos_heading * pitch_tan + sin_heading * roll_tan)) * p->velocity_x_78 * (1.0 / 72.0);
        p->position_z_70 += cos(atan(sin_heading * pitch_tan + cos_heading * roll_tan)) * p->velocity_z_80 * (1.0 / 72.0);
    } else {
        p->lateral_speed_a0 = sin(p->heading_28 + 1.570798) * p->velocity_z_80 + cos(p->heading_28 + 1.570798) * p->velocity_x_78;
        p->forward_speed_98 = cos(p->heading_28) * p->velocity_x_78 + sin(p->heading_28) * p->velocity_z_80;
        p->grip_force_e0 = 0.0;
        p->friction_force_e8 = 0.0;
        p->limited_a8 = 1;
        p->heading_28 += p->yaw_rate_30 * (1.0 / 72.0);
        p->position_x_68 += cos(atan(tan(p->slope_x_b4) * cos(p->heading_28) + sin(p->heading_28) * tan(p->slope_z_bc))) * p->velocity_x_78 * (1.0 / 72.0);
        p->position_z_70 += cos(atan(tan(p->slope_x_b4) * sin(p->heading_28) + cos(p->heading_28) * tan(p->slope_z_bc))) * p->velocity_z_80 * (1.0 / 72.0);
    }
}
