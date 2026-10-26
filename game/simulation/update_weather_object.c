/* ft_sim_update_weather_object (0x00434840). Original file: pool 0x0047A448-0x0047A4D7;
 * ft_sim_update_weather_system repeats 120 (0x0047A448 here, 0x0047A518 there).
 */
#include "game/simulation/update_weather_object.h"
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

/* Indicateur « dans la zone de pluie ou de neige » de la caméra (participants 0 et 1, voisins dans
 * l'original, lus par indice). */
static int32_t camera_speed_range_flag(int32_t camera_index)
{
    return camera_index == 0 ? g_sim_participant0_speed_range_flag : g_sim_participant1_speed_range_flag;
}

/*
 * Faces du maillage de la météo, après les sommets de drop_count gouttes ou flocons : pluie, deux
 * faces de 6 mots par goutte (4 sommets) ; neige, deux faces de 9 mots par flocon (2 sommets).
 */
static void rebuild_weather_faces(int32_t *mesh, int32_t drop_count, int32_t face_count)
{
    int32_t face_index;
    int32_t *face;

    if (FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE == 1) {
        face = mesh + 2 + drop_count * 12;
        for (face_index = 0; face_index < face_count; ++face_index, face += 6) {
            face[0] = 13;
            face[1] = face_index * 2;
            face[2] = face_index * 2 + 1;
            face[3] = 30464;
            face[4] = 31488;
            face[5] = (int32_t)FT_RASTER_WORD(g_level_shd_aligned_allocation);
        }
    } else if (FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE == 2) {
        face = mesh + 2 + drop_count * 6;
        for (face_index = 0; face_index < face_count; ++face_index, face += 9) {
            face[0] = 7;
            face[1] = face_index;
            face[2] = 0;
            face[3] = 29952;
            face[4] = 7936;
            face[5] = 37888;
            face[6] = 0;
            face[7] = g_race_view_width_scale * 100;
            face[8] = g_race_view_height_scale * 100;
        }
    }
}

/* Palette du niveau assombrie selon le nombre de gouttes (pluie, une seule vue). */
static void darken_palette_for_rain(int32_t drop_count)
{
    ft_render_upload_graphics_palette(ft_gfx_blend_rgb_palette_toward_color(
        FT_WEATHER_OBJECT_UPDATE_SOUND_BASE + 8, 34, 34, 49,
        ((double)drop_count * 0.02) * 0.5, 0));
}

/* Origine : 0x00434840 UpdateWeatherObject. */
/*
 * Met à jour la météo de chaque vue : ajoute ou retire des gouttes (pluie) ou des flocons (neige)
 * dans le maillage de la vue selon que la voiture suivie est dans la zone, les fait tomber, place
 * les neuf objets spatiaux de la météo autour de la voiture, règle le volume du son de pluie et
 * déclenche parfois un éclair.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_sim_update_weather_object(void)
{
    int32_t camera_index;
    int32_t owner_index;
    int32_t *mesh;
    int32_t *vertex;
    const FtSimCar *car;
    int32_t drop_count;
    int32_t x;
    int32_t y;
    int32_t z;
    int32_t row;
    int32_t column;
    int32_t height;
    int32_t random_offset;
    int32_t segment;
    FtAnimatedObjectTransform *owner;
    FtAudioVoice *voice;
    const FtSimPlacement *placement;

    /* Course finie : maillages vidés et palette rendue (voiture suivie, et la seconde en
     * écran partagé). */
    if (FT_WEATHER_OBJECT_UPDATE_CAR_BASE[0].has_finished == 1 && FT_WEATHER_OBJECT_UPDATE_TIME >= 120.0) {
        if (FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE == 1 || FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE == 2) {
            if (((int32_t *)FT_WEATHER_OBJECT_UPDATE_PRIMARY)[1] <= 0 &&
                ((int32_t *)FT_WEATHER_OBJECT_UPDATE_SECONDARY)[1] <= 0) {
                goto finish_sound_fade;
            }
            if ((FT_WEATHER_OBJECT_UPDATE_RACE_MODE == 0 && FT_WEATHER_OBJECT_UPDATE_CAR_BASE[0].has_finished == 1 &&
                 FT_WEATHER_OBJECT_UPDATE_TIME >= 120.0) ||
                (FT_WEATHER_OBJECT_UPDATE_RACE_MODE == 1 && FT_WEATHER_OBJECT_UPDATE_CAR_BASE[0].has_finished == 1 &&
                 FT_WEATHER_OBJECT_UPDATE_CAR_BASE[1].has_finished == 1 && FT_WEATHER_OBJECT_UPDATE_TIME >= 120.0)) {
                ft_render_upload_graphics_palette(FT_WEATHER_OBJECT_UPDATE_SOUND_BASE + 8);
                ((int32_t *)FT_WEATHER_OBJECT_UPDATE_PRIMARY)[1] = 0;
                ((int32_t *)FT_WEATHER_OBJECT_UPDATE_SECONDARY)[1] = 0;
            }
            goto finish_sound_fade;
        }
    }

    if (FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE != 1 && FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE != 2) {
        goto finish_sound_fade;
    }

    for (camera_index = 0; camera_index < FT_WEATHER_OBJECT_UPDATE_CAMERA_COUNT; ++camera_index) {
        /* Maillage de la vue : nombre de sommets, nombre de faces, sommets puis faces. */
        if (camera_index == 0) {
            owner_index = g_app_observed_car_index;
            mesh = (int32_t *)FT_WEATHER_OBJECT_UPDATE_PRIMARY;
        } else {
            owner_index = 1;
            mesh = (int32_t *)FT_WEATHER_OBJECT_UPDATE_SECONDARY;
        }
        car = &FT_WEATHER_OBJECT_UPDATE_CAR_BASE[owner_index];

        if (!((double)(FT_WEATHER_OBJECT_UPDATE_WEATHER_PHASE + 2) >= FT_WEATHER_OBJECT_UPDATE_PHASE_LIMIT)) {
            if (camera_speed_range_flag(camera_index) == 1 && 0.0 > FT_WEATHER_OBJECT_UPDATE_TIME &&
                (double)mesh[1] < 100.0) {
                /* Une goutte ou un flocon de plus, tiré au hasard autour de la vue. */
                drop_count = mesh[1] / 2;
                if (1 == FT_WEATHER_OBJECT_UPDATE_CAMERA_COUNT && FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE == 1) {
                    darken_palette_for_rain(drop_count);
                }
                x = (int32_t)(ft_math_draw_random_unit() * 1000.0);
                y = (int32_t)(ft_math_draw_random_unit() * 800.0);
                z = (int32_t)(ft_math_draw_random_unit() * 1000.0);
                if (FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE == 1) {
                    mesh[0] += 4;
                    mesh[1] += 2;
                    vertex = mesh + 2 + drop_count * 12;
                    vertex[0] = x;
                    vertex[1] = -y;
                    vertex[2] = z;
                    vertex[3] = x + 4;
                    vertex[4] = 60 - y;
                    vertex[5] = z;
                    vertex[6] = x;
                    vertex[7] = -800 - y;
                    vertex[8] = z;
                    vertex[9] = x + 4;
                    vertex[10] = -740 - y;
                    vertex[11] = z;
                } else if (FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE == 2) {
                    mesh[0] += 2;
                    mesh[1] += 2;
                    vertex = mesh + 2 + drop_count * 6;
                    vertex[0] = x;
                    vertex[1] = -y;
                    vertex[2] = z;
                    vertex[3] = x;
                    vertex[4] = -800 - y;
                    vertex[5] = z;
                }
                rebuild_weather_faces(mesh, drop_count + 1, drop_count * 2 + 2);
            }

            if ((camera_speed_range_flag(camera_index) == 0 || !(0.0 > FT_WEATHER_OBJECT_UPDATE_TIME)) && mesh[1] > 0) {
                /* Une goutte ou un flocon de moins. */
                if (FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE == 1) {
                    mesh[0] -= 4;
                    mesh[1] -= 2;
                } else if (FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE == 2) {
                    mesh[0] -= 2;
                    mesh[1] -= 2;
                }
                drop_count = mesh[1] / 2;
                if (1 == FT_WEATHER_OBJECT_UPDATE_CAMERA_COUNT && FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE == 1) {
                    darken_palette_for_rain(drop_count);
                }
                rebuild_weather_faces(mesh, drop_count, drop_count * 2);
            }
        }

        /* Chute de la pluie ou de la neige. */
        if (FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE == 1) {
            if (mesh[0] > 0) {
                g_sim_precipitation_offset_x_by_camera[camera_index] += 5;
                g_sim_precipitation_offset_y_by_camera[camera_index] -= 25;
                if ((int32_t)(ft_math_draw_random_unit() * 100.0) == 0 && 0.0 > FT_WEATHER_OBJECT_UPDATE_TIME) {
                    ft_sound_start_positional_sound(1, 0, 1, 0, 65536, 0, 0,
                        (float)(int32_t)car->rear_axle_x, (float)(int32_t)car->rear_axle_z);
                }
            }
        } else if (FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE == 2) {
            if (mesh[0] > 0) {
                double scale;
                int32_t drift_x;
                int32_t drift_z;

                g_sim_snow_sway_phase_by_camera[camera_index] += 0.11781;
                if (g_sim_snow_sway_phase_by_camera[camera_index] > 6.2831853071796) {
                    g_sim_snow_sway_phase_by_camera[camera_index] -= 6.2831853071796;
                }
                g_sim_precipitation_offset_x_by_camera[camera_index] =
                    (int32_t)(sin(g_sim_snow_sway_phase_by_camera[camera_index]) * 20.0);
                g_sim_precipitation_offset_y_by_camera[camera_index] -= 5;
                /* Les flocons dérivent à l'opposé de la vitesse de la voiture. */
                scale = car->speed_kmh * 0.3333333333333333 + 3.0;
                drift_x = (int32_t)(-(cos(car->motion_heading_rad) * scale));
                drift_z = (int32_t)(-(sin(car->motion_heading_rad) * scale));
                drop_count = mesh[1] / 2;
                /* Bizarrerie d'origine : chaque flocon recopie son premier sommet décalé dans son
                 * second et dans le second du suivant ; après le dernier, cela écrit dans les mots 3
                 * et 5 de la première face. */
                for (vertex = mesh + 2; drop_count > 0; --drop_count, vertex += 6) {
                    x = vertex[0] + drift_x;
                    z = vertex[2] + drift_z;
                    vertex[3] = x;
                    vertex[5] = z;
                    vertex[9] = x;
                    vertex[11] = z;
                }
            }
        }

        if (g_sim_precipitation_offset_y_by_camera[camera_index] < -800) {
            g_sim_precipitation_offset_x_by_camera[camera_index] = 0;
            g_sim_precipitation_offset_y_by_camera[camera_index] += 800;
        }

        /* Les neuf objets de la vue en carrés de 1000 unités autour de la voiture. */
        owner = &FT_WEATHER_OBJECT_UPDATE_OWNER_BASE[camera_index * 9];
        for (row = 0; row < 3; ++row) {
            for (column = 0; column < 3; ++column, ++owner) {
                height = (int32_t)(car->position_y - 200.0);
                z = ((int32_t)(car->position_z * 0.001) + row) * 1000 - 1000;
                x = (((int32_t)(car->position_x * 0.001) + column) * 5 - 5) * 25;
                owner->position_x = g_sim_precipitation_offset_x_by_camera[camera_index] + x * 8;
                owner->position_y = g_sim_precipitation_offset_y_by_camera[camera_index] + height;
                owner->position_z = z;
                owner->angle_x = 0;
                owner->angle_y = 0;
                owner->angle_z = 0;
                if (ft_scene_move_world_object(owner) != 0) {
                    ft_diag_debug_log("FEL VID LI_MOVEOBJECT WEATHER\n");
                }
            }
        }

        voice = ft_audio_resolve_sound_voice_handle(g_sim_weather_sound_handles[camera_index]);
        if (voice != 0) {
            voice->volume = (uint32_t)(int32_t)(((double)mesh[0] * 0.01) * 65536.0);
        }

        /* Pluie : un éclair de temps en temps, au-dessus d'un segment proche de la voiture. */
        if (FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE == 1 && camera_speed_range_flag(camera_index) == 1 &&
            g_race_has_obstacles == 1 && (int32_t)(ft_math_draw_random_unit() * 200.0) == 0) {
            /* Bizarrerie d'origine : le tirage réutilise la case de l'indice de caméra, et la boucle
             * des vues continue avec cette valeur. */
            random_offset = (int32_t)(ft_math_draw_random_unit() * 4.0);
            camera_index = random_offset;
            segment = abs(car->track_segment) + random_offset;
            if (segment >= g_sim_track_segment_count) {
                segment = random_offset;
            }
            placement = &g_sim_level_placements->records[g_race_track_segments[segment].forward_placement];
            x = placement->x + 25600;
            y = -placement->y;
            z = placement->z + 25600;
            g_sim_dynamic_effect_request.words[0] = 6;
            g_sim_dynamic_effect_request.words[1] = (int32_t)(((double)x + ft_math_draw_random_unit() * 200.0 - 100.0) * 1024.0);
            g_sim_dynamic_effect_request.words[2] = y << 10;
            g_sim_dynamic_effect_request.words[3] = (int32_t)(((double)z + ft_math_draw_random_unit() * 200.0 - 100.0) * 1024.0);
            g_sim_dynamic_effect_request.words[6] = 6;
            g_sim_dynamic_effect_request.words[5] = 0;
            g_sim_dynamic_effect_request.words[4] = owner_index;
            ft_sim_insert_dynamic_world_object(FT_WEATHER_OBJECT_UPDATE_EFFECT);
            ft_sound_start_positional_sound(1, 0, 2, 0, 65536, 0, 0,
                (float)(int32_t)car->rear_axle_x, (float)(int32_t)car->rear_axle_z);
        }
    }

    /* TEST AH,1 takes the assignment for less-than and unordered. */
    if (!((double)(FT_WEATHER_OBJECT_UPDATE_WEATHER_PHASE + 2) >= FT_WEATHER_OBJECT_UPDATE_PHASE_LIMIT)) {
        FT_WEATHER_OBJECT_UPDATE_WEATHER_PHASE = (int32_t)FT_WEATHER_OBJECT_UPDATE_PHASE_LIMIT;
    }

finish_sound_fade:
    /* Volume du son de pluie (ou du vent, mode 3) : monte dans la zone, descend en dehors. */
    if (FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE == 1 || 3 == FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE) {
        for (camera_index = 0; camera_index < FT_WEATHER_OBJECT_UPDATE_CAMERA_COUNT; ++camera_index) {
            voice = ft_audio_resolve_sound_voice_handle(g_sim_weather_sound_handles[camera_index]);
            if (voice == 0) {
                continue;
            }
            if (camera_speed_range_flag(camera_index) == 1) {
                if ((int32_t)voice->volume < 30000) {
                    voice->volume += 2500;
                }
            } else if (camera_speed_range_flag(camera_index) == 0) {
                if ((int32_t)voice->volume > 0) {
                    voice->volume -= 2500;
                    if ((int32_t)voice->volume < 0) {
                        voice->volume = 0;
                    }
                }
            }
        }
    }
}
