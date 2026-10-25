#ifndef FUNTRACKS_GAME_LIFECYCLE_GRAPHICS_H
#define FUNTRACKS_GAME_LIFECYCLE_GRAPHICS_H
#include "base_types.h"
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
enum {
    FT_MULTIPLAYER_EVENT_HOST_QUIT = 100,
    FT_MULTIPLAYER_EVENT_HOST_RESTART = 101,
    FT_MULTIPLAYER_EVENT_PARTICIPANT_QUIT = 102,
    FT_MULTIPLAYER_NOTIFICATION_TEXT_SIZE = 50,
    FT_MULTIPLAYER_NOTIFICATION_LIFETIME = 80,
    FT_MULTIPLAYER_NOTIFICATION_DISPLAY = 8,
    FT_MULTIPLAYER_PARTICIPANT_COUNT = 8
};
#pragma pack(push, 8)
typedef struct FtLocalizedMultiplayerNotificationText {
    char text[FT_MULTIPLAYER_NOTIFICATION_TEXT_SIZE];
    char next_language_padding[100];
} FtLocalizedMultiplayerNotificationText;
#pragma pack(pop)
#pragma pack(push, 8)
typedef struct FtMultiplayerParticipantPartial {
    uint8_t unknown_00[0x3C];
    char name[16];
} FtMultiplayerParticipantPartial;
#pragma pack(pop)
#pragma pack(push, 8)
typedef struct FtMultiplayerCarPartial {
    uint8_t unknown_000[0x374];
    int32_t field_374;
    uint8_t unknown_378[0x528 - 0x378];
    int32_t state_flag_528;
    uint8_t unknown_52c[0x484C - 0x52C];
} FtMultiplayerCarPartial;
#pragma pack(pop)
#pragma pack(push, 8)
typedef struct FtTextSlot {
    uint8_t pad_00[0x54];
    int32_t centered_54;
    uint8_t pad_58[0x640 - 0x58];
} FtTextSlot;
#pragma pack(pop)

int ft_app_initialize_game_lifecycle(void);
int ft_app_shutdown_game_lifecycle(void);
long ft_app_run_game_frame(void);
void ft_app_process_pending_multiplayer_notification(void);
int ft_app_initialize_game_core(void);
void ft_app_load_system_graphics_and_fonts(void);
void ft_app_update_insert_cd_loading_screen(void);
long ft_app_finalize_game_initialization(void);
int32_t ft_app_apply_selected_graphics_mode(void);
int32_t ft_app_configure_default_320x200_render_target(void);

extern long g_FtApplicationLifecyclePhase;
extern long g_FtApplicationClockMilliseconds;
extern long g_FtGamePaused;
extern long g_FtSelectedMenuRepeat;
extern long g_FtObservedAbsoluteData_00494980;
extern uint8_t g_FtObservedAbsoluteData_00494990[12];
extern long g_FtNetworkModeByOffset50F9E4;
extern long g_FtRaceClockBaselineMilliseconds;
extern long g_FtGameStateByOffset525E5C;
extern long g_FtCdTrackSelectionByOffset527F6C;
extern long g_FtMode7OutputFlag;
extern long g_FtActiveRaceParticipantIndex;
extern uint8_t g_FtObservedAbsoluteData_005285C4[16];
extern double g_FtGhostFrameTime;
extern long g_FtPendingMultiplayerEventCode;
extern unsigned char g_FtObservedAbsoluteData_0054F9A0[8];
extern long g_FtObservedAbsoluteData_0054F9C8;
extern double g_FtRaceControlTimeValueByOffset552E48;
extern long g_FtSelectedCdTrackNumberByOffset552E54;
extern long g_FtRaceModeByOffset552F10;
extern unsigned char g_FtObservedAbsoluteData_00552F18[4];
extern long g_FtRaceParticipantCountByOffset552F28;
extern FtAddress32 g_FtRaceParticipantBase;
extern long g_FtFrameWidth;
extern unsigned char g_FtObservedAbsoluteData_00553068[4];
extern long g_FtRaceModeByOffset55306C;
extern unsigned char g_FtObservedAbsoluteData_00553070[12];
extern double g_FtRaceElapsedSeconds;
extern long g_FtGhostRecordingBufferFull;
extern long g_FtRaceParticipantProcessingCountByOffset553280;
extern long g_FtGameStateByOffset553290;
extern long g_FtHostQuitNotificationAge;
extern long g_FtDynamicWorldObjectDistanceGateFlag;
extern long g_FtRaceTimingState;
extern unsigned char g_FtObservedAbsoluteData_00553780[12];
extern unsigned char g_FtObservedAbsoluteData_00563BD0[20];
extern long g_FtGameStateByOffset563BF4;
extern long g_FtFrameHeight;
extern long g_FtGameStateByOffset563C3C;
extern long g_FtHostRestartNotificationAge;
extern unsigned char g_FtObservedAbsoluteData_00563D44[16];
extern FtAddress32 g_FtCarMotionBase;
extern double g_FtSimulationFrameDelta;
extern unsigned char g_FtObservedAbsoluteData_00563D8C[4];
extern long g_FtGameStateByOffset563DA4;
extern long g_FtRaceStateFlagByOffset563DA8;
extern FtAddress32 g_FtFrameBuffer;
extern long g_FtRaceStateFlagByOffset563DB4;
extern unsigned char g_FtObservedAbsoluteData_00563DBC[4];
extern FtAddress32 g_FtCarStateBase;
extern long g_FtConfirmationPromptMode;
extern long g_FtActiveCarCount;
extern long g_FtGameLifecycleState;
extern int32_t g_FtLftFontSlotLoadedByOffset5C80B0[13093];
extern char g_FtParticipantQuitTextsByLanguage[900];
extern char g_FtInsertCdPromptTextByLanguage[6][2][50];
extern char g_FtFontAssetDirectoryName[32];
extern int32_t g_FtPendingMultiplayerParticipantIndex;
extern int32_t g_FtParticipantQuitHandled[FT_MULTIPLAYER_PARTICIPANT_COUNT];
extern char g_FtGraphicsErrorBufferAnchor[256];
extern double g_FtObservedAbsoluteData_00494958;
extern FtAddress32 g_FtMainMemoryArenaByOffset55307C;
extern FtAddress32 g_FtColorLookupTableByOffset525E64;
extern FtAddress32 g_FtActiveColorLookupTableByOffset5C80A8;
extern FtAddress32 g_FtByteBandLookupArenaIndex;
extern int g_FtGraphicsOptionByOffset4BA6E4;
extern int g_FtGraphicsWidth;
extern int g_FtGraphicsHeight;
extern int g_FtGraphicsColorDepth;
extern int g_FtInitializationStatusByOffset54F970;
extern uint8_t g_FtGraphicsBackendConfigBlock[768];
extern volatile FtAddress32 g_FtObservedAbsoluteData_00563C58;
extern unsigned char g_FtObservedAbsoluteData_00497958[592];
#ifndef FT_DEBUG_LOG_SWITCHES_DEFINED
#define FT_DEBUG_LOG_SWITCHES_DEFINED
/* Debug log switches, three bytes in a row (0x004BAC80). */
typedef struct FtDebugLogSwitches {
    unsigned char enabled;
    unsigned char console_output;
    unsigned char file_output;
} FtDebugLogSwitches;
#endif
extern FtDebugLogSwitches g_FtDebugLogSwitches;
extern FtAddress32 g_FtSystemGraphicsData;
extern uint32_t g_FtShutdownRendererHandles[4];
extern int g_FtKeyboardCheatToggleFlags[10];
extern uint32_t g_FtAdditionalShutdownRendererHandle;
extern FtAddress32 g_FtSystemColorData;
extern unsigned char g_FtLookupAlignmentAnchor[131072];
extern int32_t g_FtSystemFontHandles[8];
extern FtAddress32 g_FtSystemGraphics2Data;
extern int32_t g_FtScreenWidth;
extern int32_t g_FtScreenHeight;
extern int32_t g_ClearWidth;
extern int32_t g_FtTextSlotIndex;
extern uint32_t g_FtRenderContext;
extern uint32_t g_FtAlternateRenderContext;
extern int32_t g_FtUiMode;
extern int32_t g_FtLoadingState;
extern int32_t g_FtLoadingAux;
extern const char g_MsgInsertCd[];
extern const char g_MsgPressEnter[];
extern const char g_MsgLoading[];
extern int32_t g_FtGameInitializationReady;
extern long g_FtGameStateByOffset4949C0;
extern char g_FtTrackRegionName[128];

/* Routines and data used by the lifecycle and graphics code. */
extern int32_t ft_app_add_timed_message(const char *text, int32_t lifetime,
                                       int32_t display_parameter, int32_t target_index);
extern void ft_app_shutdown_game_core(void);
extern void ft_net_shutdown_direct_play_session(void);
extern long ft_gfx_initialize_menu_scene_resources(void);
extern long ft_gfx_update_frontend_sequence_frame(void);
extern long ft_gfx_shutdown_game_runtime_resources(void);
extern void ft_app_load_level_surface(void);
extern void ft_app_initialize_world_assets_with_progress(void);
extern void ft_app_initialize_race_session_memory_and_load_level(void);
extern void ft_render_restore_graphics_surfaces(void);
extern double ft_app_compute_frame_delta(void);
extern void ft_platform_poll_direct_input_events(void);
extern void ft_app_update_frame_and_race_timers(void);
extern void ft_app_broadcast_multiplayer_session_state(long *,unsigned char *,unsigned char *);
extern void ft_app_update_multiplayer_sync_state_machine(void *,void *,void *,long,long);
extern void ft_sim_update_car_pair_averages(long);
extern void ft_app_update_race_cars(double);
extern void ft_sim_update_car_mesh_state(void);
extern void ft_sim_update_car_and_wheel_objects(long);
extern long ft_scene_remove_world_spatial_object(void *);
extern void ft_diag_debug_log(const char *,...);
extern void ft_sim_update_car_physics_state(void);
extern void ft_sim_process_active_car_effects_if_unblocked(void);
extern void ft_audio_process_sound_queue(void);
extern void ft_app_update_participant_speed_range_flags(void);
extern void ft_sim_update_car_heading_alignment_counter(long,double);
extern void ft_sim_update_ghost_car_objects(void);
extern void ft_gfx_present_frame(void);
extern void ft_sim_update_weather_system(void);
extern void ft_app_process_race_frame_input_and_state(void);
extern void ft_app_update_active_participant_controls(void);
extern void UpdateActiveCarSoundAndParticleEffects(void);
extern void SpawnActiveCarDynamicEffects(void);
extern void ft_sim_update_dynamic_world_objects(void);
extern void ft_sim_update_animated_object(void);
extern void ft_app_render_race_frame(double);
extern void ft_sim_update_active_car_input_and_audio(void);
extern long ft_audio_is_cd_audio_playing(void);
extern long ft_audio_play_cd_audio_track(long track_number);
extern long ft_render_lft_text(const char *,long,long,long);
extern void ft_app_process_multiplayer_sync_stage3(void *);
extern long ft_audio_update_cd_audio_status(void);
extern long ReadCdAudioDiscTrackInformation(void);
extern void ft_app_process_multiplayer_sync_stage4(void *);
extern void ft_app_reset_race_timing_state(void);
extern void ft_app_render_pause_menu_overlay(void);
extern void ft_app_render_confirmation_prompt_overlay(void);
extern void ft_app_reload_session_resources(void);
extern FtAddress32 ft_platform_allocate_from_memory_arena(FtAddress32 arena, unsigned long size);
extern int ft_platform_create_named_memory_arena(const char *name);
extern int ft_render_graphics_backend_dispatch08(void);
extern int ft_diag_initialize_debug_log(void);
extern void ft_gfx_load_menu_background_data(void);
extern void ft_app_initialize_800x405_byte_band_lookup(void);
extern void ft_platform_initialize_joystick_input_devices(void);
extern long ft_audio_initialize_cd_audio_device(void);
extern long ft_audio_set_cd_audio_output_for_level(long level);
extern int ft_render_configure_software_render_target( FtAddress32 buffer, int pitch, int width, int height, int bits_per_pixel);
extern int ft_render_software_renderer_dispatch20(void *command, int zero);
extern FtAddress32 ft_file_load_file_into_tracked_allocation( const char *file_name);
extern int32_t ft_render_load_lft_font(const char *file_name, int32_t option);
extern int32_t ft_gfx_present_frame_impl(void);
extern int32_t ft_platform_get_keyboard_key_state(int32_t key);
extern int32_t ft_render_graphics_backend_dispatch30(uint32_t palette_data);

#endif /* FUNTRACKS_GAME_LIFECYCLE_GRAPHICS_H */
