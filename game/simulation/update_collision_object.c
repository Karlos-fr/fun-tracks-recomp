/**
 * @file update_collision_object.c
 * @brief Objets de collision (0x00429A40).
 *
 * Fichier d'origine : réserve 0x00479E70-0x00479F27 ; son 0,0 inutilisé (0x00479EB8) se répète dans
 * ft_sim_adjust_collision_vector_pair et ft_sim_update_world_object_sound_voices, qui étaient donc
 * dans leurs propres fichiers.
 */
#include "game/simulation/car_collision_spatial_kernel.h"
#include "game/audio/audio.h"
#include "platform/ft_math.h"
#include "game/simulation/update_collision_object.h"
#include "game/data/global_data_links.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/world_asset_loading.h"
#include "game/simulation/active_car_surface_effect.h"
#include "game/simulation/animated_object.h"
#include "game/simulation/dynamic_world_object_update.h"
#include "game/simulation/race_timing_reset.h"

/* Coins (x, z) de la voiture (0 à 7) puis du carré de l'objet (8 à 15), passés au test de
 * recouvrement ft_sim_compute_collision_object_orientation_response.
 * Origine : 0x004CD848 g_FtObservedAbsoluteData_004CD848. */
FtPoint2f g_sim_collision_overlap_quads[8];

/* Objet de collision et corps de voiture à un décalage d'octets de leur table (pas 0x98 et 0x1D0). */
#define COLLISION_OBJECT(offset) ((FtSimCollisionObject *)(void *)(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + (offset)))
#define CAR_BODY(offset) ((FtSimCarBody *)(void *)(FT_UPDATE_COLLISION_OBJECT_BODIES_29A40 + (offset)))

/* Origine : 0x00429A40 UpdateCollisionObject. */
/** Avance les objets de collision : contacts avec les voitures, mouvement, mise à
 *  jour de leurs objets spatiaux et effets du genre 4. */
void ft_sim_update_collision_object(void)
{
    FtAnimatedObjectTransform *transform;
    int object_index;
    int car_index;
    int32_t car_offset;
    int32_t object_offset;
    int32_t body_offset;
    FtSimCollisionObject *object;
    FtSimCar *car;
    int32_t sound_value;
    int32_t sprite_offset;
    int32_t frame;
    int32_t effect_frames;
    const FtSimTrackContact *probe;
    FtCollisionContact car_contact;
    FtCollisionContact object_contact;
    double vector_pair[6];
    double angular_rate;
    double cosine_product;
    double dy;
    double dz;
    double dx;
    double ex;
    double ey;
    double ez;

    object_index = 0;
    if (g_sim_collision_object_count > 0) {
        object_offset = 0;
        do {
            object = COLLISION_OBJECT(object_offset);
            if (object->is_moving == 0) {
                car_index = 0;
                if (g_sim_active_car_count > 0) {
                    body_offset = 0;
                    car_offset = 0;
                    do {
                        if (fabs(((FtSimCar *)(FT_UPDATE_COLLISION_OBJECT_CARS_29A40 + car_offset))->position_y -
                                 COLLISION_OBJECT(object_offset)->position_y) < 50.0) {
                            car = (FtSimCar *)(void *)(FT_UPDATE_COLLISION_OBJECT_CARS_29A40 + car_offset);
                            if (car->is_recovering_fall == 0 && car->is_recovering_crash == 0 && car->is_recovering_drowned == 0) {
                                object = COLLISION_OBJECT(object_offset);
                                if (fabs(car->position_x - object->position_x) < 150.0 &&
                                    fabs(car->position_z - object->position_z) < 150.0) {
                                    cosine_product = ft_cos(car->heading_rad) * car->body_corner_x[0];
                                    g_sim_collision_overlap_quads[0].x = (float)(cosine_product -
                                        ft_sin(car->heading_rad) * car->body_corner_z[0] + car->position_x);
                                    cosine_product = ft_cos(car->heading_rad) * car->body_corner_z[0];
                                    g_sim_collision_overlap_quads[0].y = (float)(ft_sin(car->heading_rad) *
                                        car->body_corner_x[0] + cosine_product + car->position_z);
                                    cosine_product = ft_cos(car->heading_rad) * car->body_corner_x[1];
                                    g_sim_collision_overlap_quads[1].x = (float)(cosine_product -
                                        ft_sin(car->heading_rad) * car->body_corner_z[1] + car->position_x);
                                    cosine_product = ft_cos(car->heading_rad) * car->body_corner_z[1];
                                    g_sim_collision_overlap_quads[1].y = (float)(ft_sin(car->heading_rad) *
                                        car->body_corner_x[1] + cosine_product + car->position_z);
                                    cosine_product = ft_cos(car->heading_rad) * car->body_corner_x[2];
                                    g_sim_collision_overlap_quads[2].x = (float)(cosine_product -
                                        ft_sin(car->heading_rad) * car->body_corner_z[2] + car->position_x);
                                    cosine_product = ft_cos(car->heading_rad) * car->body_corner_z[2];
                                    g_sim_collision_overlap_quads[2].y = (float)(ft_sin(car->heading_rad) *
                                        car->body_corner_x[2] + cosine_product + car->position_z);
                                    cosine_product = ft_cos(car->heading_rad) * car->body_corner_x[3];
                                    g_sim_collision_overlap_quads[3].x = (float)(cosine_product -
                                        ft_sin(car->heading_rad) * car->body_corner_z[3] + car->position_x);
                                    cosine_product = ft_cos(car->heading_rad) * car->body_corner_z[3];
                                    g_sim_collision_overlap_quads[3].y = (float)(ft_sin(car->heading_rad) *
                                        car->body_corner_x[3] + cosine_product + car->position_z);
                                    g_sim_collision_overlap_quads[4].x = (float)(object->position_x - 30.0);
                                    g_sim_collision_overlap_quads[4].y = (float)(object->position_z - 30.0);
                                    g_sim_collision_overlap_quads[5].x = (float)(object->position_x + 30.0);
                                    g_sim_collision_overlap_quads[5].y = (float)(object->position_z - 30.0);
                                    g_sim_collision_overlap_quads[6].x = (float)(object->position_x + 30.0);
                                    g_sim_collision_overlap_quads[6].y = (float)(object->position_z + 30.0);
                                    g_sim_collision_overlap_quads[7].x = (float)(object->position_x - 30.0);
                                    g_sim_collision_overlap_quads[7].y = (float)(object->position_z + 30.0);
                                    if (ft_sim_compute_collision_object_orientation_response(g_sim_collision_overlap_quads, 4,
                                            g_sim_collision_overlap_quads + 4, 4) != 0) {
                                        car = (FtSimCar *)(void *)(FT_UPDATE_COLLISION_OBJECT_CARS_29A40 + car_offset);
                                        car_contact.coordinate_x_00 = car->position_x;
                                        car_contact.coordinate_z_08 = car->position_z;
                                        car_contact.response_x_10 = car->mean_axle_velocity_x;
                                        car_contact.response_z_18 = car->mean_axle_velocity_z;
                                        car_contact.response_20 = CAR_BODY(body_offset)->yaw_rate_rad;
                                        car_contact.scale_28 = car->collision_mass;
                                        car_contact.divisor_2c = car->collision_inertia;
                                        car_contact.magnitude_30 = car->collision_impulse;
                                        object = COLLISION_OBJECT(object_offset);
                                        object_contact.coordinate_x_00 = object->position_x;
                                        object_contact.coordinate_z_08 = object->position_z;
                                        object_contact.response_x_10 = object->contact_response_x;
                                        object_contact.response_z_18 = object->contact_response_z;
                                        object_contact.response_20 = object->contact_response;
                                        object_contact.scale_28 = object->contact_scale;
                                        object_contact.divisor_2c = object->contact_divisor;
                                        object_contact.magnitude_30 = object->contact_magnitude;
                                        if (ft_sim_compute_collision_object_contact_response(&car_contact, &object_contact) != 0) {
                                            ((FtSimCar *)(FT_UPDATE_COLLISION_OBJECT_CARS_29A40 + car_offset))->position_x = car_contact.coordinate_x_00;
                                            ((FtSimCar *)(FT_UPDATE_COLLISION_OBJECT_CARS_29A40 + car_offset))->position_z = car_contact.coordinate_z_08;
                                            CAR_BODY(body_offset)->yaw_rate_rad = car_contact.response_20;
                                            ((FtSimCar *)(FT_UPDATE_COLLISION_OBJECT_CARS_29A40 + car_offset))->collision_mass = car_contact.scale_28;
                                            ((FtSimCar *)(FT_UPDATE_COLLISION_OBJECT_CARS_29A40 + car_offset))->collision_inertia = car_contact.divisor_2c;
                                            ((FtSimCar *)(FT_UPDATE_COLLISION_OBJECT_CARS_29A40 + car_offset))->collision_impulse = car_contact.magnitude_30;
                                            COLLISION_OBJECT(object_offset)->position_x = object_contact.coordinate_x_00;
                                            COLLISION_OBJECT(object_offset)->position_z = object_contact.coordinate_z_08;
                                            COLLISION_OBJECT(object_offset)->contact_response_x = object_contact.response_x_10;
                                            COLLISION_OBJECT(object_offset)->contact_response_z = object_contact.response_z_18;
                                            COLLISION_OBJECT(object_offset)->contact_response = object_contact.response_20;
                                            COLLISION_OBJECT(object_offset)->contact_scale = object_contact.scale_28;
                                            COLLISION_OBJECT(object_offset)->contact_divisor = object_contact.divisor_2c;
                                            COLLISION_OBJECT(object_offset)->contact_magnitude = object_contact.magnitude_30;
                                            COLLISION_OBJECT(object_offset)->velocity_x = object_contact.response_x_10;
                                            cosine_product = (ft_math_draw_random_unit() * 2.0) + 2.0;
                                            COLLISION_OBJECT(object_offset)->velocity_y = cosine_product;
                                            COLLISION_OBJECT(object_offset)->velocity_z = object_contact.response_z_18;
                                            COLLISION_OBJECT(object_offset)->is_moving = 1;
                                            object = COLLISION_OBJECT(object_offset);
                                            object->angular_velocity_x = object->contact_magnitude * 5.0f;
                                            object = COLLISION_OBJECT(object_offset);
                                            object->angular_velocity_y = object->contact_magnitude * 5.0f;
                                            object = COLLISION_OBJECT(object_offset);
                                            object->angular_velocity_z = object->contact_magnitude * 5.0f;
                                            if (car_contact.magnitude_30 > 10.0f) {
                                                sound_value = (int32_t)((fabs(car_contact.magnitude_30) -
                                                    10.0) * 3000.0);
                                                if (sound_value > 65536) sound_value = 65536;
                                                car = (FtSimCar *)(void *)(FT_UPDATE_COLLISION_OBJECT_CARS_29A40 + car_offset);
                                                ft_sound_start_positional_sound(0, 2, 1, 0, sound_value, FT_SOUND_RATE_HZ, 0,
                                                    (float)(int32_t)car->position_x, (float)(int32_t)car->position_z);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        body_offset += FT_UPDATE_COLLISION_OBJECT_BODY_STRIDE_29A40;
                        car_offset += FT_UPDATE_COLLISION_OBJECT_CAR_STRIDE_29A40;
                        car_index++;
                    } while (car_index < g_sim_active_car_count);
                }
            } else {
                double ground_height;
                double speed;
                object->velocity_x *= 0.99;
                COLLISION_OBJECT(object_offset)->velocity_y -= 0.4;
                COLLISION_OBJECT(object_offset)->velocity_z *= 0.99;
                object = COLLISION_OBJECT(object_offset);
                object->angle_x = object->angular_velocity_x + object->angle_x;
                object = COLLISION_OBJECT(object_offset);
                object->angle_y = object->angular_velocity_y + object->angle_y;
                object = COLLISION_OBJECT(object_offset);
                object->angle_z = object->angular_velocity_z + object->angle_z;
                object = COLLISION_OBJECT(object_offset);
                if (0.0 > object->angle_x) object->angle_x += 3600.0;
                object = COLLISION_OBJECT(object_offset);
                if (object->angle_x > 3599.0) object->angle_x -= 3600.0;
                object = COLLISION_OBJECT(object_offset);
                if (0.0 > object->angle_y) object->angle_y += 3600.0;
                object = COLLISION_OBJECT(object_offset);
                if (object->angle_y > 3599.0) object->angle_y -= 3600.0;
                object = COLLISION_OBJECT(object_offset);
                if (0.0 > object->angle_z) object->angle_z += 3600.0;
                object = COLLISION_OBJECT(object_offset);
                if (object->angle_z > 3599.0) object->angle_z -= 3600.0;
                COLLISION_OBJECT(object_offset)->angular_velocity_x *= 0.98;
                COLLISION_OBJECT(object_offset)->angular_velocity_y *= 0.98;
                COLLISION_OBJECT(object_offset)->angular_velocity_z *= 0.98;
                object = COLLISION_OBJECT(object_offset);
                object->position_x = object->velocity_x + object->position_x;
                object = COLLISION_OBJECT(object_offset);
                object->position_y = object->velocity_y + object->position_y;
                object = COLLISION_OBJECT(object_offset);
                object->position_z = object->velocity_z + object->position_z;
                object = COLLISION_OBJECT(object_offset);
                if (0.0 > object->position_x) object->position_x = 0.0;
                object = COLLISION_OBJECT(object_offset);
                if (object->position_x > 51200.0) object->position_x = 51200.0;
                object = COLLISION_OBJECT(object_offset);
                if (object->position_y < (-10000.0)) object->position_y = -10000.0;
                object = COLLISION_OBJECT(object_offset);
                if (object->position_y > 10000.0) object->position_y = 10000.0;
                object = COLLISION_OBJECT(object_offset);
                if (0.0 > object->position_z) object->position_z = 0.0;
                object = COLLISION_OBJECT(object_offset);
                if (object->position_z > 51200.0) object->position_z = 51200.0;
                object = COLLISION_OBJECT(object_offset);
                probe = ft_sim_probe_track_contact((int32_t)object->position_x,
                    (int32_t)object->position_y + 150, (int32_t)object->position_z);
                if (probe->surface_code != -1) {
                    object = COLLISION_OBJECT(object_offset);
                    ground_height = -((((double)(probe->vertices[1][0] - probe->vertices[0][0]) -
                        (object->position_x - (double)probe->vertices[0][0])) * (double)probe->normal[0] +
                        ((double)(probe->vertices[1][2] - probe->vertices[0][2]) -
                        (object->position_z - (double)probe->vertices[0][2])) * (double)probe->normal[2] +
                        (double)(probe->vertices[1][1] - probe->vertices[0][1]) * (double)probe->normal[1]) / (double)probe->normal[1] +
                        (double)probe->vertices[0][1]);
                    ground_height += 15.0;
                    if (ground_height > object->position_y) {
                        speed = sqrt(object->velocity_x * object->velocity_x +
                            object->velocity_y * object->velocity_y + object->velocity_z * object->velocity_z);
                        if (speed > 2.0) {
                            dx = (double)(probe->vertices[0][0] - probe->vertices[1][0]);
                            dz = (double)(probe->vertices[0][2] - probe->vertices[1][2]);
                            dy = (double)(probe->vertices[0][1] - probe->vertices[1][1]);
                            ex = (double)(probe->vertices[2][0] - probe->vertices[1][0]);
                            ey = (double)(probe->vertices[2][1] - probe->vertices[1][1]);
                            ez = (double)(probe->vertices[2][2] - probe->vertices[1][2]);
                            vector_pair[0] = ez * dy - dz * ey;
                            vector_pair[1] = -(dz * ex - ez * dx);
                            vector_pair[2] = dx * ey - dy * ex;
                            vector_pair[3] = object->velocity_x;
                            vector_pair[4] = object->velocity_y;
                            vector_pair[5] = object->velocity_z;
                            ft_sim_adjust_collision_vector_pair(vector_pair);
                            COLLISION_OBJECT(object_offset)->velocity_x = vector_pair[3] * 0.9;
                            COLLISION_OBJECT(object_offset)->velocity_y = vector_pair[4] * 0.6;
                            COLLISION_OBJECT(object_offset)->velocity_z = vector_pair[5] * 0.9;
                            object = COLLISION_OBJECT(object_offset);
                            if (object->velocity_y > 20.0) object->velocity_y = 20.0;
                            angular_rate = speed * 5.0;
                            COLLISION_OBJECT(object_offset)->position_y = ground_height;
                            COLLISION_OBJECT(object_offset)->angular_velocity_x = angular_rate;
                            COLLISION_OBJECT(object_offset)->angular_velocity_y = angular_rate;
                            COLLISION_OBJECT(object_offset)->angular_velocity_z = angular_rate;
                        } else {
                            object->velocity_x = 0.0;
                            COLLISION_OBJECT(object_offset)->velocity_y = 0.0;
                            COLLISION_OBJECT(object_offset)->velocity_z = 0.0;
                            COLLISION_OBJECT(object_offset)->angular_velocity_x = 0.0;
                            COLLISION_OBJECT(object_offset)->angular_velocity_y = 0.0;
                            COLLISION_OBJECT(object_offset)->angular_velocity_z = 0.0;
                            COLLISION_OBJECT(object_offset)->is_moving = 0;
                        }
                    }
                }
                object = COLLISION_OBJECT(object_offset);
                transform = &g_sim_level_object_transforms[object->placement_index];
                transform->position_x = (int32_t)COLLISION_OBJECT(object_offset)->position_x;
                transform->position_y = (int32_t)COLLISION_OBJECT(object_offset)->position_y;
                transform->position_z = (int32_t)COLLISION_OBJECT(object_offset)->position_z;
                transform->angle_x = (int32_t)COLLISION_OBJECT(object_offset)->angle_x;
                transform->angle_y = (int32_t)COLLISION_OBJECT(object_offset)->angle_y;
                transform->angle_z = (int32_t)COLLISION_OBJECT(object_offset)->angle_z;
                if (ft_scene_move_world_object(transform) != 0)
                    ft_diag_debug_log("FEL VID LI_MOVEOBJECT COLLISION OBJECT\n");
            }
            object = COLLISION_OBJECT(object_offset);
            frame = (int32_t)object->smoke_frame;
            if (object->kind == 4) {
                effect_frames = object->smoke_period_frames / 5;
                if (effect_frames > frame) {
                    sprite_offset = 32;
                    if (frame == 0) sprite_offset = 0;
                    if (effect_frames - frame == 1) sprite_offset = 64;
                    g_sim_dynamic_effect_request.sprite.type = 1;
                    g_sim_dynamic_effect_request.sprite.position_x = (int32_t)(object->position_x * 1024.0);
                    g_sim_dynamic_effect_request.sprite.position_y = (int32_t)((object->position_y + 20.0) * 1024.0);
                    sound_value = (int32_t)(object->position_z * 1024.0);
                    g_sim_dynamic_effect_request.sprite.velocity_x = 0;
                    g_sim_dynamic_effect_request.sprite.velocity_y = 0;
                    g_sim_dynamic_effect_request.sprite.velocity_z = 0;
                    g_sim_dynamic_effect_request.sprite.horizontal_damping = 1024;
                    g_sim_dynamic_effect_request.sprite.vertical_acceleration = 0;
                    g_sim_dynamic_effect_request.sprite.resource_index = 3;
                    g_sim_dynamic_effect_request.sprite.animation_position = 0;
                    g_sim_dynamic_effect_request.sprite.animation_step = 0;
                    g_sim_dynamic_effect_request.sprite.size = 409600;
                    g_sim_dynamic_effect_request.sprite.size_step = 0;
                    g_sim_dynamic_effect_request.sprite.vertex_x = 0;
                    g_sim_dynamic_effect_request.sprite.vertex_y = 0;
                    g_sim_dynamic_effect_request.sprite.vertex_z = 0;
                    g_sim_dynamic_effect_request.sprite.angle_x = 0;
                    g_sim_dynamic_effect_request.sprite.angle_y = 0;
                    g_sim_dynamic_effect_request.sprite.position_z = sound_value;
                    g_sim_dynamic_effect_request.sprite.animation_frames = (const FtTransparentSpriteAnimationFrame *)(const void *)(((uint8_t *)&g_sim_collision_object_sprite_frames[0]) + sprite_offset);
                    g_sim_dynamic_effect_request.sprite.angle_z = 0;
                    g_sim_dynamic_effect_request.sprite.age = 0;
                    g_sim_dynamic_effect_request.sprite.lifetime = 2;
                    ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
                }
                COLLISION_OBJECT(object_offset)->smoke_frame += 1.0f;
                object = COLLISION_OBJECT(object_offset);
                if (object->smoke_period_frames <= object->smoke_frame) object->smoke_frame = 0.0f;
            }
            object_offset += FT_UPDATE_COLLISION_OBJECT_OBJECT_STRIDE_29A40;
            object_index++;
        } while (object_index < g_sim_collision_object_count);
    }
}
