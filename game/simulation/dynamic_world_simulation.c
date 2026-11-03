/**
 * @file dynamic_world_simulation.c
 * @brief Monde dynamique : effets de la voiture active (jeu 3), avance et insertion des objets
 * dynamiques (0x00433F90-0x00434571).
 *
 * Fichier d'origine : réserve 0x0047A3E8-0x0047A447, sans valeur répétée entre les trois routines ;
 * il finit avant 0x00434580. dynamic_world_simulation.h garde les déclarations de tous les anciens
 * fichiers du monde dynamique.
 */
#include "game/simulation/dynamic_world_simulation.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/race_session_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/world_asset_loading.h"
#include "game/simulation/active_car_surface_effect.h"
#include "game/simulation/dynamic_world_object_insert.h"
#include "game/simulation/dynamic_world_object_pool.h"
#include "game/simulation/dynamic_world_object_update.h"
#include "game/simulation/race_timing_reset.h"
#include "game/ui/pause_menu_overlay.h"

/* Origine : 0x00433F90 ProcessActiveCarEffectSet3. */
/** Effets de la voiture active, jeu 3. */
void ft_sim_process_active_car_effect_set3(void)
{
    FtSimCar *car;
    FtSimSpriteParticle *command;
    int32_t surface_state;
    double scaled_magnitude;

    car = &FT_ACTIVE_CAR_SURFACE_EFFECT_CAR_STATES[FT_ACTIVE_CAR_SURFACE_EFFECT_ACTIVE_CAR_INDEX];
    surface_state = car->wheel_surface_codes[2];
    if (surface_state < 0 || surface_state > 39) {
        surface_state = car->wheel_surface_codes[3];
        if (surface_state < 0 || surface_state > 39) {
            surface_state = 0;
        }
    }

    if (surface_state != 4 && surface_state != 14 && surface_state != 24) {
        return;
    }
    if (car->speed_kmh <= 20.0) {
        return;
    }
    if (car->is_airborne != 0) {
        return;
    }

    scaled_magnitude = car->speed_kmh * car->speed_kmh *
        0.001;
    if ((double)ft_math_draw_random_unit() * 70.0 >=
            scaled_magnitude) {
        return;
    }

    car = &FT_ACTIVE_CAR_SURFACE_EFFECT_CAR_STATES[FT_ACTIVE_CAR_SURFACE_EFFECT_ACTIVE_CAR_INDEX];
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->type = 1;
    command = FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->position_x =
        (int32_t)(car->rear_axle_x * 1024.0);
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->position_y =
        (int32_t)(car->position_y * 1024.0);
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->position_z =
        (int32_t)(car->rear_axle_z * 1024.0);
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->velocity_x = 0;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->velocity_y = (int32_t)(((double)ft_math_draw_random_unit() *
        0.5 - 1.0) * 1024.0);
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->velocity_z = 0;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->horizontal_damping = 1013;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->resource_index = 4;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->animation_position = 2048;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->animation_step = 61;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->vertical_acceleration = 0;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->size = (int32_t)(((double)ft_math_draw_random_unit() *
        FT_ACTIVE_CAR_SURFACE_EFFECT_RANDOM_RANGE + FT_ACTIVE_CAR_SURFACE_EFFECT_RANDOM_RANGE) * 1024.0);
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->size_step = (int32_t)(((double)ft_math_draw_random_unit() *
        2.0 + scaled_magnitude *
        0.125) * 1024.0);
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->vertex_x = 0;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->vertex_y = 0;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->vertex_z = 0;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->angle_x = 0;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->angle_y = 0;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->angle_z = 0;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->animation_frames = FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_RESOURCE;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->lifetime = 100;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->age = 0;
    ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
}

/* Origine : 0x00434190 UpdateDynamicWorldObjects. */
/** Avance tous les objets dynamiques du monde selon leur genre. */
void ft_sim_update_dynamic_world_objects(void)
{
    FtDynamicWorldObject *object;
    FtSimCar *car;
    float interval;
    int32_t object_index;
    int32_t car_offset;
    int32_t car_index;
    int32_t zero;

    object = FT_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_OBJECTS;
    object_index = 0;
    do {
        if (object->type != 0) {
            switch (object->type) {
            case 1:
                ft_sim_update_transparent_sprite_object(&object->sprite, object_index);
                break;
            case 2:
                ft_sim_update_plot_object(&object->plot, object_index);
                break;
            case 3:
                ft_sim_update_dynamic_world_object_type3(&object->type3, object_index);
                break;
            case 4:
                ft_sim_update_transparent_sprite_object_alt(&object->sprite_alt, object_index);
                break;
            case 5:
                ft_sim_update_flying_parts_object(&object->flying_parts, object_index);
                break;
            case 6:
                ft_sim_update_lightning_object(&object->lightning, object_index);
                break;
            case 7:
                ft_sim_update_dynamic_world_object_type7(&object->type7, object_index);
                break;
            case 8:
                ft_sim_update_super_plot_object(&object->super_plot, object_index);
                break;
            case 9:
                ft_sim_update_dynamic_world_object_spatial_state(&object->mesh, object_index);
                break;
            case 10:
                ft_sim_update_dynamic_world_object_type10(&object->type10, object_index);
                break;
            case 11:
                ft_sim_update_transient_car_spatial_object(&object->transient_car, object_index);
                break;
            }
        }
        ++object;
        ++object_index;
    } while (object < FT_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_OBJECTS_END);

    FT_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_FRAME_ACCUMULATOR += 1.0f;
    interval = (float)FT_DYNAMIC_WORLD_OBJECT_UPDATE_TRACK_WORLD_FRAME_INTERVALS[FT_DYNAMIC_WORLD_OBJECT_UPDATE_SELECTED_TRACK_INDEX];
    if (interval <= FT_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_FRAME_ACCUMULATOR) {
        ft_app_apply_nested_allocation_record_frame_deltas();
        interval =
            (float)FT_DYNAMIC_WORLD_OBJECT_UPDATE_TRACK_WORLD_FRAME_INTERVALS[FT_DYNAMIC_WORLD_OBJECT_UPDATE_SELECTED_TRACK_INDEX];
        if (interval <= FT_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_FRAME_ACCUMULATOR) {
            do {
                FT_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_FRAME_ACCUMULATOR -= interval;
            } while (interval <= FT_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_FRAME_ACCUMULATOR);
        }
    }

    if (FT_DYNAMIC_WORLD_OBJECT_UPDATE_COLLISION_OBJECT_COUNT > 0) {
        ft_sim_update_collision_object();
    }
    if (FT_DYNAMIC_WORLD_OBJECT_UPDATE_WORLD_OBJECT_SOUND_COUNT > 0) {
        ft_sim_update_world_object_sound_voices();
    }
    if (FT_DYNAMIC_WORLD_OBJECT_UPDATE_WORLD_OBJECT_KIND_COUNT > 0) {
        ft_sim_update_dynamic_object_emitters();
    }
    if (FT_DYNAMIC_WORLD_OBJECT_UPDATE_TRACK_EFFECT_EMITTER_COUNT > 0) {
        ft_sim_update_track_effect_emitters();
    }

    if (FT_DYNAMIC_WORLD_OBJECT_UPDATE_SELECTION_MODE == 3) {
        zero = 0;
        car_index = zero;
        if (FT_DYNAMIC_WORLD_OBJECT_UPDATE_ACTIVE_CAR_COUNT > zero) {
            car_offset = zero;
            do {
                car = (FtSimCar *)((uint8_t *)FT_DYNAMIC_WORLD_OBJECT_UPDATE_CAR_STATES +
                    car_offset);
                if (car->race_position ==
                        FT_DYNAMIC_WORLD_OBJECT_UPDATE_REMAINING_RACE_PARTICIPANTS &&
                    FT_DYNAMIC_WORLD_OBJECT_UPDATE_RACE_CONTROL_TIME < 0.0 &&
                    car->is_recovering_fall == zero &&
                    car->is_recovering_crash == zero &&
                    car->is_recovering_drowned == zero &&
                    car->has_finished == zero) {
                    ft_sim_emit_car_dynamic_particle_effects(car_index);
                }
                car_offset += FT_DYNAMIC_WORLD_OBJECT_UPDATE_CAR_STATE_STRIDE;
                ++car_index;
            } while (FT_DYNAMIC_WORLD_OBJECT_UPDATE_ACTIVE_CAR_COUNT > car_index);
        }
    }

    ft_app_update_timed_message_slot_lifetimes();
}

/* Origine : 0x00434380 InsertDynamicWorldObject. */
/* Ajoute un objet dynamique (copie de record) : les sprites et plots loin des voitures observées sont
 * ignorés ; table pleine, il remplace l'objet de plus faible priorité s'il est moins prioritaire.
 * Rend l'emplacement, ou -1. */
/**
 * @brief Ajoute un objet dynamique (copie de record) : les sprites et plots loin des voitures observées
 *        sont ignorés (voir dynamic_world_simulation.h).
 */
int32_t ft_sim_insert_dynamic_world_object(const FtDynamicWorldObject *record)
{
    int32_t selection;
    int32_t chosen_slot;
    int32_t priority;
    int32_t record_x;
    int32_t record_priority;
    int32_t index;
    int32_t observed_delta;
    const FtSimCar *observed_car;
    FtDynamicWorldObject *cursor;

    selection = 1;
    if (record->type == 1 || record->type == 2 || record->type == 8) {
        selection = 0;
        record_x = record->words[1] / 1024;
        observed_car = (const FtSimCar *)(const void *)((unsigned char *)g_car_state_base +
            FT_DYNAMIC_WORLD_OBJECT_INSERT_OBSERVED_CAR_INDEX * FT_DYNAMIC_WORLD_OBJECT_INSERT_CAR_STATE_STRIDE);
        observed_delta = record_x - (int32_t)observed_car->position_x;
        if (abs(observed_delta) < 3500) {
            observed_delta = record->words[3] / 1024 - (int32_t)observed_car->position_z;
            if (abs(observed_delta) < 3500) {
                selection = 1;
                goto observed_gate_done;
            }
        }
        /* Test ordonné : une distance non ordonnée (NaN) demande le drapeau. */
        if (FT_DYNAMIC_WORLD_OBJECT_INSERT_DISTANCE_GATE_VALUE >= 120.0 ||
            FT_DYNAMIC_WORLD_OBJECT_INSERT_DISTANCE_GATE_FLAG == 1)
            selection = 1;
    observed_gate_done:
        if (FT_DYNAMIC_WORLD_OBJECT_INSERT_RACE_MODE == 1) {
            if ((abs(record_x - (int32_t)*(double *)((unsigned char *)g_car_state_base +
                        FT_DYNAMIC_WORLD_OBJECT_INSERT_CAR_STATE_STRIDE)) < 2500 &&
                 abs(record->words[3] / 1024 - (int32_t)*(double *)((unsigned char *)g_car_state_base +
                        FT_DYNAMIC_WORLD_OBJECT_INSERT_CAR_STATE_STRIDE + 16)) < 2500) ||
                FT_DYNAMIC_WORLD_OBJECT_INSERT_DISTANCE_GATE_VALUE >= 120.0)
                selection = 1;
        }
    }
    if (selection == 1) {
        index = 0;
        cursor = FT_DYNAMIC_WORLD_OBJECT_INSERT_DYNAMIC_WORLD_OBJECTS;
        do {
            if (cursor->type == 0)
                break;
            ++cursor;
            ++index;
        } while (cursor < FT_DYNAMIC_WORLD_OBJECT_INSERT_DYNAMIC_WORLD_OBJECTS + FT_DYNAMIC_WORLD_OBJECT_INSERT_DYNAMIC_WORLD_OBJECT_COUNT);
        if (index >= FT_DYNAMIC_WORLD_OBJECT_INSERT_DYNAMIC_WORLD_OBJECT_COUNT) {
            /* Table pleine : remplace le premier emplacement de plus faible priorité, si le nouvel objet le
             * dépasse. chosen_slot n'est posé que pour une priorité inférieure à 100 (l'original ne
             * l'initialise jamais). */
            index = record->type;
            record_priority = FT_DYNAMIC_WORLD_OBJECT_INSERT_TYPE_PRIORITY[index];
            selection = 100;
            cursor = FT_DYNAMIC_WORLD_OBJECT_INSERT_DYNAMIC_WORLD_OBJECTS;
            index = 0;
            do {
                priority = FT_DYNAMIC_WORLD_OBJECT_INSERT_TYPE_PRIORITY[cursor->type];
                if (priority < selection) {
                    selection = priority;
                    chosen_slot = index;
                }
                ++cursor;
                ++index;
            } while (cursor < FT_DYNAMIC_WORLD_OBJECT_INSERT_DYNAMIC_WORLD_OBJECTS + FT_DYNAMIC_WORLD_OBJECT_INSERT_DYNAMIC_WORLD_OBJECT_COUNT);
            if (record_priority > selection)
                index = chosen_slot;
        }
        if (index < FT_DYNAMIC_WORLD_OBJECT_INSERT_DYNAMIC_WORLD_OBJECT_COUNT) {
            FT_DYNAMIC_WORLD_OBJECT_INSERT_DYNAMIC_WORLD_OBJECTS[index] = *record;
            return index;
        }
        return -1;
    }
    return -1;
}
