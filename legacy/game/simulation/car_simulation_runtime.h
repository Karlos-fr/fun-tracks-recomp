#ifndef FUNTRACKS_CAR_SIMULATION_RUNTIME_H
#define FUNTRACKS_CAR_SIMULATION_RUNTIME_H

#include "base_types.h"
#include "settings/game_settings.h"
#include "math/game_math.h"

#include "base_types.h"

#pragma pack(push, 4)
typedef struct FtCarMotionView {
    unsigned char field_000[0x68];
    double planar_position_68;
    double planar_position_70;
    double planar_velocity_78;
    double planar_velocity_80;
    unsigned char field_088[0x1D0 - 0x88];
} FtCarMotionView;

typedef struct FtCarStateView {
    unsigned char field_000[0x4848];
    long state_4848;
} FtCarStateView;
#pragma pack(pop)

#pragma pack(push, 4)
typedef struct FtPlanarResponseCar {
    unsigned char pad_000[24];
    double position_18;       /* 0x018 */
    unsigned char pad_020[8];
    double position_28;       /* 0x028 */
    double reference_30;      /* 0x030 */
    unsigned char pad_038[8];
    double reference_40;      /* 0x040 */
    unsigned char pad_048[112];
    double response_b8;       /* 0x0B8 */
    double response_c0;       /* 0x0C0 */
    double damping_c8;        /* 0x0C8 */
    double damping_d0;        /* 0x0D0 */
    double limit_d8;          /* 0x0D8 */
    double limit_e0;          /* 0x0E0 */
    unsigned char pad_0e8[16];
    double heading_f8;        /* 0x0F8 */
    unsigned char pad_100[0x484c - 0x100];
} FtPlanarResponseCar;

typedef struct FtPlanarResponseParticipant {
    int type_00;              /* 0x00 */
    unsigned char pad_004[0x4c - 4];
} FtPlanarResponseParticipant;
#pragma pack(pop)

#pragma pack(push, 4)
typedef struct FtCarPairView {
    unsigned char field_000[0x58];
    double field_058;
    double field_060;
    unsigned char field_068[0x78 - 0x68];
    double field_078;
    double field_080;
    unsigned char field_088[0x640 - 0x88];
    double average_640;
    double average_648;
    unsigned char field_650[0x484C - 0x650];
} FtCarPairView;
#pragma pack(pop)

extern unsigned long g_car_state_base;
extern unsigned long g_car_motion_base;

extern unsigned long g_race_participant_base;

extern unsigned char g_FtObservedAbsoluteData_00527F80[1600];
extern long g_FtWorldRenderWidthScaleByOffset552D80;

#pragma pack(push, 4)
typedef union FtDoubleLongPair {
    double value;
    struct {
        long low;
        long high;
    } dword;
} FtDoubleLongPair;

typedef struct FtRaceStateCarPartial {
    double pos_000;                 /* +0x000 */
    double pos_008;                 /* +0x008 */
    double pos_010;                 /* +0x010 */
    unsigned char pad_018[0x020 - 0x018];
    double field_020;               /* +0x020 */
    unsigned char pad_028[0x048 - 0x028];
    double field_048;               /* +0x048 */
    double field_050;               /* +0x050 */
    unsigned char pad_058[0x0F8 - 0x058];
    double angle_0f8;               /* +0x0F8 */
    unsigned char pad_100[0x108 - 0x100];
    double field_108;               /* +0x108 */
    double field_110;               /* +0x110 */
    double field_118;               /* +0x118 */
    double field_120;               /* +0x120 */
    double field_128;               /* +0x128 */
    double field_130;               /* +0x130 */
    unsigned char pad_138[0x148 - 0x138];
    double field_148;               /* +0x148 */
    long current_slot_150;          /* +0x150 */
    long current_slot_154;          /* +0x154 */
    long current_slot_158;          /* +0x158 */
    long current_slot_15c;          /* +0x15C */
    long previous_slot_160;         /* +0x160 */
    long previous_slot_164;         /* +0x164 */
    long previous_slot_168;         /* +0x168 */
    long previous_slot_16c;         /* +0x16C */
    long record_table_170[64];      /* +0x170 */
    long field_270;                 /* +0x270 */
    long field_274;                 /* +0x274 */
    long field_278;                 /* +0x278 */
    unsigned char pad_27c[0x2FC - 0x27C];
    double field_2fc;               /* +0x2FC */
    unsigned char pad_304[0x314 - 0x304];
    double field_314;               /* +0x314 */
    double field_31c;               /* +0x31C */
    double field_324;               /* +0x324 */
    unsigned char pad_32c[0x350 - 0x32C];
    long field_350;                 /* +0x350 */
    long field_354;                 /* +0x354 */
    long field_358;                 /* +0x358 */
    long field_35c;                 /* +0x35C */
    unsigned char pad_360[0x364 - 0x360];
    long field_364;                 /* +0x364 */
    long field_368;                 /* +0x368 */
    long field_36c;                 /* +0x36C */
    long field_370;                 /* +0x370 */
    long field_374;                 /* +0x374 */
    long field_378;                 /* +0x378 */
    unsigned char pad_37c[0x39C - 0x37C];
    long field_39c;                 /* +0x39C */
    long field_3a0;                 /* +0x3A0 */
    double field_3a4;               /* +0x3A4 */
    long field_3ac;                 /* +0x3AC */
    long field_3b0;                 /* +0x3B0 */
    FtDoubleLongPair field_3b4_history[4]; /* +0x3B4 */
    FtDoubleLongPair field_3d4;     /* +0x3D4 */
    unsigned char pad_3dc[0x528 - 0x3DC];
    long field_528;                 /* +0x528 */
    unsigned char pad_52c[0x554 - 0x52C];
    long field_554;                 /* +0x554 */
    long field_558;                 /* +0x558 */
    long field_55c;                 /* +0x55C */
    long field_560;                 /* +0x560 */
    unsigned char pad_564[0x57C - 0x564];
    long field_57c;                 /* +0x57C */
    unsigned char pad_580[0x584 - 0x580];
    double field_584;               /* +0x584 */
    long field_58c;                 /* +0x58C */
    long field_590;                 /* +0x590 */
    unsigned char pad_594[0x5C8 - 0x594];
    long field_5c8;                 /* +0x5C8 */
    double field_5cc;               /* +0x5CC */
    long field_5d4;                 /* +0x5D4 */
    long field_5d8;                 /* +0x5D8 */
    unsigned char pad_5dc[0x5FC - 0x5DC];
    long field_5fc;                 /* +0x5FC */
    long field_600;                 /* +0x600 */
    long field_604;                 /* +0x604 */
    long field_608;                 /* +0x608 */
    unsigned char pad_60c[0x4844 - 0x60C];
    long state_4844;                /* +0x4844 */
    long state_4848;                /* +0x4848 */
} FtRaceStateCarPartial;

typedef struct FtSpatialResult412F00Partial {
    long field_00;
    long field_04;
    long field_08;
    long field_0c;
    long field_10;
    long field_14;
    long field_18;
    long field_1c;
    long field_20;
    long field_24;
    long field_28;
    long field_2c;
    long field_30;
    long field_34;
    long field_38;
} FtSpatialResult412F00Partial;

typedef struct FtWorldCandidateEntryPartial {
    long field_00;
    long field_04;
    long field_08;
    long field_0c;
} FtWorldCandidateEntryPartial;

typedef struct FtRaceParticipantPartial {
    long field_00;
    long field_04;
} FtRaceParticipantPartial;

typedef struct FtCarMotionPartial {
    unsigned char pad_000[0x0C4];
    double field_0c4;
    double field_0cc;
} FtCarMotionPartial;

#pragma pack(pop)

#pragma pack(push,4)
typedef struct FtCarMeshAssetPartial { long vertex_count_00; long polygon_count_04; long data_08[1]; } FtCarMeshAssetPartial;
typedef struct FtCarMeshBufferPartial { long vertex_count_00; long polygon_count_04; long data_08[(0x1f40-8)/4]; } FtCarMeshBufferPartial;
typedef struct FtRaceParticipantMeshPartial { long mesh_asset_index_00; unsigned char unknown_004[0x4c-4]; } FtRaceParticipantMeshPartial;
typedef struct FtCarMeshPositionPartial { double position_00; unsigned char unknown_008[8]; double position_10; unsigned char unknown_018[0x484c-0x18]; } FtCarMeshPositionPartial;
#pragma pack(pop)
extern FtAddress32 g_sim_animated_object_transforms;
extern FtAddress32 g_sim_animated_object_count_pointer;
extern long g_app_selected_track_index;
extern long g_FtRaceModeByOffset55306C;
extern long g_FtRaceModeByOffset552F10;
extern long g_FtRaceParticipantProcessingCountByOffset553280;
extern double g_race_elapsed_seconds;
extern long g_FtRaceTimeSnapshotLowByOffset553090;
extern long g_FtRaceTimeSnapshotHighByOffset553094;
extern long g_app_observed_car_switch_delay;
extern FtDoubleLongPair g_sim_current_lap_record_time;

extern long g_car_sound_reference_variant;
extern long g_FtGameStateByOffset4949C0;

extern double g_car_motion_slot_weights[30];
extern unsigned char g_FtObservedInitializedBlock_00492348[88];
extern unsigned char g_FtObservedInitializedBlock_004929F8[232];
extern unsigned char g_FtObservedInitializedBlock_00499928[352];
extern unsigned char g_FtObservedAbsoluteData_004923A0[8];
extern long g_sim_vehicle_setup_lookup_table[11];
extern long g_sim_opponent_configuration_index;
extern long g_FtDynamicEffectCommand[25];
extern long g_FtObservedAbsoluteData_005A20D0;
extern long g_sim_active_car_count;


extern uint8_t g_FtObservedAbsoluteData_00525E68[44];

extern int abs(int value);
extern int sprintf(char *destination, const char *format, ...);
extern long ft_app_add_timed_message(
    const char *text,
    long lifetime,
    long display_parameter,
    long target_index);

extern FtSpatialResult412F00Partial *BuildCarCollisionSpatialObject412F00(
    long coordinate_a,
    long coordinate_b,
    long coordinate_c);
extern long ft_sim_insert_dynamic_world_object(const long *record);
extern long ft_sound_start_positional_sound(
    long lookup_key_00,
    long lookup_key_04,
    long lookup_key_08,
    long field_0c,
    long field_10,
    long field_14,
    long field_18,
    float position_x,
    float position_z);
extern int ft_scene_initialize_spatial_object(
    void *object,
    void *mesh,
    long field_08,
    unsigned short object_id,
    long field_10,
    long radius,
    long field_18);
extern long ft_diag_debug_log(const char *format, ...);
#include <stdlib.h>
extern FtAddress32 g_ghost_wheel_mesh_table_anchor[44];
extern unsigned char g_FtObservedAbsoluteData_005533B0[176];
extern unsigned char g_FtObservedAbsoluteData_00553300[176];
extern unsigned char g_FtObservedAbsoluteData_00563DAC[4];
extern unsigned char g_FtObservedAbsoluteData_005537D0[66560];
extern long g_FtActiveCarSurfaceEffectResourceAnchor[36];

/* Partial views used by impact effects and mesh rebuilding. */
#pragma pack(push, 4)
typedef struct FtCarRecSound {
    double x, y, z;
    unsigned char tail[0x4834];
} FtCarRecSound;
#pragma pack(pop)

extern unsigned long g_car_mesh_asset_table_anchor;
extern unsigned long g_car_world_object_base;
extern unsigned long g_car_mesh_buffer_anchor[22000];

/* Typed relocation alias of g_car_state_base, owned by world_asset_loading.c.
 * It has no separate storage definition. */

#include "audio/audio.h"
#include "world/world.h"
/* Partial views and existing storage owners; the original object boundary is unproved. */
#define FT_CAR_STATE_MOTION_CAR_STATE_BYTES ((unsigned char *)g_car_state_base)

#define FT_CAR_STATE_MOTION_OUTPUT(base, offset) (*(long *)((base) + output_offset + (offset)))

#define FT_CAR_STATE_MOTION_CAR (&((FtPlanarResponseCar *)g_car_state_base)[car_index])

#define FT_CAR_STATE_MOTION_PARTICIPANTS ((FtPlanarResponseParticipant *)g_race_participant_base)

#define FT_CAR_STATE_MOTION_MOTION_JOIN_(a, b) a##b

#define FT_CAR_STATE_MOTION_MOTION_JOIN(a, b) FT_CAR_STATE_MOTION_MOTION_JOIN_(a, b)

#define FT_CAR_STATE_MOTION_MOTION_ASSERT(expr, message) \
    typedef char FT_CAR_STATE_MOTION_MOTION_JOIN(ft_motion_check_, __LINE__)[(expr) ? 1 : -1]

#define FT_CAR_STATE_MOTION_D64(p,o) (*(double *)((p)+(o)))

#define FT_CAR_STATE_MOTION_RACE_CARS ((FtRaceStateCarPartial *)(void *)g_car_state_base)

#define FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(offset_) \
    ((FtRaceStateCarPartial *)(void *) \
        ((unsigned char *)(void *)g_car_state_base + (offset_)))

#define FT_CAR_STATE_MOTION_RACE_PARTICIPANT_AT_OFFSET(offset_) \
    ((FtRaceParticipantPartial *)(void *) \
        ((unsigned char *)(void *)g_race_participant_base + (offset_)))

#define FT_CAR_STATE_MOTION_CAR_MOTION_AT_OFFSET(offset_) \
    ((FtCarMotionPartial *)(void *) \
        ((unsigned char *)(void *)g_car_motion_base + (offset_)))

#define FT_CAR_STATE_MOTION_TABLE_DOUBLE(table_, index_) \
    (*(double *)(void *)((unsigned char *)(table_) + ((index_) * 8)))

/* Meilleur temps total du circuit index_ (première ligne du tableau). */
#define FT_CAR_STATE_MOTION_TRACK_COMPARISON_VALUE(index_) \
    (g_settings_race.track_records[(index_)].race.times_s[0])

#define FT_CAR_STATE_MOTION_WHEEL_MESH_COUNTS \
    ((long *)(void *)*(FtAddress32 *)(void *)g_FtObservedAbsoluteData_00563DAC)

#define FT_CAR_STATE_MOTION_PARTICIPANT_BASE g_race_participant_base

#define FT_CAR_STATE_MOTION_CAR_STATE_BASE g_car_state_base

#define FT_CAR_STATE_MOTION_MESH_ASSET_TABLE (&g_car_mesh_asset_table_anchor)

#define FT_CAR_STATE_MOTION_CAR_WORLD_OBJECT_BASE g_car_world_object_base

#define FT_CAR_STATE_MOTION_CAR_MESH_BUFFERS ((FtCarMeshBufferPartial *)g_car_mesh_buffer_anchor)

#define FT_CAR_STATE_MOTION_CAR_MESH_VERTEX_DATA ((long *)&g_car_mesh_buffer_anchor[2])

#define FT_CAR_STATE_MOTION_CAR_MESH_CHANGE_ERROR "Error while changing car mesh\n"

#define FT_CAR_STATE_MOTION_MESH_PARTICIPANTS ((FtRaceParticipantMeshPartial *)(uintptr_t)FT_CAR_STATE_MOTION_PARTICIPANT_BASE)

#define FT_CAR_STATE_MOTION_CAR_POSITIONS ((FtCarMeshPositionPartial *)(uintptr_t)FT_CAR_STATE_MOTION_CAR_STATE_BASE)

#define FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_L(ptr, off) (*(long *)(void *)((ptr) + (off)))

#define FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_W(ptr, off) (*(short *)(void *)((ptr) + (off)))

#define FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK g_FtObservedAbsoluteData_004C5AC8

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionCursor g_settings_race.cd_track

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtObservedGlobal_00494970 g_game_paused

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtSelectedMenuRepeat g_app_selected_menu_repeat

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuHorizontalIntent g_menu_horizontal_intent

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuVerticalIntent g_menu_vertical_intent

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuPreviousHorizontalIntent g_menu_previous_horizontal_intent

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuPreviousVerticalIntent g_menu_previous_vertical_intent

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionAvailable (*(long *)&g_cd_audio_state_storage)

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionLimitCurrent (*(long *)((unsigned char *)&g_cd_audio_state_storage + 0x124))

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtRaceViewSelection g_FtCdTrackSelectionByOffset527F6C

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7OutputFlag g_game_mode7_output_flag

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtActiveCarIndex g_app_active_race_participant_index

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuNeedsRefresh (*(long *)(void *)(g_FtObservedAbsoluteData_005285C4 + 4))

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7Selection (*(long *)(void *)(g_FtObservedAbsoluteData_0054F988 + 0))

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionCommittedValue g_FtSelectedCdTrackNumberByOffset552E54

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtRaceMode g_FtRaceModeByOffset552F10

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtRaceSubModeValue g_FtRaceParticipantCountByOffset552F28

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionProfileIndex g_app_selected_track_index

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtGameStateByOffset55306C g_FtRaceModeByOffset55306C

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtGameStateByOffset5530A8 g_FtRaceSetupStateByOffset5530A8

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuChoice g_FtPauseMenuSelectionByOffset563C04

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7CursorX (*(long *)(void *)(g_FtObservedAbsoluteData_00563C14 + 4))

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7Blocked g_app_simulation_threshold_reached

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7ConfirmEnabled g_game_mode7_confirm_enabled

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7FlagA g_FtRaceStateFlagByOffset563DA8

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7FlagB g_FtRaceStateFlagByOffset563DB4

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuVideoState g_ui_confirmation_prompt_mode

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtInputAxisWords ((short *)(void *)(g_FtObservedAbsoluteData_004BA9E8 + 16))

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtInputButtonBytes ((signed char *)(void *)(g_FtObservedAbsoluteData_004BA9E8 + 32))

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionTableByProfile ((const long *)(const void *)((g_FtObservedAbsoluteData_00497CE8 + 108) + 324))

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_RACE_PARTICIPANT_STRIDE 0x4c

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_CAR_STATE_STRIDE 0x484c

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_PARTICIPANT_BASE ((unsigned char *)(void *)g_race_participant_base)

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_ACTIVE_CAR (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_CAR_BASE + FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtActiveCarIndex * FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_CAR_STATE_STRIDE)

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_CAR_BASE ((unsigned char *)(void *)g_car_state_base)

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_L(base, offset) (*(long *)(void *)((unsigned char *)(void *)(base) + (offset)))

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_D(base, offset) (*(double *)(void *)((unsigned char *)(void *)(base) + (offset)))

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_X(player) (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtInputAxisWords[(player) * 34])

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_Y(player) (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtInputAxisWords[(player) * 34 + 1])

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_BUTTON_A(player) (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtInputButtonBytes[(player) * 68])

#define FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_BUTTON_B(player) (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtInputButtonBytes[(player) * 68 + 1])

#define FT_UPDATE_ACTIVE_CAR_CONTROL_INTENSITY_CONTROL_CAR ((unsigned char *)(void *)g_car_state_base + g_app_active_race_participant_index * 18508)

#define FT_UPDATE_ACTIVE_CAR_CONTROL_INTENSITY_CONTROL_MOTION ((unsigned char *)(void *)g_car_motion_base + g_app_active_race_participant_index * 464)

#define FT_UPDATE_ACTIVE_CAR_CONTROL_INTENSITY_CONTROL_LONG(base, off) (*(long *)(void *)((base) + (off)))

#define FT_UPDATE_ACTIVE_CAR_CONTROL_INTENSITY_CONTROL_DOUBLE(base, off) (*(double *)(void *)((base) + (off)))

#define FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_CAR ((unsigned char *)(void *)g_car_state_base + g_app_active_race_participant_index * 18508)

#define FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_MOTION ((unsigned char *)(void *)g_car_motion_base + g_app_active_race_participant_index * 464)

#define FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_PARTICIPANT ((unsigned char *)(void *)g_race_participant_base + g_app_active_race_participant_index * 76)

#define FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_LONG(base,off) (*(long *)(void *)((base)+(off)))

#define FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_DOUBLE(base,off) (*(double *)(void *)((base)+(off)))

#define FT_CHANGE_CAR_MESH_FOR_STATE_CAR_STRIDE_26B40 0x484c

#define FT_CHANGE_CAR_MESH_FOR_STATE_BODY_STRIDE_26B40 0x1d0

#define FT_CHANGE_CAR_MESH_FOR_STATE_PARTICIPANT_STRIDE_26B40 0x4c

#define FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 ((unsigned char *)g_car_state_base)

#define FT_CHANGE_CAR_MESH_FOR_STATE_L(ptr, off) (*(long *)(void *)((unsigned char *)(ptr) + (off)))

#define FT_CHANGE_CAR_MESH_FOR_STATE_D(ptr, off) (*(double *)(void *)((unsigned char *)(ptr) + (off)))

#define FT_CHANGE_CAR_MESH_FOR_STATE_DISTANCE_WORD_26B40(i) (((long *)(void *)&g_dynamic_world_object_distance_gate_value)[i])

#define FT_CHANGE_CAR_MESH_FOR_STATE_TIME_WORD_26B40(i) (((long *)(void *)&g_race_elapsed_seconds)[i])

#define FT_UPDATE_CAR_TRACK_COLLISION_STATE_CAR_STRIDE_27DC0 0x484c

#define FT_UPDATE_CAR_TRACK_COLLISION_STATE_CAR_BASE_27DC0 ((unsigned char *)g_car_state_base)

#define FT_UPDATE_CAR_TRACK_COLLISION_STATE_CONTEXT_27DC0 ((unsigned char *)g_world_renderer_state)

#define FT_UPDATE_CAR_TRACK_COLLISION_STATE_RECORD_TABLE_27DC0 ((unsigned char **)g_world_dword_pool1500)

#define FT_UPDATE_CAR_TRACK_COLLISION_STATE_L(ptr, off) (*(long *)(void *)((unsigned char *)(ptr) + (off)))

#define FT_UPDATE_CAR_TRACK_COLLISION_STATE_W(ptr, off) (*(short *)(void *)((unsigned char *)(ptr) + (off)))

#define FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0 ((long *)(g_FtObservedAbsoluteData_004C5488 + 0x10))

#define FT_UPDATE_CAR_TRACK_COLLISION_STATE_X_27DC0 ((long *)(g_FtObservedAbsoluteData_004C5488 + 0x50))

#define FT_UPDATE_CAR_TRACK_COLLISION_STATE_Y_27DC0 ((long *)(void *)g_FtObservedAbsoluteData_004C5500)

#define FT_UPDATE_CAR_TRACK_COLLISION_STATE_Z_27DC0 ((long *)(void *)g_FtObservedAbsoluteData_004C57A8)

#define FT_UPDATE_CAR_TRACK_COLLISION_STATE_CANDIDATES_27DC0 ((long *)(void *)g_FtObservedAbsoluteData_004C5528)
/* One 16-long candidate record field, indexed as the original does. */
#define FT_TRACK_CANDIDATE_FIELD(index, field) FT_UPDATE_CAR_TRACK_COLLISION_STATE_CANDIDATES_27DC0[(index) * 16 + (field)]

#define FT_UPDATE_CAR_MESH_STATE_CAR_STRIDE_35910 0x484c

#define FT_UPDATE_CAR_MESH_STATE_BODY_STRIDE_35910 0x1d0

#define FT_UPDATE_CAR_MESH_STATE_PARTICIPANT_STRIDE_35910 0x4c

#define FT_UPDATE_CAR_MESH_STATE_WORLD_OBJECT_STRIDE_35910 0x20

#define FT_UPDATE_CAR_MESH_STATE_TRACK_ENTRY_STRIDE_35910 0x14

#define FT_UPDATE_CAR_MESH_STATE_MESH_STATE_STRIDE_35910 0x18

#define FT_UPDATE_CAR_MESH_STATE_CAR_BASE_35910 ((unsigned char *)(uintptr_t)g_car_state_base)

#define FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910 \
    ((FtCarRestartState35910 *)(void *)(FT_UPDATE_CAR_MESH_STATE_CAR_BASE_35910 + g_app_active_race_participant_index * FT_UPDATE_CAR_MESH_STATE_CAR_STRIDE_35910))

#define FT_UPDATE_CAR_MESH_STATE_BODY_BASE_35910 ((unsigned char *)(uintptr_t)g_car_motion_base)

#define FT_UPDATE_CAR_MESH_STATE_ACTIVE_BODY_35910 \
    (FT_UPDATE_CAR_MESH_STATE_BODY_BASE_35910 + g_app_active_race_participant_index * FT_UPDATE_CAR_MESH_STATE_BODY_STRIDE_35910)

#define FT_UPDATE_CAR_MESH_STATE_PARTICIPANT_BASE_35910 ((unsigned char *)(uintptr_t)g_race_participant_base)

#define FT_UPDATE_CAR_MESH_STATE_TABLE_552F60_35910 ((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20)))

#define FT_UPDATE_CAR_MESH_STATE_TABLE_552E40_35910 ((unsigned char *)(uintptr_t)g_world_object_component_table)

#define FT_UPDATE_CAR_MESH_STATE_TRACK_RECORDS_35910 ((unsigned char *)(uintptr_t)g_sim_animated_object_count_pointer)

#define FT_UPDATE_CAR_MESH_STATE_LEVEL_MESH_35910 ((unsigned char *)(uintptr_t)g_level_mesh_data)

#define FT_UPDATE_CAR_MESH_STATE_POINT_TABLE_552E60_35910 ((FtAddress32 *)(void *)&g_ghost_wheel_mesh_table_anchor)

#define FT_UPDATE_CAR_MESH_STATE_CAR_EXTRA_35910 ((unsigned char *)(uintptr_t)g_car_auxiliary_state_base)

#define FT_UPDATE_CAR_MESH_STATE_MESH_ASSET_TABLE_35910 ((FtAddress32 *)(uintptr_t)&g_car_mesh_asset_table_anchor)

#define FT_UPDATE_CAR_MESH_STATE_WORLD_OBJECT_BASE_35910 ((unsigned char *)(uintptr_t)g_car_world_object_base)

#define FT_UPDATE_CAR_MESH_STATE_NEXT_STATE_TABLE_35910 ((long *)(uintptr_t)*(FtAddress32 *)(void *)(g_FtObservedAbsoluteData_00553780 + 4))

#define FT_UPDATE_CAR_MESH_STATE_L_35910(ptr, off) (*(long *)(void *)((unsigned char *)(ptr) + (off)))

#define FT_UPDATE_CAR_MESH_STATE_D_35910(ptr, off) (*(double *)(void *)((unsigned char *)(ptr) + (off)))

#define FT_UPDATE_CAR_PHYSICS_STATE_PHYSICS_CAR_STRIDE 18508

#define FT_UPDATE_CAR_PHYSICS_STATE_PHYSICS_AUXILIARY_STRIDE 200

#define FT_UPDATE_CAR_PHYSICS_STATE_PHYSICS_CARS ((FtPhysicsCarSourcePartial *)(uintptr_t)g_car_state_base)

#define FT_UPDATE_CAR_PHYSICS_STATE_PHYSICS_AUXILIARY_STATES ((FtPhysicsAuxiliaryStatePartial *)(uintptr_t)g_car_auxiliary_state_base)

#define FT_UPDATE_CAR_PHYSICS_STATE_DIRECTION_RECORD_BYTES ((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20)))

#define FT_UPDATE_CAR_PHYSICS_STATE_COMPONENT_RECORD_BYTES ((unsigned char *)(uintptr_t)g_world_object_component_table)

#define FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR (&FT_UPDATE_CAR_PHYSICS_STATE_PHYSICS_CARS[g_app_active_race_participant_index])

#define FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY (&FT_UPDATE_CAR_PHYSICS_STATE_PHYSICS_AUXILIARY_STATES[g_app_active_race_participant_index])

#define FT_UPDATE_CAR_PHYSICS_STATE_RECORD_LONG(ptr, off) (*(long *)(void *)((unsigned char *)(ptr) + (off)))

#define FT_UPDATE_CAR_PHYSICS_STATE_RECORD_DOUBLE(ptr, off) (*(double *)(void *)((unsigned char *)(ptr) + (off)))

#define FT_ACTIVE_CAR_AUXILIARY_POSITION_ACTIVE_CAR_INDEX g_app_active_race_participant_index

#define FT_ACTIVE_CAR_AUXILIARY_POSITION_DISTANCE_GATE_VALUE g_dynamic_world_object_distance_gate_value

#define FT_ACTIVE_CAR_AUXILIARY_POSITION_CAR_AUXILIARY_STATES \
    ((FtCarAuxiliaryStatePartial *)(uintptr_t)g_car_auxiliary_state_base)

#define FT_ACTIVE_CAR_AUXILIARY_POSITION_CAR_POSITION_SOURCES \
    ((FtActiveCarPositionSourcePartial *)(uintptr_t)g_car_state_base)

#define FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(base,off) (*(long *)(void *)((unsigned char *)(base)+(off)))

#define FT_UPDATE_CAR_AND_WHEEL_OBJECTS_DOUBLE(base,off) (*(double *)(void *)((unsigned char *)(base)+(off)))

/* Add the byte offset to the stored address before casting: MSVC 4.2 then
 * reloads the car base in EAX as in the original, without an extra EBX base. */
#define FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR ((FtCarWheelSourcePartial *)(g_car_state_base + car_offset))

#define FT_UPDATE_CAR_AND_WHEEL_OBJECTS_BODY ((unsigned char *)(uintptr_t)g_car_world_object_base + object_offset)

#define FT_UPDATE_CAR_AND_WHEEL_OBJECTS_WHEEL ((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x7c)) + wheel_offset)

#define FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SECONDARY ((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x30)) + object_offset)

#define FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SHADOW ((unsigned char *)(uintptr_t)g_FtCarObjectTransformRecordBaseByOffset552F20 + object_offset)

#define FT_UPDATE_CAR_AND_WHEEL_OBJECTS_NAME ((unsigned char *)(uintptr_t)*(FtAddress32 *)(void *)(g_FtObservedAbsoluteData_00553780+8) + object_offset)

#define FT_UPDATE_CAR_AND_WHEEL_OBJECTS_PARTICIPANT ((unsigned char *)(uintptr_t)g_race_participant_base + participant_offset)

#define FT_UPDATE_CAR_AND_WHEEL_OBJECTS_POINT_COUNTS ((long *)(uintptr_t)*(FtAddress32 *)(void *)g_FtObservedAbsoluteData_00563DAC)

#define FT_UPDATE_CAR_AND_WHEEL_OBJECTS_POINT_TABLE ((FtAddress32 *)&g_ghost_wheel_mesh_table_anchor)

#define FT_UPDATE_CAR_AND_WHEEL_OBJECTS_TRANSLATION_X ((long *)(void *)g_FtObservedAbsoluteData_005533B0)

#define FT_UPDATE_CAR_AND_WHEEL_OBJECTS_TRANSLATION_Z ((long *)(void *)g_FtObservedAbsoluteData_00553300)

#define FT_UPDATE_CAR_AND_WHEEL_OBJECTS_MOVE_DISABLED g_keyboard_cheat_toggle_flags[4]

#define FT_CAR_HEADING_ALIGNMENT_TRACK_DIRECTION_RECORDS \
    ((FtTrackDirectionRecordPartial *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20)))

#define FT_CAR_HEADING_ALIGNMENT_CAR_HEADING_RECORDS \
    ((FtCarHeadingAlignmentPartial *)(uintptr_t)g_car_state_base)

#define FT_ACTIVE_CAR_SIMULATION_CURRENT_COMMANDS \
    (*(FtActiveCarCurrentCommandPair *)(void *)g_FtObservedAbsoluteData_00563D58)

#define FT_ACTIVE_CAR_SIMULATION_SAVED_COMMANDS \
    ((FtActiveCarSavedCommandSet *)(void *)g_FtObservedAbsoluteData_005531D0)

#define FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS \
    ((FtActiveCarSimulationStatePartial *)(uintptr_t)g_car_state_base)

#define FT_ACTIVE_CAR_SIMULATION_ACTIVE_PARTICIPANTS \
    ((FtActiveParticipantSimulationPartial *)(uintptr_t)g_race_participant_base)

#define FT_ACTIVE_CAR_SIMULATION_ACTIVE_MOTION \
    ((FtActiveCarMotionPartial *)(uintptr_t)g_car_motion_base)

#define FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_CAR_BASE ((unsigned char *)(void *)g_car_state_base)

#define FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_PARTICIPANT_BASE ((unsigned char *)(void *)g_race_participant_base)

#define FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_MOTION_BASE ((unsigned char *)(void *)g_car_motion_base)

#define FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_ACTIVE_CAR (FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_CAR_BASE + g_app_active_race_participant_index * 18508)

#define FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_ACTIVE_PARTICIPANT (FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_PARTICIPANT_BASE + g_app_active_race_participant_index * 76)

#define FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_ACTIVE_MOTION (FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_MOTION_BASE + g_app_active_race_participant_index * 464)

#define FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(base, off) (*(long *)(void *)((unsigned char *)(void *)(base) + (off)))

#define FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(base, off) (*(double *)(void *)((unsigned char *)(void *)(base) + (off)))

#define FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_DYNAMICS_FLAG (g_FtObservedAbsoluteData_004949A0)

#define FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_CONFIG_DIVISOR (*(double *)(void *)(g_FtObservedAbsoluteData_00492978 + 96 + g_sim_opponent_configuration_index * 8))

#define FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_FIRST_RATIO_DIVISOR(index) (*(const long *)(const void *)(g_FtObservedInitializedBlock_004924F8 + 112 + (index) * 32))

#define FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_SECOND_RATIO_DIVISOR(index) (*(long *)(void *)(g_FtObservedAbsoluteData_00492978 + 16 + (index) * 32))

#define FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_ACTIVE_CAR_INDEX g_app_active_race_participant_index

#define FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_CARS ((FtSoundParticleCarPartial *)(uintptr_t)g_car_state_base)

#define FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_PARTICIPANT_WORDS ((int32_t *)(uintptr_t)g_race_participant_base)

#define FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_EFFECT_COMMAND ((FtSoundParticleCommandPartial *)&g_FtDynamicEffectCommand[0])

#define FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_EFFECT_TYPE_WORD g_FtDynamicEffectCommand[0]

#define FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_EFFECT_RESOURCE \
    ((FtAddress32)(uintptr_t)&g_app_active_car_particle_resource_grid[0])

#define FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_CAR ((unsigned char *)(void *)g_car_state_base + g_app_active_race_participant_index * 18508)

#define FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_PARTICIPANT ((unsigned char *)(void *)g_race_participant_base + g_app_active_race_participant_index * 76)

#define FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_LONG(base,off) (*(long *)(void *)((base)+(off)))

#define FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(base,off) (*(double *)(void *)((base)+(off)))

#define FT_ACTIVE_CAR_DYNAMIC_EFFECTS_CAR_MOTION_BASE ((FtDynamicEffectCarMotionPartial *)(uintptr_t)g_car_motion_base)

#define FT_ACTIVE_CAR_DYNAMIC_EFFECTS_CAR_STATE_BASE ((FtDynamicEffectCarStatePartial *)(uintptr_t)g_car_state_base)

#define FT_ACTIVE_CAR_DYNAMIC_EFFECTS_EFFECT_COMMAND ((FtDynamicEffectCommandPartial *)(void *)&g_FtDynamicEffectCommand[0])

#define FT_ACTIVE_CAR_DYNAMIC_EFFECTS_EFFECT_RESOURCE ((FtAddress32)(uintptr_t)&g_app_flying_parts_smoke_frames[0])

#define FT_ACTIVE_CAR_DRIVE_RESPONSE_DRIVE_THRESHOLDS g_app_drive_response_thresholds

#define FT_ACTIVE_CAR_DRIVE_RESPONSE_DRIVE_MODE_ONE_THRESHOLD g_app_drive_response_mode_one_threshold

#define FT_ACTIVE_CAR_DRIVE_RESPONSE_DRIVE_DIVISORS g_app_drive_response_divisors

#define FT_ACTIVE_CAR_DRIVE_RESPONSE_DRIVE_MODE_ONE_DIVISOR g_app_drive_response_mode_one_divisor

#define FT_ACTIVE_CAR_DRIVE_RESPONSE_DRIVE_STEP_COUNTS g_app_drive_response_step_counts

#define FT_ACTIVE_CAR_DRIVE_RESPONSE_ACTIVE_PARTICIPANT_INDEX g_app_active_race_participant_index

#define FT_ACTIVE_CAR_DRIVE_RESPONSE_DRIVE_CARS ((FtDriveResponseCarPartial *)(unsigned long)g_car_state_base)

#define FT_ACTIVE_CAR_DRIVE_RESPONSE_DRIVE_MOTIONS \
    ((FtDriveResponseMotionPartial *)(unsigned long)g_car_motion_base)

#define FT_ACTIVE_CAR_DRIVE_RESPONSE_DRIVE_PARTICIPANTS \
    ((FtDriveResponseParticipantPartial *)(unsigned long)g_race_participant_base)

#define FT_CAR_DIRECTION_STATE_DIRECTION_TABLE_A (((int16_t *)(g_FtOpaqueZeroFillRegion_0054F9F0 + 0x190)))

#define FT_CAR_DIRECTION_STATE_DIRECTION_TABLE_B (((int16_t *)(g_FtOpaqueZeroFillRegion_0054F9F0 + 0x320)))

#define FT_CAR_DIRECTION_STATE_CAR_MOTION_BASE g_car_motion_base

#define FT_CAR_DIRECTION_STATE_CAR_STATE_BASE g_car_state_base

#define FT_CAR_DIRECTION_STATE_PARTICIPANT_BASE g_race_participant_base

#define FT_CAR_DIRECTION_STATE_DIRECTION_MOTION ((FtCarDirectionMotionPartial *)(uintptr_t)FT_CAR_DIRECTION_STATE_CAR_MOTION_BASE)

#define FT_CAR_DIRECTION_STATE_DIRECTION_STATE ((FtCarDirectionStatePartial *)(uintptr_t)FT_CAR_DIRECTION_STATE_CAR_STATE_BASE)

#define FT_CAR_DIRECTION_STATE_DIRECTION_PARTICIPANT ((FtRaceParticipantDirectionPartial *)(uintptr_t)FT_CAR_DIRECTION_STATE_PARTICIPANT_BASE)

#define FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_ROUTE_VALUES g_car_sound_route_values

#define FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_TRACK_REFERENCES g_car_sound_track_references

#define FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_REFERENCE_VARIANT g_car_sound_reference_variant

#define FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_ACTIVE_INDEX g_app_active_race_participant_index

#define FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_OBSERVED_INDEX g_app_observed_car_index

#define FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_SELECTED_TRACK g_app_selected_track_index

#define FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_RACE_MODE g_FtRaceModeByOffset55306C

#define FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_DISTANCE_STATE g_dynamic_world_object_distance_gate_value

#define FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_TRACK_FLAG (*(const long *)(const void *)(g_track_region_name + 0x18))

#define FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_CARS ((FtCarSoundStatePartial *)(g_car_state_base))

#define FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_CARS ((unsigned char *)(void *)g_car_state_base)

#define FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_ACTIVE (FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_CARS + g_app_active_race_participant_index * 18508)

#define FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_LONG(base,off) (*(long *)(void *)((base)+(off)))

#define FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_DOUBLE(base,off) (*(double *)(void *)((base)+(off)))

#define FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_BYTE(base,off) (*(signed char *)(void *)((base)+(off)))

#define FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_GHOST ((unsigned char *)(void *)g_ghost_object_transforms)

#define FT_UPDATE_CAR_LOOPING_SOUND_VOICES_LOOP_REFERENCE(off) (*(float *)(void *)((unsigned char *)g_car_sound_track_references+(off)))

#define FT_GHOST_CAR_PLAYBACK_GHOST_OBJECTS ((FtAnimatedObjectTransform *)(g_ghost_object_transforms))

#define FT_GHOST_CAR_PLAYBACK_GHOST_WHEEL_MESH_TABLE ((FtAddress32 *)&g_ghost_wheel_mesh_table_anchor)

#define FT_GHOST_CAR_PLAYBACK_GHOST_WHEEL_SHADE ((long *)(g_FtOpaqueZeroFillRegion_00525E98 + 0x20))

#define FT_GHOST_CAR_PLAYBACK_GHOST_BODY_SHADE (g_ghost_body_mesh_vertex_count + 6)

#define FT_GHOST_CAR_PLAYBACK_GHOST_BODY_ERROR "FEL VID LI_MOVEOBJECT HANDLE GHOST\n"

#define FT_GHOST_CAR_PLAYBACK_GHOST_WHEEL_ERROR "FEL VID LI_MOVEOBJECT HANDLE GHOST WHEEL\n"

#define FT_GHOST_CAR_PLAYBACK_PLAYBACK_CAR_INDEX g_ghost_playback_car_index

#define FT_GHOST_CAR_PLAYBACK_BODY_VERTEX_COUNT (g_ghost_body_mesh_vertex_count[0])

#define FT_GHOST_CAR_PLAYBACK_BODY_POLYGON_COUNT (g_ghost_body_mesh_vertex_count[1])

#define FT_GHOST_CAR_PLAYBACK_GHOST_TIME g_ghost_frame_time

#define FT_GHOST_CAR_PLAYBACK_GHOST_FRAME_CURSOR (*(long *)(g_track_region_name + 0x14))

#define FT_GHOST_CAR_PLAYBACK_SIMULATION_THRESHOLD_REACHED \
    (g_app_simulation_threshold_reached)

#define FT_GHOST_CAR_PLAYBACK_GHOST_FRAMES ((FtGhostCarFrame *)(unsigned long)g_ghost_frame_buffer)

typedef struct FtMeshSurfaceRecord26B40 {
    long words[16];
} FtMeshSurfaceRecord26B40;
#pragma pack(push, 4)

// SIZE 0x484C
typedef struct FtSurfaceLookupCar {
    long position_x;                 /* 0x00 */
    long position_x_high;            /* 0x04 */
    double position_y;               /* 0x08 */
    long position_z;                 /* 0x10 */
    long position_z_high;            /* 0x14 */
    unsigned char pad_18[604];
    long field_274;                  /* 0x274 */
    unsigned char pad_278[17876];
} FtSurfaceLookupCar;

// SIZE 0xC8
typedef struct FtSurfaceLookupCarAuxiliary {
    unsigned char pad_00[88];
    long field_58;                   /* 0x58 */
    long field_5c;                   /* 0x5c */
    double field_60;                 /* 0x60 */
    unsigned char pad_68[96];
} FtSurfaceLookupCarAuxiliary;

// SIZE 0xA8
typedef struct FtSurfaceLookupRenderer {
    long position_x;                 /* 0x00 */
    long position_x_high;            /* 0x04 */
    double raised_position_y;        /* 0x08 */
    long position_z;                 /* 0x10 */
    long position_z_high;            /* 0x14 */
    long field_18;                   /* 0x18 */
    float field_1c;                  /* 0x1c */
    long field_20;                   /* 0x20 */
    long field_24;                   /* 0x24 */
    long field_28;                   /* 0x28 */
    long field_2c;                   /* 0x2c */
    unsigned char pad_30[8];
    long field_38;                   /* 0x38 */
    unsigned char pad_3c[36];
    long nearby_count;               /* 0x60 */
    unsigned char pad_64[24];
    long field_7c;                   /* 0x7c */
    long field_80;                   /* 0x80 */
    long field_84;                   /* 0x84 */
    long field_88;                   /* 0x88 */
    unsigned char pad_8c[28];
} FtSurfaceLookupRenderer;

typedef struct FtSurfaceLookupObject {
    long field_00;                   /* 0x00 */
    FtAddress32 mesh;                /* 0x04 */
    unsigned char pad_08[4];
    long position_x;                 /* 0x0c */
    long position_z;                 /* 0x10 */
    long position_y;                 /* 0x14 */
    unsigned char pad_18[6];
    short kind;                      /* 0x1e */
    short field_20;                  /* 0x20 */
} FtSurfaceLookupObject;

typedef struct FtSurfaceLookupFace {
    long field_00;                   /* 0x00 */
    long vertex_1;                   /* 0x04 */
    long vertex_2;                   /* 0x08 */
    long vertex_3;                   /* 0x0c */
    unsigned char pad_10[28];
} FtSurfaceLookupFace;

typedef struct FtSurfaceLookupVertex {
    long x;                          /* 0x00 */
    long z;                          /* 0x04 */
    long y;                          /* 0x08 */
} FtSurfaceLookupVertex;

typedef struct FtSurfaceLookupMesh {
    long vertex_count;               /* 0x00 */
    long face_count;                 /* 0x04 */
    FtSurfaceLookupVertex vertices[1]; /* 0x08 */
} FtSurfaceLookupMesh;

#pragma pack(pop)
#pragma pack(push,4)
/* Partial car view: only fields read or written by 00435910 are named. */
typedef struct FtCarRestartState35910 {
    double x;
    double y;
    double z;
    double field_018;
    double field_020;
    double field_028;
    double field_030;
    double field_038;
    double field_040;
    double field_048;
    double field_050;
    double field_058;
    double field_060;
    double field_068;
    double field_070;
    double field_078;
    double field_080;
    double field_088;
    double field_090;
    double field_098;
    double field_0a0;
    unsigned char unknown_0a8[0x8];
    double field_0b0;
    double field_0b8;
    double field_0c0;
    unsigned char unknown_0c8[0x30];
    double heading;
    double field_100;
    double field_108;
    double field_110;
    double speed_118;
    double field_120;
    double field_128;
    unsigned char unknown_130[0x20];
    long field_150;
    long field_154;
    long field_158;
    long field_15c;
    unsigned char unknown_160[0x10];
    long collision_words[64];
    long field_270;
    long field_274;
    long field_278;
    long field_27c;
    unsigned char unknown_280[0x8];
    double field_288;
    unsigned char unknown_290[0x8];
    long field_298;
    long field_29c;
    unsigned char unknown_2a0[0x58];
    long field_2f8;
    unsigned char unknown_2fc[0x40];
    long field_33c;
    unsigned char unknown_340[0x4];
    long field_344;
    long field_348;
    long field_34c;
    long field_350;
    unsigned char unknown_354[0x10];
    long mesh_state_364;
    long mesh_state_copy_368;
    unsigned char unknown_36c[0x1ec];
    long field_558;
    long field_55c;
    long field_560;
    unsigned char unknown_564[0x20];
    double field_584;
    double field_58c;
    unsigned char unknown_594[0x18];
    long field_5ac;
    long field_5b0;
    unsigned char unknown_5b4[18508-0x5b4];
} FtCarRestartState35910;
#pragma pack(pop)
#pragma pack(push, 4)
typedef struct FtPhysicsCarSourcePartial {
    double field_00; /* +0x00 */
    double field_08; /* +0x08 */
    double field_10; /* +0x10 */
    unsigned char pad_018[224];
    double field_f8; /* +0xF8 */
    unsigned char pad_100[16];
    double field_110; /* +0x110 */
    double field_118; /* +0x118 */
    unsigned char pad_120[336];
    long field_270; /* +0x270 */
    unsigned char pad_274[224];
    long field_354; /* +0x354 */
    long field_358; /* +0x358 */
    long field_35c; /* +0x35C */
    unsigned char pad_360[4];
    long field_364; /* +0x364 */
    unsigned char pad_368[4];
    long field_36c; /* +0x36C */
    unsigned char pad_370[440];
    long field_528; /* +0x528 */
    unsigned char pad_52c[40];
    long field_554; /* +0x554 */
    unsigned char pad_558[172];
    long field_604; /* +0x604 */
    unsigned char pad_608[16964];
} FtPhysicsCarSourcePartial;

typedef struct FtPhysicsAuxiliaryStatePartial {
    double field_00; /* +0x00 */
    double field_08; /* +0x08 */
    unsigned char pad_010[24];
    double field_28; /* +0x28 */
    double field_30; /* +0x30 */
    unsigned char pad_038[16];
    double field_48; /* +0x48 */
    long field_50; /* +0x50 */
    long field_54; /* +0x54 */
    unsigned char pad_058[16];
    double field_68; /* +0x68 */
    double field_70; /* +0x70 */
    double field_78; /* +0x78 */
    double field_80; /* +0x80 */
    double field_88; /* +0x88 */
    double field_90; /* +0x90 */
    double field_98; /* +0x98 */
    double field_a0; /* +0xA0 */
    double field_a8; /* +0xA8 */
    double field_b0; /* +0xB0 */
    double field_b8; /* +0xB8 */
    double field_c0; /* +0xC0 */
} FtPhysicsAuxiliaryStatePartial;
#pragma pack(pop)
#pragma pack(push, 4)
typedef struct FtCarAuxiliaryStatePartial {
    uint8_t unknown_000[0x08];
    double heading_08;
    uint8_t unknown_010[0x54 - 0x10];
    int32_t projection_distance_54;
    uint8_t unknown_058[0x78 - 0x58];
    double projected_position_78;
    uint8_t unknown_080[0x88 - 0x80];
    double projected_position_88;
    uint8_t unknown_090[0xA8 - 0x90];
    double copied_heading_a8;
    uint8_t unknown_0b0[0xC8 - 0xB0];
} FtCarAuxiliaryStatePartial;

typedef struct FtActiveCarPositionSourcePartial {
    double position_00;
    double position_08;
    double position_10;
    uint8_t unknown_018[0xF8 - 0x18];
    double heading_f8;
    uint8_t unknown_100[0x484C - 0x100];
} FtActiveCarPositionSourcePartial;
#pragma pack(pop)
#pragma pack(push, 4)
typedef struct FtCarWheelSourcePartial {
    double field_00; /* +0x0 */
    double field_08; /* +0x8 */
    double field_10; /* +0x10 */
    unsigned char pad_018[152];
    double field_b0; /* +0xB0 */
    unsigned char pad_0b8[64];
    double field_f8; /* +0xF8 */
    unsigned char pad_100[8];
    double field_108; /* +0x108 */
    double field_110; /* +0x110 */
    unsigned char pad_118[8];
    double field_120; /* +0x120 */
    unsigned char pad_128[468];
    double field_2fc; /* +0x2FC */
    double field_304; /* +0x304 */
    double field_30c; /* +0x30C */
    double field_314; /* +0x314 */
    double field_31c; /* +0x31C */
    double field_324; /* +0x324 */
    double field_32c; /* +0x32C */
    double field_334; /* +0x334 */
    unsigned char pad_33c[540];
    long field_558; /* +0x558 */
    unsigned char pad_55c[40];
    double field_584; /* +0x584 */
    double field_58c; /* +0x58C */
    unsigned char pad_594[17080];
} FtCarWheelSourcePartial;
#pragma pack(pop)
#pragma pack(push, 4)
typedef struct FtTrackDirectionRecordPartial {
    uint32_t unknown_00;
    double forward_heading_04;
    uint32_t unknown_0c;
    double reverse_heading_10;
} FtTrackDirectionRecordPartial;

typedef struct FtCarHeadingAlignmentPartial {
    uint8_t unknown_000[0xF8];
    double heading_f8;
    uint8_t unknown_100[0x364 - 0x100];
    int32_t direction_record_364;
    uint8_t unknown_368[0x580 - 0x368];
    int32_t alignment_counter_580;
    uint8_t unknown_584[0x484C - 0x584];
} FtCarHeadingAlignmentPartial;

#pragma pack(pop)
#pragma pack(push, 4)
typedef struct FtActiveCarSimulationStatePartial {
    unsigned char unknown_0000[0x48];
    double position_x_0048;          /* +0x48 */
    double position_z_0050;          /* +0x50 */
    unsigned char unknown_0058[0x90 - 0x58];
    double angle_metric_0090;        /* +0x90 */
    unsigned char unknown_0098[0x27C - 0x98];
    long field_027c;                /* +0x27C */
    unsigned char unknown_0280[0x528 - 0x280];
    long field_0528;                /* +0x528 */
    unsigned char unknown_052c[0x534 - 0x52C];
    double field_0534;              /* +0x534 */
    long mode_053c;                 /* +0x53C */
    unsigned char unknown_0540[0x544 - 0x540];
    long sound_handle_0544;         /* +0x544 */
    long countdown_0548;            /* +0x548 */
    unsigned char unknown_054c[0x484C - 0x54C];
} FtActiveCarSimulationStatePartial;

typedef struct FtActiveParticipantSimulationPartial {
    long state_00;                  /* +0x00 */
    long suppress_sound_04;         /* +0x04 */
    long field_08;                  /* +0x08 */
    long control_gate_0c;           /* +0x0C */
    unsigned char unknown_10[0x4C - 0x10];
} FtActiveParticipantSimulationPartial;

typedef struct FtActiveCarMotionPartial {
    unsigned char unknown_0000[0x98];
    double field_0098;              /* +0x98 */
    unsigned char unknown_00a0[0x1D0 - 0xA0];
} FtActiveCarMotionPartial;

typedef struct FtActiveCarSavedCommandSet {
    long command_a_00;
    long command_b_04;
    long command_c_08;
    long command_d_0c;
} FtActiveCarSavedCommandSet;

typedef struct FtActiveCarCurrentCommandPair {
    long command_a_00;
    long command_b_04;
} FtActiveCarCurrentCommandPair;
#pragma pack(pop)
#pragma pack(push, 4)
typedef struct FtSoundParticleCarPartial {
    double position_x_000;
    double position_y_008;
    double position_z_010;
    uint8_t unknown_018[0x48 - 0x18];
    double sound_position_x_048;
    double sound_position_z_050;
    uint8_t unknown_058[0xF8 - 0x58];
    double particle_axis_0f8;
    uint8_t unknown_100[0x108 - 0x100];
    double particle_axis_108;
    double particle_axis_110;
    uint8_t unknown_118[0x5B8 - 0x118];
    int32_t particle_height_5b8;
    uint8_t unknown_5bc[0x5C4 - 0x5BC];
    int32_t sound_handle_5c4;
    uint8_t unknown_5c8[0x484C - 0x5C8];
} FtSoundParticleCarPartial;

typedef struct FtSoundParticleCommandPartial {
    int32_t type_00;
    int32_t position_x_04;
    int32_t position_y_08;
    int32_t position_z_0c;
    int32_t velocity_x_10;
    int32_t velocity_y_14;
    int32_t velocity_z_18;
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
} FtSoundParticleCommandPartial;
#pragma pack(pop)
#pragma pack(push, 4)
typedef struct FtDynamicEffectCarMotionPartial {
    unsigned char pad_000[0x098];
    double field_098;
    unsigned char pad_0a0[0x1D0 - 0x0A0];
} FtDynamicEffectCarMotionPartial;

typedef struct FtDynamicEffectCarStatePartial {
    double field_000;
    double field_008;
    double field_010;
    double field_018;
    unsigned char pad_020[0x028 - 0x020];
    double field_028;
    unsigned char pad_030[0x0F8 - 0x030];
    double field_0f8;
    unsigned char pad_100[0x108 - 0x100];
    double field_108;
    double field_110;
    unsigned char pad_118[0x5A8 - 0x118];
    long state_5a8;
    unsigned char pad_5ac[0x484C - 0x5AC];
} FtDynamicEffectCarStatePartial;

typedef struct FtDynamicEffectCommandPartial {
    long type_00;
    long position_x_04;
    long position_y_08;
    long position_z_0c;
    long velocity_x_10;
    long velocity_y_14;
    long velocity_z_18;
    long field_1c;
    long field_20;
    long field_24;
    long field_28;
    long field_2c;
    long field_30;
    long field_34;
    FtAddress32 resource_38;
    long field_3c;
    long field_40;
    long field_44;
    long field_48;
    long field_4c;
    long field_50;
    long field_54;
    long field_58;
    long field_5c;
    long field_60;
} FtDynamicEffectCommandPartial;
#pragma pack(pop)
#pragma pack(push,4)
typedef struct FtCarPartial {
    double position_x_000;
    double position_y_008;
    double position_z_010;
    double velocity_x_018;
    uint8_t unknown_020[0x28-0x20];
    double velocity_z_028;
    uint8_t unknown_030[0xF8-0x30];
    double axis_f8;
    uint8_t unknown_100[0x108-0x100];
    double axis_108;
    double axis_110;
    uint8_t unknown_118[0x5B8-0x118];
    int32_t particle_height_5b8;
    uint8_t unknown_5bc[0x484C-0x5BC];
} FtCarPartial;

typedef struct FtCarParticleCommandPartial {
    int32_t type_00;
    int32_t position_x_04;
    int32_t position_y_08;
    int32_t position_z_0c;
    int32_t velocity_x_10;
    int32_t velocity_y_14;
    int32_t velocity_z_18;
    int32_t field_1c;
    int32_t field_20;
    int32_t field_24;
    int32_t field_28;
    int32_t field_2c;
    int32_t field_30;
    int32_t field_34;
    uint32_t resource_38;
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
} FtCarParticleCommandPartial;
#pragma pack(pop)
enum {
    FT_ACTIVE_CAR_DRIVE_RESPONSE_CAR_STATE_STRIDE = 0x484C,
    FT_ACTIVE_CAR_DRIVE_RESPONSE_CAR_MOTION_STRIDE = 0x1D0,
    FT_ACTIVE_CAR_DRIVE_RESPONSE_RACE_PARTICIPANT_STRIDE = 0x4C
};
#pragma pack(push, 4)
typedef struct FtDriveResponseCarPartial {
    unsigned char unknown_000[0xA8];
    double drive_source_0a8;
    double filtered_input_0b0;
    unsigned char unknown_0b8[0x118 - 0xB8];
    double response_state_118;
    unsigned char unknown_120[0x148 - 0x120];
    double response_scale_148;
    unsigned char unknown_150[FT_ACTIVE_CAR_DRIVE_RESPONSE_CAR_STATE_STRIDE - 0x150];
} FtDriveResponseCarPartial;

typedef struct FtDriveResponseMotionPartial {
    unsigned char unknown_000[0xAC];
    double response_0ac;
    unsigned char unknown_0b4[FT_ACTIVE_CAR_DRIVE_RESPONSE_CAR_MOTION_STRIDE - 0xB4];
} FtDriveResponseMotionPartial;

typedef struct FtDriveResponseParticipantPartial {
    long vehicle_parameter_index_00;
    long control_mode_04;
    long response_state_08;
    unsigned char unknown_00c[FT_ACTIVE_CAR_DRIVE_RESPONSE_RACE_PARTICIPANT_STRIDE - 0x0C];
} FtDriveResponseParticipantPartial;
#pragma pack(pop)
#pragma pack(push, 4)
struct FtDriveLocals {
    double control;
    double divisor;
    double ratio;
};
#pragma pack(pop)
#pragma pack(push, 4)
typedef struct FtCarDirectionMotionPartial {
    uint8_t unknown_000[0x98];
    double direction_speed_98;
    uint8_t unknown_0a0[0x1d0 - 0xa0];
} FtCarDirectionMotionPartial;

typedef struct FtCarDirectionStatePartial {
    uint8_t unknown_000[0x48];
    double sound_position_48;
    double sound_position_50;
    uint8_t unknown_058[0x90 - 0x58];
    double direction_angle_90;
    uint8_t unknown_098[0x27c - 0x98];
    int32_t direction_state_27c;
    uint8_t unknown_280[0x484c - 0x280];
} FtCarDirectionStatePartial;

typedef struct FtRaceParticipantDirectionPartial {
    int32_t participant_id_00;
    int32_t participant_type_04;
    uint8_t unknown_008[0x10 - 0x08];
    int32_t direction_change_counter_10;
    int32_t direction_change_threshold_14;
    uint8_t unknown_018[0x4c - 0x18];
} FtRaceParticipantDirectionPartial;
#pragma pack(pop)
enum {
    FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_CAR_STRIDE = 0x484C,
    FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_HANDLE_COUNT = 2,
    FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_ROUTE_COUNT = 10,
    FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_REFERENCE_COUNT = 21
};
#pragma pack(push, 4)
typedef struct FtCarSoundStatePartial {
    double position_00;
    unsigned char unknown_008[0x10 - 0x08];
    double position_10;
    unsigned char unknown_018[0x118 - 0x18];
    double response_118;
    unsigned char unknown_120[0x158 - 0x120];
    long route_selector_158;
    unsigned char unknown_15c[0x270 - 0x15c];
    long state_flag_270;
    unsigned char unknown_274[0x354 - 0x274];
    long state_flag_354;
    long state_flag_358;
    long state_flag_35c;
    unsigned char unknown_360[0x528 - 0x360];
    long state_flag_528;
    unsigned char unknown_52c[0x604 - 0x52c];
    long state_flag_604;
    unsigned char unknown_608[0x978 - 0x608];
    long sound_handles_978[FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_HANDLE_COUNT];
    unsigned char unknown_980[FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_CAR_STRIDE - 0x980];
} FtCarSoundStatePartial;

typedef struct FtCarSoundReferencePartial {
    float position_00;
    float field_04;
    float position_08;
    float field_0c;
    float field_10;
} FtCarSoundReferencePartial;
#pragma pack(pop)
enum {
    FT_GHOST_CAR_PLAYBACK_GHOST_OBJECT_COUNT = 5,
    FT_GHOST_CAR_PLAYBACK_GHOST_WHEEL_COUNT = 4,
    FT_GHOST_CAR_PLAYBACK_GHOST_WHEEL_SHADE_STRIDE = 2080,
    FT_GHOST_CAR_PLAYBACK_GHOST_SHADE_FIELD_STRIDE = 5,
    FT_GHOST_CAR_PLAYBACK_GHOST_SHADE_BASE = 49,
    FT_GHOST_CAR_PLAYBACK_GHOST_POSITION_BIAS = 25600
};
#pragma pack(push, 2)
typedef struct FtGhostCarFrame {
    short position_x;
    short position_y;
    short position_z;
    short angle_x;
    short angle_y;
    short angle_z;
    short state;
} FtGhostCarFrame;
#pragma pack(pop)
typedef struct FtGhostMeshHeader {
    long vertex_count;
    long polygon_count;
} FtGhostMeshHeader;
/* Routine interfaces and references to storage retained in its owners. */

extern FtAddress32 g_world_dword_pool1500;
extern FtAddress32 g_world_renderer_state;
extern double g_FtObservedAbsoluteData_004C5AC8[];
extern long g_game_paused;
extern long g_app_selected_menu_repeat;
extern long g_menu_horizontal_intent;
extern long g_menu_vertical_intent;
extern long g_menu_previous_horizontal_intent;
extern long g_menu_previous_vertical_intent;
extern long g_race_render_configuration_group;
extern long g_FtCdTrackSelectionByOffset527F6C;
extern long g_game_mode7_output_flag;
extern long g_app_active_race_participant_index;
extern unsigned char g_FtObservedAbsoluteData_005285C4[16];
extern unsigned char g_FtObservedAbsoluteData_0054F988[8];
extern long g_FtSelectedCdTrackNumberByOffset552E54;
extern long g_FtRaceParticipantCountByOffset552F28;
extern long g_FtRaceSetupStateByOffset5530A8;
extern long g_FtPauseMenuSelectionByOffset563C04;
extern unsigned char g_FtObservedAbsoluteData_00563C14[8];
extern long g_app_simulation_threshold_reached;
extern long g_game_mode7_confirm_enabled;
extern long g_FtRaceStateFlagByOffset563DA8;
extern long g_FtRaceStateFlagByOffset563DB4;
extern long g_ui_confirmation_prompt_mode;
extern FtAddress32 g_frame_buffer;
extern unsigned long g_frame_height;
extern unsigned long g_frame_width;
extern unsigned char g_FtObservedAbsoluteData_004BA9E8[264];
extern unsigned char g_FtObservedAbsoluteData_00497CE8[752];

extern void ft_platform_poll_joystick_input_state(void);
extern long ft_audio_update_cd_audio_status(void);
extern long ReadCdAudioDiscTrackInformation(void);
extern long ft_audio_play_cd_audio_track(long track_number);
extern double cos(double value);

extern unsigned char g_app_flying_parts_flame_frames[256]; /* 0x00498288 */

extern long g_FtRaceParticipantCountByOffset5287F8;
extern long g_FtObservedAbsoluteData_00527F40[];

extern uint8_t g_FtObservedAbsoluteData_004C5488[120];
extern unsigned char g_FtObservedAbsoluteData_004C5500[12];
extern unsigned char g_FtObservedAbsoluteData_004C57A8[40];
extern unsigned char g_FtObservedAbsoluteData_004C5528[640];
extern FtAddress32 g_car_auxiliary_state_base;
extern long g_FtObservedAbsoluteData_004C57D0[];
extern long ft_scene_collect_nearby_world_spatial_objects(void);
extern FtAddress32 g_world_object_component_table;
extern unsigned char g_FtObservedAbsoluteData_00553780[12];
extern unsigned char g_FtObservedAbsoluteData_005C53A8[4];
extern FtAddress32 g_level_mesh_data;


extern double sin(double value);

extern FtAddress32 g_FtCarObjectTransformRecordBaseByOffset552F20;
extern long g_keyboard_cheat_toggle_flags[10];
extern unsigned char g_FtObservedAbsoluteData_0058C4E0[960];

extern long ft_scene_move_world_object(FtAnimatedObjectTransform *record);
extern long ft_scene_insert_world_spatial_object(void *record);

extern unsigned char g_FtObservedAbsoluteData_005531D0[176];
extern unsigned char g_FtObservedAbsoluteData_00563D58[8];

extern FtActiveSoundVoicePartial *ft_audio_resolve_sound_voice_handle(long handle);
extern long g_FtObservedAbsoluteData_004949A0;
extern double g_ghost_frame_time;
extern unsigned char g_FtOpaqueZeroFillRegion_0054F9F0[13200];
extern unsigned char g_FtObservedInitializedBlock_004924F8[1152];
extern char g_FtObservedAbsoluteData_00492978[128];
extern double g_FtRaceControlTimeValueByOffset552E48;

extern uint32_t g_app_active_car_particle_resource_grid[36];

extern unsigned char g_FtObservedInitializedBlock_00498388[208];
extern unsigned char g_app_flying_parts_smoke_frames[400];
extern double fmod(double value, double divisor);

extern double g_app_drive_response_thresholds[11];
extern double g_app_drive_response_mode_one_threshold;
extern double g_app_drive_response_divisors[11];
extern double g_app_drive_response_mode_one_divisor;
extern long g_app_drive_response_step_counts[11];

extern long g_car_sound_route_values[FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_ROUTE_COUNT];
extern FtCarSoundReferencePartial
    g_car_sound_track_references[FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_REFERENCE_COUNT];
extern long g_app_observed_car_index;
extern char g_track_region_name[128];
extern FtAddress32 g_ghost_object_transforms;
extern unsigned char g_FtObservedAbsoluteData_00553068[4];
extern unsigned char g_FtObservedAbsoluteData_0058C8A8[4];
extern double g_dynamic_world_object_distance_gate_value;

extern uint8_t g_FtOpaqueZeroFillRegion_00525E98[8328];
extern long g_ghost_playback_car_index;
extern long g_ghost_body_mesh_vertex_count[2000];
extern FtAddress32 g_ghost_frame_buffer;


extern long g_app_vehicle_initial_motion_values[12];
extern long g_FtVehicleEffectMotionCoefficients[11];
extern long g_FtObservedAbsoluteData_00492404;
#endif
