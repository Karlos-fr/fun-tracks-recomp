#ifndef FUNTRACKS_RACE_LOADING_H
#define FUNTRACKS_RACE_LOADING_H

#include "base_types.h"
#include "math/game_math.h"

void ft_app_draw_track_loading_screen(void);
void ft_app_update_loading_progress(long progress);
void ft_app_initialize_race_session_memory_and_load_level(void);
void ft_app_initialize_world_assets_with_progress(void);
void ft_app_load_level_surface(void);
int ft_app_load_level_data_bundle(void);

/* Existing storage owners remain separate until their layouts are proven. */
extern FtAddress32 g_FtCarStateBase;
extern FtAddress32 g_FtCarMotionBase;
extern FtAddress32 g_FtCarWorldObjectBase;
extern FtAddress32 g_FtColorLookupTableByOffset525E64;
extern long g_FtRaceModeByOffset55306C;
extern FtAddress32 g_FtRaceLargeWorkBufferByOffset563D40;
extern FtAddress32 g_FtRaceSmallWorkBufferBByOffset563D88;
extern FtAddress32 g_FtRaceSmallWorkBufferAByOffset563D90;
extern FtAddress32 g_FtActiveColorLookupTableByOffset5C80A8;
extern FtAddress32 g_FtRaceParticipantBase;
extern FtAddress32 g_FtLevelColorFileBuffer;
extern FtAddress32 g_FtRenderDataByOffset5C43C0;
extern FtAddress32 g_FtLevelShadowData;

#endif

/* Staged declarations preserve the six existing exact bodies and improve
 * configuration code from 86.2132% to 96.4154% in the measured MSVC 4.2 unit.
 * Other translation units see all declarations on their first include. */
#if !defined(FT_RACE_LOADING_IMPLEMENTATION) || defined(FT_RACE_LOADING_CONFIGURATION)
#ifndef FUNTRACKS_RACE_LOADING_CONFIGURATION_H
#define FUNTRACKS_RACE_LOADING_CONFIGURATION_H
extern int open(const char *path, int flags);
extern int close(int handle);
extern long ft_file_get_file_size_by_path(const char *path);
extern int ft_file_read_exact_file_slice_at_offset(
    const char *path, void *destination, unsigned long count, long offset);
extern void ft_diag_debug_log(const char *format, ...);
extern void _exit(int status);
extern void ft_app_set_selected_track_asset_names(void);
extern int sprintf(char *destination, const char *format, ...);

extern char *g_FtObservedPointer_00494AB8;
extern long g_FtCdTrackSelectionByOffset527F6C;
extern long g_FtSelectedTrackIndex;
extern long g_FtSelectedCdTrackNumberByOffset552E54;
extern char g_FtTrackRegionName[128];
extern long g_FtRaceRenderConfigurationGroup;
extern uint8_t g_FtObservedAbsoluteData_00563C64[12];
extern long g_FtRaceModeByOffset55306C;
extern long g_FtRaceModeByOffset552F10;
extern long g_FtObservedAbsoluteData_00553068;
extern long g_FtObservedAbsoluteData_00553084;
extern FtAddress32 g_FtLevelShdAlignedAllocation;
extern long g_FtObservedAbsoluteData_00525E68;
extern long g_FtObservedAbsoluteData_00552E58;
extern uint8_t g_FtObservedAbsoluteData_00563BD0[20];
extern long g_FtOpponentConfigurationIndex;
extern long g_FtActiveCarCount;
extern long g_FtObservedAbsoluteData_0054F958;
extern long g_FtObservedAbsoluteData_00527F20;
extern long g_FtObservedAbsoluteData_00527F30;
extern long g_FtObservedAbsoluteData_00563DBC;
extern uint8_t g_FtObservedAbsoluteData_0058A434[8];
extern uint8_t g_FtObservedAbsoluteData_0054F988[8];
extern FtAddress32 g_FtRaceParticipantBase;
extern long g_FtObservedInitializedBlock_00498480[];
extern unsigned char g_FtObservedAbsoluteData_00497CE8[752];
extern long g_FtObservedInitializedBlock_00497290[];

// SIZE 0x4C
typedef struct FtRaceParticipantRecord {
    long vehicle_id;                 /* 0x00 */
    long control_type;               /* 0x04 */
    long value_08;                   /* 0x08 */
    long value_0c;                   /* 0x0C */
    long value_10;                   /* 0x10 */
    long value_14;                   /* 0x14 */
    long value_18;                   /* 0x18 */
    unsigned char display_code[8];  /* 0x1C */
    unsigned char pad_24[24];       /* 0x24 */
    char display_name[16];          /* 0x3C */
} FtRaceParticipantRecord;


void ft_app_load_selected_track_configuration(void);

#endif
#endif

#if !defined(FT_RACE_LOADING_IMPLEMENTATION) || defined(FT_RACE_LOADING_VEHICLES)
#ifndef FUNTRACKS_RACE_LOADING_VEHICLES_H
#define FUNTRACKS_RACE_LOADING_VEHICLES_H
enum {
    FT_PARTICIPANT_COUNT_LIMIT = 8,
    FT_PARTICIPANT_STRIDE = 0x4C,
    FT_CAR_STATE_STRIDE = 0x484C,
    FT_VEHICLE_COUNT = 10,
    FT_VEHICLE_CODE_SIZE = 4,
    FT_TUNING_VALUES_PER_VEHICLE = 9,
    FT_SETUP_VALUES_PER_CONFIGURATION = 11
};

#pragma pack(push, 4)
typedef struct FtVehicleParticipantPartial {
    int32_t vehicle_id_00;
    int32_t control_type_04;
    uint8_t unknown_08[0x3C - 0x08];
    char display_code_3c[0x10];
} FtVehicleParticipantPartial;

typedef struct FtVehicleSetupCarPartial {
    uint8_t unknown_000[0x524];
    int32_t setup_value_524;
    uint8_t unknown_528[FT_CAR_STATE_STRIDE - 0x528];
} FtVehicleSetupCarPartial;
#pragma pack(pop)


extern double g_FtVehicleTuningTable[(FT_VEHICLE_COUNT + 1) * FT_TUNING_VALUES_PER_VEHICLE];
extern char g_FtVehicleCodeTable[40];
extern int32_t g_FtComputerVehicleAssignmentTable[40];
extern int32_t g_FtVehicleSetupValueTable[44];
extern int32_t g_FtVehicleSetupLookupTable[11];
extern int32_t g_FtOpponentConfigurationIndex;

void ft_app_configure_race_participant_vehicles(void);

#endif
#endif

#if !defined(FT_RACE_LOADING_IMPLEMENTATION) || defined(FT_RACE_LOADING_ASSET_NAMES)
#ifndef FUNTRACKS_RACE_LOADING_ASSET_NAMES_H
#define FUNTRACKS_RACE_LOADING_ASSET_NAMES_H
extern char g_FtTrackRegionName[128];
extern int32_t g_FtSelectedTrackIndex;
extern char g_FtTrackLevelName[12];
extern char g_FtTrackDirectoryPrefix[64];

void ft_app_set_selected_track_asset_names(void);

#endif
#endif
