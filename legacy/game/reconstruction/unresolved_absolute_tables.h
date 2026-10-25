#ifndef FUNTRACKS_UNRESOLVED_ABSOLUTE_TABLES_H
#define FUNTRACKS_UNRESOLVED_ABSOLUTE_TABLES_H
#include "base_types.h"
#include "reconstruction/global_data_links.h"

/* Observed storage retained here while original object ownership remains open. */
extern int16_t g_track_interaction_configuration[92];
extern double g_car_motion_slot_weights[30];
extern double g_race_view_scale_pairs[8];
extern int32_t g_car_effect_state_configuration[68];
extern uint8_t g_keyboard_scan_code_to_character[84];
extern int32_t g_menu_renderer_offsets[8];
extern int32_t g_app_vehicle_initial_motion_values[12];
extern int32_t g_FtVehicleEffectMotionCoefficients[11];
extern uint8_t g_FtObservedInitializedBlock_0047E4D8[128];
extern uint8_t g_FtObservedInitializedBlock_00492348[88];
extern uint8_t g_FtObservedInitializedBlock_004924F8[1152];
extern uint8_t g_FtObservedInitializedBlock_004929F8[232];
extern uint8_t g_FtObservedInitializedBlock_00499928[352];
extern uint8_t g_FtOpaqueZeroFillRegion_004BE7D0[48];
extern uint8_t g_FtOpaqueZeroFillRegion_0051FB70[8];
extern uint8_t g_FtOpaqueZeroFillRegion_0051FD28[256];
extern uint8_t g_sim_weather_sound_handles[8];
extern uint8_t g_race_ghost_wheel_meshes[8328];
extern uint8_t g_sim_car_direction_tables[13200];
extern uint8_t g_race_hud_slot_timers[80];
extern uint8_t g_keyboard_key_name_storage[1976];
extern uint8_t * g_keyboard_scan_code_names[256];
extern unsigned char g_sim_car_special_bounds[1600];
extern unsigned char g_sim_car_wheel_meshes[66560];
extern unsigned char g_sim_car_shadow_bounds[960];
extern unsigned char g_FtObservedAbsoluteData_005C2710[480];
extern char g_direct_play_player_name_buffer[80];
extern unsigned char g_FtObservedDescriptorBlock_004C5110[32];
extern unsigned char g_FtObservedResourceRecord_00525640[84];
extern unsigned char g_FtObservedResourceRecord_005256B8[1332];
extern unsigned char g_app_default_configuration_word_storage[840];
extern long g_PerCarRecordProcessed[8];
#endif
