/*
 * Interface du dessin du menu pause et declarations de ses donnees.
 * Les definitions des globales restent dans pause_menu_overlay.c.
 *
 * Original compilation unit: not established.
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#ifndef FUNTRACKS_PAUSE_MENU_OVERLAY_H
#define FUNTRACKS_PAUSE_MENU_OVERLAY_H

#include "reconstruction/absolute_symbols.h"

extern int sprintf(char *destination, const char *format, ...);
extern long ft_render_configure_software_render_target(
    void *buffer, long width, long pitch, long height,
    long bits_per_pixel);
extern long ft_render_measure_lft_text_width(const char *text, long font);
extern void ft_gfx_append_region_node(
    long x, long row, long width, long vertical_offset, long remap_mode);
extern void ft_gfx_render_region_node_chain_to_buffer(void *buffer, long pitch);
extern void ft_gfx_reset_region_node_chain(void);
extern long ft_render_lft_text(
    const char *text, long font, long x, long y);
extern void ft_render_software_renderer_dispatch1c(
    unsigned long resource, const long *position, unsigned long transform);
extern void ft_gfx_composite_indexed_rect_with_lookup(
    void *source, long source_x, long source_y,
    long width, long height, unsigned long destination,
    long destination_x, long destination_y,
    unsigned long renderer_state, long source_pitch,
    long destination_pitch);

extern char g_app_localized_pause_menu_texts[6][7][30];
extern unsigned long g_FtColorLookupTableByOffset525E64;
extern long g_race_game_mode;
extern uint8_t g_FtObservedAbsoluteData_005285E0[536];
extern long g_race_cd_track_number;
extern long g_race_network_mode;
extern long g_race_championship_retries_left;
extern long g_app_system_font_handles[8];
extern long g_race_results_screen_step;
extern long g_race_pause_menu_selection;
extern unsigned long g_FtRaceLargeWorkBufferByOffset563D40;
extern long g_race_is_results_retry_taken;
extern long g_race_pause_restart_ticks;
extern unsigned long g_race_color_blend_table;
extern unsigned long g_FtActiveColorLookupTableByOffset5C80A8;
extern int32_t g_FtLftFontSlotLoadedByOffset5C80B0[13093];

void ft_app_render_pause_menu_overlay(void);

#endif /* FUNTRACKS_PAUSE_MENU_OVERLAY_H */
