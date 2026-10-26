/* ft_sim_update_flying_parts_object (0x0042FC80). Original file: pool
 * 0x0047A1C0-0x0047A20F; ft_sim_update_lightning_object repeats 4 (0x0047A1D8 here,
 * 0x0047A210 there).
 */
#include "game/simulation/update_flying_parts_object.h"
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


/* Origine : 0x0042FC80 UpdateFlyingPartsObject. */
void ft_sim_update_flying_parts_object(FtFlyingPartsMoveState *state,int32_t object_index)
{
    int32_t x,y,z;
    int32_t vx,vy,vz;
    int32_t damping,accel;
    int32_t az,ax,ay;
    int32_t avx,avy,avz;
    int32_t material,variant,mode,lifetime,age;

    x=state->position_x_04;
    y=state->position_y_08;
    z=state->position_z_0c;
    vx=state->velocity_x_10;
    vy=state->velocity_y_14;
    vz=state->velocity_z_18;
    damping=state->horizontal_damping_1c;
    accel=state->vertical_acceleration_20;
    ax=state->orientation_x_24;
    ay=state->orientation_y_28;
    az=state->orientation_z_2c;
    avx=state->angular_velocity_x_30;
    avy=state->angular_velocity_y_34;
    avz=state->angular_velocity_z_38;
    material=state->material_3c;
    variant=state->smoke_variant_40;
    mode=state->trail_mode_44;
    age=state->age_48;
    lifetime=state->lifetime_4c;

    /* Generate the initial two-sided triangular debris mesh. */
    if(age==0) {
        FT_FLYING_PARTS_OBJECT_UPDATE_MESH[object_index].words[0]=3;
        FT_FLYING_PARTS_OBJECT_UPDATE_MESH[object_index].words[1]=2;
        FT_FLYING_PARTS_OBJECT_UPDATE_MESH[object_index].words[2]=(int32_t)(ft_math_draw_random_unit()*5.0+8.0);
        FT_FLYING_PARTS_OBJECT_UPDATE_MESH[object_index].words[3]=0;
        FT_FLYING_PARTS_OBJECT_UPDATE_MESH[object_index].words[4]=0;
        FT_FLYING_PARTS_OBJECT_UPDATE_MESH[object_index].words[5]=(int32_t)(ft_math_draw_random_unit()*-5.0-4.0);
        FT_FLYING_PARTS_OBJECT_UPDATE_MESH[object_index].words[6]=0;
        FT_FLYING_PARTS_OBJECT_UPDATE_MESH[object_index].words[7]=(int32_t)(ft_math_draw_random_unit()*-5.0-4.0);
        FT_FLYING_PARTS_OBJECT_UPDATE_MESH[object_index].words[8]=(int32_t)(ft_math_draw_random_unit()*-5.0-4.0);
        FT_FLYING_PARTS_OBJECT_UPDATE_MESH[object_index].words[9]=0;
        FT_FLYING_PARTS_OBJECT_UPDATE_MESH[object_index].words[10]=(int32_t)(ft_math_draw_random_unit()*5.0+4.0);
        FT_FLYING_PARTS_OBJECT_UPDATE_MESH[object_index].words[11]=15;
        FT_FLYING_PARTS_OBJECT_UPDATE_MESH[object_index].words[12]=0;
        FT_FLYING_PARTS_OBJECT_UPDATE_MESH[object_index].words[13]=1;
        FT_FLYING_PARTS_OBJECT_UPDATE_MESH[object_index].words[14]=2;
        FT_FLYING_PARTS_OBJECT_UPDATE_MESH[object_index].words[15]=material;
        FT_FLYING_PARTS_OBJECT_UPDATE_MESH[object_index].words[16]=15;
        FT_FLYING_PARTS_OBJECT_UPDATE_MESH[object_index].words[17]=0;
        FT_FLYING_PARTS_OBJECT_UPDATE_MESH[object_index].words[18]=2;
        FT_FLYING_PARTS_OBJECT_UPDATE_MESH[object_index].words[19]=1;
        FT_FLYING_PARTS_OBJECT_UPDATE_MESH[object_index].words[20]=material;
        ft_scene_initialize_spatial_object(&g_sim_dynamic_world_owner_slots[object_index],(const FtWorldMesh *)&FT_FLYING_PARTS_OBJECT_UPDATE_MESH[object_index],0,200,0,0,0);
    }
    /* Mode 0 and 1 intentionally use different vertical effect speeds. */
    if(mode==0) {
        if(ft_math_draw_random_unit()>0.85) {
            g_sim_dynamic_effect_request.sprite.type=1;
            g_sim_dynamic_effect_request.sprite.position_x=x; g_sim_dynamic_effect_request.sprite.position_y=y; g_sim_dynamic_effect_request.sprite.position_z=z;
            g_sim_dynamic_effect_request.sprite.velocity_x=0;
            g_sim_dynamic_effect_request.sprite.velocity_y=(int32_t)(ft_math_draw_random_unit()+1.0);
            g_sim_dynamic_effect_request.sprite.velocity_z=0;
            g_sim_dynamic_effect_request.sprite.horizontal_damping=1024;
            g_sim_dynamic_effect_request.sprite.vertical_acceleration=0;
            g_sim_dynamic_effect_request.sprite.resource_index=variant+4;
            g_sim_dynamic_effect_request.sprite.animation_position=0;
            g_sim_dynamic_effect_request.sprite.animation_step=409;
            g_sim_dynamic_effect_request.sprite.size=51200;
            g_sim_dynamic_effect_request.sprite.size_step=2048;
            g_sim_dynamic_effect_request.sprite.animation_frames= (const FtTransparentSpriteAnimationFrame *)(const void *)((const uint8_t *)g_app_flying_parts_smoke_frames);
            g_sim_dynamic_effect_request.sprite.vertex_x=0; g_sim_dynamic_effect_request.sprite.vertex_y=0; g_sim_dynamic_effect_request.sprite.vertex_z=0;
            g_sim_dynamic_effect_request.sprite.angle_x=0; g_sim_dynamic_effect_request.sprite.angle_y=0; g_sim_dynamic_effect_request.sprite.angle_z=0; g_sim_dynamic_effect_request.sprite.age=0;
            g_sim_dynamic_effect_request.sprite.lifetime=19;
            ft_sim_insert_dynamic_world_object(FT_FLYING_PARTS_OBJECT_UPDATE_EFFECT);
        }
    } else if(mode==1) {
        if(ft_math_draw_random_unit()>0.85) {
            g_sim_dynamic_effect_request.sprite.type=1;
            g_sim_dynamic_effect_request.sprite.position_x=x; g_sim_dynamic_effect_request.sprite.position_y=y; g_sim_dynamic_effect_request.sprite.position_z=z;
            g_sim_dynamic_effect_request.sprite.velocity_x=0;
            g_sim_dynamic_effect_request.sprite.velocity_y=(int32_t)((ft_math_draw_random_unit()+1.0)*1024.0);
            g_sim_dynamic_effect_request.sprite.velocity_z=0;
            g_sim_dynamic_effect_request.sprite.horizontal_damping=1024;
            g_sim_dynamic_effect_request.sprite.vertical_acceleration=0;
            g_sim_dynamic_effect_request.sprite.resource_index=7;
            g_sim_dynamic_effect_request.sprite.animation_position=0;
            g_sim_dynamic_effect_request.sprite.animation_step=256;
            g_sim_dynamic_effect_request.sprite.size=51200;
            g_sim_dynamic_effect_request.sprite.size_step=2048;
            g_sim_dynamic_effect_request.sprite.animation_frames= (const FtTransparentSpriteAnimationFrame *)(const void *)g_app_flying_parts_flame_frames;
            g_sim_dynamic_effect_request.sprite.vertex_x=0; g_sim_dynamic_effect_request.sprite.vertex_y=0; g_sim_dynamic_effect_request.sprite.vertex_z=0;
            g_sim_dynamic_effect_request.sprite.angle_x=0; g_sim_dynamic_effect_request.sprite.angle_y=0; g_sim_dynamic_effect_request.sprite.angle_z=0; g_sim_dynamic_effect_request.sprite.age=0;
            g_sim_dynamic_effect_request.sprite.lifetime=28;
            if(ft_sim_insert_dynamic_world_object(FT_FLYING_PARTS_OBJECT_UPDATE_EFFECT)!=-1) {
                if(ft_math_draw_random_unit()*24.0<2.0) {
                    ft_sound_start_positional_sound(0,2,8,0,0x4000,0,0,(float)(x/1024),(float)(z/1024));
                }
            }
        }
    }
    /* Single-step wrap, not modulo: equality at 0x384000 is retained. */
    ax+=avx; ay+=avy; az+=avz;
    if(ax>0x384000) ax-=0x384000;
    if(ax<0) ax+=0x384000;
    if(ay>0x384000) ay-=0x384000;
    if(ay<0) ay+=0x384000;
    if(az>0x384000) az-=0x384000;
    if(az<0) az+=0x384000;
    {
    FtAnimatedObjectTransform *owner;
    owner=&g_sim_dynamic_world_owner_slots[object_index];
    owner->position_x=x/1024;
    owner->position_y=y/1024;
    owner->position_z=z/1024;
    owner->angle_x=ax/1024;
    owner->angle_y=ay/1024;
    owner->angle_z=az/1024;
    if(owner->movement_mode==0) {
        ft_scene_insert_world_spatial_object(owner);
    } else {
        if(ft_scene_move_world_object(owner)!=0) {
            ft_diag_debug_log("FEL VID LI_MOVEOBJECT FLYING PARTS\n");
        }
    }
    /* Publish the old position above; integrate the next state only now. */
    x+=vx; y+=vy; z+=vz;
    vx=(int32_t)((double)vx*damping*0.0009765625);
    vy+=accel;
    vz=(int32_t)((double)vz*damping*0.0009765625);
    ++age;
    if(age>=lifetime) {
        ft_scene_remove_world_spatial_object(&g_sim_dynamic_world_owner_slots[object_index]);
        state->type_00=0;
    }
    }
    state->position_x_04=x;
    state->position_y_08=y;
    state->position_z_0c=z;
    state->velocity_x_10=vx;
    state->velocity_y_14=vy;
    state->velocity_z_18=vz;
    state->orientation_x_24=ax;
    state->orientation_y_28=ay;
    state->orientation_z_2c=az;
    state->age_48=age;
}
