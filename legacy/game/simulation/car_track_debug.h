#ifndef FUNTRACKS_CAR_TRACK_DEBUG_H
#define FUNTRACKS_CAR_TRACK_DEBUG_H
#include "base_types.h"
#include "simulation/update_active_car_simulation.h"
#include "simulation/update_car_track_interaction.h"
#include "renderer/lft_font.h"
#include "reconstruction/global_data_links.h"
#include "simulation/car.h"
#include "world/track_geometry_loading.h"
#pragma pack(push, 8)
/* Sommet d'un maillage du décor (12 octets) ; seule la hauteur est lue. */
typedef struct FtIndexedTripletValue {
    unsigned long x;     /* +0x00 */
    long value_04;       /* +0x04, hauteur */
    unsigned long z;     /* +0x08 */
} FtIndexedTripletValue;
#pragma pack(pop)
#pragma pack(push, 8)
/* Enregistrement spatial de l'objet qui porte le triangle (même disposition que FtSpatialOwner). */
typedef struct FtIndexedTripletOwner {
    unsigned long record_id;     /* +0x00 */
    FtAddress32 values_04;       /* +0x04, maillage : deux compteurs puis les sommets */
    unsigned long resource_index; /* +0x08 */
    long origin_x;               /* +0x0C */
    long bias_10;                /* +0x10, hauteur de l'origine de l'objet */
} FtIndexedTripletOwner;
#pragma pack(pop)
#pragma pack(push, 8)
/* Triangle du décor (FtTripletRecord) : genre et normale, puis trois index de sommets. */
typedef struct FtTripletIndices {
    unsigned long normal_or_sort; /* +0x00, genre de surface dans le mot haut */
    long indices_04_0c[3];
} FtTripletIndices;
#pragma pack(pop)
#pragma pack(push, 8)
typedef struct FtIndexedTripletContext {
    FtAddress32 owner_00;
    FtAddress32 indices_04;
} FtIndexedTripletContext;
#pragma pack(pop)
#pragma pack(push, 1)
typedef struct FtBitmapFontAtlasPartial {
    unsigned char unread_header[2]; /* +0x00, non lus par le dessin du texte. */
    short glyph_height;
    short glyph_spacing;
    signed char glyph_widths[192];
    signed char character_to_glyph[256];
    int glyph_bitmap_offsets[224];
    unsigned char bitmap_pixels[1];
} FtBitmapFontAtlasPartial;
#pragma pack(pop)
/** Tailles des enregistrements lus par la conduite des adversaires. */
enum FtSimTrackInteractionStrides {
    FT_TRACK_INTERACTION_CAR_STRIDE = 0x484C,
    FT_TRACK_INTERACTION_WORK_STRIDE = 0x7C,
    FT_TRACK_INTERACTION_PARTICIPANT_STRIDE = 0x4C,
    FT_TRACK_DIRECTION_STRIDE = 24
};
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 4)
#pragma pack(pop)

void ft_sim_draw_car_debug_linked_record_markers(int32_t car_index);
void ft_sim_draw_debug_vector_endpoints(
    double horizontal_delta,
    int16_t y,
    int8_t color);
void ft_sim_draw_active_car_debug_bars(void);
extern FtAddress32 g_sim_ignition_bitmap_font_data;

extern long g_ui_debug_integer_overlay_row_y;
extern int32_t g_sim_track_segment_count;
extern int32_t g_app_selected_track_index;
extern int32_t g_sim_active_car_count;
extern char g_track_region_name[12];
extern long g_race_end_fade_countdown;
extern long g_race_view_height;
extern long g_ghost_frame_cursor;
extern long g_race_is_single_view;
extern long g_race_view_height_scale;
extern FtAddress32 g_race_track_segments;
extern double g_race_results_panel_angle_rad;
extern FtAddress32 g_race_car_body_transforms;
extern long g_race_track_effect_emitter_count;
extern long g_race_car_arrow_bounds[14];
extern FtAddress32 g_race_car_wheel_transforms;
extern FtAddress32 g_race_participant_base;
extern FtAddress32 g_car_state_base;
extern FtAddress32 g_car_motion_base;
extern short g_track_interaction_configuration[92];
/** Limite de vitesse d'un adversaire sur un segment de piste (update_car_track_interaction.c). */
typedef struct FtSimOpponentSpeedLimit {
    short segment_index;   /**< Segment de piste pair ; -999 : inutilisé. */
    short speed_limit_kmh; /**< Vitesse visée ; 500 : pleine accélération. */
} FtSimOpponentSpeedLimit;
enum FtSimOpponentSpeedLimitLayout {
    FT_SIM_SPEED_LIMIT_TRACK_COUNT = 7,
    FT_SIM_SPEED_LIMITS_PER_TRACK = 8
};
extern FtSimOpponentSpeedLimit g_sim_opponent_speed_limits[FT_SIM_SPEED_LIMIT_TRACK_COUNT][FT_SIM_SPEED_LIMITS_PER_TRACK];
extern double g_car_motion_slot_weights[30];
extern int32_t g_app_system_font_handles[8];



#endif /* FUNTRACKS_CAR_TRACK_DEBUG_H */
