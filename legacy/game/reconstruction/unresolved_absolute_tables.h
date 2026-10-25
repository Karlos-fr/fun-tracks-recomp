#ifndef FUNTRACKS_UNRESOLVED_ABSOLUTE_TABLES_H
#define FUNTRACKS_UNRESOLVED_ABSOLUTE_TABLES_H
#include "base_types.h"
#include "renderer/sprite_descriptor.h"

/* Observed storage retained here while original object ownership remains open. */
extern int16_t g_track_interaction_configuration[92];
extern double g_car_motion_slot_weights[30];
extern double g_race_view_scale_pairs[8];
extern int32_t g_car_effect_state_configuration[68];
extern uint8_t g_keyboard_scan_code_to_character[84];
extern int32_t g_menu_renderer_offsets[8];
extern int32_t g_app_vehicle_initial_motion_values[12];
extern int32_t g_FtVehicleEffectMotionCoefficients[11];
extern uint8_t g_menu_credits_phases[128];
extern uint8_t g_FtObservedInitializedBlock_00492348[88];
extern uint8_t g_FtObservedInitializedBlock_004924F8[1152];
extern uint8_t g_FtObservedInitializedBlock_004929F8[232];
extern uint8_t g_FtObservedInitializedBlock_00497290[32];
extern uint8_t g_FtObservedInitializedBlock_00498388[208];
extern uint8_t g_FtObservedInitializedBlock_00498480[152];
extern uint8_t g_FtObservedInitializedBlock_00499928[352];
extern FtAddress32 g_menu_car_icons[12];
extern uint8_t g_FtOpaqueZeroFillRegion_0051FB70[8];
extern uint8_t g_FtOpaqueZeroFillRegion_0051FD28[256];
extern uint8_t g_FtOpaqueZeroFillRegion_00525E50[8];
extern uint8_t g_FtOpaqueZeroFillRegion_00525E98[8328];
extern uint8_t g_FtObservedAbsoluteData_005285E0[536];
extern uint8_t g_FtOpaqueZeroFillRegion_0054F9F0[13200];
extern uint8_t g_FtOpaqueZeroFillRegion_00552D90[176];
extern uint8_t g_FtOpaqueZeroFillRegion_005A2070[80];
extern uint8_t g_keyboard_key_name_storage[1976];
extern uint8_t * g_keyboard_scan_code_names[256];
extern unsigned char g_FtObservedAbsoluteData_00527F80[1600];
extern unsigned char g_FtObservedAbsoluteData_005537D0[66560];
extern unsigned char g_FtObservedAbsoluteData_0058C4E0[960];
extern unsigned char g_FtObservedAbsoluteData_005C2710[480];
extern char g_direct_play_player_name_buffer[80];
extern FtSpriteDescriptor g_menu_page_sprite_descriptor;
extern unsigned char g_FtObservedResourceRecord_00525640[84];
extern unsigned char g_FtObservedResourceRecord_005256B8[1332];
extern unsigned char g_FtObservedAbsoluteData_004974D8[576];
extern unsigned char g_FtObservedAbsoluteData_00497718[576];
extern unsigned char g_FtObservedAbsoluteData_00497958[592];
extern unsigned char g_FtObservedAbsoluteData_00497C08[112];
extern unsigned char g_FtObservedAbsoluteData_00497C78[112];
extern unsigned char g_FtObservedAbsoluteData_00497CE8[752];
extern unsigned char g_app_default_configuration_word_storage[840];
extern long g_PerCarRecordProcessed[8];
#endif
