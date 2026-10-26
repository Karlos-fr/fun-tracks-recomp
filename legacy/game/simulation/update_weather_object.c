/* ft_sim_update_weather_object (0x00434840). Original file: pool 0x0047A448-0x0047A4D7;
 * ft_sim_update_weather_system repeats 120 (0x0047A448 here, 0x0047A518 there).
 */
#include "simulation/update_weather_object.h"
#include "reconstruction/global_data_links.h"

/* Origine : 0x00434840 UpdateWeatherObject. */
/*
 * Updates weather mesh buffers, weather spatial owners, weather audio and
 * lightning effects.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_sim_update_weather_object(void)
{
    /* Keep the measured order of locals and independent mesh/motion calculations. */
    int temp_10;
    /* Camera index, later reused for the random effect offset (same slot as the original). */
    int camera_index_14;
    int32_t owner_index_1c;
    int32_t list_18;
    int loop_20;
    int car_offset_28;
    int ptr_24;
    int esi_value;
    int eax_value;
    int32_t edi_value;
    int32_t ebx_value;
    int32_t edx_value;
    int ebp_value;
    int *list_words;
    void *voice;

    /* Keep the original threshold address and ordered x87 comparison. */
    if (FT_WEATHER_OBJECT_UPDATE_I(((uint8_t *)FT_WEATHER_OBJECT_UPDATE_CAR_BASE) + 1320) == 1) {
        if (FT_WEATHER_OBJECT_UPDATE_TIME >= 120.0) {
            eax_value = FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE;
            if (eax_value == 1 || eax_value == 2) {
                eax_value = FT_WEATHER_OBJECT_UPDATE_PRIMARY;
                edx_value = FT_WEATHER_OBJECT_UPDATE_I(eax_value + 4);
                if (edx_value <= 0) {
                    eax_value = FT_WEATHER_OBJECT_UPDATE_SECONDARY;
                    edx_value = FT_WEATHER_OBJECT_UPDATE_I(eax_value + 4);
                    if (edx_value <= 0) {
                        goto finish_sound_fade;
                    }
                }
                eax_value = FT_WEATHER_OBJECT_UPDATE_RACE_MODE;
                if (eax_value == 0 && FT_WEATHER_OBJECT_UPDATE_I(((uint8_t *)FT_WEATHER_OBJECT_UPDATE_CAR_BASE) + 1320) == 1 &&
                        FT_WEATHER_OBJECT_UPDATE_TIME >= 120.0) {
                    goto reset_weather;
                }
                eax_value = FT_WEATHER_OBJECT_UPDATE_RACE_MODE;
                if (eax_value == 1 && FT_WEATHER_OBJECT_UPDATE_I(((uint8_t *)FT_WEATHER_OBJECT_UPDATE_CAR_BASE) + 1320) == 1 &&
                        FT_WEATHER_OBJECT_UPDATE_I(((uint8_t *)FT_WEATHER_OBJECT_UPDATE_CAR_BASE) + 19828) == 1 &&
                        FT_WEATHER_OBJECT_UPDATE_TIME >= 120.0) {
reset_weather:
                    ft_render_upload_graphics_palette((uint32_t)(FT_WEATHER_OBJECT_UPDATE_SOUND_BASE + 8));
                    FT_WEATHER_OBJECT_UPDATE_I(FT_WEATHER_OBJECT_UPDATE_PRIMARY + 4) = 0;
                    FT_WEATHER_OBJECT_UPDATE_I(FT_WEATHER_OBJECT_UPDATE_SECONDARY + 4) = 0;
                    goto finish_sound_fade;
                }
                goto finish_sound_fade;
            }
        }
    }

    eax_value = FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE;
    if (eax_value != 1) {
        if (eax_value != 2) {
            goto finish_sound_fade;
        }
    }

    camera_index_14 = 0;
    if (FT_WEATHER_OBJECT_UPDATE_CAMERA_COUNT <= 0) {
        goto after_camera_loop;
    }

camera_loop:
    eax_value = camera_index_14;
    if (eax_value == 0) {
        owner_index_1c = g_app_observed_car_index;
        list_18 = FT_WEATHER_OBJECT_UPDATE_PRIMARY;
    } else {
        owner_index_1c = 1;
        list_18 = FT_WEATHER_OBJECT_UPDATE_SECONDARY;
    }

    temp_10 = FT_WEATHER_OBJECT_UPDATE_WEATHER_PHASE + 2;
    if ((double)temp_10 >= FT_WEATHER_OBJECT_UPDATE_PHASE_LIMIT) {
        goto weather_motion;
    }

    eax_value = ((int *)&g_sim_participant0_speed_range_flag)[camera_index_14];
    if (eax_value != 1) {
        goto maybe_remove_weather;
    }
    if (!(0.0 > FT_WEATHER_OBJECT_UPDATE_TIME)) {
        goto maybe_remove_weather;
    }
    eax_value = FT_WEATHER_OBJECT_UPDATE_I(list_18 + 4);
    if (!((double)eax_value < 100.0)) {
        goto maybe_remove_weather;
    }

    esi_value = eax_value / 2;
    if (1 == FT_WEATHER_OBJECT_UPDATE_CAMERA_COUNT && FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE == 1) {
        temp_10 = esi_value;
        ft_render_upload_graphics_palette((uint32_t)ft_gfx_blend_rgb_palette_toward_color(
            (const uint8_t *)(8 + FT_WEATHER_OBJECT_UPDATE_SOUND_BASE), 34, 34, 49,
            ((double)temp_10 * 0.02) * 0.5, 0));
    }

    ebx_value = (int)(ft_math_draw_random_unit() * 1000.0);
    edi_value = (int)(ft_math_draw_random_unit() * 800.0);
    eax_value = (int)(ft_math_draw_random_unit() * 1000.0);

    if (FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE == 1) {
        FT_WEATHER_OBJECT_UPDATE_I(list_18) += 4;
        edx_value = esi_value << 4;
        ebp_value = FT_WEATHER_OBJECT_UPDATE_I(4 + list_18) + 2;
        FT_WEATHER_OBJECT_UPDATE_I(list_18 + 4) = ebp_value;
        edx_value += edx_value * 2 + list_18;
        ebp_value = ebx_value + 4;
        FT_WEATHER_OBJECT_UPDATE_I(edx_value + 8) = ebx_value;
        FT_WEATHER_OBJECT_UPDATE_I(edx_value + 12) = -edi_value;
        FT_WEATHER_OBJECT_UPDATE_I(edx_value + 16) = eax_value;
        FT_WEATHER_OBJECT_UPDATE_I(edx_value + 20) = ebp_value;
        FT_WEATHER_OBJECT_UPDATE_I(edx_value + 24) = 60 - edi_value;
        FT_WEATHER_OBJECT_UPDATE_I(edx_value + 28) = eax_value;
        FT_WEATHER_OBJECT_UPDATE_I(edx_value + 32) = ebx_value;
        FT_WEATHER_OBJECT_UPDATE_I(edx_value + 36) = -800 - edi_value;
        FT_WEATHER_OBJECT_UPDATE_I(edx_value + 40) = eax_value;
        FT_WEATHER_OBJECT_UPDATE_I(edx_value + 44) = ebp_value;
        FT_WEATHER_OBJECT_UPDATE_I(edx_value + 48) = -740 - edi_value;
        FT_WEATHER_OBJECT_UPDATE_I(52 + edx_value) = eax_value;
    } else if (FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE == 2) {
        FT_WEATHER_OBJECT_UPDATE_I(list_18) += 2;
        edx_value = esi_value + esi_value * 2;
        edx_value = list_18 + edx_value * 8;
        ebp_value = FT_WEATHER_OBJECT_UPDATE_I(4 + list_18) + 2;
        FT_WEATHER_OBJECT_UPDATE_I(4 + list_18) = ebp_value;
        FT_WEATHER_OBJECT_UPDATE_I(edx_value + 8) = ebx_value;
        FT_WEATHER_OBJECT_UPDATE_I(edx_value + 12) = -edi_value;
        FT_WEATHER_OBJECT_UPDATE_I(edx_value + 16) = eax_value;
        FT_WEATHER_OBJECT_UPDATE_I(edx_value + 20) = ebx_value;
        FT_WEATHER_OBJECT_UPDATE_I(edx_value + 24) = -800 - edi_value;
        FT_WEATHER_OBJECT_UPDATE_I(edx_value + 28) = eax_value;
    }

    edi_value = esi_value * 2 + 2;
    edx_value = 0;
    esi_value++;
    if (edi_value > 0) {
        eax_value = esi_value + esi_value * 2;
        ebx_value = list_18 + eax_value * 8 + 8;
        esi_value <<= 4;
        eax_value = esi_value + esi_value * 2;
        esi_value = eax_value + list_18 + 8;
        eax_value = 0;
        ebp_value = 0;
        do {
            if (FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE == 1) {
                FT_WEATHER_OBJECT_UPDATE_I(esi_value) = 13;
                FT_WEATHER_OBJECT_UPDATE_I(esi_value + 4) = eax_value;
                FT_WEATHER_OBJECT_UPDATE_I(esi_value + 8) = eax_value + 1;
                FT_WEATHER_OBJECT_UPDATE_I(esi_value + 12) = 30464;
                FT_WEATHER_OBJECT_UPDATE_I(esi_value + 16) = 31488;
                FT_WEATHER_OBJECT_UPDATE_I(esi_value + 20) = g_level_shd_aligned_allocation;
            } else if (FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE == 2) {
                FT_WEATHER_OBJECT_UPDATE_I(ebx_value) = 7;
                FT_WEATHER_OBJECT_UPDATE_I(ebx_value + 4) = edx_value;
                FT_WEATHER_OBJECT_UPDATE_I(ebx_value + 8) = ebp_value;
                FT_WEATHER_OBJECT_UPDATE_I(ebx_value + 12) = 29952;
                FT_WEATHER_OBJECT_UPDATE_I(ebx_value + 16) = 7936;
                FT_WEATHER_OBJECT_UPDATE_I(ebx_value + 20) = 37888;
                FT_WEATHER_OBJECT_UPDATE_I(ebx_value + 24) = ebp_value;
                FT_WEATHER_OBJECT_UPDATE_I(ebx_value + 28) = g_race_view_width_scale * 100;
                FT_WEATHER_OBJECT_UPDATE_I(ebx_value + 32) = g_race_view_height_scale * 100;
            }
            ebx_value += 36;
            esi_value += 24;
            eax_value += 2;
            edx_value++;
        } while (edx_value < edi_value);
    }

maybe_remove_weather:
    eax_value = ((int *)&g_sim_participant0_speed_range_flag)[camera_index_14];
    if (eax_value == 0 || !(0.0 > FT_WEATHER_OBJECT_UPDATE_TIME)) {
        eax_value = FT_WEATHER_OBJECT_UPDATE_I(list_18 + 4);
        if (eax_value > 0) {
            if (FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE == 1) {
                FT_WEATHER_OBJECT_UPDATE_I(list_18) -= 4;
                FT_WEATHER_OBJECT_UPDATE_I(list_18 + 4) -= 2;
            } else if (FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE == 2) {
                FT_WEATHER_OBJECT_UPDATE_I(list_18) -= 2;
                FT_WEATHER_OBJECT_UPDATE_I(4 + list_18) -= 2;
            }
            esi_value = FT_WEATHER_OBJECT_UPDATE_I(list_18 + 4) / 2;
            if (1 == FT_WEATHER_OBJECT_UPDATE_CAMERA_COUNT && FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE == 1) {
                temp_10 = esi_value;
                ft_render_upload_graphics_palette((uint32_t)ft_gfx_blend_rgb_palette_toward_color(
                    (const uint8_t *)(FT_WEATHER_OBJECT_UPDATE_SOUND_BASE + 8), 34, 34, 49,
                    ((double)temp_10 * 0.02) * 0.5, 0));
            }
            edx_value = 0;
            edi_value = esi_value * 2;
            if (edi_value > 0) {
                eax_value = esi_value + esi_value * 2;
                ebx_value = list_18 + eax_value * 8 + 8;
                esi_value <<= 4;
                eax_value = esi_value + esi_value * 2;
                esi_value = 0;
                ebp_value = list_18 + eax_value + 8;
                eax_value = 0;
                do {
                    if (FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE == 1) {
                        FT_WEATHER_OBJECT_UPDATE_I(ebp_value) = 13;
                        FT_WEATHER_OBJECT_UPDATE_I(ebp_value + 4) = eax_value;
                        FT_WEATHER_OBJECT_UPDATE_I(ebp_value + 8) = eax_value + 1;
                        FT_WEATHER_OBJECT_UPDATE_I(ebp_value + 12) = 30464;
                        FT_WEATHER_OBJECT_UPDATE_I(ebp_value + 16) = 31488;
                        FT_WEATHER_OBJECT_UPDATE_I(ebp_value + 20) = g_level_shd_aligned_allocation;
                    } else if (FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE == 2) {
                        FT_WEATHER_OBJECT_UPDATE_I(ebx_value) = 7;
                        FT_WEATHER_OBJECT_UPDATE_I(4 + ebx_value) = edx_value;
                        FT_WEATHER_OBJECT_UPDATE_I(ebx_value + 8) = esi_value;
                        FT_WEATHER_OBJECT_UPDATE_I(ebx_value + 12) = 29952;
                        FT_WEATHER_OBJECT_UPDATE_I(ebx_value + 16) = 7936;
                        FT_WEATHER_OBJECT_UPDATE_I(ebx_value + 20) = 37888;
                        FT_WEATHER_OBJECT_UPDATE_I(ebx_value + 24) = esi_value;
                        FT_WEATHER_OBJECT_UPDATE_I(ebx_value + 28) = 100 * g_race_view_width_scale;
                        FT_WEATHER_OBJECT_UPDATE_I(ebx_value + 32) = g_race_view_height_scale * 100;
                    }
                    ebx_value += 36;
                    ebp_value += 24;
                    eax_value += 2;
                    edx_value++;
                } while (edi_value > edx_value);
            }
        }
    }

weather_motion:
    if (FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE == 1) {
        if (FT_WEATHER_OBJECT_UPDATE_I(list_18) > 0) {
            /* Both lanes are loaded before either store. */
            eax_value = (*(int *)((((uint8_t *)&g_sim_precipitation_offset_x_by_camera[0]) + camera_index_14 * 4))) + 5;
            edx_value = (*(int *)((((uint8_t *)&g_sim_precipitation_offset_y_by_camera[0]) + camera_index_14 * 4))) - 25;
            (*(int *)((((uint8_t *)&g_sim_precipitation_offset_x_by_camera[0]) + camera_index_14 * 4))) = eax_value;
            (*(int *)((((uint8_t *)&g_sim_precipitation_offset_y_by_camera[0]) + camera_index_14 * 4))) = edx_value;
            if ((int)(ft_math_draw_random_unit() * 100.0) == 0 &&
                    0.0 > FT_WEATHER_OBJECT_UPDATE_TIME) {
                eax_value = owner_index_1c;
                esi_value = owner_index_1c;
                esi_value <<= 8;
                esi_value += eax_value;
                esi_value = eax_value + (esi_value + esi_value * 8) * 2;
                esi_value = ((uint8_t *)FT_WEATHER_OBJECT_UPDATE_CAR_BASE) + esi_value * 4;
                temp_10 = (int)FT_WEATHER_OBJECT_UPDATE_D(esi_value + 80);
                ft_sound_start_positional_sound(1, 0, 1, 0, 65536, 0, 0,
                    (float)(int)FT_WEATHER_OBJECT_UPDATE_D(esi_value + 72),
                    (float)temp_10);
            }
        }
    } else if (FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE == 2) {
        if (FT_WEATHER_OBJECT_UPDATE_I(list_18) > 0) {
            g_sim_snow_sway_phase_by_camera[camera_index_14] += 0.11781;
            if (g_sim_snow_sway_phase_by_camera[camera_index_14] > 6.2831853071796) {
                g_sim_snow_sway_phase_by_camera[camera_index_14] -= 6.2831853071796;
            }
            eax_value = (int)(sin(g_sim_snow_sway_phase_by_camera[camera_index_14]) *
                20.0);
            (*(int *)((((uint8_t *)&g_sim_precipitation_offset_x_by_camera[0]) + camera_index_14 * 4))) = eax_value;
            (*(int *)((((uint8_t *)&g_sim_precipitation_offset_y_by_camera[0]) + camera_index_14 * 4))) -= 5;
            ebp_value = FT_WEATHER_OBJECT_UPDATE_CAR_BASE;
            ebx_value = owner_index_1c;
            edi_value = owner_index_1c;
            edi_value <<= 8;
            edi_value += ebx_value;
            edi_value = ebx_value + (edi_value + edi_value * 8) * 2;
            {
                double scale;
                edi_value = ebp_value + edi_value * 4;
                scale = FT_WEATHER_OBJECT_UPDATE_D(edi_value + 280) * 0.3333333333333333;
                scale += 3.0;
                esi_value = (int)(-(cos(FT_WEATHER_OBJECT_UPDATE_D(edi_value + 256)) * scale));
                edi_value = (int)(-(sin(FT_WEATHER_OBJECT_UPDATE_D(edi_value + 256)) * scale));
            }
            eax_value = FT_WEATHER_OBJECT_UPDATE_I(4 + list_18) / 2;
            if (eax_value > 0) {
                ebx_value = list_18 + 8;
                do {
                    edx_value = FT_WEATHER_OBJECT_UPDATE_I(ebx_value) + esi_value;
                    ebp_value = FT_WEATHER_OBJECT_UPDATE_I(ebx_value + 8);
                    ebx_value += 24;
                    FT_WEATHER_OBJECT_UPDATE_I(ebx_value - 12) = edx_value;
                    ebp_value += edi_value;
                    FT_WEATHER_OBJECT_UPDATE_I(ebx_value - 4) = ebp_value;
                    FT_WEATHER_OBJECT_UPDATE_I(ebx_value + 12) = edx_value;
                    FT_WEATHER_OBJECT_UPDATE_I(ebx_value + 20) = ebp_value;
                    --eax_value;
                } while (0 != eax_value);
            }
        }
    }

    ptr_24 = (int)(uintptr_t)(((uint8_t *)&g_sim_precipitation_offset_y_by_camera[0]) + camera_index_14 * 4);
    eax_value = FT_WEATHER_OBJECT_UPDATE_I(ptr_24);
    if (eax_value < -800) {
        (*(int *)((((uint8_t *)&g_sim_precipitation_offset_x_by_camera[0]) + camera_index_14 * 4))) = 0;
        eax_value += 800;
        FT_WEATHER_OBJECT_UPDATE_I(ptr_24) = eax_value;
    }

    edx_value = owner_index_1c;
    eax_value = owner_index_1c;
    eax_value = (eax_value << 8) + edx_value;
    edx_value = eax_value + eax_value * 8;
    loop_20 = 0;
    car_offset_28 = (edx_value * 2 + owner_index_1c) * 4;
    edi_value = (camera_index_14 + camera_index_14 * 8) << 5;
    for (; loop_20 < 3; loop_20++) {
        for (esi_value = 0; esi_value < 3; esi_value++) {
            ebp_value = ((uint8_t *)FT_WEATHER_OBJECT_UPDATE_CAR_BASE) + car_offset_28;
            temp_10 = (int)(FT_WEATHER_OBJECT_UPDATE_D(ebp_value + 8) - 200.0);
            eax_value = (int)(FT_WEATHER_OBJECT_UPDATE_D(ebp_value + 16) * 0.001);
            ebx_value = loop_20 + eax_value;
            ebx_value = (((ebx_value + ebx_value * 4 - 5) * 5) * 5) << 3;
            eax_value = (int)(FT_WEATHER_OBJECT_UPDATE_D(ebp_value + 0) * 0.001);
            eax_value += esi_value;
            eax_value = ((eax_value + eax_value * 4 - 5) * 5) * 5;
            edx_value = (*(int *)((((uint8_t *)&g_sim_precipitation_offset_x_by_camera[0]) + camera_index_14 * 4)));
            ebp_value = ptr_24;
            eax_value = edx_value + eax_value * 8;
            FT_WEATHER_OBJECT_UPDATE_I(((uint8_t *)FT_WEATHER_OBJECT_UPDATE_OWNER_BASE) + edi_value + 4) = eax_value;
            eax_value = FT_WEATHER_OBJECT_UPDATE_I(ebp_value) + temp_10;
            FT_WEATHER_OBJECT_UPDATE_I(((uint8_t *)FT_WEATHER_OBJECT_UPDATE_OWNER_BASE) + edi_value + 8) = eax_value;
            FT_WEATHER_OBJECT_UPDATE_I(((uint8_t *)FT_WEATHER_OBJECT_UPDATE_OWNER_BASE) + edi_value + 12) = ebx_value;
            FT_WEATHER_OBJECT_UPDATE_I(((uint8_t *)FT_WEATHER_OBJECT_UPDATE_OWNER_BASE) + edi_value + 16) = 0;
            FT_WEATHER_OBJECT_UPDATE_I(((uint8_t *)FT_WEATHER_OBJECT_UPDATE_OWNER_BASE) + edi_value + 20) = 0;
            FT_WEATHER_OBJECT_UPDATE_I(((uint8_t *)FT_WEATHER_OBJECT_UPDATE_OWNER_BASE) + edi_value + 24) = 0;
            if (ft_scene_move_world_object((void *)(((uint8_t *)FT_WEATHER_OBJECT_UPDATE_OWNER_BASE) + edi_value)) != 0) {
                ft_diag_debug_log("FEL VID LI_MOVEOBJECT WEATHER\n");
            }
            edi_value += 32;
        }
    }

    voice = ft_audio_resolve_sound_voice_handle(((int *)g_sim_weather_sound_handles)[camera_index_14]);
    if (voice != 0) {
        ((int32_t *)voice)[3] =
            (int)(((double)FT_WEATHER_OBJECT_UPDATE_I(list_18) * 0.01) * 65536.0);
    }

    if (FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE == 1 &&
            ((int *)&g_sim_participant0_speed_range_flag)[camera_index_14] == 1 &&
            g_race_has_obstacles == 1 &&
            (int)(ft_math_draw_random_unit() * 200.0) == 0) {
        /* Original +08F8 reuses the camera-index slot for this random value. */
        camera_index_14 = (int)(ft_math_draw_random_unit() * 4.0);
        eax_value = ((uint8_t *)FT_WEATHER_OBJECT_UPDATE_CAR_BASE) + car_offset_28;
        ebx_value = g_sim_track_segment_count;
        eax_value = abs(FT_WEATHER_OBJECT_UPDATE_I(eax_value + 868)) + camera_index_14;
        if (eax_value < ebx_value) {
            eax_value = FT_WEATHER_OBJECT_UPDATE_I(((uint8_t *)g_race_track_segments) + (eax_value + eax_value * 2) * 8);
        } else {
            eax_value = FT_WEATHER_OBJECT_UPDATE_I(((uint8_t *)g_race_track_segments) + (camera_index_14 + camera_index_14 * 2) * 8);
        }
        eax_value = ((uint8_t *)g_sim_level_placements) + eax_value * 20;
        edi_value = FT_WEATHER_OBJECT_UPDATE_I(eax_value + 12) + 25600;
        ebx_value = -FT_WEATHER_OBJECT_UPDATE_I(eax_value + 16);
        ebp_value = FT_WEATHER_OBJECT_UPDATE_I(eax_value + 20) + 25600;
        esi_value = 6;
        g_sim_dynamic_effect_request.words[0] = esi_value;
        g_sim_dynamic_effect_request.words[1] = (int)(((double)edi_value + ft_math_draw_random_unit() *
            200.0 - 100.0) * 1024.0);
        g_sim_dynamic_effect_request.words[2] = ebx_value << 10;
        g_sim_dynamic_effect_request.words[3] = (int)(((double)ebp_value + ft_math_draw_random_unit() *
            200.0 - 100.0) * 1024.0);
        g_sim_dynamic_effect_request.words[6] = esi_value;
        g_sim_dynamic_effect_request.words[5] = 0;
        g_sim_dynamic_effect_request.words[4] = owner_index_1c;
        ft_sim_insert_dynamic_world_object(FT_WEATHER_OBJECT_UPDATE_EFFECT);
        esi_value = ((uint8_t *)FT_WEATHER_OBJECT_UPDATE_CAR_BASE) + car_offset_28;
        temp_10 = (int)FT_WEATHER_OBJECT_UPDATE_D(esi_value + 80);
        ft_sound_start_positional_sound(1, 0, 2, 0, 65536, 0, 0,
            (float)(int)FT_WEATHER_OBJECT_UPDATE_D(esi_value + 72), (float)temp_10);
    }

    eax_value = camera_index_14 + 1;
    camera_index_14 = eax_value;
    if (eax_value < FT_WEATHER_OBJECT_UPDATE_CAMERA_COUNT) {
        goto camera_loop;
    }

after_camera_loop:
    temp_10 = FT_WEATHER_OBJECT_UPDATE_WEATHER_PHASE + 2;
    /* TEST AH,1 takes the assignment for less-than and unordered. */
    if (!((double)temp_10 >= FT_WEATHER_OBJECT_UPDATE_PHASE_LIMIT)) {
        FT_WEATHER_OBJECT_UPDATE_WEATHER_PHASE = (int)FT_WEATHER_OBJECT_UPDATE_PHASE_LIMIT;
    }

finish_sound_fade:
    eax_value = FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE;
    if (eax_value == 1 || 3 == eax_value) {
        /* Voice word 3 is the volume; indexing it as long[] keeps each access on [voice+0Ch]. */
        esi_value = 0;
        edi_value = 0;
        if (FT_WEATHER_OBJECT_UPDATE_CAMERA_COUNT > esi_value) {
            do {
                voice = ft_audio_resolve_sound_voice_handle(*(int *)(((uint8_t *)g_sim_weather_sound_handles) + esi_value));
                if (voice != 0) {
                    eax_value = *(int *)((char *)&g_sim_participant0_speed_range_flag + esi_value);
                    if (eax_value == 1) {
                        edx_value = ((int32_t *)voice)[3];
                        if (edx_value < 30000) {
                            edx_value += 2500;
                            ((int32_t *)voice)[3] = edx_value;
                        }
                    } else if (eax_value == 0) {
                        eax_value = ((int32_t *)voice)[3];
                        if (eax_value > 0) {
                            eax_value -= 2500;
                            ((int32_t *)voice)[3] = eax_value;
                            if (eax_value < 0) {
                                ((int32_t *)voice)[3] = 0;
                            }
                        }
                    }
                }
                esi_value += 4;
                ++edi_value;
            } while (FT_WEATHER_OBJECT_UPDATE_CAMERA_COUNT > edi_value);
        }
    }
}
