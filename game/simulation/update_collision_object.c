/* ft_sim_update_collision_object (0x00429A40). Original file: pool
 * 0x00479E70-0x00479F27; ft_sim_update_dynamic_object_emitters repeats 2.0 (0x00479E88
 * here, 0x00479F70 there), and the unreferenced 0.0 of this pool (0x00479EB8)
 * is repeated by ft_sim_adjust_collision_vector_pair (0x00479F28) and
 * ft_sim_update_world_object_sound_voices (0x00479F50), which were therefore files of
 * their own.
 */
#include "game/simulation/car_collision_spatial_kernel.h"
#include "game/simulation/update_collision_object.h"
#include "game/data/global_data_links.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/race_session_loading.h"
#include "game/application/session_asset_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/update_script_player_object_transforms.h"
#include "game/application/world_asset_loading.h"
#include "game/data/unresolved_absolute_tables.h"
#include "game/simulation/active_car_auxiliary_position.h"
#include "game/simulation/active_car_ghost_recording.h"
#include "game/simulation/active_car_sound_response.h"
#include "game/simulation/active_car_surface_effect.h"
#include "game/simulation/animated_object.h"
#include "game/simulation/dynamic_world_object_insert.h"
#include "game/simulation/dynamic_world_object_pool.h"
#include "game/simulation/dynamic_world_object_update.h"
#include "game/simulation/eligible_car_race_times.h"
#include "game/simulation/ghost_car_playback.h"
#include "game/simulation/participant_speed_range_flags.h"
#include "game/simulation/race_participant_vehicles.h"
#include "game/simulation/race_timing_reset.h"
#include "game/simulation/race_world_initialization.h"
#include "game/simulation/world_object_slot_pool.h"
#include "game/ui/pause_menu_overlay.h"
#include "game/world/transparent_sprite_object_update.h"

/* Coins (x, z) de la voiture (0 à 7) puis du carré de l'objet (8 à 15), passés au test de
 * recouvrement ft_sim_compute_collision_object_orientation_response.
 * Origine : 0x004CD848 g_FtObservedAbsoluteData_004CD848. */
FtPoint2f g_sim_collision_overlap_quads[8];

/* Origine : 0x00429A40 UpdateCollisionObject. */
/* Update car contacts and moving collision objects, synchronize their spatial
 * records and advance effects for type 4. Parameters: none. Returns: nothing.
 */
void ft_sim_update_collision_object(void)
{
    /* This local and independent calculation order improves the measured
     * MSVC 4.2 allocation; keep the arithmetic and captured reads intact. */
    FtAnimatedObjectTransform *transform;
    int object_index;
    int car_index;
    int32_t car_offset;
    int32_t object_offset;
    int32_t body_offset;
    unsigned char *object;
    unsigned char *car;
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
            object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
            if (FT_UPDATE_COLLISION_OBJECT_L(object, 8) == 0) {
                car_index = 0;
                if (g_sim_active_car_count > 0) {
                    body_offset = 0;
                    car_offset = 0;
                    do {
                        if (fabs(FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_CARS_29A40 + car_offset, 8) -
                                 FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x14)) < 50.0) {
                            car = FT_UPDATE_COLLISION_OBJECT_CARS_29A40 + car_offset;
                            if (FT_UPDATE_COLLISION_OBJECT_L(car, 0x354) == 0 && FT_UPDATE_COLLISION_OBJECT_L(car, 0x358) == 0 && FT_UPDATE_COLLISION_OBJECT_L(car, 0x35c) == 0) {
                                object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
                                if (fabs(FT_UPDATE_COLLISION_OBJECT_D(car, 0) - FT_UPDATE_COLLISION_OBJECT_D(object, 0x0c)) < 150.0 &&
                                    fabs(FT_UPDATE_COLLISION_OBJECT_D(car, 0x10) - FT_UPDATE_COLLISION_OBJECT_D(object, 0x1c)) < 150.0) {
                                    /* Repeated trig and the rounded cosine product follow the ASM. */
                                    cosine_product = cos(FT_UPDATE_COLLISION_OBJECT_D(car, 0xf8)) * FT_UPDATE_COLLISION_OBJECT_D(car, 0x2fc);
                                    g_sim_collision_overlap_quads[0].x = (float)(cosine_product -
                                        sin(FT_UPDATE_COLLISION_OBJECT_D(car, 0xf8)) * FT_UPDATE_COLLISION_OBJECT_D(car, 0x31c) + FT_UPDATE_COLLISION_OBJECT_D(car, 0));
                                    cosine_product = cos(FT_UPDATE_COLLISION_OBJECT_D(car, 0xf8)) * FT_UPDATE_COLLISION_OBJECT_D(car, 0x31c);
                                    g_sim_collision_overlap_quads[0].y = (float)(sin(FT_UPDATE_COLLISION_OBJECT_D(car, 0xf8)) *
                                        FT_UPDATE_COLLISION_OBJECT_D(car, 0x2fc) + cosine_product + FT_UPDATE_COLLISION_OBJECT_D(car, 0x10));
                                    /* Repeated trig and the rounded cosine product follow the ASM. */
                                    cosine_product = cos(FT_UPDATE_COLLISION_OBJECT_D(car, 0xf8)) * FT_UPDATE_COLLISION_OBJECT_D(car, 0x304);
                                    g_sim_collision_overlap_quads[1].x = (float)(cosine_product -
                                        sin(FT_UPDATE_COLLISION_OBJECT_D(car, 0xf8)) * FT_UPDATE_COLLISION_OBJECT_D(car, 0x324) + FT_UPDATE_COLLISION_OBJECT_D(car, 0));
                                    cosine_product = cos(FT_UPDATE_COLLISION_OBJECT_D(car, 0xf8)) * FT_UPDATE_COLLISION_OBJECT_D(car, 0x324);
                                    g_sim_collision_overlap_quads[1].y = (float)(sin(FT_UPDATE_COLLISION_OBJECT_D(car, 0xf8)) *
                                        FT_UPDATE_COLLISION_OBJECT_D(car, 0x304) + cosine_product + FT_UPDATE_COLLISION_OBJECT_D(car, 0x10));
                                    /* Repeated trig and the rounded cosine product follow the ASM. */
                                    cosine_product = cos(FT_UPDATE_COLLISION_OBJECT_D(car, 0xf8)) * FT_UPDATE_COLLISION_OBJECT_D(car, 0x30c);
                                    g_sim_collision_overlap_quads[2].x = (float)(cosine_product -
                                        sin(FT_UPDATE_COLLISION_OBJECT_D(car, 0xf8)) * FT_UPDATE_COLLISION_OBJECT_D(car, 0x32c) + FT_UPDATE_COLLISION_OBJECT_D(car, 0));
                                    cosine_product = cos(FT_UPDATE_COLLISION_OBJECT_D(car, 0xf8)) * FT_UPDATE_COLLISION_OBJECT_D(car, 0x32c);
                                    g_sim_collision_overlap_quads[2].y = (float)(sin(FT_UPDATE_COLLISION_OBJECT_D(car, 0xf8)) *
                                        FT_UPDATE_COLLISION_OBJECT_D(car, 0x30c) + cosine_product + FT_UPDATE_COLLISION_OBJECT_D(car, 0x10));
                                    /* Repeated trig and the rounded cosine product follow the ASM. */
                                    cosine_product = cos(FT_UPDATE_COLLISION_OBJECT_D(car, 0xf8)) * FT_UPDATE_COLLISION_OBJECT_D(car, 0x314);
                                    g_sim_collision_overlap_quads[3].x = (float)(cosine_product -
                                        sin(FT_UPDATE_COLLISION_OBJECT_D(car, 0xf8)) * FT_UPDATE_COLLISION_OBJECT_D(car, 0x334) + FT_UPDATE_COLLISION_OBJECT_D(car, 0));
                                    cosine_product = cos(FT_UPDATE_COLLISION_OBJECT_D(car, 0xf8)) * FT_UPDATE_COLLISION_OBJECT_D(car, 0x334);
                                    g_sim_collision_overlap_quads[3].y = (float)(sin(FT_UPDATE_COLLISION_OBJECT_D(car, 0xf8)) *
                                        FT_UPDATE_COLLISION_OBJECT_D(car, 0x314) + cosine_product + FT_UPDATE_COLLISION_OBJECT_D(car, 0x10));
                                    g_sim_collision_overlap_quads[4].x = (float)(FT_UPDATE_COLLISION_OBJECT_D(object, 0x0c) - 30.0);
                                    g_sim_collision_overlap_quads[4].y = (float)(FT_UPDATE_COLLISION_OBJECT_D(object, 0x1c) - 30.0);
                                    g_sim_collision_overlap_quads[5].x = (float)(FT_UPDATE_COLLISION_OBJECT_D(object, 0x0c) + 30.0);
                                    g_sim_collision_overlap_quads[5].y = (float)(FT_UPDATE_COLLISION_OBJECT_D(object, 0x1c) - 30.0);
                                    g_sim_collision_overlap_quads[6].x = (float)(FT_UPDATE_COLLISION_OBJECT_D(object, 0x0c) + 30.0);
                                    g_sim_collision_overlap_quads[6].y = (float)(FT_UPDATE_COLLISION_OBJECT_D(object, 0x1c) + 30.0);
                                    g_sim_collision_overlap_quads[7].x = (float)(FT_UPDATE_COLLISION_OBJECT_D(object, 0x0c) - 30.0);
                                    g_sim_collision_overlap_quads[7].y = (float)(FT_UPDATE_COLLISION_OBJECT_D(object, 0x1c) + 30.0);
                                    if (ft_sim_compute_collision_object_orientation_response(g_sim_collision_overlap_quads, 4,
                                            g_sim_collision_overlap_quads + 4, 4) != 0) {
                                        car = FT_UPDATE_COLLISION_OBJECT_CARS_29A40 + car_offset;
                                        car_contact.coordinate_x_00 = FT_UPDATE_COLLISION_OBJECT_D(car, 0x0);
                                        car_contact.coordinate_z_08 = FT_UPDATE_COLLISION_OBJECT_D(car, 0x10);
                                        car_contact.response_x_10 = FT_UPDATE_COLLISION_OBJECT_D(car, 0x640);
                                        car_contact.response_z_18 = FT_UPDATE_COLLISION_OBJECT_D(car, 0x648);
                                        car_contact.response_20 = FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_BODIES_29A40 + body_offset, 0x30);
                                        car_contact.scale_28 = FT_UPDATE_COLLISION_OBJECT_F(car, 0x634);
                                        car_contact.divisor_2c = FT_UPDATE_COLLISION_OBJECT_F(car, 0x638);
                                        car_contact.magnitude_30 = FT_UPDATE_COLLISION_OBJECT_F(car, 0x63c);
                                        object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
                                        object_contact.coordinate_x_00 = FT_UPDATE_COLLISION_OBJECT_D(object, 0xc);
                                        object_contact.coordinate_z_08 = FT_UPDATE_COLLISION_OBJECT_D(object, 0x1c);
                                        object_contact.response_x_10 = FT_UPDATE_COLLISION_OBJECT_D(object, 0x6c);
                                        object_contact.response_z_18 = FT_UPDATE_COLLISION_OBJECT_D(object, 0x74);
                                        object_contact.response_20 = FT_UPDATE_COLLISION_OBJECT_D(object, 0x7c);
                                        object_contact.scale_28 = FT_UPDATE_COLLISION_OBJECT_F(object, 0x84);
                                        object_contact.divisor_2c = FT_UPDATE_COLLISION_OBJECT_F(object, 0x88);
                                        object_contact.magnitude_30 = FT_UPDATE_COLLISION_OBJECT_F(object, 0x8c);
                                        if (ft_sim_compute_collision_object_contact_response(&car_contact, &object_contact) != 0) {
                                            FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_CARS_29A40 + car_offset, 0x0) = car_contact.coordinate_x_00;
                                            FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_CARS_29A40 + car_offset, 0x10) = car_contact.coordinate_z_08;
                                            FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_BODIES_29A40 + body_offset, 0x30) = car_contact.response_20;
                                            FT_UPDATE_COLLISION_OBJECT_F(FT_UPDATE_COLLISION_OBJECT_CARS_29A40 + car_offset, 0x634) = car_contact.scale_28;
                                            FT_UPDATE_COLLISION_OBJECT_F(FT_UPDATE_COLLISION_OBJECT_CARS_29A40 + car_offset, 0x638) = car_contact.divisor_2c;
                                            FT_UPDATE_COLLISION_OBJECT_F(FT_UPDATE_COLLISION_OBJECT_CARS_29A40 + car_offset, 0x63c) = car_contact.magnitude_30;
                                            FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0xc) = object_contact.coordinate_x_00;
                                            FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x1c) = object_contact.coordinate_z_08;
                                            FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x6c) = object_contact.response_x_10;
                                            FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x74) = object_contact.response_z_18;
                                            FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x7c) = object_contact.response_20;
                                            FT_UPDATE_COLLISION_OBJECT_F(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x84) = object_contact.scale_28;
                                            FT_UPDATE_COLLISION_OBJECT_F(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x88) = object_contact.divisor_2c;
                                            FT_UPDATE_COLLISION_OBJECT_F(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x8c) = object_contact.magnitude_30;
                                            FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x24) = object_contact.response_x_10;
                                            cosine_product = (ft_math_draw_random_unit() * 2.0) + 2.0;
                                            FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x2c) = cosine_product;
                                            FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x34) = object_contact.response_z_18;
                                            FT_UPDATE_COLLISION_OBJECT_L(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 8) = 1;
                                            object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
                                            FT_UPDATE_COLLISION_OBJECT_D(object, 0x54) = FT_UPDATE_COLLISION_OBJECT_F(object, 0x8c) * 5.0f;
                                            object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
                                            FT_UPDATE_COLLISION_OBJECT_D(object, 0x5c) = FT_UPDATE_COLLISION_OBJECT_F(object, 0x8c) * 5.0f;
                                            object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
                                            FT_UPDATE_COLLISION_OBJECT_D(object, 0x64) = FT_UPDATE_COLLISION_OBJECT_F(object, 0x8c) * 5.0f;
                                            if (car_contact.magnitude_30 > 10.0f) {
                                                sound_value = (int32_t)((fabs(car_contact.magnitude_30) -
                                                    10.0) * 3000.0);
                                                if (sound_value > 65536) sound_value = 65536;
                                                car = FT_UPDATE_COLLISION_OBJECT_CARS_29A40 + car_offset;
                                                ft_sound_start_positional_sound(0, 2, 1, 0, sound_value, 22000, 0,
                                                    (float)(int32_t)FT_UPDATE_COLLISION_OBJECT_D(car, 0), (float)(int32_t)FT_UPDATE_COLLISION_OBJECT_D(car, 0x10));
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
                FT_UPDATE_COLLISION_OBJECT_D(object, 0x24) *= 0.99;
                FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x2c) -= 0.4;
                FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x34) *= 0.99;
                object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
                FT_UPDATE_COLLISION_OBJECT_D(object, 0x3c) = FT_UPDATE_COLLISION_OBJECT_D(object, 0x54) + FT_UPDATE_COLLISION_OBJECT_D(object, 0x3c);
                object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
                FT_UPDATE_COLLISION_OBJECT_D(object, 0x44) = FT_UPDATE_COLLISION_OBJECT_D(object, 0x5c) + FT_UPDATE_COLLISION_OBJECT_D(object, 0x44);
                object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
                FT_UPDATE_COLLISION_OBJECT_D(object, 0x4c) = FT_UPDATE_COLLISION_OBJECT_D(object, 0x64) + FT_UPDATE_COLLISION_OBJECT_D(object, 0x4c);
                object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
                if (0.0 > FT_UPDATE_COLLISION_OBJECT_D(object, 0x3c)) FT_UPDATE_COLLISION_OBJECT_D(object, 0x3c) += 3600.0;
                object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
                if (FT_UPDATE_COLLISION_OBJECT_D(object, 0x3c) > 3599.0) FT_UPDATE_COLLISION_OBJECT_D(object, 0x3c) -= 3600.0;
                object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
                if (0.0 > FT_UPDATE_COLLISION_OBJECT_D(object, 0x44)) FT_UPDATE_COLLISION_OBJECT_D(object, 0x44) += 3600.0;
                object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
                if (FT_UPDATE_COLLISION_OBJECT_D(object, 0x44) > 3599.0) FT_UPDATE_COLLISION_OBJECT_D(object, 0x44) -= 3600.0;
                object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
                if (0.0 > FT_UPDATE_COLLISION_OBJECT_D(object, 0x4c)) FT_UPDATE_COLLISION_OBJECT_D(object, 0x4c) += 3600.0;
                object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
                if (FT_UPDATE_COLLISION_OBJECT_D(object, 0x4c) > 3599.0) FT_UPDATE_COLLISION_OBJECT_D(object, 0x4c) -= 3600.0;
                FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x54) *= 0.98;
                FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x5c) *= 0.98;
                FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x64) *= 0.98;
                object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
                FT_UPDATE_COLLISION_OBJECT_D(object, 0xc) = FT_UPDATE_COLLISION_OBJECT_D(object, 0x24) + FT_UPDATE_COLLISION_OBJECT_D(object, 0xc);
                object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
                FT_UPDATE_COLLISION_OBJECT_D(object, 0x14) = FT_UPDATE_COLLISION_OBJECT_D(object, 0x2c) + FT_UPDATE_COLLISION_OBJECT_D(object, 0x14);
                object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
                FT_UPDATE_COLLISION_OBJECT_D(object, 0x1c) = FT_UPDATE_COLLISION_OBJECT_D(object, 0x34) + FT_UPDATE_COLLISION_OBJECT_D(object, 0x1c);
                object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
                if (0.0 > FT_UPDATE_COLLISION_OBJECT_D(object, 0xc)) FT_UPDATE_COLLISION_OBJECT_D(object, 0xc) = 0.0;
                object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
                if (FT_UPDATE_COLLISION_OBJECT_D(object, 0xc) > 51200.0) FT_UPDATE_COLLISION_OBJECT_D(object, 0xc) = 51200.0;
                object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
                if (FT_UPDATE_COLLISION_OBJECT_D(object, 0x14) < (-10000.0)) FT_UPDATE_COLLISION_OBJECT_D(object, 0x14) = -10000.0;
                object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
                if (FT_UPDATE_COLLISION_OBJECT_D(object, 0x14) > 10000.0) FT_UPDATE_COLLISION_OBJECT_D(object, 0x14) = 10000.0;
                object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
                if (0.0 > FT_UPDATE_COLLISION_OBJECT_D(object, 0x1c)) FT_UPDATE_COLLISION_OBJECT_D(object, 0x1c) = 0.0;
                object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
                if (FT_UPDATE_COLLISION_OBJECT_D(object, 0x1c) > 51200.0) FT_UPDATE_COLLISION_OBJECT_D(object, 0x1c) = 51200.0;
                object = object_offset + FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40;
                probe = ft_sim_probe_track_contact((int32_t)FT_UPDATE_COLLISION_OBJECT_D(object, 0x0c),
                    (int32_t)FT_UPDATE_COLLISION_OBJECT_D(object, 0x14) + 150, (int32_t)FT_UPDATE_COLLISION_OBJECT_D(object, 0x1c));
                if (probe->surface_code != -1) {
                    object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
                    /* Integer differences occur before conversion; keep the plane unsimplified. */
                    ground_height = -((((double)(probe->vertices[1][0] - probe->vertices[0][0]) -
                        (FT_UPDATE_COLLISION_OBJECT_D(object, 0x0c) - (double)probe->vertices[0][0])) * (double)probe->normal[0] +
                        ((double)(probe->vertices[1][2] - probe->vertices[0][2]) -
                        (FT_UPDATE_COLLISION_OBJECT_D(object, 0x1c) - (double)probe->vertices[0][2])) * (double)probe->normal[2] +
                        (double)(probe->vertices[1][1] - probe->vertices[0][1]) * (double)probe->normal[1]) / (double)probe->normal[1] +
                        (double)probe->vertices[0][1]);
                    ground_height += 15.0;
                    if (ground_height > FT_UPDATE_COLLISION_OBJECT_D(object, 0x14)) {
                        speed = sqrt(FT_UPDATE_COLLISION_OBJECT_D(object, 0x24) * FT_UPDATE_COLLISION_OBJECT_D(object, 0x24) +
                            FT_UPDATE_COLLISION_OBJECT_D(object, 0x2c) * FT_UPDATE_COLLISION_OBJECT_D(object, 0x2c) + FT_UPDATE_COLLISION_OBJECT_D(object, 0x34) * FT_UPDATE_COLLISION_OBJECT_D(object, 0x34));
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
                            vector_pair[3] = FT_UPDATE_COLLISION_OBJECT_D(object, 0x24);
                            vector_pair[4] = FT_UPDATE_COLLISION_OBJECT_D(object, 0x2c);
                            vector_pair[5] = FT_UPDATE_COLLISION_OBJECT_D(object, 0x34);
                            ft_sim_adjust_collision_vector_pair(vector_pair);
                            FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x24) = vector_pair[3] * 0.9;
                            FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x2c) = vector_pair[4] * 0.6;
                            FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x34) = vector_pair[5] * 0.9;
                            object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
                            if (FT_UPDATE_COLLISION_OBJECT_D(object, 0x2c) > 20.0) FT_UPDATE_COLLISION_OBJECT_D(object, 0x2c) = 20.0;
                            angular_rate = speed * 5.0;
                            FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x14) = ground_height;
                            FT_UPDATE_COLLISION_OBJECT_D(object_offset + FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40, 0x54) = angular_rate;
                            FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x5c) = angular_rate;
                            FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x64) = angular_rate;
                        } else {
                            FT_UPDATE_COLLISION_OBJECT_D(object, 0x24) = 0.0;
                            FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x2c) = 0.0;
                            FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x34) = 0.0;
                            FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x54) = 0.0;
                            FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x5c) = 0.0;
                            FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x64) = 0.0;
                            FT_UPDATE_COLLISION_OBJECT_L(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 8) = 0;
                        }
                    }
                }
                object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
                transform = &g_sim_level_object_transforms[FT_UPDATE_COLLISION_OBJECT_L(object, 4)];
                transform->position_x = (int32_t)FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0xc);
                transform->position_y = (int32_t)FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x14);
                transform->position_z = (int32_t)FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x1c);
                transform->angle_x = (int32_t)FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x3c);
                transform->angle_y = (int32_t)FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x44);
                transform->angle_z = (int32_t)FT_UPDATE_COLLISION_OBJECT_D(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x4c);
                if (ft_scene_move_world_object(transform) != 0)
                    ft_diag_debug_log("FEL VID LI_MOVEOBJECT COLLISION OBJECT\n");
            }
            object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
            frame = (int32_t)FT_UPDATE_COLLISION_OBJECT_F(object, 0x90);
            if (FT_UPDATE_COLLISION_OBJECT_L(object, 0) == 4) {
                effect_frames = FT_UPDATE_COLLISION_OBJECT_L(object, 0x94) / 5;
                if (effect_frames > frame) {
                    sprite_offset = 32;
                    if (frame == 0) sprite_offset = 0;
                    if (effect_frames - frame == 1) sprite_offset = 64;
                    g_sim_dynamic_effect_request.sprite.type = 1;
                    g_sim_dynamic_effect_request.sprite.position_x = (int32_t)(FT_UPDATE_COLLISION_OBJECT_D(object, 0x0c) * 1024.0);
                    g_sim_dynamic_effect_request.sprite.position_y = (int32_t)((FT_UPDATE_COLLISION_OBJECT_D(object, 0x14) + 20.0) * 1024.0);
                    sound_value = (int32_t)(FT_UPDATE_COLLISION_OBJECT_D(object, 0x1c) * 1024.0);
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
                FT_UPDATE_COLLISION_OBJECT_F(FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset, 0x90) += 1.0f;
                object = FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 + object_offset;
                if (FT_UPDATE_COLLISION_OBJECT_L(object, 0x94) <= FT_UPDATE_COLLISION_OBJECT_F(object, 0x90)) FT_UPDATE_COLLISION_OBJECT_F(object, 0x90) = 0.0f;
            }
            object_offset += FT_UPDATE_COLLISION_OBJECT_OBJECT_STRIDE_29A40;
            object_index++;
        } while (object_index < g_sim_collision_object_count);
    }
}
