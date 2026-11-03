/**
 * @file update_script_player_object_transforms.c
 * @brief Choc entre deux voitures et tables des voitures (puissance,
 * direction, masses) et de la scène du Canada.
 *
 * Fichier d'origine établi par sa réserve de constantes (MSVC 4.2 garde une copie de chaque
 * constante par fichier) : 0x00479328-0x00479337 (0,0, 1,0) ;
 * 0,0 se trouve aussi en 0x00479300 et 0x00479340, dans les fichiers voisins.
 */
#include "game/application/update_script_player_object_transforms.h"
#include "platform/ft_math.h"
#include "game/data/global_data_links.h"

/* Origine : 0x00492198 g_FtCanadaTextureFileNames. */
/* Eight texture paths of 50 characters. */
char g_app_canada_texture_file_names[8 * 50] =
    "baltazar\\data\\TEXTURES\\CANADA.TEX"
    "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "baltazar\\data\\TEXTURES\\CARS.TEX"
    "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "baltazar\\data\\TEXTURES\\DIVSPR.TEX"
    "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "baltazar\\data\\TEXTURES\\LIGHT.TEX"
    "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "baltazar\\data\\TEXTURES\\SMOKE.TEX"
    "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "baltazar\\data\\TEXTURES\\DARKSMOK.TEX"
    "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "baltazar\\data\\TEXTURES\\BOOM.TEX"
    "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
    "baltazar\\data\\TEXTURES\\EXSMOKE.TEX"
    "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0";
/* Origine : 0x00492328 g_FtCanadaShadowFileName. */
char g_app_canada_shadow_file_name[25] = "levels\\canada\\canada.SHD";
/* Origine : 0x00492348 g_FtObservedInitializedBlock_00492348. */
double g_sim_computer_car_power_by_model[11] = { 1.3, 1.0, 1.3, 1.1, 1.1, 1.2, 1.01, 1.2, 1.5, 1.0, 1.45 };
/* Origine : 0x004923A0 g_FtObservedAbsoluteData_004923A0. */
double g_sim_player_car_power_factor = 1.3;
/* Origine : 0x004923A8 g_FtVehicleInitialMotionValues. */
int32_t g_app_vehicle_initial_motion_values[12] = {
    500, 570, 750, 570, 600, 1000, 1000, 500, 1000, 600, 500, 900
};
/* Origine : 0x004923D8 g_FtVehicleEffectMotionCoefficients. */
/** Coefficient d'effet des voitures de l'ordinateur, par modèle (les joueurs :
 *  g_sim_player_car_effect_coefficient). */
int32_t g_sim_computer_car_effect_coefficient_by_model[11] = {
    110, 250, 125, 280, 220, 210, 370, 200, 190, 375, 380
};
/* Origine : 0x00492404 g_sim_player_car_effect_coefficient. */
int32_t g_sim_player_car_effect_coefficient = 145;
/* Origine : 0x00492408 g_FtDriveResponseThresholds. */
double g_app_drive_response_thresholds[11] = {
    20.0, 40.0, 40.0, 40.0, 40.0, 130.0,
    40.0, 40.0, 130.0, 40.0, 40.0
};
/* Origine : 0x00492460 g_FtDriveResponseModeOneThreshold. */
double g_app_drive_response_mode_one_threshold = 40.0;
/* Origine : 0x00492468 g_FtDriveResponseDivisors. */
double g_app_drive_response_divisors[11] = {
    90.0, 90.0, 90.0, 80.0, 80.0, 205.0,
    90.0, 80.0, 205.0, 80.0, 80.0
};
/* Origine : 0x004924C0 g_FtDriveResponseModeOneDivisor. */
double g_app_drive_response_mode_one_divisor = 90.0;
/* Origine : 0x004924C8 g_FtDriveResponseStepCounts. */
int32_t g_app_drive_response_step_counts[11] = {
    14, 6, 16, 11, 9, 7, 10, 8, 9, 5, 5
};
/* Origine : 0x004924F8 g_FtObservedInitializedBlock_004924F8. */
double g_sim_car_effect_rate_by_model[12] = { 0.55, 0.4, 0.6, 0.4, 0.45, 0.4, 0.4, 0.5, 0.55, 0.4, 0.4, 0.4 };
/* Origine : 0x00492558 g_FtObservedInitializedBlock_004924F8. */
int32_t g_sim_car_drive_profiles[33][8] = {
    { 0, 30, 30, 30, 60, 0, 199, -50 },
    { 0, 30, 50, 60, 90, 0, 199, -50 },
    { 0, 15, 80, 50, 131, 0, 199, -34 },
    { 0, 30, 30, 30, 60, 0, 199, -50 },
    { 0, 20, 50, 45, 100, 0, 199, -50 },
    { 0, 5, 90, 50, 135, 0, 199, -30 },
    { 0, 30, 30, 30, 60, 0, 199, -50 },
    { 0, 35, 50, 50, 85, 0, 199, -50 },
    { 0, 20, 80, 40, 122, 0, 199, -30 },
    { 0, 30, 30, 30, 60, 0, 199, -50 },
    { 0, 15, 60, 50, 105, 0, 199, -50 },
    { 0, 5, 100, 50, 130, 0, 199, -40 },
    { 0, 30, 30, 30, 60, 0, 199, -50 },
    { 0, 25, 50, 50, 95, 0, 199, -50 },
    { 0, 5, 90, 50, 131, 0, 199, -37 },
    { 0, 30, 30, 30, 60, 0, 199, -50 },
    { 0, 95, 50, 80, 90, 0, 199, -50 },
    { 0, 60, 90, 60, 129, 0, 199, -35 },
    { 0, 30, 30, 30, 60, 0, 199, -50 },
    { 0, 80, 60, 60, 100, 0, 199, -50 },
    { 0, 30, 90, 60, 136, 0, 199, -35 },
    { 0, 30, 30, 30, 60, 0, 199, -50 },
    { 0, 20, 60, 40, 100, 0, 199, -50 },
    { 0, 10, 100, 50, 126, 0, 199, -35 },
    { 0, 30, 30, 30, 60, 0, 199, -50 },
    { 0, 110, 50, 85, 95, 0, 199, -50 },
    { 0, 60, 80, 50, 124, 0, 199, -40 },
    { 0, 10, 30, 20, 50, 0, 199, -50 },
    { 0, 30, 50, 50, 105, 0, 199, -50 },
    { 0, 5, 90, 50, 137, 0, 199, -30 },
    { 0, 10, 30, 20, 50, 0, 199, -50 },
    { 0, 60, 70, 80, 110, 0, 199, -50 },
    { 0, 50, 90, 90, 140, 0, 199, -25 }
};
/* Origine : 0x00492978 g_FtObservedAbsoluteData_00492978. */
int32_t g_sim_player_drive_profiles[3][8] = {
    { 0, 30, 30, 30, 60, 0, 199, -50 },
    { 0, 70, 60, 50, 100, 0, 199, -50 },
    { 0, 30, 90, 60, 135, 0, 199, -40 }
};
/* Origine : 0x004929D8 g_FtObservedAbsoluteData_00492978. */
double g_sim_player_difficulty_power[4] = { 1.0, 1.15, 1.3, 1.3 };
/* Origine : 0x004929F8 g_FtObservedInitializedBlock_004929F8. */
double g_sim_computer_difficulty_power[4] = { 1.0, 1.15, 1.3, 1.3 };
/* Origine : 0x00492A18 g_FtObservedInitializedBlock_004929F8. */
int32_t g_race_points_by_place[6] = { 10, 7, 5, 3, 2, 1 };
/* Origine : 0x00492AA0 g_FtObservedInitializedBlock_004929F8. */
int32_t g_app_car_outline_edges[16] = {
        0, 1, 1, 2, 2, 3, 3, 0, 0, 1, 1, 2,
        2, 3, 3, 0
    };
/* Origine : 0x00492AE0 g_FtScriptPlayerArenaName. */
char g_script_player_arena_name[14] = "Script Player";
/* Origine : 0x004C4B50 g_FtObservedAbsoluteData_004C4B50. */
double g_app_car_pair_contact_z[8];

/* Origine : 0x004C4B90 g_FtObservedAbsoluteData_004C4B90. */
double g_app_car_pair_contact_x[8];

/* Origine : 0x0040EF90 UpdateScriptPlayerObjectTransforms. */
/*
 * Cherche les croisements des contours de deux voitures, range le point de contact moyen
 * dans les deux enregistrements, applique l'impulsion du choc puis recalcule les contours.
 *
 * Parameters:
 *   first_record, second_record: mouvement des deux voitures, modifié sur place.
 * Returns: 1 when at least one valid contact span was applied; otherwise 0.
 */
/**
 * @brief Cherche les croisements des contours de deux voitures, range le point de contact moyen dans les
 *        deux enregistrements, applique l'impulsion du choc puis recalcule les contours
 *        (voir update_script_player_object_transforms.h).
 */
int32_t ft_app_resolve_car_pair_contact(
    FtCarContactBody *first_record,
    FtCarContactBody *second_record)
{
    const FtSimPlanarPoint *first_points;
    double current_relative_x;
    const int32_t *outer_indices;
    const int32_t *inner_indices;
    double dx;
    double dz;
    double first_x0;
    double radius_sum;
    double first_z0;
    double first_z1;
    double first_x1;
    double second_x0;
    double second_x1;
    double first_segment_x;
    double second_segment_z;
    double second_z1;
    double first_segment_z;
    double second_z0;
    double end_relative_z;
    double current_relative_z;
    int32_t outer;
    int inner;
    const FtSimPlanarPoint *second_points;
    double end_relative_x;
    double product_a;
    double product_b;
    double contact_z;
    double average_x;
    double contact_x;
    int32_t contact_offset;
    double average_z;
    int32_t second_gate;
    double contact_angle;
    double denominator;
    double distance;
    int first_gate;
    double far_distance;
    double second_segment_x;
    int32_t contact_count;
    int32_t far_a;
    int far_b;

    first_points = first_record->world_outline;
    second_points = second_record->world_outline;

    first_record->contact_impulse = 0.0;
    second_record->contact_impulse = 0.0;
    first_record->contact_x = 0.0;
    first_record->contact_z = 0.0;
    second_record->contact_x = 0.0;
    second_record->contact_z = 0.0;

    dx = first_record->position_x - second_record->position_x;
    dz = first_record->position_z - second_record->position_z;
    /* Squared distance first, then the squared radius stored before FCOMP. */
    dx = dx * dx + dz * dz;
    radius_sum = second_record->contact_radius + first_record->contact_radius;
    radius_sum *= radius_sum;
    if (!(radius_sum >= dx)) {
        return 0;
    }

    contact_count = 0;
    outer_indices = FT_CAR_OUTLINE_EDGES;
    do {
        int32_t outer_end;
        int32_t outer_start;

        outer_start = outer_indices[0];
        first_x0 = first_points[outer_start].x;
        first_z0 = first_points[outer_start].z;
        outer_end = outer_indices[1];
        first_x1 = first_points[outer_end].x;
        first_z1 = first_points[outer_end].z;
        first_segment_x = first_x0 - first_x1;
        inner_indices = FT_CAR_OUTLINE_EDGES;
        first_segment_z = first_z0 - first_z1;
        contact_offset = contact_count * 8;
        do {
            int32_t inner_end;
            int32_t inner_start;

            inner_start = inner_indices[0];
            inner_end = inner_indices[1];
            second_x0 = second_points[inner_start].x;
            second_z0 = second_points[inner_start].z;
            second_x1 = second_points[inner_end].x;
            second_z1 = second_points[inner_end].z;

            current_relative_x = first_x0 - second_x0;
            current_relative_z = first_z0 - second_z0;
            end_relative_x = first_x0 - second_x1;
            end_relative_z = first_z0 - second_z1;
            first_gate = ft_sim_compare_double_to_zero(
                current_relative_z * first_segment_x -
                current_relative_x * first_segment_z);
            second_gate = ft_sim_compare_double_to_zero(
                end_relative_z * first_segment_x -
                end_relative_x * first_segment_z);
            if (second_gate == first_gate) goto advance_second_pair;

            second_segment_x = second_x0 - second_x1;
            second_segment_z = second_z0 - second_z1;
            denominator = (second_z0 - first_z0) * second_segment_x -
                (second_x0 - first_x0) * second_segment_z;
            end_relative_z = second_z0 - first_z1;
            end_relative_x = second_x0 - first_x1;
            first_gate = ft_sim_compare_double_to_zero(denominator);
            second_gate = ft_sim_compare_double_to_zero(
                end_relative_z * second_segment_x -
                end_relative_x * second_segment_z);
            if (second_gate == first_gate) goto advance_second_pair;

            /* Point d'intersection des deux segments (formule usuelle). */
            product_a = (second_z0 - second_z1) * (first_x0 - first_x1);
            product_b = (first_z0 - first_z1) * (second_x0 - second_x1);
            denominator = product_a - product_b;
            if (denominator == 0.0) goto advance_second_pair;
            contact_x = (current_relative_z * (first_x0 - first_x1) * (second_x0 - second_x1) -
                first_x0 * ((first_z0 - first_z1) * (second_x0 - second_x1)) + second_x0 * ((second_z0 - second_z1) * (first_x0 - first_x1))) / denominator;
            denominator = product_b - product_a;
            if (0.0 == denominator) goto advance_second_pair;
            contact_z = ((current_relative_x * (first_z0 - first_z1) * (second_z0 - second_z1) -
                first_z0 * ((second_z0 - second_z1) * (first_x0 - first_x1))) + second_z0 * ((first_z0 - first_z1) * (second_x0 - second_x1))) / denominator;
            if (contact_offset >= 64) return 0;
            g_app_car_pair_contact_x[contact_count] = contact_x;
            g_app_car_pair_contact_z[contact_count] = contact_z;
            contact_offset += 8;
            ++contact_count;

advance_second_pair:
            inner_indices += 2;
        } while (inner_indices < FT_CAR_OUTLINE_EDGES + 8);
        outer_indices += 2;
    } while (outer_indices < FT_CAR_OUTLINE_EDGES + 8);

    if (contact_count < 1) {
        return 0;
    }

    contact_z = 0.0;
    contact_x = 0.0;
    for (outer = 0; outer < contact_count; outer++) {
        contact_x += FT_CAR_PAIR_CONTACT_X(outer);
        contact_z += FT_CAR_PAIR_CONTACT_Z(outer);
    }
    average_x = contact_x / (double)contact_count;
    average_z = contact_z / (double)contact_count;

    /* L'original n'écrit les indices de la paire que si le maximum augmente strictement. */
    far_distance = 0.0;
    for (outer = 0; outer <= contact_count - 2; outer++) {
        for (inner = outer; inner <= contact_count - 1; inner++) {
            dz = FT_CAR_PAIR_CONTACT_Z(outer) - FT_CAR_PAIR_CONTACT_Z(inner);
            dx = FT_CAR_PAIR_CONTACT_X(outer) - FT_CAR_PAIR_CONTACT_X(inner);
            distance = dx * dx + dz * dz;
            if (distance > far_distance) {
                far_a = outer;
                far_distance = distance;
                far_b = inner;
            }
        }
    }

    dz = FT_CAR_PAIR_CONTACT_Z(far_a) - FT_CAR_PAIR_CONTACT_Z(far_b);
    if (0.0 == dz) {
        if (0.0 == FT_CAR_PAIR_CONTACT_X(far_a) - FT_CAR_PAIR_CONTACT_X(far_b)) {
            contact_angle = 0.0;
            goto store_contact;
        }
    }
    contact_angle = ft_atan2(dz,
        FT_CAR_PAIR_CONTACT_X(far_a) - FT_CAR_PAIR_CONTACT_X(far_b));
store_contact:

    /* +452 et +460 sont les mots hauts de ces deux doubles. */
    first_record->contact_x = average_x;
    first_record->contact_z = average_z;
    second_record->contact_x = average_x;
    second_record->contact_z = average_z;

    ft_app_apply_car_pair_contact_impulse(
        first_record,
        second_record,
        average_x,
        average_z,
        contact_angle);
    ft_sim_transform_car_planar_points((FtSimCarBody *)first_record, 1.0);
    ft_sim_transform_car_planar_points((FtSimCarBody *)second_record, 1.0);
    return 1;
}

