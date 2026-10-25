#ifndef FUNTRACKS_DYNAMIC_WORLD_SIMULATION_H
#define FUNTRACKS_DYNAMIC_WORLD_SIMULATION_H
#include "base_types.h"
#include "math/game_math.h"
#include "world/world.h"
#include "audio/audio.h"
#include "simulation/car.h"
#include "simulation/flying_parts.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* segment intersection views. */

typedef struct FtSegmentIntersectionAccumulator {
    int32_t count;
    int32_t x_sum;
    int32_t y_sum;
} FtSegmentIntersectionAccumulator;
extern const double g_FtSegmentDegenerateOffset;
#define FT_SEGMENT_INTERSECTION_SEGMENT_DEGENERATE_OFFSET g_FtSegmentDegenerateOffset

/* clockwise angle views. */

/* compute collision object contact response views. */
#pragma pack(push, 4)
typedef struct FtCollisionObjectContactPartial {
    double coordinate_a_00;      /* 0x00 */
    double coordinate_b_08;      /* 0x08 */
    double response_a_10;        /* 0x10 */
    double response_b_18;        /* 0x18 */
    double response_c_20;        /* 0x20 */
    float scale_28;              /* 0x28 */
    float divisor_2c;            /* 0x2C */
    float magnitude_30;          /* 0x30 */
} FtCollisionObjectContactPartial;
#pragma pack(pop)


extern float g_FtObservedAbsoluteData_00563C0C;
extern float g_FtObservedAbsoluteData_0058A460;
extern float g_FtObservedAbsoluteData_0054F90C;


extern double atan2(double y, double x);

extern double cos(double value);

extern double sin(double value);

extern double sqrt(double value);

extern long ft_sim_get_float_sign(float value);

/* compute collision object orientation response views. */

typedef struct FtPoint2f {
    float x; /* 0x00 */
    float y; /* 0x04 */
} FtPoint2f;


extern float g_sim_segment_intersection_coordinates[8];
extern float g_sim_segment_intersection_second_coordinates[8];

/* update collision object views. */
#pragma pack(push, 4)
typedef struct FtCollisionContactSnapshot29A40 {
    double coordinate_x_00;
    double coordinate_z_08;
    double response_x_10;
    double response_z_18;
    double response_20;
    float scale_28;
    float divisor_2c;
    float magnitude_30;
} FtCollisionContactSnapshot29A40;
#pragma pack(pop)
extern long g_FtWorldRecordCountByOffset54F954;
extern FtAddress32 g_FtObservedAbsoluteData_0054F904;
extern long g_sim_active_car_count;
extern FtAddress32 g_car_state_base;
extern FtAddress32 g_car_motion_base;
extern FtAddress32 g_sim_animated_object_transforms;
extern unsigned char g_FtObservedAbsoluteData_004CD848[64];
extern long g_FtDynamicEffectCommand[25];
extern unsigned char g_FtObservedAbsoluteData_00497CE8[752];


extern long *BuildCarCollisionSpatialObject412F00(long coordinate_a,
    long coordinate_b, long coordinate_c);
extern long ft_sound_start_positional_sound(long,long,long,long,long,long,long,float,float);
extern long ft_scene_move_world_object(void *owner);
extern long ft_diag_debug_log(const char *format, ...);
#define FT_UPDATE_COLLISION_OBJECT_OBJECT_STRIDE_29A40 0x98
#define FT_UPDATE_COLLISION_OBJECT_CAR_STRIDE_29A40 0x484c
#define FT_UPDATE_COLLISION_OBJECT_BODY_STRIDE_29A40 0x1d0
#define FT_UPDATE_COLLISION_OBJECT_OBJECTS_29A40 ((unsigned char *)g_FtObservedAbsoluteData_0054F904)
#define FT_UPDATE_COLLISION_OBJECT_CARS_29A40 ((unsigned char *)g_car_state_base)
#define FT_UPDATE_COLLISION_OBJECT_BODIES_29A40 ((unsigned char *)g_car_motion_base)
#define FT_UPDATE_COLLISION_OBJECT_SPATIAL_29A40 ((unsigned char *)g_sim_animated_object_transforms)
#define FT_UPDATE_COLLISION_OBJECT_L(ptr, off) (*(long *)(void *)((unsigned char *)(ptr) + (off)))
#define FT_UPDATE_COLLISION_OBJECT_F(ptr, off) (*(float *)(void *)((unsigned char *)(ptr) + (off)))
#define FT_UPDATE_COLLISION_OBJECT_D(ptr, off) (*(double *)(void *)((unsigned char *)(ptr) + (off)))
#define FT_UPDATE_COLLISION_OBJECT_POLYGON_29A40 ((float *)(void *)g_FtObservedAbsoluteData_004CD848)


/* collision vector pair views. */

typedef struct FtCollisionVectorPair {
    FtVec3d normal;
    FtVec3d velocity;
} FtCollisionVectorPair;


/* world object sound voices views. */

typedef struct FtCarSoundReferencePartial {
    float x_00;                   /* 0x00 */
    float field_04;               /* 0x04 */
    float z_08;                   /* 0x08 */
    float field_0c;               /* 0x0C */
    float field_10;               /* 0x10 */
} FtCarSoundReferencePartial;


typedef struct FtWorldObjectSoundPosition {
    unsigned char pad_00[4];      /* 0x00 */
    long position_x;              /* 0x04 */
    unsigned char pad_08[4];      /* 0x08 */
    long position_z;              /* 0x0C */
} FtWorldObjectSoundPosition;


extern FtActiveSoundVoicePartial *ft_audio_resolve_sound_voice_handle(long handle);
extern long g_FtWorldRecordCountByOffset563CF0;
extern uint8_t g_FtObservedAbsoluteData_00553070[12];
extern FtAddress32 g_sim_animation_sequence_table;
extern unsigned char g_FtObservedAbsoluteData_00553084[4];
extern long g_FtRaceModeByOffset55306C;
extern long g_app_selected_track_index;
extern long g_car_sound_reference_variant;
extern long g_app_observed_car_index;
/* This declaration order preserves the value-first x87 comparison in
 * ft_sim_insert_dynamic_world_object with MSVC 4.2. */
extern FtCarSoundReferencePartial g_car_sound_track_references[];


enum {
    /* Proven by FtAnimatedObjectTransform size and 0x0042AA00 shl object id by 5. */
    FT_WORLD_OBJECT_SOUND_VOICES_ANIMATED_OBJECT_TRANSFORM_STRIDE = 32
};
#define FT_WORLD_OBJECT_SOUND_VOICES_DOUBLE_AT(address) (*(double *)(uintptr_t)(address))
#define FT_WORLD_OBJECT_SOUND_VOICES_WORLD_OBJECT_SOUND_COUNT g_FtWorldRecordCountByOffset563CF0
#define FT_WORLD_OBJECT_SOUND_VOICES_WORLD_OBJECT_SOUND_TABLE (*(FtAddress32 *)(g_FtObservedAbsoluteData_00553070 + 0x8))
#define FT_WORLD_OBJECT_SOUND_VOICES_WORLD_OBJECT_SOUND_SEQUENCE_TABLE g_sim_animation_sequence_table
#define FT_WORLD_OBJECT_SOUND_VOICES_WORLD_OBJECT_SOUND_REQUIRE_SEQUENCE (*(long *)g_FtObservedAbsoluteData_00553084)
#define FT_WORLD_OBJECT_SOUND_VOICES_RACE_MODE g_FtRaceModeByOffset55306C
#define FT_WORLD_OBJECT_SOUND_VOICES_CAR_STATE_BASE g_car_state_base
#define FT_WORLD_OBJECT_SOUND_VOICES_SELECTED_TRACK_INDEX g_app_selected_track_index
#define FT_WORLD_OBJECT_SOUND_VOICES_ROUTE_REFERENCE_VARIANT g_car_sound_reference_variant
#define FT_WORLD_OBJECT_SOUND_VOICES_TRACK_REFERENCE_TABLE g_car_sound_track_references
#define FT_WORLD_OBJECT_SOUND_VOICES_OBSERVED_CAR_INDEX g_app_observed_car_index
#define FT_WORLD_OBJECT_SOUND_VOICES_WORLD_OBJECT_POSITION_BASE g_sim_animated_object_transforms
#define FT_WORLD_OBJECT_SOUND_VOICES_DISTANCE_GATE_VALUE g_dynamic_world_object_distance_gate_value
#define FT_WORLD_OBJECT_SOUND_VOICES_CAR_STATE_FLAG_OFFSET offsetof(FtCarStatePartial, state_flag_528)
#define FT_WORLD_OBJECT_SOUND_VOICES_CAR_STATE_STRIDE sizeof(FtCarStatePartial)

/* update dynamic object emitters views. */
extern long g_FtWorldRecordCountByOffset563D78;
extern unsigned char g_FtObservedAbsoluteData_00563C64[12];
#define g_FtDynamicObjectEmitterTable (*(FtAddress32 *)(void *)(g_FtObservedAbsoluteData_00563C64 + 4))
extern unsigned char g_FtObservedAbsoluteData_00563BD0[20];
#define g_FtEmitterGlobalGate563BE0 (*(long *)(void *)(g_FtObservedAbsoluteData_00563BD0 + 16))
#define g_FtEmitterGate553084 (*(long *)(void *)g_FtObservedAbsoluteData_00553084)
extern long g_FtCdTrackSelectionByOffset527F6C;
extern long g_FtActiveCarSurfaceEffectResourceAnchor[36];
extern unsigned long g_app_active_car_particle_resource_grid[36];


typedef struct FtDynamicEmitterRecord {
    long object_index;            /* 0 */
    long type;                    /* 4 */
    long counter;                 /* 8 */
} FtDynamicEmitterRecord;


typedef struct FtEmitterTransform {
    unsigned char field_00[4];
    long x;                       /* 4 */
    long y;                       /* 8 */
    long z;                       /* 12 */
    unsigned char field_10[16];
} FtEmitterTransform;
#define FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_BASE ((unsigned char *)(uintptr_t)g_FtDynamicObjectEmitterTable)
#define FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD ((FtDynamicEmitterRecord *)(void *)(FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_BASE + table_offset))
#define FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_TRANSFORM_BASE ((unsigned char *)(uintptr_t)g_sim_animated_object_transforms)
#define FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_TRANSFORM_RECORD ((FtEmitterTransform *)(void *)(FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_TRANSFORM_BASE + (object_index << 5)))


/* update track effect emitters views. */
extern uint8_t g_FtObservedAbsoluteData_00525E68[44];
#define FT_UPDATE_TRACK_EFFECT_EMITTERS_TRACK_EMITTER_STRIDE_42B5D0 0x10
#define FT_UPDATE_TRACK_EFFECT_EMITTERS_TRACK_EMITTER_BASE_42B5D0 ((unsigned char *)(*(FtAddress32 *)(g_FtObservedAbsoluteData_00525E68 + 0x4)))
#define FT_UPDATE_TRACK_EFFECT_EMITTERS_ANIMATED_OBJECT_BASE_42B5D0 ((unsigned char *)g_sim_animated_object_transforms)
#define FT_UPDATE_TRACK_EFFECT_EMITTERS_L42B5(ptr_, off_) (*(long *)(void *)((ptr_) + (off_)))
#define FT_UPDATE_TRACK_EFFECT_EMITTERS_ENTRY42B5(off_) FT_UPDATE_TRACK_EFFECT_EMITTERS_L42B5(FT_UPDATE_TRACK_EFFECT_EMITTERS_TRACK_EMITTER_BASE_42B5D0 + entry_offset, (off_))
#define FT_UPDATE_TRACK_EFFECT_EMITTERS_ANIM42B5(off_) FT_UPDATE_TRACK_EFFECT_EMITTERS_L42B5(FT_UPDATE_TRACK_EFFECT_EMITTERS_ANIMATED_OBJECT_BASE_42B5D0 + object_offset, (off_))

/* active car effects views. */
extern int32_t g_app_active_race_participant_index;
#define FT_ACTIVE_CAR_EFFECTS_ACTIVE_RACE_PARTICIPANT_INDEX g_app_active_race_participant_index
#define FT_ACTIVE_CAR_EFFECTS_CAR_STATE_BASE g_car_state_base
#define FT_ACTIVE_CAR_EFFECTS_CAR_STATE ((FtCarStatePartial *)(uintptr_t)FT_ACTIVE_CAR_EFFECTS_CAR_STATE_BASE)

/* process active car effect set0 views. */
#pragma pack(push, 4)
typedef struct FtCarEffectStatePartial {
    unsigned char pad_000[0x8];
    double field_008;
    unsigned char pad_010[0x38];
    double field_048;
    double field_050;
    unsigned char pad_058[0x10];
    double field_068;
    double field_070;
    unsigned char pad_078[0x18];
    double field_090;
    unsigned char pad_098[0x8];
    double field_0a0;
    unsigned char pad_0a8[0x50];
    double field_0f8;
    unsigned char pad_100[0x10];
    double field_110;
    double field_118;
    unsigned char pad_120[0x30];
    long field_150;
    long field_154;
    long field_158;
    long field_15c;
    unsigned char pad_160[0x8];
    long field_168;
    unsigned char pad_16c[0x104];
    long field_270;
    unsigned char pad_274[0x24];
    long field_298;
    long field_29c;
    long field_2a0;
    long field_2a4;
    long field_2a8;
    long field_2ac;
    long field_2b0;
    long field_2b4;
    long field_2b8;
    long field_2bc;
    long field_2c0;
    long field_2c4;
    long field_2c8;
    long field_2cc;
    long field_2d0;
    long field_2d4;
    long field_2d8;
    long field_2dc;
    long field_2e0;
    long field_2e4;
    long field_2e8;
    long field_2ec;
    long field_2f0;
    long field_2f4;
    long field_2f8;
    unsigned char pad_2fc[0x6a0];
    long field_99c;
    unsigned char pad_9a0[0x3eac];
} FtCarEffectStatePartial;
#pragma pack(pop)


extern FtAddress32 g_race_participant_base;
extern unsigned char g_FtObservedAbsoluteData_00563DAC[4];
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_EMITTER_GATE42BC (*(long *)(g_FtObservedAbsoluteData_00563BD0 + 16))
extern long g_car_effect_state_configuration[68];
extern long g_FtWorldObjectSlotCountByOffset5532F0;
extern FtAddress32 g_FtWorldObjectSlotRecordsByOffset563CEC;
extern unsigned char g_FtWorldObjectSharedBoundsByOffset568C40[];
extern unsigned char g_FtObservedAbsoluteData_00552E58[4];
extern int ft_scene_initialize_spatial_object(void *owner, void *mesh, long field_08,
    unsigned short object_id, unsigned short field_20, short radius_or_auto,
    unsigned short field_24);
extern long ft_scene_insert_world_spatial_object(void *owner);
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80 (&((FtCarEffectStatePartial *)g_car_state_base)[g_app_active_race_participant_index])
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(p, o) (*(long *)((unsigned char *)(p) + (o)))
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_D42BC(p, o) (*(double *)((unsigned char *)(p) + (o)))
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC ((unsigned char *)*(FtAddress32 *)g_FtObservedAbsoluteData_00563DAC +     ((long *)g_race_participant_base)[g_app_active_race_participant_index * 19] * 48)
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC ((unsigned char *)g_FtWorldObjectSlotRecordsByOffset563CEC +     g_FtWorldObjectSlotCountByOffset5532F0 * 32)
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_TRACE_GATE42BC (*(long *)g_FtObservedAbsoluteData_00552E58)
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SOUND_RATE42BC(t) (g_car_effect_state_configuration[38 + (t)])
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SOUND_LEVEL42BC(t) (g_car_effect_state_configuration[48 + (t)])

/* update transparent sprite object views. */

enum {
    FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_DYNAMIC_WORLD_OWNER_STRIDE = 0x20,
    FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_DYNAMIC_WORLD_BOUNDS_STRIDE = 0x320
};
#pragma pack(push, 4)
typedef struct FtTransparentSpriteAnimationFrame {
    long value_00;
    long value_04;
    long value_08;
    long value_0c;
} FtTransparentSpriteAnimationFrame;


typedef struct FtDynamicWorldOwnerSlotPartial {
    FtAddress32 spatial_object_00;
    long position_x_04;
    long position_y_08;
    long position_z_0c;
    long orientation_x_10;
    long orientation_y_14;
    long orientation_z_18;
    long linked_1c;
} FtDynamicWorldOwnerSlotPartial;


typedef struct FtTransparentSpriteBoundsPartial {
    long vertex_count_00;
    long polygon_count_04;
    long field_08;
    long field_0c;
    long field_10;
    long polygon_type_14;
    long field_18;
    long frame_value_0_1c;
    long frame_value_1_20;
    long frame_value_2_24;
    long frame_value_3_28;
    long field_2c;
    long width_30;
    long height_34;
    unsigned char unknown_38[FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_DYNAMIC_WORLD_BOUNDS_STRIDE - 0x38];
} FtTransparentSpriteBoundsPartial;
#pragma pack(pop)


extern unsigned char g_dynamic_world_object_bounds_storage[0x27100];
extern FtAddress32 g_FtDynamicWorldOwnerSlotsByOffset54F994;
extern char g_track_region_name[128];
extern long g_FtWorldRenderWidthScaleByOffset552D80;
#define FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS ((FtTransparentSpriteBoundsPartial *)g_dynamic_world_object_bounds_storage)
#define FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_DYNAMIC_WORLD_OWNER_BASE ((FtDynamicWorldOwnerSlotPartial *)g_FtDynamicWorldOwnerSlotsByOffset54F994)
#define FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_WORLD_RENDER_WIDTH_SCALE g_FtWorldRenderWidthScaleByOffset552D80
#define FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_WORLD_RENDER_HEIGHT_SCALE (*(long *)(g_track_region_name + 0x1c))
extern long ft_scene_remove_world_spatial_object(void *owner);


typedef struct FtTransparentSpriteMoveState {
    long type_00;
    long position_x_04;
    long position_y_08;
    long position_z_0c;
    long velocity_x_10;
    long velocity_y_14;
    long velocity_z_18;
    long horizontal_damping_1c;
    long vertical_acceleration_20;
    long mesh_field_24;
    long animation_position_28;
    long animation_step_2c;
    long width_scale_30;
    long width_step_34;
    FtAddress32 animation_frames_38;
    long bounds_field_3c;
    long bounds_field_40;
    long bounds_field_44;
    long orientation_x_48;
    long orientation_y_4c;
    long orientation_z_50;
    long age_54;
    long lifetime_58;
    unsigned char field_5c[8];
} FtTransparentSpriteMoveState;


/* transparent sprite object update views. */

enum {
    FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_STRIDE = 0x20,
    FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_DYNAMIC_WORLD_BOUNDS_STRIDE = 0x320
};
#pragma pack(push, 4)
typedef struct FtTransparentSpriteObjectTransparentSpriteAnimationFrame {
    int32_t value_00;
    int32_t value_04;
    int32_t value_08;
    int32_t value_0c;
} FtTransparentSpriteObjectTransparentSpriteAnimationFrame;


typedef struct FtTransparentSpriteMoveStateAlt {
    int32_t type_00;
    int32_t position_x_04;
    int32_t position_y_08;
    int32_t position_z_0c;
    int32_t velocity_x_10;
    int32_t velocity_y_14;
    int32_t velocity_z_18;
    int32_t horizontal_damping_1c;
    int32_t vertical_acceleration_20;
    int32_t mesh_field_24;
    int32_t animation_position_28;
    int32_t animation_step_2c;
    int32_t width_scale_30;
    int32_t height_scale_34;
    FtAddress32 animation_frames_38;
    int32_t age_3c;
    int32_t lifetime_40;
} FtTransparentSpriteMoveStateAlt;


typedef struct FtTransparentSpriteObjectDynamicWorldOwnerSlotPartial {
    FtAddress32 spatial_object_00;
    int32_t position_x_04;
    int32_t position_y_08;
    int32_t position_z_0c;
    int32_t orientation_x_10;
    int32_t orientation_y_14;
    int32_t orientation_z_18;
    int32_t linked_1c;
} FtTransparentSpriteObjectDynamicWorldOwnerSlotPartial;


typedef struct FtTransparentSpriteObjectTransparentSpriteBoundsPartial {
    int32_t vertex_count_00;
    int32_t polygon_count_04;
    int32_t field_08;
    int32_t field_0c;
    int32_t field_10;
    int32_t polygon_type_14;
    int32_t field_18;
    int32_t frame_value_0_1c;
    int32_t frame_value_1_20;
    int32_t frame_value_2_24;
    int32_t frame_value_3_28;
    int32_t field_2c;
    int32_t width_30;
    int32_t height_34;
    uint8_t unknown_38[FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_DYNAMIC_WORLD_BOUNDS_STRIDE - 0x38];
} FtTransparentSpriteObjectTransparentSpriteBoundsPartial;
#pragma pack(pop)


extern const double g_FtTransparentSpriteFixedPointOneOver1024;
#define FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS \
    ((FtTransparentSpriteObjectTransparentSpriteBoundsPartial *)&((uint8_t *)g_dynamic_world_object_bounds_storage)[0])
/* Native aliases preserve MSVC 4.2 reloads and address-register allocation.
 * Their existing declarations map to the same external storage. */
#define FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_BASE \
    ((FtTransparentSpriteObjectDynamicWorldOwnerSlotPartial *)(*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994))
#define FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_WORLD_RENDER_WIDTH_SCALE \
    g_FtWorldRenderWidthScaleByOffset552D80
#define FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_WORLD_RENDER_HEIGHT_SCALE \
    (*(long *)(g_track_region_name + 0x1c))
#define FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_FIXED_POINT_ONE_OVER_1024 \
    g_FtTransparentSpriteFixedPointOneOver1024

/* plot object update views. */

enum {
    FT_PLOT_OBJECT_UPDATE_PLOT_OBJECT_COUNT = 200,
    FT_PLOT_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_STRIDE = 0x20,
    FT_PLOT_OBJECT_UPDATE_DYNAMIC_WORLD_BOUNDS_STRIDE = 0x320
};
#pragma pack(push, 4)
typedef struct FtPlotMoveState {
    long type_00;
    long position_x_04;
    long position_y_08;
    long position_z_0c;
    long velocity_x_10;
    long velocity_y_14;
    long velocity_z_18;
    long horizontal_damping_1c;
    long vertical_acceleration_20;
    long angle_24;
    long angular_velocity_28;
    long shape_variant_2c;
    long age_30;
    long lifetime_34;
} FtPlotMoveState;


typedef struct FtPlotObjectDynamicWorldOwnerSlotPartial {
    FtAddress32 spatial_object_00;
    long position_x_04;
    long position_y_08;
    long position_z_0c;
    long angle_x_10;
    long angle_y_14;
    long angle_z_18;
    long angle_1c;
} FtPlotObjectDynamicWorldOwnerSlotPartial;


typedef struct FtPlotBoundsRecordPartial {
    long vertex_count_00;
    long polygon_count_04;
    long vertex_x_08;
    long vertex_y_0c;
    long vertex_z_10;
    long polygon_field_14;
    long polygon_field_18;
    long polygon_field_1c;
    unsigned char unknown_20[FT_PLOT_OBJECT_UPDATE_DYNAMIC_WORLD_BOUNDS_STRIDE - 0x20];
} FtPlotBoundsRecordPartial;
#pragma pack(pop)


#define FT_PLOT_OBJECT_UPDATE_PLOT_BOUNDS \
    ((FtPlotBoundsRecordPartial *)&g_dynamic_world_object_bounds_storage[0])
#define FT_PLOT_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_BASE g_FtDynamicWorldOwnerSlotsByOffset54F994
#define FT_PLOT_OBJECT_UPDATE_PLOT_MOVE_ERROR "FEL VID LI_MOVEOBJECT HANDLE PLOT\n"

/* super plot object update views. */

enum {
    FT_SUPER_PLOT_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_STRIDE = 0x20,
    FT_SUPER_PLOT_OBJECT_UPDATE_DYNAMIC_WORLD_BOUNDS_STRIDE = 0x320
};
#pragma pack(push, 4)
typedef struct FtSuperPlotMoveState {
    long type_00;
    long position_x_04;
    long position_y_08;
    long position_z_0c;
    long velocity_x_10;
    long velocity_y_14;
    long velocity_z_18;
    long horizontal_damping_1c;
    long vertical_acceleration_20;
    long angle_24;
    long angular_velocity_28;
    long shape_variant_2c;
    long orientation_x_30;
    long orientation_y_34;
    long orientation_z_38;
    long orientation_velocity_x_3c;
    long orientation_velocity_y_40;
    long orientation_velocity_z_44;
    long age_48;
    long lifetime_4c;
} FtSuperPlotMoveState;


typedef struct FtSuperPlotObjectDynamicWorldOwnerSlotPartial {
    FtAddress32 spatial_object_00;
    long position_x_04;
    long position_y_08;
    long position_z_0c;
    long orientation_x_10;
    long orientation_y_14;
    long orientation_z_18;
    long angle_1c;
} FtSuperPlotObjectDynamicWorldOwnerSlotPartial;


typedef struct FtSuperPlotBoundsRecordPartial {
    long vertex_count_00;
    long polygon_count_04;
    long vertex_0_x_08;
    long vertex_0_y_0c;
    long vertex_0_z_10;
    long vertex_1_x_14;
    long vertex_1_y_18;
    long vertex_1_z_1c;
    long vertex_2_x_20;
    long vertex_2_y_24;
    long vertex_2_z_28;
    long vertex_3_x_2c;
    long vertex_3_y_30;
    long vertex_3_z_34;
    long polygon_0_variant_38;
    long polygon_0_index_3c;
    long polygon_0_angle_40;
    long polygon_1_variant_44;
    long polygon_1_index_48;
    long polygon_1_angle_4c;
    long polygon_2_variant_50;
    long polygon_2_index_54;
    long polygon_2_angle_58;
    long polygon_3_variant_5c;
    long polygon_3_index_60;
    long polygon_3_angle_64;
    unsigned char unknown_68[FT_SUPER_PLOT_OBJECT_UPDATE_DYNAMIC_WORLD_BOUNDS_STRIDE - 0x68];
} FtSuperPlotBoundsRecordPartial;
#pragma pack(pop)


#define FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS \
    ((FtSuperPlotBoundsRecordPartial *)&g_dynamic_world_object_bounds_storage[0])
#define FT_SUPER_PLOT_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_BASE g_FtDynamicWorldOwnerSlotsByOffset54F994
#define FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_MOVE_ERROR "FEL VID LI_MOVEOBJECT SUPER PLOT\n"

/* update dynamic world object type3 views. */
extern FtAddress32 g_car_world_object_base;
extern FtAddress32 g_FtCarObjectTransformRecordBaseByOffset552F20;
extern long g_keyboard_cheat_toggle_flags[28];
extern unsigned char g_app_flying_parts_smoke_frames[400];
extern FtAddress32 g_car_auxiliary_state_base;
extern long g_FtRaceParticipantCountByOffset5287F8;
extern FtAddress32 g_sim_animated_object_count_pointer;
extern FtAddress32 g_level_mesh_data;
#pragma pack(push, 4)
typedef union FtType3DoubleWords { double value; long words[2]; } FtType3DoubleWords;

typedef struct FtType3WorldObjectPartial {
    long type, x, y, z, car_index, phase, lifetime, flag;
} FtType3WorldObjectPartial;

typedef struct FtType3CarRecord {
    FtType3DoubleWords position_x; /* +0x000 */
    FtType3DoubleWords position_y; /* +0x008 */
    FtType3DoubleWords position_z; /* +0x010 */
    unsigned char padding_018[224];
    FtType3DoubleWords heading; /* +0x0f8 */
    unsigned char padding_100[368];
    long field_270; /* +0x270 */
    unsigned char padding_274[36];
    long sound_flag_298; /* +0x298 */
    long sound_flag_29c; /* +0x29c */
    unsigned char padding_2a0[176];
    long field_350; /* +0x350 */
    long field_354; /* +0x354 */
    long field_358; /* +0x358 */
    long field_35c; /* +0x35c */
    unsigned char padding_360[4];
    long direction_index; /* +0x364 */
    unsigned char padding_368[20];
    FtType3DoubleWords saved_heading; /* +0x37c */
    FtType3DoubleWords saved_x; /* +0x384 */
    FtType3DoubleWords saved_y; /* +0x38c */
    FtType3DoubleWords saved_z; /* +0x394 */
    unsigned char padding_39c[396];
    long field_528; /* +0x528 */
    unsigned char padding_52c[8];
    FtType3DoubleWords field_534; /* +0x534 */
    long field_53c; /* +0x53c */
    unsigned char padding_540[196];
    long field_604; /* +0x604 */
    unsigned char padding_608[916];
    long sound_handle_99c; /* +0x99c */
    long sound_handle_9a0; /* +0x9a0 */
    unsigned char padding_9a4[16040];
} FtType3CarRecord;
#pragma pack(pop)
#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_OWNER_GROUP (*(FtAddress32 *)(void *)&(*(FtAddress32 *)(g_track_region_name + 0x7c)))
#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_OWNER_EXTRA (*(FtAddress32 *)(void *)&(*(FtAddress32 *)(g_track_region_name + 0x30)))
#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CHEAT_GATE g_keyboard_cheat_toggle_flags[4]
#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(i) ((unsigned char *)(uintptr_t)g_car_state_base + (i)*18508)
#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED(p,o) (*(long *)(void *)((unsigned char *)(p)+(o)))
#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_D42ED(p,o) (*(double *)(void *)((unsigned char *)(p)+(o)))


typedef char FtType3CarStrideProof[(sizeof(FtType3CarRecord)==18508)?1:-1];

typedef char FtType3StateProof[(sizeof(FtType3WorldObjectPartial)==32)?1:-1];

typedef char FtType3Offset_position_x[(offsetof(FtType3CarRecord,position_x)==0x0)?1:-1];

typedef char FtType3Offset_position_y[(offsetof(FtType3CarRecord,position_y)==0x8)?1:-1];

typedef char FtType3Offset_position_z[(offsetof(FtType3CarRecord,position_z)==0x10)?1:-1];

typedef char FtType3Offset_heading[(offsetof(FtType3CarRecord,heading)==0xf8)?1:-1];

typedef char FtType3Offset_field_270[(offsetof(FtType3CarRecord,field_270)==0x270)?1:-1];

typedef char FtType3Offset_sound_flag_298[(offsetof(FtType3CarRecord,sound_flag_298)==0x298)?1:-1];

typedef char FtType3Offset_sound_flag_29c[(offsetof(FtType3CarRecord,sound_flag_29c)==0x29c)?1:-1];

typedef char FtType3Offset_field_350[(offsetof(FtType3CarRecord,field_350)==0x350)?1:-1];

typedef char FtType3Offset_field_354[(offsetof(FtType3CarRecord,field_354)==0x354)?1:-1];

typedef char FtType3Offset_field_358[(offsetof(FtType3CarRecord,field_358)==0x358)?1:-1];

typedef char FtType3Offset_field_35c[(offsetof(FtType3CarRecord,field_35c)==0x35c)?1:-1];

typedef char FtType3Offset_direction_index[(offsetof(FtType3CarRecord,direction_index)==0x364)?1:-1];

typedef char FtType3Offset_saved_heading[(offsetof(FtType3CarRecord,saved_heading)==0x37c)?1:-1];

typedef char FtType3Offset_saved_x[(offsetof(FtType3CarRecord,saved_x)==0x384)?1:-1];

typedef char FtType3Offset_saved_y[(offsetof(FtType3CarRecord,saved_y)==0x38c)?1:-1];

typedef char FtType3Offset_saved_z[(offsetof(FtType3CarRecord,saved_z)==0x394)?1:-1];

typedef char FtType3Offset_field_528[(offsetof(FtType3CarRecord,field_528)==0x528)?1:-1];

typedef char FtType3Offset_field_534[(offsetof(FtType3CarRecord,field_534)==0x534)?1:-1];

typedef char FtType3Offset_field_53c[(offsetof(FtType3CarRecord,field_53c)==0x53c)?1:-1];

typedef char FtType3Offset_field_604[(offsetof(FtType3CarRecord,field_604)==0x604)?1:-1];

typedef char FtType3Offset_sound_handle_99c[(offsetof(FtType3CarRecord,sound_handle_99c)==0x99c)?1:-1];

typedef char FtType3Offset_sound_handle_9a0[(offsetof(FtType3CarRecord,sound_handle_9a0)==0x9a0)?1:-1];

/* flying parts object update exact views. */
extern uint8_t g_app_flying_parts_flame_frames[];
#define FT_FLYING_PARTS_OBJECT_UPDATE_MESH ((FtFlyingPartsMesh *)&((uint8_t *)g_dynamic_world_object_bounds_storage)[0])
#define FT_FLYING_PARTS_OBJECT_UPDATE_OWNER ((FtFlyingPartsOwner *)(uintptr_t)g_FtDynamicWorldOwnerSlotsByOffset54F994)
#define FT_FLYING_PARTS_OBJECT_UPDATE_EFFECT ((int32_t *)g_FtDynamicEffectCommand)

/* dynamic world object update views. */

enum {
    FT_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_OBJECT_COUNT = 200,
    FT_DYNAMIC_WORLD_OBJECT_UPDATE_CAR_STATE_STRIDE = 0x484C
};
#pragma pack(push, 4)
typedef struct FtWorldUpdateCarPartial {
    uint8_t unknown_0000[0x354];
    int32_t state_0354;
    int32_t state_0358;
    int32_t state_035c;
    uint8_t unknown_0360[0x39C - 0x360];
    int32_t participant_order_039c;
    uint8_t unknown_03a0[0x528 - 0x3A0];
    int32_t state_0528;
    uint8_t unknown_052c[FT_DYNAMIC_WORLD_OBJECT_UPDATE_CAR_STATE_STRIDE - 0x52C];
} FtWorldUpdateCarPartial;
#pragma pack(pop)


extern void ft_app_apply_nested_allocation_record_frame_deltas(void);

extern void EmitCarDynamicParticleEffects(int32_t car_index);

extern void ft_app_update_timed_message_slot_lifetimes(void);
extern int32_t g_track_world_frame_intervals[7];
extern int32_t g_FtRemainingRaceParticipantCountByOffset527F24;
extern float g_dynamic_world_frame_accumulator;
extern uint8_t g_dynamic_world_objects[20000];
extern double g_FtRaceControlTimeValueByOffset552E48;
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_OBJECTS \
    ((FtDynamicWorldObject *)&g_dynamic_world_objects[0])
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_OBJECTS_END \
    ((FtDynamicWorldObject *)&g_dynamic_world_objects[20000])
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_TRACK_WORLD_FRAME_INTERVALS g_track_world_frame_intervals
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_REMAINING_RACE_PARTICIPANTS \
    g_FtRemainingRaceParticipantCountByOffset527F24
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_WORLD_RECORD_COUNT_54F954 g_FtWorldRecordCountByOffset54F954
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_WORLD_RECORD_COUNT_563CF0 g_FtWorldRecordCountByOffset563CF0
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_FRAME_ACCUMULATOR g_dynamic_world_frame_accumulator
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_WORLD_RECORD_COUNT_563D78 g_FtWorldRecordCountByOffset563D78
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_WORLD_RECORD_COUNT_552F78 \
    (*(int32_t *)(g_track_region_name + 0x38))
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_SELECTED_TRACK_INDEX g_app_selected_track_index
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_SELECTION_MODE g_FtCdTrackSelectionByOffset527F6C
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_RACE_CONTROL_TIME g_FtRaceControlTimeValueByOffset552E48
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_ACTIVE_CAR_COUNT (*(int32_t *)&g_sim_active_car_count)
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_CAR_STATES \
    ((FtWorldUpdateCarPartial *)(uintptr_t)g_car_state_base)
#pragma pack(push, 4)
typedef struct FtLightningObjectPartial {
    int32_t field_00;
    int32_t position_x_04;
    int32_t position_y_08;
    int32_t position_z_0c;
    int32_t field_10;
    int32_t current_step_14;
    int32_t step_limit_18;
} FtLightningObjectPartial;


typedef struct FtLightningRuntimeRecordPartial {
    int32_t field_00;
    int32_t coarse_x_04;
    int32_t coarse_y_08;
    int32_t coarse_z_0c;
    int32_t random_10;
    int32_t random_14;
    int32_t field_18;
    FtAddress32 spatial_owner_1c;
} FtLightningRuntimeRecordPartial;
#pragma pack(pop)


extern uint8_t *ft_gfx_blend_rgb_palette_toward_color(const uint8_t *source_arg,
    int32_t red, int32_t green, int32_t blue, double amount,
    const int32_t *preserve_mask);

extern int32_t ft_render_graphics_backend_dispatch30(uint32_t a0);
extern FtAddress32 g_level_color_file_buffer;
extern uint8_t g_FtObservedAbsoluteData_005285C4[16];
extern uint8_t g_FtObservedAbsoluteData_0054F988[8];
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_LIGHTNING_RUNTIME_RECORD(index_) \
    ((FtLightningRuntimeRecordPartial *)(uintptr_t) \
        (g_FtDynamicWorldOwnerSlotsByOffset54F994 + ((index_) << 5)))
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_LIGHTNING_COMMAND ((int32_t *)g_FtDynamicEffectCommand)
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_LIGHTNING_MESH_00493CD0 g_FtObservedInitializedBlock_00493CD0
#define FT_DYNAMIC_WORLD_OBJECT_UPDATE_LIGHTNING_COARSE_COORDINATE(coordinate_) ((coordinate_) / 1024)

/* update dynamic world object type7 views. */

extern void ft_sim_update_car_and_wheel_objects(long car_index);
#pragma pack(push, 4)
typedef union FtType7DoubleWords { double value; long words[2]; } FtType7DoubleWords;

typedef struct FtType7WorldObjectPartial {
    long type, x, y, z, car_index, phase, lifetime;
} FtType7WorldObjectPartial;

typedef struct FtType7CarRecord {
    FtType7DoubleWords position_x; /* +0x000 */
    FtType7DoubleWords position_y; /* +0x008 */
    FtType7DoubleWords position_z; /* +0x010 */
    unsigned char padding_018[224];
    FtType7DoubleWords heading; /* +0x0f8 */
    unsigned char padding_100[368];
    long field_270; /* +0x270 */
    unsigned char padding_274[36];
    long sound_flag_298; /* +0x298 */
    long sound_flag_29c; /* +0x29c */
    unsigned char padding_2a0[176];
    long field_350; /* +0x350 */
    long field_354; /* +0x354 */
    long field_358; /* +0x358 */
    long field_35c; /* +0x35c */
    unsigned char padding_360[4];
    long direction_index; /* +0x364 */
    unsigned char padding_368[20];
    FtType7DoubleWords saved_heading; /* +0x37c */
    FtType7DoubleWords saved_x; /* +0x384 */
    FtType7DoubleWords saved_y; /* +0x38c */
    FtType7DoubleWords saved_z; /* +0x394 */
    unsigned char padding_39c[396];
    long field_528; /* +0x528 */
    unsigned char padding_52c[8];
    FtType7DoubleWords field_534; /* +0x534 */
    long field_53c; /* +0x53c */
    unsigned char padding_540[196];
    long field_604; /* +0x604 */
    unsigned char padding_608[916];
    long sound_handle_99c; /* +0x99c */
    long sound_handle_9a0; /* +0x9a0 */
    unsigned char padding_9a4[16040];
} FtType7CarRecord;
#pragma pack(pop)
#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_OWNER_GROUP (*(FtAddress32 *)(void *)&(*(FtAddress32 *)(g_track_region_name + 0x7c)))
#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_OWNER_EXTRA (*(FtAddress32 *)(void *)&(*(FtAddress32 *)(g_track_region_name + 0x30)))
#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CHEAT_GATE g_keyboard_cheat_toggle_flags[4]
#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(i) ((unsigned char *)(uintptr_t)g_car_state_base + (i)*18508)
#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307(p,o) (*(long *)(void *)((unsigned char *)(p)+(o)))
#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_D4307(p,o) (*(double *)(void *)((unsigned char *)(p)+(o)))


typedef char FtType7CarStrideProof[(sizeof(FtType7CarRecord)==18508)?1:-1];

typedef char FtType7StateProof[(sizeof(FtType7WorldObjectPartial)==28)?1:-1];

typedef char FtType7Offset_position_x[(offsetof(FtType7CarRecord,position_x)==0x0)?1:-1];

typedef char FtType7Offset_position_y[(offsetof(FtType7CarRecord,position_y)==0x8)?1:-1];

typedef char FtType7Offset_position_z[(offsetof(FtType7CarRecord,position_z)==0x10)?1:-1];

typedef char FtType7Offset_heading[(offsetof(FtType7CarRecord,heading)==0xf8)?1:-1];

typedef char FtType7Offset_field_270[(offsetof(FtType7CarRecord,field_270)==0x270)?1:-1];

typedef char FtType7Offset_sound_flag_298[(offsetof(FtType7CarRecord,sound_flag_298)==0x298)?1:-1];

typedef char FtType7Offset_sound_flag_29c[(offsetof(FtType7CarRecord,sound_flag_29c)==0x29c)?1:-1];

typedef char FtType7Offset_field_350[(offsetof(FtType7CarRecord,field_350)==0x350)?1:-1];

typedef char FtType7Offset_field_354[(offsetof(FtType7CarRecord,field_354)==0x354)?1:-1];

typedef char FtType7Offset_field_358[(offsetof(FtType7CarRecord,field_358)==0x358)?1:-1];

typedef char FtType7Offset_field_35c[(offsetof(FtType7CarRecord,field_35c)==0x35c)?1:-1];

typedef char FtType7Offset_direction_index[(offsetof(FtType7CarRecord,direction_index)==0x364)?1:-1];

typedef char FtType7Offset_saved_heading[(offsetof(FtType7CarRecord,saved_heading)==0x37c)?1:-1];

typedef char FtType7Offset_saved_x[(offsetof(FtType7CarRecord,saved_x)==0x384)?1:-1];

typedef char FtType7Offset_saved_y[(offsetof(FtType7CarRecord,saved_y)==0x38c)?1:-1];

typedef char FtType7Offset_saved_z[(offsetof(FtType7CarRecord,saved_z)==0x394)?1:-1];

typedef char FtType7Offset_field_528[(offsetof(FtType7CarRecord,field_528)==0x528)?1:-1];

typedef char FtType7Offset_field_534[(offsetof(FtType7CarRecord,field_534)==0x534)?1:-1];

typedef char FtType7Offset_field_53c[(offsetof(FtType7CarRecord,field_53c)==0x53c)?1:-1];

typedef char FtType7Offset_field_604[(offsetof(FtType7CarRecord,field_604)==0x604)?1:-1];

typedef char FtType7Offset_sound_handle_99c[(offsetof(FtType7CarRecord,sound_handle_99c)==0x99c)?1:-1];

typedef char FtType7Offset_sound_handle_9a0[(offsetof(FtType7CarRecord,sound_handle_9a0)==0x9a0)?1:-1];

/* deferred dynamic world object update views. */

enum {
    FT_DEFERRED_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_STRIDE = 0x20,
    FT_DEFERRED_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_BOUNDS_STRIDE = 0x320
};
#pragma pack(push, 4)
typedef struct FtAnimatedMeshFrame {
    long value_00;
    long value_04;
    long value_08;
    long value_0c;
} FtAnimatedMeshFrame;


typedef struct FtDynamicMeshMoveState {
    long type_00;
    long vertex_0_x_04;
    long vertex_0_y_08;
    long vertex_0_z_0c;
    long vertex_1_x_10;
    long vertex_1_y_14;
    long vertex_1_z_18;
    long vertex_2_x_1c;
    long vertex_2_y_20;
    long vertex_2_z_24;
    long vertex_3_x_28;
    long vertex_3_y_2c;
    long vertex_3_z_30;
    FtAddress32 animation_frames_34;
    long mesh_field_38;
    long position_x_3c;
    long position_y_40;
    long position_z_44;
    long animation_position_48;
    long animation_step_4c;
    long age_50;
    long lifetime_54;
} FtDynamicMeshMoveState;


typedef struct FtDynamicMeshBoundsPartial {
    long vertex_count_00;
    long polygon_count_04;
    long vertex_0_x_08;
    long vertex_0_y_0c;
    long vertex_0_z_10;
    long vertex_1_x_14;
    long vertex_1_y_18;
    long vertex_1_z_1c;
    long vertex_2_x_20;
    long vertex_2_y_24;
    long vertex_2_z_28;
    long vertex_3_x_2c;
    long vertex_3_y_30;
    long vertex_3_z_34;
    long polygon_0_type_38;
    long polygon_0_index_0_3c;
    long polygon_0_index_1_40;
    long polygon_0_index_2_44;
    long polygon_0_value_0_48;
    long polygon_0_value_1_4c;
    long polygon_0_value_2_50;
    long polygon_0_value_3_54;
    long polygon_0_value_4_58;
    long polygon_0_value_5_5c;
    long polygon_0_field_60;
    long polygon_1_type_64;
    long polygon_1_index_0_68;
    long polygon_1_index_1_6c;
    long polygon_1_index_2_70;
    long polygon_1_value_0_74;
    long polygon_1_value_1_78;
    long polygon_1_value_2_7c;
    long polygon_1_value_3_80;
    long polygon_1_value_4_84;
    long polygon_1_value_5_88;
    long polygon_1_field_8c;
    unsigned char unknown_90[FT_DEFERRED_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_BOUNDS_STRIDE - 0x90];
} FtDynamicMeshBoundsPartial;
#pragma pack(pop)


#define FT_DEFERRED_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_MESH_BOUNDS ((FtDynamicMeshBoundsPartial *)&g_dynamic_world_object_bounds_storage[0])
#define FT_DEFERRED_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_BASE g_FtDynamicWorldOwnerSlotsByOffset54F994
#define FT_DEFERRED_DYNAMIC_WORLD_OBJECT_UPDATE_MOVE_OBJECT_WATER_SPLASH_DIAGNOSTIC "FEL VID LI_MOVEOBJECT WATER SPLASH\n"

/* update dynamic world object type10 views. */
#pragma pack(push, 4)
typedef union FtType10DoubleWords { double value; long words[2]; } FtType10DoubleWords;

typedef struct FtType10WorldObjectPartial {
    long type, x, y, z, car_index, phase, lifetime;
} FtType10WorldObjectPartial;

typedef struct FtType10CarRecord {
    FtType10DoubleWords position_x; /* +0x000 */
    FtType10DoubleWords position_y; /* +0x008 */
    FtType10DoubleWords position_z; /* +0x010 */
    unsigned char padding_018[224];
    FtType10DoubleWords heading; /* +0x0f8 */
    unsigned char padding_100[8];
    FtType10DoubleWords field_108;
    FtType10DoubleWords field_110;
    unsigned char padding_118[344];
    long field_270; /* +0x270 */
    unsigned char padding_274[36];
    long sound_flag_298; /* +0x298 */
    long sound_flag_29c; /* +0x29c */
    unsigned char padding_2a0[176];
    long field_350; /* +0x350 */
    long field_354; /* +0x354 */
    long field_358; /* +0x358 */
    long field_35c; /* +0x35c */
    unsigned char padding_360[4];
    long direction_index; /* +0x364 */
    unsigned char padding_368[20];
    FtType10DoubleWords saved_heading; /* +0x37c */
    FtType10DoubleWords saved_x; /* +0x384 */
    FtType10DoubleWords saved_y; /* +0x38c */
    FtType10DoubleWords saved_z; /* +0x394 */
    unsigned char padding_39c[396];
    long field_528; /* +0x528 */
    unsigned char padding_52c[8];
    FtType10DoubleWords field_534; /* +0x534 */
    long field_53c; /* +0x53c */
    unsigned char padding_540[196];
    long field_604; /* +0x604 */
    unsigned char padding_608[916];
    long sound_handle_99c; /* +0x99c */
    long sound_handle_9a0; /* +0x9a0 */
    unsigned char padding_9a4[16040];
} FtType10CarRecord;
#pragma pack(pop)
#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_OWNER_GROUP (*(FtAddress32 *)(void *)&(*(FtAddress32 *)(g_track_region_name + 0x7c)))
#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_OWNER_EXTRA (*(FtAddress32 *)(void *)&(*(FtAddress32 *)(g_track_region_name + 0x30)))
#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CHEAT_GATE g_keyboard_cheat_toggle_flags[4]
#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(i) ((unsigned char *)(uintptr_t)g_car_state_base + (i)*18508)
#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_L432040(p,o) (*(long *)(void *)((unsigned char *)(p)+(o)))
#define FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_D432040(p,o) (*(double *)(void *)((unsigned char *)(p)+(o)))


typedef char FtType10CarStrideProof[(sizeof(FtType10CarRecord)==18508)?1:-1];

typedef char FtType10StateProof[(sizeof(FtType10WorldObjectPartial)==28)?1:-1];

typedef char FtType10Offset_position_x[(offsetof(FtType10CarRecord,position_x)==0x0)?1:-1];

typedef char FtType10Offset_position_y[(offsetof(FtType10CarRecord,position_y)==0x8)?1:-1];

typedef char FtType10Offset_position_z[(offsetof(FtType10CarRecord,position_z)==0x10)?1:-1];

typedef char FtType10Offset_heading[(offsetof(FtType10CarRecord,heading)==0xf8)?1:-1];

typedef char FtType10Offset_field_270[(offsetof(FtType10CarRecord,field_270)==0x270)?1:-1];

typedef char FtType10Offset_sound_flag_298[(offsetof(FtType10CarRecord,sound_flag_298)==0x298)?1:-1];

typedef char FtType10Offset_sound_flag_29c[(offsetof(FtType10CarRecord,sound_flag_29c)==0x29c)?1:-1];

typedef char FtType10Offset_field_350[(offsetof(FtType10CarRecord,field_350)==0x350)?1:-1];

typedef char FtType10Offset_field_354[(offsetof(FtType10CarRecord,field_354)==0x354)?1:-1];

typedef char FtType10Offset_field_358[(offsetof(FtType10CarRecord,field_358)==0x358)?1:-1];

typedef char FtType10Offset_field_35c[(offsetof(FtType10CarRecord,field_35c)==0x35c)?1:-1];

typedef char FtType10Offset_direction_index[(offsetof(FtType10CarRecord,direction_index)==0x364)?1:-1];

typedef char FtType10Offset_saved_heading[(offsetof(FtType10CarRecord,saved_heading)==0x37c)?1:-1];

typedef char FtType10Offset_saved_x[(offsetof(FtType10CarRecord,saved_x)==0x384)?1:-1];

typedef char FtType10Offset_saved_y[(offsetof(FtType10CarRecord,saved_y)==0x38c)?1:-1];

typedef char FtType10Offset_saved_z[(offsetof(FtType10CarRecord,saved_z)==0x394)?1:-1];

typedef char FtType10Offset_field_528[(offsetof(FtType10CarRecord,field_528)==0x528)?1:-1];

typedef char FtType10Offset_field_534[(offsetof(FtType10CarRecord,field_534)==0x534)?1:-1];

typedef char FtType10Offset_field_53c[(offsetof(FtType10CarRecord,field_53c)==0x53c)?1:-1];

typedef char FtType10Offset_field_604[(offsetof(FtType10CarRecord,field_604)==0x604)?1:-1];

typedef char FtType10Offset_sound_handle_99c[(offsetof(FtType10CarRecord,sound_handle_99c)==0x99c)?1:-1];

typedef char FtType10Offset_sound_handle_9a0[(offsetof(FtType10CarRecord,sound_handle_9a0)==0x9a0)?1:-1];

typedef char FtType10Offset_field108[(offsetof(FtType10CarRecord,field_108)==0x108)?1:-1];

typedef char FtType10Offset_field110[(offsetof(FtType10CarRecord,field_110)==0x110)?1:-1];

/* transient car spatial object views. */
#define FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(p,o) (*(int32_t *)((uint8_t *)(p)+(o)))
#define FT_TRANSIENT_CAR_SPATIAL_OBJECT_D64(p,o) (*(double *)((uint8_t *)(p)+(o)))
/* This declaration order preserves the measured transient-object addressing. */

typedef struct FtPos3d { double x; double y; double z; } FtPos3d;

/* spawn weather dynamic objects views. */
#pragma pack(push,4)
typedef struct FtWeatherCarState432F20 {
    double x, y, z;
    unsigned char unknown_18[0xf8-0x18];
    double heading;
    unsigned char unknown_100[0x118-0x100];
    double speed_118;
    unsigned char unknown_120[0x270-0x120];
    long field_270;
    unsigned char unknown_274[0x2fc-0x274];
    double contact_x[4];
    double contact_z[4];
    long weather_counter;
    unsigned char unknown_340[0x5d8-0x340];
    long surface_code[4];
    long saved_surface_code[4];
    unsigned char unknown_5f8[18508-0x5f8];
} FtWeatherCarState432F20;
#pragma pack(pop)
#define FT_SPAWN_WEATHER_DYNAMIC_OBJECTS_ACTIVE_CAR ((FtWeatherCarState432F20 *)(uintptr_t)g_car_state_base + g_app_active_race_participant_index)


/* process active car effect set1 views. */
#pragma pack(push, 4)
typedef struct FtEffectSet1CarPartial {
    double position_x_000;          /* 0x000 */
    double position_y_008;          /* 0x008 */
    double position_z_010;          /* 0x010 */
    double field_018;               /* 0x018 */
    unsigned char pad_020[0x028 - 0x020];
    double field_028;               /* 0x028 */
    unsigned char pad_030[0x0F8 - 0x030];
    double heading_0f8;             /* 0x0f8 */
    unsigned char pad_100[0x118 - 0x100];
    double field_118;               /* 0x118 */
    unsigned char pad_120[0x150 - 0x120];
    long slot_150;                  /* 0x150 */
    long slot_154;                  /* 0x154 */
    long slot_158;                  /* 0x158 */
    long slot_15c;                  /* 0x15c */
    unsigned char pad_160[0x270 - 0x160];
    long blocked_270;               /* 0x270 */
    unsigned char pad_274[0x360 - 0x274];
    long effect_active_360;         /* 0x360 */
    unsigned char pad_364[0x484C - 0x364];
} FtEffectSet1CarPartial;
#pragma pack(pop)


extern unsigned char g_FtObservedAbsoluteData_00494990[12];
extern unsigned char g_FtObservedAbsoluteData_00553300[176];
extern unsigned char g_FtObservedAbsoluteData_005533B0[176];
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_CARS_4333E0 ((FtEffectSet1CarPartial *)(unsigned long)g_car_state_base)
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_GLOBAL_EFFECT_GATE_4333E0 (*(long *)(void *)g_FtObservedAbsoluteData_00494990)
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_LOCAL_X_TABLE_4333E0 ((long *)(void *)g_FtObservedAbsoluteData_00553300)
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_LOCAL_Z_TABLE_4333E0 ((long *)(void *)g_FtObservedAbsoluteData_005533B0)
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_RACE_PARTICIPANT_INDEX_TABLE_4333E0 ((long *)(unsigned long)g_race_participant_base)

/* process active car effect set2 views. */
#pragma pack(push, 4)
typedef struct FtEffectSet2CarPartial {
    double position_x_000;          /* 0x000 */
    double position_y_008;          /* 0x008 */
    double position_z_010;          /* 0x010 */
    unsigned char pad_018[0x048 - 0x018];
    double field_048;               /* 0x048 */
    double field_050;               /* 0x050 */
    unsigned char pad_058[0x068 - 0x058];
    double field_068;               /* 0x068 */
    double field_070;               /* 0x070 */
    unsigned char pad_078[0x0F8 - 0x078];
    double heading_0f8;             /* 0x0f8 */
    unsigned char pad_100[0x158 - 0x100];
    long slot_158;                  /* 0x158 */
    long slot_15c;                  /* 0x15c */
    unsigned char pad_160[0x278 - 0x160];
    long field_278;                 /* 0x278 */
    unsigned char pad_27c[0x484C - 0x27C];
} FtEffectSet2CarPartial;
#pragma pack(pop)


#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET2_CARS_4338D0 ((FtEffectSet2CarPartial *)(unsigned long)g_car_state_base)
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET2_DISTANCE_TABLE_4338D0 \
    ((long *)(unsigned long)(*(FtAddress32 *)(void *)g_FtObservedAbsoluteData_00563DAC))
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET2_PARTICIPANT_TABLE_4338D0 ((long *)(unsigned long)g_race_participant_base)
#define FT_PROCESS_ACTIVE_CAR_EFFECT_SET2_COMMAND_4338D0 g_FtDynamicEffectCommand

/* active car surface effect views. */
#pragma pack(push, 4)
typedef struct FtSurfaceEffectCarPartial {
    uint8_t unknown_000[0x08];
    double position_y_008;
    uint8_t unknown_010[0x48 - 0x10];
    double effect_position_x_048;
    double effect_position_z_050;
    uint8_t unknown_058[0x118 - 0x58];
    double magnitude_118;
    uint8_t unknown_120[0x158 - 0x120];
    int32_t surface_state_158;
    int32_t alternate_surface_state_15c;
    uint8_t unknown_160[0x270 - 0x160];
    int32_t effect_blocked_270;
    uint8_t unknown_274[0x484C - 0x274];
} FtSurfaceEffectCarPartial;


typedef struct FtDynamicEffectCommand {
    int32_t type_00;
    int32_t position_x_04;
    int32_t position_y_08;
    int32_t position_z_0c;
    int32_t field_10;
    int32_t field_14;
    int32_t field_18;
    int32_t field_1c;
    int32_t field_20;
    int32_t field_24;
    int32_t field_28;
    int32_t field_2c;
    int32_t field_30;
    int32_t field_34;
    FtAddress32 resource_38;
    int32_t field_3c;
    int32_t field_40;
    int32_t field_44;
    int32_t field_48;
    int32_t field_4c;
    int32_t field_50;
    int32_t field_54;
    int32_t field_58;
    int32_t field_5c;
    int32_t field_60;
} FtDynamicEffectCommand;
#pragma pack(pop)


#define FT_ACTIVE_CAR_SURFACE_EFFECT_ACTIVE_CAR_INDEX g_app_active_race_participant_index
#define FT_ACTIVE_CAR_SURFACE_EFFECT_CAR_STATES ((FtSurfaceEffectCarPartial *)(uintptr_t)g_car_state_base)
#define FT_ACTIVE_CAR_SURFACE_EFFECT_RANDOM_RANGE 150.0
#define FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_RESOURCE ((FtAddress32)(uintptr_t)&g_FtActiveCarSurfaceEffectResourceAnchor)
#define FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND ((FtDynamicEffectCommand *)&((int32_t *)g_FtDynamicEffectCommand)[0])

/* dynamic world object insert views. */

enum {
    FT_DYNAMIC_WORLD_OBJECT_INSERT_DYNAMIC_WORLD_OBJECT_COUNT = 200,
    FT_DYNAMIC_WORLD_OBJECT_INSERT_DYNAMIC_WORLD_OBJECT_DWORDS = 25,
    FT_DYNAMIC_WORLD_OBJECT_INSERT_CAR_STATE_STRIDE = 0x484C
};
extern double g_dynamic_world_object_distance_gate_value;
extern long g_dynamic_world_object_type_priority[20];
extern long g_dynamic_world_object_distance_gate_flag;
#define FT_DYNAMIC_WORLD_OBJECT_INSERT_DYNAMIC_WORLD_OBJECTS ((FtDynamicWorldObject *)((unsigned char *)g_dynamic_world_objects))
#define FT_DYNAMIC_WORLD_OBJECT_INSERT_CAR_STATE_BYTES ((unsigned char *)(uintptr_t)g_car_state_base)
#define FT_DYNAMIC_WORLD_OBJECT_INSERT_OBSERVED_CAR_INDEX g_app_observed_car_index
#define FT_DYNAMIC_WORLD_OBJECT_INSERT_RACE_MODE g_FtRaceModeByOffset55306C
#define FT_DYNAMIC_WORLD_OBJECT_INSERT_TYPE_PRIORITY g_dynamic_world_object_type_priority
#define FT_DYNAMIC_WORLD_OBJECT_INSERT_DISTANCE_GATE_VALUE g_dynamic_world_object_distance_gate_value
#define FT_DYNAMIC_WORLD_OBJECT_INSERT_DISTANCE_GATE_FLAG g_dynamic_world_object_distance_gate_flag
extern int abs(int value);

/* weather object update views. */

extern unsigned char g_FtObservedAbsoluteData_00563D28[8];
extern unsigned char g_FtObservedAbsoluteData_00563D38[8];
extern FtAddress32 g_level_shd_aligned_allocation;
extern int g_race_speed_range_rule_mode;
extern uint8_t g_FtObservedAbsoluteData_00563C30[12];
extern long g_FtObservedAbsoluteData_00563CF4;
extern double g_ghost_frame_time;
extern int g_sim_participant0_speed_range_flag;
extern uint8_t g_FtObservedAbsoluteData_00525E18[40];
extern uint8_t g_FtOpaqueZeroFillRegion_00525E50[8];
extern FtAddress32 g_FtObservedAbsoluteData_00553030;
#define FT_WEATHER_OBJECT_UPDATE_I(addr) (*(int *)(addr))
#define FT_WEATHER_OBJECT_UPDATE_U(addr) (*(FtAddress32 *)(addr))
#define FT_WEATHER_OBJECT_UPDATE_D(addr) (*(double *)(addr))
#define FT_WEATHER_OBJECT_UPDATE_P(addr) ((int *)(addr))
#define FT_WEATHER_OBJECT_UPDATE_OWNER(addr) ((char *)(addr))
#define FT_WEATHER_OBJECT_UPDATE_CAR_BASE FT_WEATHER_OBJECT_UPDATE_U(0x00563DC0u)
#define FT_WEATHER_OBJECT_UPDATE_TIME FT_WEATHER_OBJECT_UPDATE_D(0x0054F980u)
#define FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE FT_WEATHER_OBJECT_UPDATE_I(0x00553774u)
#define FT_WEATHER_OBJECT_UPDATE_PRIMARY FT_WEATHER_OBJECT_UPDATE_U(0x00563C34u)
#define FT_WEATHER_OBJECT_UPDATE_SECONDARY FT_WEATHER_OBJECT_UPDATE_U(0x00563C30u)
#define FT_WEATHER_OBJECT_UPDATE_RACE_MODE FT_WEATHER_OBJECT_UPDATE_I(0x0055306Cu)
#define FT_WEATHER_OBJECT_UPDATE_SOUND_BASE FT_WEATHER_OBJECT_UPDATE_U(0x0054F900u)
#define FT_WEATHER_OBJECT_UPDATE_CAMERA_COUNT FT_WEATHER_OBJECT_UPDATE_I(0x0054F98Cu)
#define FT_WEATHER_OBJECT_UPDATE_WEATHER_PHASE FT_WEATHER_OBJECT_UPDATE_I(0x00563CF4u)
#define FT_WEATHER_OBJECT_UPDATE_PHASE_LIMIT FT_WEATHER_OBJECT_UPDATE_D(0x005285D8u)
#define FT_WEATHER_OBJECT_UPDATE_OWNER_BASE FT_WEATHER_OBJECT_UPDATE_U(0x00553030u)
#define FT_WEATHER_OBJECT_UPDATE_EFFECT FT_WEATHER_OBJECT_UPDATE_P(0x005C2100u)
#undef FT_WEATHER_OBJECT_UPDATE_CAR_BASE
#undef FT_WEATHER_OBJECT_UPDATE_TIME
#undef FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE
#undef FT_WEATHER_OBJECT_UPDATE_PRIMARY
#undef FT_WEATHER_OBJECT_UPDATE_SECONDARY
#undef FT_WEATHER_OBJECT_UPDATE_RACE_MODE
#undef FT_WEATHER_OBJECT_UPDATE_SOUND_BASE
#undef FT_WEATHER_OBJECT_UPDATE_CAMERA_COUNT
#undef FT_WEATHER_OBJECT_UPDATE_WEATHER_PHASE
#undef FT_WEATHER_OBJECT_UPDATE_PHASE_LIMIT
#undef FT_WEATHER_OBJECT_UPDATE_OWNER_BASE
#undef FT_WEATHER_OBJECT_UPDATE_EFFECT
#define FT_WEATHER_OBJECT_UPDATE_CAR_BASE g_car_state_base
#define FT_WEATHER_OBJECT_UPDATE_TIME g_dynamic_world_object_distance_gate_value
#define FT_WEATHER_OBJECT_UPDATE_WEATHER_MODE g_race_speed_range_rule_mode
#define FT_WEATHER_OBJECT_UPDATE_PRIMARY (*(FtAddress32 *)(g_FtObservedAbsoluteData_00563C30 + 0x4))
#define FT_WEATHER_OBJECT_UPDATE_SECONDARY (*(FtAddress32 *)g_FtObservedAbsoluteData_00563C30)
#define FT_WEATHER_OBJECT_UPDATE_RACE_MODE g_FtRaceModeByOffset55306C
#define FT_WEATHER_OBJECT_UPDATE_SOUND_BASE g_level_color_file_buffer
#define FT_WEATHER_OBJECT_UPDATE_CAMERA_COUNT (*(int *)(&(*(int32_t *)(g_FtObservedAbsoluteData_0054F988 + 0x4))))
#define FT_WEATHER_OBJECT_UPDATE_WEATHER_PHASE (g_FtObservedAbsoluteData_00563CF4)
#define FT_WEATHER_OBJECT_UPDATE_PHASE_LIMIT g_ghost_frame_time
#define FT_WEATHER_OBJECT_UPDATE_OWNER_BASE g_FtObservedAbsoluteData_00553030
#define FT_WEATHER_OBJECT_UPDATE_EFFECT ((int *)g_FtDynamicEffectCommand)

/* weather system update views. */

extern FtAddress32 ft_render_allocate_memory_if_nonzero(uint32_t size);

extern void ft_render_free_memory_if_nonzero(FtAddress32 allocation);

extern double __cdecl fmod(double x, double y);
#pragma pack(push, 4)
typedef struct FtWeatherSystemCarPartial {
    unsigned char pad_000[0x0B8];
    double field_0b8;
    double field_0c0;
    unsigned char pad_0c8[0x108 - 0x0C8];
    double field_108;
    double field_110;
    unsigned char pad_118[0x528 - 0x118];
    long state_flag_528;
    unsigned char pad_52c[0x554 - 0x52C];
    long weather_state_554;
    unsigned char pad_558[0x584 - 0x558];
    double field_584;
    double field_58c;
    unsigned char pad_594[0x60C - 0x594];
    double field_60c;
    unsigned char pad_614[0x484C - 0x614];
} FtWeatherSystemCarPartial;
#pragma pack(pop)
extern long g_app_simulation_threshold_reached;
extern unsigned char g_FtObservedAbsoluteData_00563E08[8];
extern long g_FtRaceParticipantProcessingCountByOffset553280;
extern unsigned char g_FtObservedAbsoluteData_0054F9D0[4];
extern unsigned char g_FtObservedAbsoluteData_00525E44[4];
extern double g_race_elapsed_seconds;
extern unsigned char g_FtOpaqueZeroFillRegion_005A2070[80];
extern long g_FtRaceSetupStateByOffset5530A8;
#define FT_WEATHER_SYSTEM_UPDATE_LONG_IN(bytes) (*(long *)(void *)(bytes))
#define FT_WEATHER_SYSTEM_UPDATE_WEATHER_CARS ((FtWeatherSystemCarPartial *)(void *)g_car_state_base)
#define FT_WEATHER_SYSTEM_UPDATE_ACTIVE_CAR_COUNT g_sim_active_car_count
#define FT_WEATHER_SYSTEM_UPDATE_ACTIVE_PARTICIPANT_INDEX g_app_active_race_participant_index
#define FT_WEATHER_SYSTEM_UPDATE_RACE_MODE g_FtRaceModeByOffset55306C
#define FT_WEATHER_SYSTEM_UPDATE_DISTANCE_GATE_VALUE g_dynamic_world_object_distance_gate_value
#define FT_WEATHER_SYSTEM_UPDATE_SIMULATION_THRESHOLD_REACHED g_app_simulation_threshold_reached
#define FT_WEATHER_SYSTEM_UPDATE_WEATHER_STAGE_TIMER FT_WEATHER_SYSTEM_UPDATE_LONG_IN(g_FtObservedAbsoluteData_00563E08)
#define FT_WEATHER_SYSTEM_UPDATE_SELECTION_MODE g_FtCdTrackSelectionByOffset527F6C
#define FT_WEATHER_SYSTEM_UPDATE_PARTICIPANT_PROCESSING_COUNT g_FtRaceParticipantProcessingCountByOffset553280
#define FT_WEATHER_SYSTEM_UPDATE_WEATHER_STAGE_INDEX FT_WEATHER_SYSTEM_UPDATE_LONG_IN(g_FtObservedAbsoluteData_0054F9D0)
#define FT_WEATHER_SYSTEM_UPDATE_OBSERVED_FRAME_VALUE FT_WEATHER_SYSTEM_UPDATE_LONG_IN(g_FtObservedAbsoluteData_00525E44)
#define FT_WEATHER_SYSTEM_UPDATE_RACE_ELAPSED_SECONDS g_race_elapsed_seconds
#define FT_WEATHER_SYSTEM_UPDATE_POST_FRAME_COUNTERS ((long *)(void *)g_FtOpaqueZeroFillRegion_005A2070)
#define FT_WEATHER_SYSTEM_UPDATE_RACE_SETUP_STATE g_FtRaceSetupStateByOffset5530A8
#define FT_WEATHER_SYSTEM_UPDATE_RACE_VALUE_00552F68 (*(double *)(g_track_region_name + 0x28))

/* quantized curve views. */
/* Lightning mesh of ft_sim_update_lightning_object (0x00493CD0, global_data_links.c).
   Declared here, in place of a former unused declaration: moving this name
   elsewhere in the header shifts the codegen of 0042E5A0, 00432BB0, 004307B0. */
extern char g_FtObservedInitializedBlock_00493CD0[2032];
extern int32_t g_app_quantized_curve_lookup[200];

/* animated object views. */
#define FT_ANIMATED_OBJECT_ANIMATED_OBJECT_COUNT \
    (*(int32_t *)(uintptr_t)g_sim_animated_object_count_pointer)
#define FT_ANIMATED_OBJECT_ANIMATED_OBJECT_TRANSFORMS g_sim_animated_object_transforms
#define FT_ANIMATED_OBJECT_ANIMATION_SEQUENCE_TABLE g_sim_animation_sequence_table

/* Canonical entry points. */
void ft_sim_accumulate_segment_intersection2d(
    double first_x1,
    double first_y1,
    double first_x2,
    double first_y2,
    double second_x1,
    double second_y1,
    double second_x2,
    double second_y2,
    FtSegmentIntersectionAccumulator *result);
double ft_sim_compute_wrapped_clockwise_angle(double first, double second);
long ft_sim_compute_collision_object_contact_response(
    FtCollisionObjectContactPartial *object_a,
    FtCollisionObjectContactPartial *object_b);
int ft_sim_compute_collision_object_orientation_response(
    FtPoint2f *first_points,
    int first_count,
    FtPoint2f *second_points,
    int second_count);
void ft_sim_update_collision_object(void);
void ft_sim_adjust_collision_vector_pair(void *vector_pair);
void ft_sim_update_world_object_sound_voices(void);
void ft_sim_update_dynamic_object_emitters(void);
void ft_sim_update_track_effect_emitters(void);
void ft_sim_process_active_car_effects_if_unblocked(void);
void ft_sim_process_active_car_effect_set0(void);
void ft_sim_update_transparent_sprite_object(void *object_record, long object_index);
void ft_sim_update_transparent_sprite_object_alt(
    FtTransparentSpriteMoveStateAlt *state,
    int32_t object_index);
void ft_sim_update_plot_object(FtPlotMoveState *state, long object_index);
void ft_sim_update_super_plot_object(
    FtSuperPlotMoveState *state,
    long object_index);
void ft_sim_update_dynamic_world_object_type3(void *object_record, long object_index);
void ft_sim_update_flying_parts_object(FtFlyingPartsMoveState *state,int32_t object_index);
void ft_sim_update_lightning_object(void *object_arg, int32_t index);
void ft_sim_update_dynamic_world_objects(void);
void ft_sim_update_dynamic_world_object_type7(void *object_record, long object_index);
void ft_sim_update_dynamic_world_object_spatial_state(
    FtDynamicMeshMoveState *state,
    long object_index);
void ft_sim_update_dynamic_world_object_type10(void *object_record, long object_index);
void __cdecl ft_sim_update_transient_car_spatial_object(uint8_t *state, int32_t slot);
void ft_sim_spawn_weather_dynamic_objects(void);
void ft_sim_process_active_car_effect_set1(void);
void ft_sim_process_active_car_effect_set2(void);
void ft_sim_process_active_car_effect_set3(void);
long ft_sim_insert_dynamic_world_object(const long *record);
void ft_sim_update_weather_object(void);
void ft_sim_update_weather_system(void);
double ft_sim_evaluate_quantized_curve(double value);
void ft_sim_build_cyclic_animation_translation_deltas(void);
void ft_sim_update_animated_object(void);

#endif
