/**
 * @file render_race_hud_status.c
 * @brief Interface de course d'une voiture (0x0043F050).
 *
 * Fichier d'origine : réserve 0x0047A8B0-0x0047A947 ; ft_app_format_race_time répète 100.
 */
#include "game/application/timed_messages.h"
#include "game/audio/audio.h"
#include "game/application/render_race_hud_status.h"
#include "game/data/global_data_links.h"
#include "game/settings/game_settings.h"
#include "render/software/software_render_parameters.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/race_session_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/world_asset_loading.h"
#include "game/data/unresolved_absolute_tables.h"
#include "game/renderer/empty_render_submission.h"
#include "game/renderer/renderer_byte_lookup.h"
#include "game/simulation/active_car_auxiliary_position.h"
#include "game/simulation/active_car_ghost_recording.h"
#include "game/simulation/dynamic_world_object_insert.h"
#include "game/simulation/dynamic_world_object_update.h"
#include "game/simulation/race_participant_vehicles.h"
#include "game/simulation/race_render_configuration.h"
#include "game/simulation/race_timing_reset.h"
#include "game/simulation/race_world_initialization.h"
#include "game/ui/pause_menu_overlay.h"
#include "render/ft_render_scene.h"
#include "game/text/ft_text.h"

/*
 * Race HUD/status renderer.
 *
 * Probable original compilation unit: race renderer / HUD.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */


/* Vues locales des données d'origine ; aucune donnée n'est définie ici. */
#define FT_HUD_FT_WORDS(block) ((int32_t *)(void *)(block))
#define FT_HUD_g_FtRaceMode g_race_network_mode
#define FT_HUD_g_FtRaceViewSelection g_race_game_mode
#define FT_HUD_g_FtRaceParticipantCount g_sim_active_car_count
#define FT_HUD_g_FtHudSequenceState g_race_hud_sequence_state
#define FT_HUD_g_FtHudSpriteAlpha g_race_sprite_transform.scale_00
/* La rotation du sprite est le float qui suit l'échelle (0x563D74). */
#define FT_HUD_g_FtHudSpriteRotation g_race_sprite_transform.angle_04
#define FT_HUD_g_FtCurrentLapOrPosition g_sim_remaining_participant_count
#define FT_HUD_g_FtRaceEliminationSlots ((int32_t *)&g_race_finish_banner_timers[0])
#define FT_HUD_g_FtHudSlotTimers FT_HUD_FT_WORDS(g_race_hud_slot_timers)
#define FT_HUD_g_FtHudSlotTriggered ((int32_t *)&g_race_hud_slot_triggered[0])
#define FT_HUD_g_FtHudSlotX ((int32_t *)&g_race_hud_slot_x[0])
#define FT_HUD_g_FtHudSlotY ((int32_t *)&g_race_hud_slot_y[0])
#define FT_HUD_g_FtHudPositionTableA ((int32_t *)(uintptr_t)g_sim_active_race_render_configuration)
#define FT_HUD_g_FtHudPositionTableB ((int32_t *)(uintptr_t)(g_race_hud_configuration))
#define FT_HUD_g_FtHudResourceTable (&g_race_resource_handles[0])
#define FT_HUD_YELLOW_FONTS (g_race_font_handles.yellow)
#define FT_HUD_g_FtHudGaugeIconTable (&g_race_resource_handles[29])
#define FT_HUD_g_FtHudDriverIconTable (&g_race_resource_handles[87])
#define FT_HUD_g_FtHudParticipantIconTable (&g_race_resource_handles[97])
#define FT_HUD_g_FtHudObjectiveIconTable (&g_race_resource_handles[109])
#define FT_HUD_g_FtHudScreenIconA g_race_resource_handles[131]
#define FT_HUD_g_FtHudScreenIconB g_race_resource_handles[132]
#define FT_HUD_g_FtHudMarkerIcon g_race_resource_handles[133]
#define FT_HUD_g_FtHudScaleDivisor g_sim_track_segment_count
#define FT_HUD_g_FtHudPrimitiveStorage ((unsigned char *)(uintptr_t)g_render_command_write_cursor)

#define FT_HUD_FT_CAR_STATUS_STRIDE (int32_t)sizeof(FtSimCar)
#define FT_HUD_FT_HUD_RECT_STRIDE 76
#define FT_HUD_FT_RACE_BODY_STRIDE 200
#define FT_HUD_FT_CAR_BASE ((unsigned char *)(void *)g_car_state_base)
#define FT_HUD_FT_RECT_BASE ((unsigned char *)(void *)g_race_participant_base)
#define FT_HUD_FT_BODY_BASE ((unsigned char *)(void *)g_sim_car_camera_base)


/* Origine : 0x00552D90 g_FtOpaqueZeroFillRegion_00552D90. */
int32_t g_race_hud_slot_x[24];
/* Origine : 0x00552DF0 g_FtOpaqueZeroFillRegion_00552D90. */
int32_t g_race_hud_slot_y[20];

/* Origine : 0x00553068 g_FtObservedAbsoluteData_00553068. */
int32_t g_race_is_ghost_car_enabled;

/* Échelle et rotation des sprites du tableau de bord.
 * Origine : 0x00563D70 g_FtObservedAbsoluteData_00563D70 (échelle), 0x00563D74 (rotation). */
FtSoftwareRendererTransform g_race_sprite_transform;

/* Origine : 0x0043F050 RenderRaceHUDStatus. */
/** Dessine l'interface de course (place, tour, temps...) de la voiture car_index. */
void ft_app_render_race_hud_status(int32_t car_index, void *effect_context)
{
    int body_offset;
    int32_t left;
    int32_t top;
    int32_t right;
    int32_t bottom;
    int32_t participant_offset;
    int32_t position[2];
    int32_t local_value;
    int32_t local_value_b;
    FtSoftwareRendererResourceHandle *resource;
    int32_t loop_index;
    int32_t slot_offset;
    int32_t table_index;
    FtRaceParticipant *rect;
    FtSimCarCamera *body;
    unsigned char *car;
    int car_offset;
    double scale;
    double values[8];
    char text[32];

    participant_offset = car_index * FT_HUD_FT_HUD_RECT_STRIDE;
    rect = (FtRaceParticipant *)(void *)(FT_HUD_FT_RECT_BASE + participant_offset);
    ft_render_set_software_viewport(left = rect->view_left, top = rect->view_top,
        right = rect->view_right, bottom = rect->view_bottom);

    body_offset = car_index * FT_HUD_FT_RACE_BODY_STRIDE;
    body = (FtSimCarCamera *)(void *)(FT_HUD_FT_BODY_BASE + body_offset);
    if ((body->extra_height != 0.0) &&
            g_game_paused != 1) {
        if (ft_math_draw_random_unit() >= 0.5) {
            body = (FtSimCarCamera *)(void *)(FT_HUD_FT_BODY_BASE + body_offset);
            scale = body->extra_height * 0.04;
            rect = (FtRaceParticipant *)(void *)(FT_HUD_FT_RECT_BASE + participant_offset);
            left = (int32_t)((double)rect->view_left + scale);
            top = (int32_t)((double)rect->view_top + scale);
            right = (int32_t)((double)rect->view_right + scale);
            bottom = (int32_t)((double)rect->view_bottom + scale);
        } else {
            body = (FtSimCarCamera *)(void *)(FT_HUD_FT_BODY_BASE + body_offset);
            scale = body->extra_height * (-0.04);
            rect = (FtRaceParticipant *)(void *)(FT_HUD_FT_RECT_BASE + participant_offset);
            left = (int32_t)((double)rect->view_left + scale);
            top = (int32_t)((double)rect->view_top + scale);
            right = (int32_t)((double)rect->view_right + scale);
            bottom = (int32_t)((double)rect->view_bottom + scale);
        }
    }

    else {
        rect = (FtRaceParticipant *)(void *)(FT_HUD_FT_RECT_BASE + participant_offset);
        left = rect->view_left;
        top = rect->view_top;
        right = rect->view_right;
        bottom = rect->view_bottom;
    }

    /* Recomp (docs/WIDESCREEN_PLAN.md, étape 3) : en écran large, chaque partie de l'interface suit
     * le bord de la vue élargie d'après lequel elle est placée ici (left, right ou le milieu). Temps
     * et place : bord gauche. */
    ft_render_scene_set_interface_anchor(FT_RENDER_ANCHOR_LEFT);
    if (FT_HUD_g_FtRaceViewSelection != 3) {
        position[0]=(left+7)<<8;
        position[1]=(top+7)<<8;
        ft_render_draw_software_resource(FT_HUD_g_FtHudResourceTable[0],position,0);
        g_render_active_color_lookup_table=g_race_color_blend_table;

        if (g_race_start_countdown_time==(-1.0)) {
            car=FT_HUD_FT_CAR_BASE+car_index*FT_HUD_FT_CAR_STATUS_STRIDE;
            ft_render_lft_text(ft_app_format_race_time(((FtSimCar *)(car))->race_time_s),
                FT_HUD_YELLOW_FONTS[g_race_render_configuration_index],left+7,
                FT_HUD_g_FtHudPositionTableA[0]+top);
        } else {
            ft_render_lft_text("--:--:--",
                FT_HUD_YELLOW_FONTS[g_race_render_configuration_index],left+7,
                FT_HUD_g_FtHudPositionTableA[0]+top);
        }
        position[0]=(left+7)<<8;
        position[1]=(FT_HUD_g_FtHudPositionTableB[0]+top)<<8;
        ft_render_draw_software_resource(FT_HUD_g_FtHudResourceTable[1],position,0);
        if ((-1.0) == g_race_start_countdown_time) {
            car=FT_HUD_FT_CAR_BASE+car_index*FT_HUD_FT_CAR_STATUS_STRIDE;
            if (((FtSimCar *)(car))->laps_completed==0) {
                ft_render_lft_text(ft_app_format_race_time(((FtSimCar *)(car))->lap_time_s),
                    FT_HUD_YELLOW_FONTS[g_race_render_configuration_index],left+7,
                    FT_HUD_g_FtHudPositionTableA[1]+top);
            } else {
                ft_render_lft_text(ft_app_format_race_time(((FtSimCar *)(car))->lap_times_s[1]),
                    FT_HUD_YELLOW_FONTS[g_race_render_configuration_index],left+7,
                    FT_HUD_g_FtHudPositionTableA[1]+top);
            }
        } else {
            ft_render_lft_text("--:--:--",
                FT_HUD_YELLOW_FONTS[g_race_render_configuration_index],left+7,
                FT_HUD_g_FtHudPositionTableA[1]+top);
        }
        car=FT_HUD_FT_CAR_BASE+car_index*FT_HUD_FT_CAR_STATUS_STRIDE;
        if (((FtSimCar *)(car))->laps_completed==1) {
            ft_render_lft_text(ft_app_format_race_time(((FtSimCar *)(car))->lap_time_s),
                FT_HUD_YELLOW_FONTS[g_race_render_configuration_index],left+7,
                FT_HUD_g_FtHudPositionTableA[2]+top);
        }
        else if (((FtSimCar *)(car))->laps_completed>1) {
            ft_render_lft_text(ft_app_format_race_time(((FtSimCar *)(car))->lap_times_s[2]),
                FT_HUD_YELLOW_FONTS[g_race_render_configuration_index],left+7,
                FT_HUD_g_FtHudPositionTableA[2]+top);
        }
        car=FT_HUD_FT_CAR_BASE+car_index*FT_HUD_FT_CAR_STATUS_STRIDE;
        if (((FtSimCar *)(car))->laps_completed==2) {
            ft_render_lft_text(ft_app_format_race_time(((FtSimCar *)(car))->lap_time_s),
                FT_HUD_YELLOW_FONTS[g_race_render_configuration_index],left+7,
                FT_HUD_g_FtHudPositionTableA[3]+top);
        }
        else if (((FtSimCar *)(car))->laps_completed>2) {
            ft_render_lft_text(ft_app_format_race_time(((FtSimCar *)(car))->lap_times_s[3]),
                FT_HUD_YELLOW_FONTS[g_race_render_configuration_index],left+7,
                FT_HUD_g_FtHudPositionTableA[3]+top);
        }
    }

    if (FT_HUD_g_FtRaceParticipantCount > 1 || g_race_is_ghost_car_enabled == 1) {

        if (FT_HUD_g_FtRaceViewSelection != 3) {
            position[0] = (FT_HUD_g_FtHudPositionTableB[1] + left) << 8;
            position[1] = (FT_HUD_g_FtHudPositionTableB[2] + bottom) << 8;
            ft_render_draw_software_resource(FT_HUD_g_FtHudResourceTable[2], position, 0);
            car = FT_HUD_FT_CAR_BASE+car_index*FT_HUD_FT_CAR_STATUS_STRIDE;
            sprintf(text, "%d",
                ((FtSimCar *)(car))->has_finished == 0 ? ((FtSimCar *)(car))->race_position : ((FtSimCar *)(car))->finish_position);
        } else {
            car = FT_HUD_FT_CAR_BASE + car_index*FT_HUD_FT_CAR_STATUS_STRIDE;
            if (((FtSimCar *)(car))->has_finished == 0) {
                sprintf(text, "%d/%d", ((FtSimCar *)(car))->race_position, FT_HUD_g_FtCurrentLapOrPosition);
            } else {
                sprintf(text, "%d", ((FtSimCar *)(car))->race_position);
            }
        }
        ft_render_lft_text(text, g_race_font_handles.position[g_race_render_configuration_index],
                     FT_HUD_g_FtHudPositionTableA[4] + left,
                     FT_HUD_g_FtHudPositionTableA[5] + bottom);
    }

    /* Compteur, aiguille, rapport et turbo : bord droit. */
    ft_render_scene_set_interface_anchor(FT_RENDER_ANCHOR_RIGHT);
    ft_app_update_race_hud_and_car_viewport_effects(car_index,effect_context);

    car_offset = car_index * FT_HUD_FT_CAR_STATUS_STRIDE;
    car = FT_HUD_FT_CAR_BASE + car_offset;
    local_value = ((FtSimCar *)(car))->gear << 2;
    if (((FtSimCar *)(car))->gear_display < (double)local_value) {
        ((FtSimCar *)(car))->gear_display = ((FtSimCar *)(car))->gear_display + g_app_simulation_frame_delta * 0.5;
        car = car_offset + FT_HUD_FT_CAR_BASE;
        local_value = ((FtSimCar *)(car))->gear<<2;
        if ((double)local_value < ((FtSimCar *)(car))->gear_display) {
            ((FtSimCar *)(car))->gear_display = (double)local_value;
        }
    }
    car = FT_HUD_FT_CAR_BASE+car_offset;
    local_value = ((FtSimCar *)(car))->gear << 2;
    if ((double)local_value < ((FtSimCar *)(car))->gear_display) {
        ((FtSimCar *)(car))->gear_display = ((FtSimCar *)(car))->gear_display + g_app_simulation_frame_delta * (-0.5);
        car = FT_HUD_FT_CAR_BASE+car_offset;
        local_value = ((FtSimCar *)(car))->gear<<2;
        if (((FtSimCar *)(car))->gear_display < (double)local_value) {
            ((FtSimCar *)(car))->gear_display = (double)local_value;
        }
    }

    position[0] = (FT_HUD_g_FtHudPositionTableB[3] + right) << 8;
    position[1] = (FT_HUD_g_FtHudPositionTableB[4] + bottom) << 8;
    ft_render_draw_software_resource(FT_HUD_g_FtHudResourceTable[5 + (int32_t)(((FtSimCar *)(FT_HUD_FT_CAR_BASE+car_offset))->gear_display)], position, 0);

    if (g_race_render_configuration_index == 0) {
        values[0] = 4.2;
    }
    if (g_race_render_configuration_index == 1) {
        values[0] = 2.1;
    }
    if (g_race_render_configuration_index == 2) {
        values[0] = 1.0;
    }

    g_world_record_pool_base[0] = g_render_command_write_cursor;
    g_world_record_pool_base[1] = g_render_command_write_cursor+48;
    g_world_record_pool_base[2] = 0;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[0] = 15;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[1] = (FT_HUD_g_FtHudPositionTableB[17] + right) << 8;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[2] = (FT_HUD_g_FtHudPositionTableB[18] + bottom) << 8;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[3] = 0;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[4] = (right + FT_HUD_g_FtHudPositionTableB[17]) << 8;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[5] = (int32_t)((double)(bottom + FT_HUD_g_FtHudPositionTableB[18]) - ((FtSimCar *)(FT_HUD_FT_CAR_BASE+car_offset))->turbo_charge/values[0]) << 8;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[6] = 0;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[7] = (FT_HUD_g_FtHudPositionTableB[19] + right) << 8;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[8] = (FT_HUD_g_FtHudPositionTableB[18] + bottom) << 8;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[9] = 0;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[10] = 215;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[11] = 0;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[12] = 15;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[13] = (FT_HUD_g_FtHudPositionTableB[19] + right) << 8;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[14] = (FT_HUD_g_FtHudPositionTableB[18] + bottom) << 8;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[15] = 0;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[16] = (right + FT_HUD_g_FtHudPositionTableB[17]) << 8;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[17] = (int32_t)((double)(FT_HUD_g_FtHudPositionTableB[18] + bottom) - ((FtSimCar *)(FT_HUD_FT_CAR_BASE+car_offset))->turbo_charge/values[0]) << 8;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[18] = 0;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[19] = (FT_HUD_g_FtHudPositionTableB[19] + right) << 8;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[20] = (int32_t)((double)(FT_HUD_g_FtHudPositionTableB[18] + bottom) - ((FtSimCar *)(FT_HUD_FT_CAR_BASE+car_offset))->turbo_charge/values[0]) << 8;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[21] = 0;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[22] = 215;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[23] = 0;
    ft_app_process_software_render_command_stream(&g_software_render_parameters);

    position[0] = (FT_HUD_g_FtHudPositionTableB[13] + right) << 8;
    position[1] = (FT_HUD_g_FtHudPositionTableB[14] + bottom) << 8;
    ft_render_draw_software_resource(g_race_resource_handles[14], position, 0);

    car = FT_HUD_FT_CAR_BASE+car_offset;
    if (((FtSimCar *)(car))->turbo_mode==0 && ((FtSimCar *)(car))->turbo_charge>=20.0 &&
        ((FtSimCar *)(car))->turbo_charge<100.0) {
        position[0]=(FT_HUD_g_FtHudPositionTableB[15]+right)<<8;
        position[1]=(FT_HUD_g_FtHudPositionTableB[16]+bottom)<<8;
        ft_render_draw_software_resource(g_race_resource_handles[15],position,0);
    } else if (((FtSimCar *)(car))->turbo_mode==0 && ((FtSimCar *)(car))->turbo_charge>=100.0) {
        if (g_game_paused==0 || g_race_network_mode!=2) {
            /* Compteur de clignotement lu depuis la voiture à chaque fois. */
            ++((FtSimCar *)((FT_HUD_FT_CAR_BASE+car_offset)))->hud_blink_frame;
            if (((FtSimCar *)((FT_HUD_FT_CAR_BASE+car_offset)))->hud_blink_frame>14) ((FtSimCar *)((FT_HUD_FT_CAR_BASE+car_offset)))->hud_blink_frame=0;
        }
        car=FT_HUD_FT_CAR_BASE+car_offset;
        if (((FtSimCar *)(car))->hud_blink_frame<7) {
            position[0]=(FT_HUD_g_FtHudPositionTableB[15]+right)<<8;
            position[1]=(FT_HUD_g_FtHudPositionTableB[16]+bottom)<<8;
            ft_render_draw_software_resource(g_race_resource_handles[16],position,0);
        } else {
            position[0]=(FT_HUD_g_FtHudPositionTableB[15]+right)<<8;
            position[1]=(FT_HUD_g_FtHudPositionTableB[16]+bottom)<<8;
            ft_render_draw_software_resource(g_race_resource_handles[15],position,0);
        }
    } else if (((FtSimCar *)(car))->turbo_mode>0 || !(((FtSimCar *)(car))->turbo_charge>=20.0)) {
        if (g_game_paused==0 || g_race_network_mode!=2) {
            ++((FtSimCar *)((FT_HUD_FT_CAR_BASE+car_offset)))->hud_blink_frame;
            if (((FtSimCar *)((FT_HUD_FT_CAR_BASE+car_offset)))->hud_blink_frame>1) ((FtSimCar *)((FT_HUD_FT_CAR_BASE+car_offset)))->hud_blink_frame=0;
        }
        position[0]=(FT_HUD_g_FtHudPositionTableB[15]+right)<<8;
        car=FT_HUD_FT_CAR_BASE+car_offset;
        position[1]=(FT_HUD_g_FtHudPositionTableB[16]+bottom)<<8;
        ft_render_draw_software_resource((&g_race_resource_handles[14])[1+((FtSimCar *)(car))->hud_blink_frame],position,0);
    }
    /* Sens interdit et panneaux de virage : milieu de la vue. */
    ft_render_scene_set_interface_anchor(FT_RENDER_ANCHOR_CENTER);
    car=FT_HUD_FT_CAR_BASE+car_offset;
    if (((FtSimCar *)(car))->has_finished == 0 && g_race_start_countdown_time == (-1.0)) {
        local_value = ((FtSimCar *)(car))->track_segment;
        if (local_value >= 0) {
            table_index = g_race_track_segments[local_value].forward_placement;
        } else {
            table_index = g_race_track_segments[abs(local_value)].reverse_placement;
        }
        if (((FtSimCar *)(car))->wrong_way_frames > 25 && ((FtSimCar *)(car))->previous_track_segment > local_value) {
            rect = (FtRaceParticipant *)(void *)(FT_HUD_FT_RECT_BASE + participant_offset);
            local_value_b = rect->view_left;
            position[0] = (((rect->view_right - local_value_b) / 2 -
                      g_race_panel_layout[34].width / 2) + local_value_b) << 8;
            position[1] = (FT_HUD_g_FtHudPositionTableB[27] + top) << 8;
            ft_render_draw_software_resource(g_race_resource_handles[48], position, 0);
        } else {
            if ((int32_t)g_world_object_component_table[table_index].component_24_31 > 0) {
                ((FtSimCar *)(car))->hud_flash_frames = ((FtSimCar *)(car))->hud_flash_frames + 1;
                car = FT_HUD_FT_CAR_BASE+car_offset;
                if ((((FtSimCar *)(car))->hud_flash_frames / 4) % 2 == 0 || ((FtSimCar *)(car))->hud_flash_frames >= 24) {
                    rect = (FtRaceParticipant *)(void *)(FT_HUD_FT_RECT_BASE + participant_offset);
                    local_value_b = rect->view_left;
                    position[0] = (((rect->view_right - local_value_b) / 2 -
                              g_race_panel_layout[34].width / 2) + local_value_b) << 8;
                    position[1] = (FT_HUD_g_FtHudPositionTableB[27] + top) << 8;
                    local_value = (int32_t)g_world_object_component_table[table_index].component_24_31;
                    if (16 < local_value) {
                        local_value = 16;
                    }
                    ft_render_draw_software_resource(FT_HUD_g_FtHudGaugeIconTable[4+g_race_sign_icon_order_by_difficulty[g_sim_opponent_configuration_index][local_value - 1]],
                        position, 0);
                }
            } else {
                ((FtSimCar *)(car))->hud_flash_frames = 0;
            }

        }
    }

    if (FT_HUD_g_FtRaceViewSelection == 3) {
        /* Mode poursuite : progression des voitures, bord gauche. */
        ft_render_scene_set_interface_anchor(FT_RENDER_ANCHOR_LEFT);
        car = FT_HUD_FT_CAR_BASE+car_offset;
        if (((FtSimCar *)(car))->race_position == FT_HUD_g_FtCurrentLapOrPosition && ((FtSimCar *)(car))->has_finished == 0 &&
                (g_game_paused == 0 || FT_HUD_g_FtRaceMode != 2)) {
            sprintf(text, "%s", ft_text(FT_TEXT_WARNING_LAST, g_settings_race.language));
            if (car_index == 0 && g_race_is_two_players == 0) {
                ft_app_add_timed_message(text,0,1,-1);
            } else if (car_index == 0 && g_race_is_two_players == 1) {
                ft_app_add_timed_message(text,0,1,0);
            } else if (car_index == 1 && g_race_is_two_players == 1) {
                ft_app_add_timed_message(text,0,1,1);
            }
        }

        if (g_graphics_mode_selection == 0) {
            rect = (FtRaceParticipant *)(void *)(FT_HUD_FT_RECT_BASE + participant_offset);
            position[0] = (rect->view_left + 8) << 8;
            position[1] = (rect->view_top + 8) << 8;
            ft_render_draw_software_resource(FT_HUD_g_FtHudScreenIconA, position, 0);
        } else {
            rect = (FtRaceParticipant *)(void *)(FT_HUD_FT_RECT_BASE + participant_offset);
            position[0] = (rect->view_left + 8) << 8;
            position[1] = (rect->view_top + 8) << 8;
            ft_render_draw_software_resource(FT_HUD_g_FtHudScreenIconB, position, 0);
        }

        local_value_b = g_graphics_mode_selection != 0 ? 300 : 120;
        loop_index = FT_HUD_g_FtRaceParticipantCount - 1;
        while (loop_index >= 0) {
            if (g_ghost_frame_time >= 250.0) {
                values[loop_index] = fabs((double)((FtSimCar *)(FT_HUD_FT_CAR_BASE + loop_index*FT_HUD_FT_CAR_STATUS_STRIDE))->track_segment) / (double)FT_HUD_g_FtHudScaleDivisor;
            } else {
                values[loop_index] = 0.0;
            }
            car = FT_HUD_FT_CAR_BASE + loop_index*FT_HUD_FT_CAR_STATUS_STRIDE;
            if (((FtSimCar *)(car))->has_finished == 0) {
                rect = (FtRaceParticipant *)(void *)(FT_HUD_FT_RECT_BASE + participant_offset);
                position[0] = (rect->view_left + 5) << 8;
                local_value = (int32_t)((double)local_value_b*values[loop_index]);
                position[1] = (rect->view_top - local_value + local_value_b + 5) << 8;
                ft_render_draw_software_resource(FT_HUD_g_FtHudParticipantIconTable[((FtRaceParticipant *)(void *)FT_HUD_FT_RECT_BASE)[loop_index].vehicle_id], position, 0);
                car=FT_HUD_FT_CAR_BASE+loop_index*FT_HUD_FT_CAR_STATUS_STRIDE;
                if (((FtSimCar *)(car))->race_position == 1) {
                    rect = (FtRaceParticipant *)(void *)(FT_HUD_FT_RECT_BASE + participant_offset);
                    position[0] = (rect->view_left + 19) << 8;
                    position[1] = (rect->view_top - local_value + local_value_b + 8) << 8;
                    ft_render_draw_software_resource(FT_HUD_g_FtHudMarkerIcon, position, 0);
                }
            }
            --loop_index;
        }
        loop_index = FT_HUD_g_FtRaceParticipantCount-1;
        while (loop_index >= 0) {
            car = FT_HUD_FT_CAR_BASE+loop_index*FT_HUD_FT_CAR_STATUS_STRIDE;
            if (((FtSimCar *)(car))->has_finished==1 && ((FtSimCar *)(car))->weather_values[0]<10.0 &&
                ((FtSimCar *)(car))->finish_position!=1) {
                rect = (FtRaceParticipant *)(void *)(FT_HUD_FT_RECT_BASE + participant_offset);
                position[0] = rect->view_left<<8;
                position[1] = (rect->view_top-
                    (int32_t)((double)local_value_b*values[loop_index])+local_value_b)<<8;
                ft_render_draw_software_resource(FT_HUD_g_FtHudDriverIconTable[(int32_t)((FtSimCar *)(car))->weather_values[0]],position,0);
            }
            loop_index--;
        }
        if (car_index==1 && ((FtSimCar *)(FT_HUD_FT_CAR_BASE+FT_HUD_FT_CAR_STATUS_STRIDE))->has_finished==0) {
            if (g_ghost_frame_time>=250.0) {
                values[1]=fabs((double)((FtSimCar *)(FT_HUD_FT_CAR_BASE+FT_HUD_FT_CAR_STATUS_STRIDE))->track_segment)/
                    (double)FT_HUD_g_FtHudScaleDivisor;
            } else {
                values[1]=0.0;
            }
            rect = (FtRaceParticipant *)(void *)(FT_HUD_FT_RECT_BASE + participant_offset);
            position[0]=(rect->view_left+5)<<8;
            position[1]=(rect->view_top-(int32_t)((double)local_value_b*values[1])+local_value_b+5)<<8;
            ft_render_draw_software_resource(FT_HUD_g_FtHudParticipantIconTable[((FtRaceParticipant *)(void *)FT_HUD_FT_RECT_BASE)[1].vehicle_id],position,0);
        }
    }

    /* Feux du départ, bandeau d'arrivée et messages : milieu de la vue. */
    ft_render_scene_set_interface_anchor(FT_RENDER_ANCHOR_CENTER);
    if ((g_race_start_countdown_time < 50.0) ||
            (100.0 <= g_race_start_countdown_time)) {
        if (100.0 <= g_race_start_countdown_time &&
                g_race_start_countdown_time < 150.0) {
            if (FT_HUD_g_FtHudSequenceState == 0) {
                car = FT_HUD_FT_CAR_BASE+car_offset;
                ft_sound_start_positional_sound(0, 4, 0, 0, 65536, FT_SOUND_RATE_HZ, 0,
                    (float)(int32_t)((FtSimCar *)(car))->rear_axle_x,
                    (float)(int32_t)((FtSimCar *)(car))->rear_axle_z);
                FT_HUD_g_FtHudSequenceState = 1;
            }
            resource = FT_HUD_g_FtHudGaugeIconTable[1];
        rect = (FtRaceParticipant *)(void *)(FT_HUD_FT_RECT_BASE + participant_offset);
        local_value = rect->view_left;
        position[0]=(((rect->view_right-local_value)/2-FT_HUD_g_FtHudPositionTableB[24]/2)+local_value)<<8;
        position[1]=(FT_HUD_g_FtHudPositionTableB[25]+top)<<8;
        ft_render_draw_software_resource(resource,position,0);

        } else if (150.0 <= g_race_start_countdown_time &&
                   g_race_start_countdown_time < 200.0) {
            if (FT_HUD_g_FtHudSequenceState == 1) {
                car = FT_HUD_FT_CAR_BASE+car_offset;
                ft_sound_start_positional_sound(0, 4, 0, 0, 65536, FT_SOUND_RATE_HZ, 0,
                    (float)(int32_t)((FtSimCar *)(car))->rear_axle_x,
                    (float)(int32_t)((FtSimCar *)(car))->rear_axle_z);
                FT_HUD_g_FtHudSequenceState = 2;
            }
            resource = FT_HUD_g_FtHudGaugeIconTable[2];
        rect = (FtRaceParticipant *)(void *)(FT_HUD_FT_RECT_BASE + participant_offset);
        local_value = rect->view_left;
        position[0]=(((rect->view_right-local_value)/2-FT_HUD_g_FtHudPositionTableB[24]/2)+local_value)<<8;
        position[1]=(FT_HUD_g_FtHudPositionTableB[25]+top)<<8;
        ft_render_draw_software_resource(resource,position,0);

        } else if (g_race_start_countdown_time == (-1.0) &&
                   g_ghost_frame_time < 250.0) {
            if (FT_HUD_g_FtHudSequenceState == 2) {
                car = FT_HUD_FT_CAR_BASE+car_offset;
                ft_sound_start_positional_sound(0, 4, 1, 0, 65536, FT_SOUND_RATE_HZ, 0,
                    (float)(int32_t)((FtSimCar *)(car))->rear_axle_x,
                    (float)(int32_t)((FtSimCar *)(car))->rear_axle_z);
                FT_HUD_g_FtHudSequenceState = 3;
            }
            resource = FT_HUD_g_FtHudGaugeIconTable[3];
        rect = (FtRaceParticipant *)(void *)(FT_HUD_FT_RECT_BASE + participant_offset);
        local_value = rect->view_left;
        position[0]=(((rect->view_right-local_value)/2-FT_HUD_g_FtHudPositionTableB[24]/2)+local_value)<<8;
        position[1]=(FT_HUD_g_FtHudPositionTableB[25]+top)<<8;
        ft_render_draw_software_resource(resource,position,0);

        } else {
            resource = 0;
        }
    } else {
        resource = FT_HUD_g_FtHudGaugeIconTable[0];
        rect = (FtRaceParticipant *)(void *)(FT_HUD_FT_RECT_BASE + participant_offset);
        local_value = rect->view_left;
        position[0]=(((rect->view_right-local_value)/2-FT_HUD_g_FtHudPositionTableB[24]/2)+local_value)<<8;
        position[1]=(FT_HUD_g_FtHudPositionTableB[25]+top)<<8;
        ft_render_draw_software_resource(resource,position,0);

    }
    if (!(0.0 > g_dynamic_world_object_distance_gate_value) && 120 > FT_HUD_g_FtRaceEliminationSlots[car_index] &&
            (FT_HUD_g_FtRaceViewSelection != 2 || 1 < FT_HUD_g_FtRaceParticipantCount)) {
        if (!((FT_HUD_g_FtRaceViewSelection != 3 && ((FtSimCar *)(FT_HUD_FT_CAR_BASE+car_offset))->finish_position < 4) ||
              (FT_HUD_g_FtRaceViewSelection == 3 && ((FtSimCar *)(FT_HUD_FT_CAR_BASE+car_offset))->finish_position < 2))) {
            goto hud_messages;
        }
        car = FT_HUD_FT_CAR_BASE+car_offset;
        if (((FtSimCar *)(car))->has_finished == 1) {
        if (((FtSimCar *)(car))->finish_banner_frames > 0 && ((FtSimCar *)(car))->finish_position < 4 &&
                (FT_HUD_g_FtRaceViewSelection != 2 || 1 < FT_HUD_g_FtRaceParticipantCount)) {
            rect = (FtRaceParticipant *)(void *)(FT_HUD_FT_RECT_BASE + participant_offset);
            position[0] = ((rect->view_right - rect->view_left) / 2 + rect->view_left) << 8;
            position[1] = ((bottom - top) / 2) << 8;
            FT_HUD_g_FtHudSpriteRotation = 0.0f;
            FT_HUD_g_FtHudSpriteAlpha = (float)((double)((FtSimCar *)(car))->finish_banner_frames*0.04);
            /* Deux appels distincts plutôt qu'un argument conditionnel, comme dans l'original. */
            if (((FtSimCar *)(car))->finish_banner_frames < 25) {
                ft_render_draw_software_resource(FT_HUD_g_FtHudObjectiveIconTable[((FtSimCar *)(car))->finish_position], position,
                    &g_race_sprite_transform);
            } else {
                ft_render_draw_software_resource(FT_HUD_g_FtHudObjectiveIconTable[((FtSimCar *)(car))->finish_position], position, 0);
            }
            if (FT_HUD_g_FtHudSlotTimers[car_index * 10] >= 100 && FT_HUD_g_FtHudSlotTriggered[car_index] == 0) {
                car = FT_HUD_FT_CAR_BASE+car_offset;
                ft_sound_start_positional_sound(0, 4, 5, 0, 65536, FT_SOUND_RATE_HZ, 0,
                    (float)(int32_t)((FtSimCar *)(car))->rear_axle_x,
                    (float)(int32_t)((FtSimCar *)(car))->rear_axle_z);
                FT_HUD_g_FtHudSlotTriggered[car_index] = 1;
            }
        }

        loop_index = 6;
        slot_offset = car_index * 10;
        while (loop_index != 0) {
            if (FT_HUD_g_FtHudSlotTimers[slot_offset] > 12 && FT_HUD_g_FtRaceEliminationSlots[car_index] < 40) {
                rect = (FtRaceParticipant *)(void *)(FT_HUD_FT_RECT_BASE + participant_offset);
                local_value = rect->view_left;
                FT_HUD_g_FtHudSlotX[slot_offset] = (int32_t)((double)((rect->view_right - local_value) / 2 + local_value) +
                                                    (ft_math_draw_random_unit()*90.0-45.0)*(double)FT_HUD_g_FtHudSpriteAlpha);
                FT_HUD_g_FtHudSlotY[slot_offset] = (int32_t)((double)((bottom - top) / 2) +
                                                    (ft_math_draw_random_unit()*90.0-45.0)*(double)FT_HUD_g_FtHudSpriteAlpha);
                if (FT_HUD_g_FtHudSlotTimers[slot_offset] >= 100) {
                    FT_HUD_g_FtHudSlotTimers[slot_offset] = (int32_t)(ft_math_draw_random_unit() * 12.0);
                } else {
                    FT_HUD_g_FtHudSlotTimers[slot_offset] = 0;
                }
            }
            if (FT_HUD_g_FtHudSlotTimers[slot_offset] < 13) {
                FT_HUD_g_FtHudSpriteAlpha = 0.5f;
                FT_HUD_g_FtHudSpriteRotation = 0.0f;
                position[0] = FT_HUD_g_FtHudSlotX[slot_offset] << 8;
                position[1] = FT_HUD_g_FtHudSlotY[slot_offset] << 8;
            }
            ++slot_offset;
            loop_index--;
        }
    }

    }
hud_messages:
    ft_render_scene_set_interface_anchor(FT_RENDER_ANCHOR_CENTER);
    ft_app_render_timed_messages();
    ft_render_scene_set_interface_anchor(FT_RENDER_ANCHOR_NONE);
}
