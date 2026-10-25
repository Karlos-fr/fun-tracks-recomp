#ifndef FUNTRACKS_CAR_TRACK_DEBUG_H
#define FUNTRACKS_CAR_TRACK_DEBUG_H
#include "base_types.h"
#include "reconstruction/global_data_links.h"
#include "simulation/car.h"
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
typedef struct FtTrackInteractionWorkRecord {
    double field_00;              /* 0x00 */
    unsigned char pad_0008[8];
    double field_10;              /* 0x10 */
    double field_18;              /* 0x18 */
    double field_20;              /* 0x20 */
    double field_28;              /* 0x28 */
    unsigned char pad_0030[0x38 - 0x30];
    double field_38;              /* 0x38 */
    double field_40;              /* 0x40 */
    unsigned char pad_0048[0x54 - 0x48];
    long throttle_command;        /* 0x54, dernière commande d'accélération (0 à 100), barre de mise au point */
    double field_58;              /* 0x58 */
    long field_60;                /* 0x60 */
    short field_64;               /* 0x64 */
    short field_66;               /* 0x66 */
    long direction_68;            /* 0x68 */
    double randomized_6c;         /* 0x6c */
    double output_74;             /* 0x74 */
} FtTrackInteractionWorkRecord;
#pragma pack(pop)
#pragma pack(push, 4)
typedef struct FtTrackInteractionEnvironmentEntry {
    long field_00;                /* 0x00 */
    FtAddress32 detail_04;        /* 0x04 */
} FtTrackInteractionEnvironmentEntry;
#pragma pack(pop)
#pragma pack(push, 2)
typedef struct FtTrackInteractionRoadDetail {
    unsigned char kind_00;        /* 0x00 */
    signed char field_01;         /* 0x01 */
    long field_02;                /* 0x02 */
    long field_06;                /* 0x06 */
    long field_0a;                /* 0x0A */
    long field_0e;                /* 0x0E */
    unsigned char pad_0012[4];
    long field_16;                /* 0x16 */
    long field_1a;                /* 0x1A */
    long field_1e;                /* 0x1E */
    long field_22;                /* 0x22 */
    long field_26;                /* 0x26 */
    unsigned char pad_002a[4];
    float field_2e;               /* 0x2E */
    unsigned char pad_0032[0x4a - 0x32];
    unsigned char mode_4a;        /* 0x4A */
} FtTrackInteractionRoadDetail;
#pragma pack(pop)
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 4)
#pragma pack(pop)

long ft_sim_average_indexed_triplet_value_with_bias(
    const FtIndexedTripletContext *context,
    unsigned long unused_1,
    unsigned long unused_2);
void ft_sim_draw_bitmap_font_text_to_8bit_surface(
    long x,
    long y,
    const char *text,
    unsigned char *surface,
    long stride,
    const void *font_data,
    int color_bias);
void ft_sim_update_car_track_interaction(char car_index);
void ft_sim_draw_debug_integer_label_and_advance_row(
    const char *label,
    int32_t value);
void ft_sim_draw_debug_float_label_and_advance_row(
    const char *label,
    double value);
void ft_sim_draw_car_debug_linked_record_markers(int32_t car_index);
void ft_sim_draw_debug_vector_endpoints(
    double horizontal_delta,
    int16_t y,
    int8_t color);
void ft_sim_draw_active_car_debug_bars(void);
extern FtAddress32 g_sim_ignition_bitmap_font_data;

extern long g_ui_debug_integer_overlay_row_y;
extern long g_sim_track_segment_count;
extern long g_app_selected_track_index;
extern long g_sim_active_car_count;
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
extern FtAddress32 g_FtWorkAllocationByOffset5C2DE8;
extern FtAddress32 g_FtWorkAllocationByOffset5C2DF4;
extern unsigned char g_FtObservedAbsoluteData_005C2F20[12];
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

extern void ft_track_find_next_valid_track_grid_entry(short entry_index, short side, short step);
extern void ft_sim_update_active_car_simulation(long control_a, long control_b, long control_c, long control_d);
extern int32_t ft_render_lft_text(
    const char *text,
    int32_t font_slot,
    int32_t x,
    int32_t y);
void ft_track_draw_debug_pixel_no_op(
    int32_t x,
    int32_t y,
    int8_t color);


#endif /* FUNTRACKS_CAR_TRACK_DEBUG_H */
