/**
 * @file dynamic_world_simulation.h
 * @brief Monde dynamique : objets du monde (sprites, débris, éclairs, objets de
 * collision...), effets des voitures, météo et animations.
 */
#ifndef FUNTRACKS_DYNAMIC_WORLD_SIMULATION_H
#define FUNTRACKS_DYNAMIC_WORLD_SIMULATION_H
#include "game/simulation/world_object_records.h"
#include "game/application/timed_messages.h"
#include "game/simulation/dynamic_world_object.h"
#include "game/simulation/emit_car_dynamic_particle_effects.h"
#include "game/renderer/race_render_runtime.h"
#include "game/simulation/update_car_and_wheel_objects.h"
#include "render/world/world_scene.h"
#include "game/audio/sound_runtime.h"
#include "game/audio/positional_sound.h"
#include "render/software/resource_memory.h"
#include "render/software/graphics_dispatch.h"
#include "platform/engine/application_diagnostics.h"
#include "game/base_types.h"
#include "game/data/global_data_links.h"
#include "game/math/game_math.h"
#include "game/world/world.h"
#include "game/audio/audio.h"
#include "game/simulation/car.h"
#include "game/simulation/flying_parts.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>




/* Un des deux corps d'un contact voiture-objet : copié avant la réponse, recopié après. */
#pragma pack(push, 4)
typedef struct FtCollisionContact {
    double coordinate_x_00;
    double coordinate_z_08;
    double response_x_10;
    double response_z_18;
    double response_20;
    float scale_28;
    float divisor_2c;
    float magnitude_30;
} FtCollisionContact;
#pragma pack(pop)








/** Signe d'un float : -1, 0 ou 1. */
extern int32_t ft_sim_get_float_sign(float value);

/* compute collision object orientation response views. */

typedef struct FtPoint2f {
    float x; /* 0x00 */
    float y; /* 0x04 */
} FtPoint2f;





#define FT_UPDATE_COLLISION_OBJECT_OBJECT_STRIDE_29A40 0x98
#define FT_UPDATE_COLLISION_OBJECT_CAR_STRIDE_29A40 0x484c
#define FT_UPDATE_COLLISION_OBJECT_BODY_STRIDE_29A40 0x1d0
#define FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 ((unsigned char *)(g_sim_collision_object_table))
#define FT_UPDATE_COLLISION_OBJECT_CARS_29A40 ((unsigned char *)g_car_state_base)
#define FT_UPDATE_COLLISION_OBJECT_BODIES_29A40 ((unsigned char *)g_car_motion_base)
#define FT_UPDATE_COLLISION_OBJECT_L(ptr, off) (*(int32_t *)(void *)((unsigned char *)(ptr) + (off)))
#define FT_UPDATE_COLLISION_OBJECT_F(ptr, off) (*(float *)(void *)((unsigned char *)(ptr) + (off)))
#define FT_UPDATE_COLLISION_OBJECT_D(ptr, off) (*(double *)(void *)((unsigned char *)(ptr) + (off)))


/* collision vector pair views. */

typedef struct FtCollisionVectorPair {
    FtVec3d normal;
    FtVec3d velocity;
} FtCollisionVectorPair;


/* world object sound voices views. */



/* Début d'un FtAnimatedObjectTransform, vu par les sons des objets (seuls x et z sont lus). */
typedef struct FtWorldObjectSoundPosition {
    struct FtSpatialObject *spatial_object;   /* 0x00 */
    int32_t position_x;              /* 0x04 */
    int32_t position_y;              /* 0x08 */
    int32_t position_z;              /* 0x0C */
} FtWorldObjectSoundPosition;




enum FtWorldObjectSoundVoicesLayout {
    /* Taille de FtAnimatedObjectTransform : l'original décale l'indice d'objet de 5 bits. */
    FT_WORLD_OBJECT_SOUND_VOICES_ANIMATED_OBJECT_TRANSFORM_STRIDE = 32
};
#define FT_WORLD_OBJECT_SOUND_VOICES_DOUBLE_AT(address) (*(double *)(uintptr_t)(address))
#define FT_WORLD_OBJECT_SOUND_VOICES_WORLD_OBJECT_SOUND_COUNT g_sim_world_object_sound_count
#define FT_WORLD_OBJECT_SOUND_VOICES_WORLD_OBJECT_SOUND_TABLE g_sim_world_object_sound_table
#define FT_WORLD_OBJECT_SOUND_VOICES_WORLD_OBJECT_SOUND_SEQUENCE_TABLE g_sim_level_pos_entries
#define FT_WORLD_OBJECT_SOUND_VOICES_WORLD_OBJECT_SOUND_REQUIRE_SEQUENCE g_race_has_obstacles
#define FT_WORLD_OBJECT_SOUND_VOICES_RACE_MODE g_race_is_two_players
#define FT_WORLD_OBJECT_SOUND_VOICES_CAR_STATE_BASE g_car_state_base
#define FT_WORLD_OBJECT_SOUND_VOICES_SELECTED_TRACK_INDEX g_app_selected_track_index
#define FT_WORLD_OBJECT_SOUND_VOICES_ROUTE_REFERENCE_VARIANT g_sim_trackside_camera_index
#define FT_WORLD_OBJECT_SOUND_VOICES_TRACK_REFERENCE_TABLE g_car_sound_track_references
#define FT_WORLD_OBJECT_SOUND_VOICES_OBSERVED_CAR_INDEX g_app_observed_car_index
#define FT_WORLD_OBJECT_SOUND_VOICES_WORLD_OBJECT_POSITION_BASE g_sim_level_object_transforms
#define FT_WORLD_OBJECT_SOUND_VOICES_DISTANCE_GATE_VALUE g_dynamic_world_object_distance_gate_value
#define FT_WORLD_OBJECT_SOUND_VOICES_CAR_STATE_FLAG_OFFSET offsetof(FtSimCar, has_finished)
#define FT_WORLD_OBJECT_SOUND_VOICES_CAR_STATE_STRIDE sizeof(FtSimCar)



typedef struct FtDynamicEmitterRecord {
    int32_t object_index;            /* 0 */
    int32_t type;                    /* 4 */
    int32_t counter;                 /* 8 */
} FtDynamicEmitterRecord;


/* Même disposition que FtAnimatedObjectTransform (common/world/world.h). */
typedef struct FtEmitterTransform {
    struct FtSpatialObject *spatial_object;   /* 0 */
    int32_t x;                       /* 4 */
    int32_t y;                       /* 8 */
    int32_t z;                       /* 12 */
    int32_t angle_x;                 /* 16 */
    int32_t angle_y;                 /* 20 */
    int32_t angle_z;                 /* 24 */
    int32_t movement_mode;           /* 28 */
} FtEmitterTransform;
#define FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_BASE ((unsigned char *)(uintptr_t)g_race_world_object_kind_table)
#define FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD ((FtDynamicEmitterRecord *)(void *)(FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_BASE + table_offset))
#define FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_TRANSFORM_BASE ((unsigned char *)(uintptr_t)g_sim_level_object_transforms)
#define FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_TRANSFORM_RECORD ((FtEmitterTransform *)(void *)(FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_TRANSFORM_BASE + (object_index << 5)))


/* FtSimTrackEffectEmitter : simulation/world_object_records.h. */

#define FT_ACTIVE_CAR_EFFECTS_ACTIVE_RACE_PARTICIPANT_INDEX g_app_active_race_participant_index
#define FT_ACTIVE_CAR_EFFECTS_CAR_STATE_BASE g_car_state_base
#define FT_ACTIVE_CAR_EFFECTS_CAR_STATE ((FtSimCar *)(uintptr_t)FT_ACTIVE_CAR_EFFECTS_CAR_STATE_BASE)

/* process active car effect set0 views. */


#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_EMITTER_GATE42BC g_race_has_smoke
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80 (&((FtSimCar *)g_car_state_base)[g_app_active_race_participant_index])
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(p, o) (*(int32_t *)((unsigned char *)(p) + (o)))
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC ((unsigned char *)g_sim_car_mesh_point_table +     ((int32_t *)g_race_participant_base)[g_app_active_race_participant_index * 19] * 48)
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC (&g_sim_skid_mark_spatial_slots[g_sim_skid_mark_next_index])
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_TRACE_GATE42BC g_race_has_skid_marks
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SOUND_RATE42BC(t) (g_car_effect_state_configuration[38 + (t)])
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SOUND_LEVEL42BC(t) (g_car_effect_state_configuration[48 + (t)])

/* update transparent sprite object views. */

/** Tailles des emplacements spatial (32 octets) et de maillage (800 octets) d'un objet dynamique. */
enum FtSimSpriteSlotStrides {
    FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_DYNAMIC_WORLD_OWNER_STRIDE = 0x20,
    FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_DYNAMIC_WORLD_BOUNDS_STRIDE = 0x320
};
#pragma pack(push, 4)




/**
 * Maillage d'un sprite transparent, écrit dans l'emplacement de maillage de 800 octets de son
 * objet dynamique : un sommet et une face de type 7 (sprite) qui porte le rectangle de texture
 * de l'image courante et la taille à l'écran.
 */
typedef struct FtSimSpriteMesh {
    int32_t vertex_count_00;        /**< +0x00, 1. */
    int32_t polygon_count_04;       /**< +0x04, 1. */
    int32_t vertex_x;               /**< +0x08, sommet relatif à l'objet (vertex_x de FtSimSpriteParticle). */
    int32_t vertex_y;               /**< +0x0C */
    int32_t vertex_z;               /**< +0x10 */
    int32_t polygon_type_14;        /**< +0x14, 7 : sprite. */
    int32_t polygon_vertex_index;   /**< +0x18, sommet de la face (0). */
    int32_t frame_value_0_1c;       /**< +0x1C, rectangle de texture de l'image courante (x 256). */
    int32_t frame_value_1_20;       /**< +0x20 */
    int32_t frame_value_2_24;       /**< +0x24 */
    int32_t frame_value_3_28;       /**< +0x28 */
    int32_t polygon_reserved;       /**< +0x2C, toujours écrit à 0. */
    int32_t width_30;               /**< +0x30, largeur à l'écran. */
    int32_t height_34;              /**< +0x34, hauteur à l'écran. */
    unsigned char unused_slot_tail[FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_DYNAMIC_WORLD_BOUNDS_STRIDE - 0x38];
} FtSimSpriteMesh;
#pragma pack(pop)


#define FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS ((FtSimSpriteMesh *)g_dynamic_world_object_bounds_storage)
#define FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_WORLD_RENDER_HEIGHT_SCALE g_race_view_height_scale




/* transparent sprite object update views. */

/** Mêmes tailles, vues par la variante 0x0042E5A0. */
enum FtSimSpriteAltSlotStrides {
    FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_STRIDE = 0x20,
    FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_DYNAMIC_WORLD_BOUNDS_STRIDE = 0x320
};
#pragma pack(push, 4)






#pragma pack(pop)


#define FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS \
    ((FtSimSpriteMesh *)&((uint8_t *)g_dynamic_world_object_bounds_storage)[0])
/* Native aliases preserve MSVC 4.2 reloads and address-register allocation.
 * Their existing declarations map to the same external storage. */
#define FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_BASE \
    g_sim_dynamic_world_owner_slots
#define FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_WORLD_RENDER_WIDTH_SCALE \
    g_race_view_width_scale
#define FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_WORLD_RENDER_HEIGHT_SCALE \
    g_race_view_height_scale

/* plot object update views. */

enum FtPlotObjectLayout {
    FT_PLOT_OBJECT_UPDATE_PLOT_OBJECT_COUNT = 200,
    FT_PLOT_OBJECT_UPDATE_DYNAMIC_WORLD_BOUNDS_STRIDE = 0x320
};
#pragma pack(push, 4)


typedef struct FtPlotBoundsRecordPartial {
    int32_t vertex_count_00;
    int32_t polygon_count_04;
    int32_t vertex_x_08;
    int32_t vertex_y_0c;
    int32_t vertex_z_10;
    int32_t polygon_field_14;
    int32_t polygon_field_18;
    int32_t polygon_field_1c;
    unsigned char tail[FT_PLOT_OBJECT_UPDATE_DYNAMIC_WORLD_BOUNDS_STRIDE - 0x20]; /* Non lu par ces routines. */
} FtPlotBoundsRecordPartial;
#pragma pack(pop)


#define FT_PLOT_OBJECT_UPDATE_PLOT_BOUNDS \
    ((FtPlotBoundsRecordPartial *)&g_dynamic_world_object_bounds_storage[0])
#define FT_PLOT_OBJECT_UPDATE_PLOT_MOVE_ERROR "FEL VID LI_MOVEOBJECT HANDLE PLOT\n"

/* super plot object update views. */

enum FtSuperPlotObjectLayout {
    FT_SUPER_PLOT_OBJECT_UPDATE_DYNAMIC_WORLD_BOUNDS_STRIDE = 0x320
};
#pragma pack(push, 4)


typedef struct FtSuperPlotBoundsRecordPartial {
    int32_t vertex_count_00;
    int32_t polygon_count_04;
    int32_t vertex_0_x_08;
    int32_t vertex_0_y_0c;
    int32_t vertex_0_z_10;
    int32_t vertex_1_x_14;
    int32_t vertex_1_y_18;
    int32_t vertex_1_z_1c;
    int32_t vertex_2_x_20;
    int32_t vertex_2_y_24;
    int32_t vertex_2_z_28;
    int32_t vertex_3_x_2c;
    int32_t vertex_3_y_30;
    int32_t vertex_3_z_34;
    int32_t polygon_0_variant_38;
    int32_t polygon_0_index_3c;
    int32_t polygon_0_angle_40;
    int32_t polygon_1_variant_44;
    int32_t polygon_1_index_48;
    int32_t polygon_1_angle_4c;
    int32_t polygon_2_variant_50;
    int32_t polygon_2_index_54;
    int32_t polygon_2_angle_58;
    int32_t polygon_3_variant_5c;
    int32_t polygon_3_index_60;
    int32_t polygon_3_angle_64;
    unsigned char tail[FT_SUPER_PLOT_OBJECT_UPDATE_DYNAMIC_WORLD_BOUNDS_STRIDE - 0x68]; /* Non lu par ces routines. */
} FtSuperPlotBoundsRecordPartial;
#pragma pack(pop)


#define FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS \
    ((FtSuperPlotBoundsRecordPartial *)&g_dynamic_world_object_bounds_storage[0])
#define FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_MOVE_ERROR "FEL VID LI_MOVEOBJECT SUPER PLOT\n"

#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CHEAT_GATE g_keyboard_cheat_toggle_flags[4]
#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(i) ((unsigned char *)(uintptr_t)g_car_state_base + (i)*18508)
#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED(p,o) (*(int32_t *)(void *)((unsigned char *)(p)+(o)))
#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_D42ED(p,o) (*(double *)(void *)((unsigned char *)(p)+(o)))


























#define FT_FLYING_PARTS_OBJECT_UPDATE_MESH ((FtFlyingPartsMesh *)&((uint8_t *)g_dynamic_world_object_bounds_storage)[0])
#define FT_FLYING_PARTS_OBJECT_UPDATE_EFFECT (&g_sim_dynamic_effect_request)

/* dynamic world object update views. */

/** Capacité de la table des objets dynamiques et pas des voitures, vus par la mise à jour. */
enum FtSimDynamicWorldUpdateConstants {
    FT_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_OBJECT_COUNT = 200,
    FT_DYNAMIC_WORLD_OBJECT_UPDATE_CAR_STATE_STRIDE = 0x484C
};


/** Applique à chaque objet lié l'écart entre deux images
 *  enregistrées (animation des maillages du circuit). */
extern void ft_app_apply_nested_allocation_record_frame_deltas(void);


#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_OBJECTS \
    (&g_dynamic_world_objects[0])
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_OBJECTS_END \
    (&g_dynamic_world_objects[200])
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_TRACK_WORLD_FRAME_INTERVALS g_track_world_frame_intervals
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_REMAINING_RACE_PARTICIPANTS \
    g_sim_remaining_participant_count
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_COLLISION_OBJECT_COUNT g_sim_collision_object_count
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_WORLD_OBJECT_SOUND_COUNT g_sim_world_object_sound_count
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_FRAME_ACCUMULATOR g_dynamic_world_frame_accumulator
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_WORLD_OBJECT_KIND_COUNT g_sim_world_object_kind_count
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_TRACK_EFFECT_EMITTER_COUNT \
    g_race_track_effect_emitter_count
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_SELECTED_TRACK_INDEX g_app_selected_track_index
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_SELECTION_MODE g_race_game_mode
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_RACE_CONTROL_TIME g_race_start_countdown_time
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_ACTIVE_CAR_COUNT (*(int32_t *)&g_sim_active_car_count)
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_CAR_STATES \
    ((FtSimCar *)(uintptr_t)g_car_state_base)

#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_LIGHTNING_COMMAND (&g_sim_dynamic_effect_request)
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_LIGHTNING_COARSE_COORDINATE(coordinate_) ((coordinate_) / 1024)

/* update dynamic world object type7 views. */

#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CHEAT_GATE g_keyboard_cheat_toggle_flags[4]
#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(i) ((unsigned char *)(uintptr_t)g_car_state_base + (i)*18508)
#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307(p,o) (*(int32_t *)(void *)((unsigned char *)(p)+(o)))
#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_D4307(p,o) (*(double *)(void *)((unsigned char *)(p)+(o)))


























/* deferred dynamic world object update views. */

enum FtDeferredDynamicWorldObjectLayout {
    FT_DEFERRED_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_STRIDE = 0x20,
    FT_DEFERRED_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_BOUNDS_STRIDE = 0x320
};
#pragma pack(push, 4)




typedef struct FtDynamicMeshBoundsPartial {
    int32_t vertex_count_00;
    int32_t polygon_count_04;
    int32_t vertex_0_x_08;
    int32_t vertex_0_y_0c;
    int32_t vertex_0_z_10;
    int32_t vertex_1_x_14;
    int32_t vertex_1_y_18;
    int32_t vertex_1_z_1c;
    int32_t vertex_2_x_20;
    int32_t vertex_2_y_24;
    int32_t vertex_2_z_28;
    int32_t vertex_3_x_2c;
    int32_t vertex_3_y_30;
    int32_t vertex_3_z_34;
    int32_t polygon_0_type_38;
    int32_t polygon_0_index_0_3c;
    int32_t polygon_0_index_1_40;
    int32_t polygon_0_index_2_44;
    int32_t polygon_0_value_0_48;
    int32_t polygon_0_value_1_4c;
    int32_t polygon_0_value_2_50;
    int32_t polygon_0_value_3_54;
    int32_t polygon_0_value_4_58;
    int32_t polygon_0_value_5_5c;
    int32_t polygon_0_field_60;
    int32_t polygon_1_type_64;
    int32_t polygon_1_index_0_68;
    int32_t polygon_1_index_1_6c;
    int32_t polygon_1_index_2_70;
    int32_t polygon_1_value_0_74;
    int32_t polygon_1_value_1_78;
    int32_t polygon_1_value_2_7c;
    int32_t polygon_1_value_3_80;
    int32_t polygon_1_value_4_84;
    int32_t polygon_1_value_5_88;
    int32_t polygon_1_field_8c;
    unsigned char tail[FT_DEFERRED_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_BOUNDS_STRIDE - 0x90]; /* Non lu par ces routines. */
} FtDynamicMeshBoundsPartial;
#pragma pack(pop)


#define FT_DEFERRED_DYNAMIC_WORLD_OBJECT_UPDATE_MOVE_OBJECT_WATER_SPLASH_DIAGNOSTIC "FEL VID LI_MOVEOBJECT WATER SPLASH\n"

/* update dynamic world object type10 views. */
#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CHEAT_GATE g_keyboard_cheat_toggle_flags[4]
#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(i) ((unsigned char *)(uintptr_t)g_car_state_base + (i)*18508)
#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_L432040(p,o) (*(int32_t *)(void *)((unsigned char *)(p)+(o)))




























/* transient car spatial object views. */
#define FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(p,o) (*(int32_t *)((uint8_t *)(p)+(o)))
/* This declaration order preserves the measured transient-object addressing. */

typedef struct FtPos3d { double x; double y; double z; } FtPos3d;

/* spawn weather dynamic objects views. */
#define FT_SPAWN_WEATHER_DYNAMIC_OBJECTS_ACTIVE_CAR ((FtSimCar *)(uintptr_t)g_car_state_base + g_app_active_race_participant_index)


/* process active car effect set1 views. */


#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_CARS ((FtSimCar *)g_car_state_base)
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_GLOBAL_EFFECT_GATE g_game_debug_forces_car_effects
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_LOCAL_X_TABLE ((int32_t *)&g_race_wheel_offsets_z[0])
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_LOCAL_Z_TABLE ((int32_t *)&g_race_wheel_offsets_x[0])
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_RACE_PARTICIPANT_INDEX_TABLE ((int32_t *)g_race_participant_base)

/* process active car effect set2 views. */


#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET2_CARS ((FtSimCar *)g_car_state_base)
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET2_DISTANCE_TABLE \
    ((int32_t *)(uintptr_t)(g_sim_car_mesh_point_table))
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET2_PARTICIPANT_TABLE ((int32_t *)g_race_participant_base)

/* active car surface effect views. */


#define FT_ACTIVE_CAR_SURFACE_EFFECT_ACTIVE_CAR_INDEX g_app_active_race_participant_index
#define FT_ACTIVE_CAR_SURFACE_EFFECT_CAR_STATES ((FtSimCar *)(uintptr_t)g_car_state_base)
#define FT_ACTIVE_CAR_SURFACE_EFFECT_RANDOM_RANGE 150.0
#define FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_RESOURCE ((const FtTransparentSpriteAnimationFrame *)g_sim_car_surface_effect_frames)
#define FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND (&g_sim_dynamic_effect_request.sprite)

/* dynamic world object insert views. */

/** Capacité de la table des objets dynamiques, taille d'un objet en mots, pas des voitures. */
enum FtSimDynamicWorldInsertConstants {
    FT_DYNAMIC_WORLD_OBJECT_INSERT_DYNAMIC_WORLD_OBJECT_COUNT = 200,
    FT_DYNAMIC_WORLD_OBJECT_INSERT_DYNAMIC_WORLD_OBJECT_DWORDS = 25,
    FT_DYNAMIC_WORLD_OBJECT_INSERT_CAR_STATE_STRIDE = 0x484C
};
#define FT_DYNAMIC_WORLD_OBJECT_INSERT_DYNAMIC_WORLD_OBJECTS g_dynamic_world_objects
#define FT_DYNAMIC_WORLD_OBJECT_INSERT_OBSERVED_CAR_INDEX g_app_observed_car_index
#define FT_DYNAMIC_WORLD_OBJECT_INSERT_RACE_MODE g_race_is_two_players
#define FT_DYNAMIC_WORLD_OBJECT_INSERT_TYPE_PRIORITY g_dynamic_world_object_type_priority
#define FT_DYNAMIC_WORLD_OBJECT_INSERT_DISTANCE_GATE_VALUE g_dynamic_world_object_distance_gate_value
#define FT_DYNAMIC_WORLD_OBJECT_INSERT_DISTANCE_GATE_FLAG g_dynamic_world_object_distance_gate_flag

/* weather object update views. */

#define FT_WEATHER_OBJECT_UPDATE_CAR_BASE g_car_state_base
#define FT_WEATHER_OBJECT_UPDATE_TIME g_dynamic_world_object_distance_gate_value
#define FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE g_race_speed_range_rule_mode
#define FT_WEATHER_OBJECT_UPDATE_PRIMARY g_race_level_info
#define FT_WEATHER_OBJECT_UPDATE_SECONDARY g_sim_weather_secondary_bounds
#define FT_WEATHER_OBJECT_UPDATE_RACE_MODE g_race_is_two_players
#define FT_WEATHER_OBJECT_UPDATE_SOUND_BASE g_level_color_file_buffer
#define FT_WEATHER_OBJECT_UPDATE_CAMERA_COUNT (*(int *)(&g_race_player_view_count))
#define FT_WEATHER_OBJECT_UPDATE_WEATHER_PHASE (g_sim_weather_phase)
#define FT_WEATHER_OBJECT_UPDATE_PHASE_LIMIT g_ghost_frame_time
#define FT_WEATHER_OBJECT_UPDATE_OWNER_BASE g_sim_weather_spatial_owners
#define FT_WEATHER_OBJECT_UPDATE_EFFECT (&g_sim_dynamic_effect_request)

/* weather system update views. */



extern double __cdecl fmod(double x, double y);
#define FT_WEATHER_SYSTEM_UPDATE_WEATHER_CARS ((FtSimCar *)(void *)g_car_state_base)
#define FT_WEATHER_SYSTEM_UPDATE_ACTIVE_CAR_COUNT g_sim_active_car_count
#define FT_WEATHER_SYSTEM_UPDATE_ACTIVE_PARTICIPANT_INDEX g_app_active_race_participant_index
#define FT_WEATHER_SYSTEM_UPDATE_RACE_MODE g_race_is_two_players
#define FT_WEATHER_SYSTEM_UPDATE_DISTANCE_GATE_VALUE g_dynamic_world_object_distance_gate_value
#define FT_WEATHER_SYSTEM_UPDATE_SIMULATION_THRESHOLD_REACHED g_app_simulation_threshold_reached
#define FT_WEATHER_SYSTEM_UPDATE_WEATHER_STAGE_TIMER g_race_result_reveal_width
#define FT_WEATHER_SYSTEM_UPDATE_SELECTION_MODE g_race_game_mode
#define FT_WEATHER_SYSTEM_UPDATE_PARTICIPANT_PROCESSING_COUNT g_race_result_row_count
#define FT_WEATHER_SYSTEM_UPDATE_WEATHER_STAGE_INDEX g_race_result_reveal_row
#define FT_WEATHER_SYSTEM_UPDATE_OBSERVED_FRAME_VALUE g_race_ghost_time_cs
#define FT_WEATHER_SYSTEM_UPDATE_RACE_ELAPSED_SECONDS g_race_elapsed_seconds
#define FT_WEATHER_SYSTEM_UPDATE_POST_FRAME_COUNTERS ((int32_t *)(void *)g_race_hud_slot_timers)
#define FT_WEATHER_SYSTEM_UPDATE_RACE_SETUP_STATE g_race_results_screen_step
/* Angle (0 à 1,57 rad, +0,1 par image à l'étape 7 de l'écran des résultats) dont le sinus fait
 * descendre un panneau de l'écran des résultats (race_presentation.c). */
#define FT_WEATHER_SYSTEM_UPDATE_RESULTS_DROP_ANGLE_RAD g_race_results_panel_angle_rad

/* quantized curve views. */

/* animated object views. */
#define FT_ANIMATED_OBJECT_ANIMATED_OBJECT_COUNT \
    (*(int32_t *)(uintptr_t)g_sim_level_placements)
#define FT_ANIMATED_OBJECT_ANIMATED_OBJECT_TRANSFORMS g_sim_level_object_transforms
#define FT_ANIMATED_OBJECT_ANIMATION_SEQUENCE_TABLE g_sim_level_pos_entries

/** Réponse de choc entre deux objets de collision ; rend 1 si
 *  une réponse est appliquée, 0 si les tests de signe la
 *  refusent. */
int32_t ft_sim_compute_collision_object_contact_response(
    FtCollisionContact *object_a,
    FtCollisionContact *object_b);
/** Croise deux contours (listes cycliques de points), range
 *  le point de contact moyen et l'orientation de la paire
 *  la plus écartée ; rend 1 si une orientation est produite. */
int ft_sim_compute_collision_object_orientation_response(
    FtPoint2f *first_points,
    int first_count,
    FtPoint2f *second_points,
    int second_count);
/** Avance les objets de collision : contacts avec les voitures, mouvement, mise à
 *  jour de leurs objets spatiaux et effets du genre 4. */
void ft_sim_update_collision_object(void);
/** Fait rebondir une vitesse sur une normale (paire de triplets de doubles). */
void ft_sim_adjust_collision_vector_pair(void *vector_pair);
/** Règle le volume des sons des objets du monde selon leur distance aux
 *  points de la piste ou à la voiture observée. */
void ft_sim_update_world_object_sound_voices(void);
/** Avance les émetteurs d'objets dynamiques et crée leurs objets. */
void ft_sim_update_dynamic_object_emitters(void);
/** Avance les émetteurs d'effets de la piste et crée leurs objets. */
void ft_sim_update_track_effect_emitters(void);
/** Effets de la voiture active, sauf pendant une remise en piste
 *  (chute, accident, noyade). */
void ft_sim_process_active_car_effects_if_unblocked(void);
/** Effets de la voiture active, jeu 0 (particules selon la surface). */
void ft_sim_process_active_car_effect_set0(void);
/** Avance un objet sprite (genre 1) et son objet spatial ; amortissement
 *  en virgule fixe (division par 1024). */
void ft_sim_update_transparent_sprite_object(FtSimSpriteParticle *object_record, int32_t object_index);
/** Avance un objet sprite de la variante alternative et son objet
 *  spatial. */
void ft_sim_update_transparent_sprite_object_alt(
    FtTransparentSpriteMoveStateAlt *state,
    int32_t object_index);
/** Avance un objet maillé en virgule fixe, publie l'angle de son maillage et le retire
 *  en fin de vie. */
void ft_sim_update_plot_object(FtPlotMoveState *state, int32_t object_index);
/** Avance un maillage de quatre faces : mouvement et orientation en virgule fixe. */
void ft_sim_update_super_plot_object(
    FtSuperPlotMoveState *state,
    int32_t object_index);
/** Avance un objet dynamique du genre 3. */
void ft_sim_update_dynamic_world_object_type3(FtType3WorldObjectPartial *object_record, int32_t object_index);
/** Avance un débris projeté (flammes et fumée). */
void ft_sim_update_flying_parts_object(FtFlyingPartsMoveState *state,int32_t object_index);
/** Avance un éclair et passe son maillage au rendu. */
void ft_sim_update_lightning_object(FtLightningObjectPartial *object_arg, int32_t index);
/** Avance tous les objets dynamiques du monde selon leur genre. */
void ft_sim_update_dynamic_world_objects(void);
/** Avance un objet dynamique du genre 7. */
void ft_sim_update_dynamic_world_object_type7(FtType7WorldObjectPartial *object_record, int32_t object_index);
/** Gerbe d'eau : prépare le maillage au premier passage, déplace
 *  son objet spatial, avance ses deux images et le retire en
 *  fin de vie. */
void ft_sim_update_dynamic_world_object_spatial_state(
    FtDynamicMeshMoveState *state,
    int32_t object_index);
/** Avance un objet dynamique du genre 10. */
void ft_sim_update_dynamic_world_object_type10(FtType10WorldObjectPartial *object_record, int32_t object_index);
/** Avance l'objet spatial temporaire d'une voiture. */
void __cdecl ft_sim_update_transient_car_spatial_object(uint8_t *state, int32_t slot);
/** Émet les particules de météo au dernier point de contact retenu de la
 *  voiture active. */
void ft_sim_spawn_weather_dynamic_objects(void);
/** Effets de la voiture active, jeu 1 : deux effets du genre 8 depuis un
 *  de ses quatre emplacements d'effet. */
void ft_sim_process_active_car_effect_set1(void);
/** Effets de la voiture active, jeu 2 : quatre effets du genre 1 autour de la
 *  voiture quand sa surface le permet. */
void ft_sim_process_active_car_effect_set2(void);
/** Effets de la voiture active, jeu 3. */
void ft_sim_process_active_car_effect_set3(void);
/** Ajoute un objet dynamique (copie de record) : les sprites et plots loin des voitures observées sont
 * ignorés ; table pleine, il remplace l'objet de plus faible priorité s'il est moins prioritaire.
 * Rend l'emplacement, ou -1. */
int32_t ft_sim_insert_dynamic_world_object(const FtDynamicWorldObject *record);
/**
 * Met à jour la météo de chaque vue : ajoute ou retire des gouttes (pluie) ou des flocons (neige)
 * dans le maillage de la vue selon que la voiture suivie est dans la zone, les fait tomber, place
 * les neuf objets spatiaux de la météo autour de la voiture, règle le volume du son de pluie et
 * déclenche parfois un éclair.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_sim_update_weather_object(void);
/** Avance la météo (pluie, neige, orage) de la course. */
void ft_sim_update_weather_system(void);
/** Lit la courbe en escalier g_app_quantized_curve_lookup (value × 200 en indice,
 *  résultat × 0,005). */
double ft_sim_evaluate_quantized_curve(double value);
/** Change les translations de chaque séquence d'animation en
 *  écarts cycliques (la dernière image revient à la première). */
void ft_sim_build_cyclic_animation_translation_deltas(void);
/** Avance les objets animés du circuit d'une image. */
void ft_sim_update_animated_object(void);

#endif
