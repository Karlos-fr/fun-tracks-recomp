/* Isolated declaration order preserves the proven O2 code generation.
 * Both contexts use the single bodies in race_presentation.c. */
#ifndef FUNTRACKS_RACE_PRESENTATION_H
#define FUNTRACKS_RACE_PRESENTATION_H

#include "base_types.h"
#include "application/race_participant.h"
#include "reconstruction/global_data_links.h"
#include "math/game_math.h"
#include "renderer/software_render_parameters.h"
#include "simulation/car.h"

/* Proven partial views; functional grouping does not prove an object boundary. */
#pragma pack(push, 4)


typedef struct FtCarSoundReferencePartial {
    float position_00, field_04, position_08, field_0c, field_10;
} FtCarSoundReferencePartial;

#pragma pack(pop)



typedef struct FtHeightBox { int32_t value; } FtHeightBox;

enum FtRacePromptConstant {
    FT_PROMPT_PROMPT_RESTART = 2,
    FT_PROMPT_PROMPT_QUIT = 1,
    FT_PROMPT_PROMPT_TEXT_STRIDE = 30,
    FT_PROMPT_FONT_SLOT_STRIDE = 0x640,
    FT_PROMPT_OVERLAY_WIDTH = 320,
    FT_PROMPT_OVERLAY_HEIGHT = 100,
    FT_PROMPT_OVERLAY_BUFFER_OFFSET = 0x25800
};

#pragma pack(push,1)


typedef struct FtResultsLocals {
    long position_x;                 /* pair passed to renderer; do not address before local */
    long position_y;              /* physical frame slot immediately after position_x */
    unsigned char unknown04[8];
    long car_map[8];
    char swap_name[8];
    char message[52];
    long scores[8];
    char retry_text[40];
    char quit_text[40];
} FtResultsLocals;

#pragma pack(pop)


typedef signed long I32;

typedef unsigned long U32;

typedef unsigned char U8;

typedef struct Car { U8 prefix[0x3a0]; I32 rank; U8 tail[0x484c-0x3a4]; } Car;

typedef struct Font { I32 loaded; I32 alignment; U8 rest[0x640-8]; } Font;

#pragma pack(push, 4)


typedef struct FtDebugTelemetryCarState {
    /* Byte storage stays opaque; only double slots +0x118/+0x120/+0x128 are read.
     * This array view keeps the original MSVC register choice for the subtraction. */
    union FtDebugTelemetryStorage {
        unsigned char bytes[0x130];
        double double_slots[0x130 / sizeof(double)];
    } telemetry_storage;
    unsigned char unknown_130[0x364 - 0x130];
    long race_value_364;             /* +0x0364 */
    unsigned char unknown_368[0x4DAC - 0x368];
    long old_road_number_4dac;       /* +0x4DAC */
} FtDebugTelemetryCarState;

#pragma pack(pop)


#pragma pack(push, 4)


#pragma pack(pop)


#pragma pack(push, 4)


typedef struct FtRaceCarShakeView {
    uint8_t auxiliary_state_before_shake[0x38];
    double shake_amount;                  /**< Secousse de l'interface après un choc ; +0x38. */
} FtRaceCarShakeView;

/** Positions du compteur de vitesse dans g_race_hud_configuration (relatives au coin bas droit
 *  de la vue du participant). Les cinq premiers mots servent à d'autres éléments. */
typedef struct FtRaceSpeedGaugeLayout {
    int32_t positions_before_gauge[5];
    int32_t dial_x;                       /**< Fond du compteur ; +0x14. */
    int32_t dial_y;                       /**< +0x18. */
    int32_t cap_x;                        /**< Cache de l'aiguille, dessiné après elle ; +0x1C. */
    int32_t cap_y;                        /**< +0x20. */
    int32_t needle_center_x;              /**< Pivot de l'aiguille ; +0x24. */
    int32_t needle_center_y;              /**< +0x28. */
    int32_t needle_length;                /**< Longueur de l'aiguille ; +0x2C. */
    int32_t needle_half_width;            /**< Demi-largeur de la base de l'aiguille ; +0x30. */
} FtRaceSpeedGaugeLayout;

/** Position du texte de vitesse dans la configuration de rendu active (8 mots). */
typedef struct FtRaceSpeedTextLayout {
    int32_t values_before_speed_text[6];
    int32_t speed_text_x;                 /**< +0x18. */
    int32_t speed_text_y;                 /**< +0x1C. */
} FtRaceSpeedTextLayout;

typedef struct FtRaceCarGaugeView {
    uint8_t car_state_before_gauge[0x288];
    double gauge_target;                  /**< Valeur visée du compteur (× 2,7 = degrés) ; +0x288. */
    double needle_angle_deg;              /**< Angle lissé de l'aiguille, borné à 270° ; +0x290. */
} FtRaceCarGaugeView;

typedef struct FtRaceCarSpeedView {
    uint8_t motion_state_before_speed[0x98];
    double speed;                         /**< Vitesse (× 3,6 = km/h affichés) ; +0x98. */
} FtRaceCarSpeedView;

/** Commande de rendu logiciel d'un triangle plein (aiguille du compteur) : sommets en 24.8. */
typedef struct FtRaceNeedleCommand {
    int32_t opcode;                       /**< 15 : triangle plein. */
    int32_t tip_x, tip_y, tip_z;          /**< Pointe de l'aiguille. */
    int32_t side_x, side_y, side_z;       /**< Côté de la base. */
    int32_t base_x, base_y, base_z;       /**< Autre côté de la base (longueur, pas demi-largeur). */
    int32_t colour;                       /**< Indice de palette (196). */
    int32_t parameter;                    /**< 0. */
} FtRaceNeedleCommand;

#pragma pack(pop)


typedef struct FtTimedMessageSlot {
    long active;
    char text[100];
    long lifetime;
    long display_parameter;
    long age;
    long target_index;
} FtTimedMessageSlot;


enum FtTimedMessageRenderConstant {
    FT_MESSAGE_RENDER_TIMED_MESSAGE_COUNT = 5,
    FT_MESSAGE_RENDER_TIMED_MESSAGE_SLOT_SIZE = 0x78,
    FT_MESSAGE_RENDER_RACE_PARTICIPANT_SIZE = 0x4C,
    FT_MESSAGE_RENDER_LFT_FONT_SLOT_SIZE = 0x640
};

typedef struct FtTimedMessageRenderSlot {
    int32_t active_00;
    char text_04[100];
    int32_t lifetime_68;
    int32_t blink_half_period_6c;
    int32_t age_70;
    int32_t target_participant_74;
} FtTimedMessageRenderSlot;



extern int32_t g_game_paused;
/* Existing declaration order preserves the observed-car CMPs in MSVC 4.2. */
extern long g_FtCdTrackSelectionByOffset527F6C;
extern FtCarSoundReferencePartial g_car_sound_track_references[21];
extern int32_t g_race_render_configuration_group;
extern double g_ghost_frame_time;
extern int32_t g_keyboard_cheat_toggle_flags[10];
extern uint32_t g_app_shutdown_renderer_handles[4];
extern double g_dynamic_world_object_distance_gate_value;
extern FtAddress32 g_world_object_component_table;
extern double g_race_start_countdown_time;
extern int32_t g_app_selected_track_index;
extern FtAddress32 g_race_participant_base;
extern unsigned long g_frame_width;
extern int32_t g_race_is_two_players;
extern int32_t g_FtRaceSetupStateByOffset5530A8;
extern double g_dynamic_world_reference_position0;
extern int32_t g_dynamic_world_object_distance_gate_flag;
extern double g_dynamic_world_reference_position1;
extern double g_dynamic_world_reference_position2;
extern FtAddress32 g_level_shadow_data;
extern unsigned long g_frame_height;
extern int32_t g_app_simulation_threshold_reached;
extern int32_t g_car_sound_reference_variant;
extern FtAddress32 g_frame_buffer;
extern FtAddress32 g_car_auxiliary_state_base;
extern FtAddress32 g_car_state_base;
extern int32_t g_app_observed_car_index;
extern double g_car_physics_accumulator0;
extern double g_car_physics_accumulator2;
extern FtAddress32 g_world_record_pool_base;
extern FtAddress32 g_world_renderer_state;
extern char g_track_region_name[128];
extern long g_app_observed_car_switch_delay;
extern int32_t g_sim_active_car_count;
extern FtAddress32 g_gfx_byte_band_lookup_base;
extern double g_D2;
extern double g_DHalf;
extern double g_DThreeQuarters;
extern char g_app_localized_pause_menu_texts[6][7][30];
extern unsigned long g_race_color_lookup_table;
extern long g_FtSelectedCdTrackNumberByOffset552E54;
extern long g_FtRaceModeByOffset552F10;
extern long g_FtRaceParticipantCountByOffset552F28;
extern long g_app_system_font_handles[8];
extern long g_FtPauseMenuSelectionByOffset563C04;
extern unsigned long g_race_large_work_buffer;
extern long g_FtRaceStateFlagByOffset563DA8;
extern long g_FtRaceStateFlagByOffset563DB4;
extern unsigned long g_FtRendererStateByOffset568C34;
extern unsigned long g_FtActiveColorLookupTableByOffset5C80A8;
extern int32_t g_render_lft_font_slots[13093];
extern char g_app_quit_prompt_text_by_language[180];
extern char g_app_restart_prompt_text_by_language[180];
extern int32_t g_ui_confirmation_prompt_mode;
extern int32_t g_race_result_row_count;
extern long g_game_mode7_confirm_enabled;
extern long g_PerCarRecordProcessed[];
extern long g_ChampionshipThresholdA[6];
extern long g_ChampionshipThresholdB[6];
extern char g_app_track_results_title_by_language[184];
extern char g_app_track_score_title_by_language[184];
extern char g_app_total_score_title_by_language[184];
extern char g_app_difficulty_completed_text_by_language[600];
extern char g_app_next_track_prompt_by_language[600];
extern char g_app_waiting_for_host_text_by_language[184];
extern char g_app_play_track_again_prompt_by_language[272];
extern char g_app_press_return_to_continue_text[6][50];
extern char g_app_points_format_by_language[96];
extern char g_app_place_required_text_by_language[6][2][50];
extern int32_t g_race_render_configuration_index_table[25];
extern char g_app_championship_completed_text_by_language[6][7][35];
extern char g_app_difficulty_names_by_language[6][4][30];
extern char g_app_gold_statue_requirement_line1[6][2][35];
extern char g_app_try_league_message_format[240];
extern double g_race_elapsed_seconds;
extern long g_app_current_frame_rate;
extern long g_app_recording_overlay_enabled;
extern FtAddress32 g_sim_ignition_bitmap_font_data;
extern long g_sim_opponent_configuration_index;
extern long g_FtRemainingRaceParticipantCountByOffset527F24;
extern long g_race_render_configuration_index;
extern long g_FtRaceParticipantCountByOffset5287F8;
extern FtAddress32 g_sim_active_race_render_configuration;
extern FtAddress32 g_render_command_write_cursor;
extern double g_app_simulation_frame_delta;
extern unsigned char g_race_hud_slot_timers[80];
extern FtAddress32 g_app_timed_message_slots_address;
extern int32_t g_race_display_mode_code;
extern FtAddress32 g_app_timed_message_slots_address;
extern char g_race_result_time_text_buffer[32];
extern char g_race_time_text_buffer[32];
extern FtAddress32 g_car_motion_base;
extern int32_t g_car_coordinate_debug_overlay_enabled;

extern void ft_scene_render_current_world_scene(void);
int ft_app_process_software_render_command_stream(void *state);
extern long ft_scene_insert_world_spatial_object(void *object);
extern long ft_scene_remove_world_spatial_object(void *object);
extern long ft_render_software_renderer_dispatch1c(unsigned long resource, long *position, void *extra);
extern void ft_app_save_ghost_car_recording(void);
extern double asin(double value);
extern double cos(double value);
extern int sprintf(char *destination, const char *format, ...);
extern long ft_render_configure_software_render_target(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long);
extern long ft_render_measure_lft_text_width(const char *text, long font);
extern void ft_gfx_append_region_node(
    long x, long row, long width, long unknown, long selected);
extern void ft_gfx_render_region_node_chain_to_buffer(FtAddress32 target, long stride);
extern void ft_gfx_reset_region_node_chain(void);
extern long ft_render_lft_text(const char *text, long font, long x, long y);
extern void ft_gfx_composite_indexed_rect_with_lookup(FtAddress32 source, long source_x, long source_y, long width, long height, FtAddress32 destination, long destination_x, long destination_y, FtAddress32 lookup, long source_stride, long destination_stride);
extern long ft_gfx_configure_race_graphics_mode(void);
extern long ft_render_software_renderer_dispatch14(unsigned long left, unsigned long top, unsigned long right, unsigned long bottom);
extern long ft_audio_play_cd_audio_track(long track_number);
extern double sin(double);
extern void ft_sim_draw_bitmap_font_text_to_8bit_surface(
    long x,
    long y,
    const char *text,
    unsigned char *surface,
    long stride,
    const void *font_data,
    int color_bias);
extern long ft_sound_start_positional_sound(long,long,long,long,long,long,long,float,float);

void ft_app_render_race_frame(double delta);
long ft_app_update_observed_car_selection(void);
void ft_app_mirror_race_participant_framebuffer_region(long participant_index);
void ft_app_apply_framebuffer_warp_blend(int32_t amount);
void ft_app_render_pause_menu_overlay(void);
void ft_app_render_confirmation_prompt_overlay(void);
long ft_app_update_race_results_presentation(void);
void __cdecl ft_app_render_race_results_screen(void);
void ft_app_render_debug_telemetry(void);
void ft_app_draw_car_coordinate_debug_overlay(void);
void ft_app_render_race_hud_status(long car_index, void *effect_context);
char *ft_app_format_race_time(double elapsed_seconds);
void ft_app_update_race_hud_and_car_viewport_effects(long car_index, void *unused_context);
long ft_app_add_timed_message(
    const char *text,
    long lifetime,
    long display_parameter,
    long target_index);
void ft_app_update_timed_message_slot_lifetimes(void);
void ft_app_render_timed_messages(void);

#endif

/* Championship threshold table at 0x005A2070, [tier][slot]; the two tiers
 * are also visible above as g_ChampionshipThresholdA/B.  Declared last on
 * purpose: moving this name earlier changes the register allocation of
 * ft_app_format_race_time (0x004408E0) and makes it non-exact. */

