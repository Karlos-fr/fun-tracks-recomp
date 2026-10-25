#ifndef FUNTRACKS_RACE_RENDER_RUNTIME_H
#define FUNTRACKS_RACE_RENDER_RUNTIME_H
#include "base_types.h"
#include "reconstruction/global_data_links.h"
#include "renderer/software_render_parameters.h"
extern FtAddress32 g_frame_buffer;
extern uint32_t g_frame_height;
extern FtAddress32 g_level_color_file_buffer;
extern uint32_t g_frame_width;

extern FtAddress32 g_world_record_pool_base;
extern FtAddress32 g_render_command_write_cursor;
extern FtAddress32 g_level_shadow_data;

#pragma pack(push,4)
/** Vue partielle de l'état auxiliaire d'une voiture (200 octets par voiture,
 *  g_sim_car_camera_base) : réglages de projection de sa vue, posés selon la résolution et
 *  recopiés dans l'état du rendu du monde (+0x80, +0x84, +0x88) avant de dessiner la vue. */
typedef struct FtRenderAuxRecord {
    uint8_t other_state_a[0x58];   /**< +0x00, non lu ici. */
    int32_t projection_scale_x;    /**< +0x58, 200 en 320×200, 425 en 640×480, 550 en 800×600. */
    int32_t projection_scale_y;    /**< +0x5C, 164, 425 et 550. */
    double combined_scale;         /**< +0x60, 25 en 320×200, 10 sinon. */
    uint8_t other_state_b[0x60];   /**< +0x68, non lu ici. */
} FtRenderAuxRecord;
typedef struct FtModeSettings {
    int32_t width, height, bits, flags;
} FtModeSettings;
/** Vue partielle de l'enregistrement pointé par le bloc 0x00563C30 (+4) : seul le second mot
 *  est lu, pour assombrir la palette (part = palette_factor / 2 * 0,01). */
typedef struct FtLevelInfo { int32_t not_read_here, palette_factor; } FtLevelInfo;
#pragma pack(pop)
typedef char FtRenderAuxRecordSizeCheck[(sizeof(FtRenderAuxRecord)==0xc8)?1:-1];
extern int32_t g_graphics_width;
extern int32_t g_sim_active_car_count;
extern FtAddress32 g_sim_car_camera_base;
extern int32_t g_game_unread_graphics_error_flag;
extern char g_graphics_error_buffer_anchor[256];
extern int32_t g_race_is_two_players;
extern int32_t g_sim_participant0_speed_range_flag;
extern int32_t g_race_speed_range_rule_mode;
extern int32_t __cdecl ft_render_reinitialize_graphics_backend(void);
extern int __cdecl sprintf(char *, const char *, ...);
extern void __cdecl ft_gfx_upload_level_palette_and_sync_render_state(void);
extern uint8_t *__cdecl ft_gfx_blend_rgb_palette_toward_color(const uint8_t *,int32_t,int32_t,int32_t,double,const int32_t *);
extern int32_t __cdecl ft_render_configure_software_render_target(uint32_t,uint32_t,uint32_t,uint32_t,uint32_t);
extern void __cdecl ft_gfx_configure_race_viewports_and_rasterizer(void);
extern double __cdecl ft_app_compute_frame_delta(void);


#pragma pack(push,4)
/** Vue partielle d'un participant de la course (76 octets, g_race_participant_base) : le
 *  rectangle de sa vue à l'écran, en pixels. */
typedef struct FtViewRecord {
    uint8_t other_state_a[0x2c];   /**< +0x00, non lu ici. */
    int32_t left, top, right, bottom; /**< +0x2C. */
    uint8_t other_state_b[0x10];   /**< +0x3C, non lu ici. */
} FtViewRecord;
#pragma pack(pop)
typedef char FtViewRecordSizeCheck[(sizeof(FtViewRecord)==0x4c)?1:-1];

extern int32_t g_race_render_configuration_group;
extern double g_race_view_scale_pairs[8];
extern char g_track_region_name[12];
extern long g_race_end_fade_countdown;
extern long g_race_view_height;
extern long g_ghost_frame_cursor;
extern long g_race_is_single_view;
extern long g_world_render_height_scale;
extern FtAddress32 g_race_track_segments;
extern double g_race_results_panel_angle_rad;
extern FtAddress32 g_race_car_body_transforms;
extern long g_race_track_effect_emitter_count;
extern long g_race_car_arrow_bounds[14];
extern FtAddress32 g_race_car_wheel_transforms;
extern int32_t g_world_render_width_scale;
extern FtAddress32 g_race_participant_base;
extern void __cdecl ft_scene_configure_world_renderer_dimensions(int32_t width, int32_t height);
extern int32_t __cdecl ft_gfx_initialize_software_rasterizer_for_frame(uint32_t width, uint32_t height, uint32_t context);
extern void __cdecl ft_diag_debug_log(const char *message);
#include <stdlib.h>
extern void __cdecl ft_gfx_submit_empty_software_render_command_stream(void);

/* Same storage as (*(int32_t *)&g_frame_width); declaration location is part of the tested context. */

extern void ft_raster_initialize_kernels(
    uint32_t width,
    uint32_t height,
    FtAddress32 context);


extern int ft_app_process_software_render_command_stream(FtAddress32 *renderer_state);

extern int32_t ft_render_upload_graphics_palette(uint32_t palette_data);

extern uint8_t g_gfx_blended_palette[768];

extern int32_t ft_platform_create_named_memory_arena(const char *name);
extern FtAddress32 ft_platform_allocate_from_memory_arena(
    FtAddress32 arena,
    uint32_t size);
extern int32_t ft_file_write_exact_file_contents(
    const char *file_name,
    void *buffer,
    int32_t byte_count);
extern int32_t ft_platform_release_named_memory_arena(int32_t arena_index);
extern int sprintf(char *destination, const char *format, ...);


extern int32_t g_app_screenshot_sequence_number;



extern long g_game_frame_presentation_mode;
#include "platform/graphics.h"

long ft_gfx_present_frame(void);
long ft_gfx_present_frame_impl(void);
long ft_render_copy_pixels_to_graphics_surface(unsigned long source,
    unsigned long source_pitch, unsigned long source_x, unsigned long source_y,
    unsigned long width, unsigned long height, unsigned long surface_state,
    unsigned long destination_x, unsigned long destination_y);
long ft_render_flip_graphics_surface(unsigned long surface_state);



typedef struct FtByteOne { unsigned char v; } FtByteOne;

void __cdecl ft_gfx_clamp_rgb_palette_difference(const unsigned char *source_a,
    const unsigned char *source_b, unsigned char *destination, long threshold);
void __cdecl ft_gfx_blend_rgb_palette_bytes(const unsigned char *source_a,
    const unsigned char *source_b, unsigned char *destination, long factor);


int32_t __cdecl ft_gfx_configure_race_graphics_mode(void);

void __cdecl ft_gfx_configure_race_viewports_and_rasterizer(void);

int32_t ft_gfx_initialize_software_rasterizer_for_frame(
    uint32_t width,
    uint32_t height,
    FtAddress32 context);

void ft_gfx_submit_empty_software_render_command_stream(void);

void ft_gfx_upload_level_palette_and_sync_render_state(void);

void ft_gfx_submit_software_render_command11(
    int32_t x0,
    int32_t y0,
    int32_t x1,
    int32_t y1,
    uint32_t value);

void ft_gfx_submit_software_render_command1(
    int32_t x,
    int32_t y,
    uint32_t value);

uint8_t *ft_gfx_blend_rgb_palette_toward_color(
    const uint8_t *source_arg,
    int32_t red,
    int32_t green,
    int32_t blue,
    double amount,
    const int32_t *preserve_mask);

void ft_gfx_save_indexed_framebuffer_screenshot(void);

long ft_gfx_present_frame(void);

long ft_gfx_present_frame_impl(void);

void __cdecl ft_gfx_clamp_rgb_palette_difference(
    const unsigned char *source_a, const unsigned char *source_b,
    unsigned char *destination, long threshold);

void __cdecl ft_gfx_blend_rgb_palette_bytes(
    const unsigned char *source_a, const unsigned char *source_b,
    unsigned char *destination, long factor);

#endif
