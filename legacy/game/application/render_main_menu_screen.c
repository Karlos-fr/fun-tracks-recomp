/*
 * Main-menu screen, race results, previews and input defaults (0x0040B6F0-0x0040C926).
 *
 * Original file proven by its constant pool, 0x00479268-0x0047929F
 * (0.0, 1080.0, 1/60, 100.0, 240.0, 1000.0, -460.0): 0.0, 1080.0 and 240.0 are
 * also kept by the preceding file and 1000.0 by the next one (0x004792A8).
 * No duplicate separates its routines; 0040C0B0, 0040C610 and 0040C6E0 use no
 * constant.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "application/render_main_menu_screen.h"
#include "settings/game_settings.h"
#include "renderer/software_render_parameters.h"
#include "application/process_main_menu_input_and_state.h"
#include "application/update_and_render_main_menu.h"
#include "application/menu_text_tables.h"

#include "base_types.h"

#include "base_types.h"

#include "base_types.h"

void *memset(void *, int, unsigned int);

extern unsigned char g_FtObservedAbsoluteData_004BE844[20];

extern unsigned char * g_FtSoftwareFramebufferByOffset4BE840;
extern unsigned short g_FtRendererSavedMode4C5334;

 /* 00403D10 */
extern int __cdecl ft_render_measure_lft_text_width(const char *text, int font); /* 00456600 */
extern long __cdecl ft_render_lft_text(const char *text, long font, long x, long y); /* 00456790 */

#include <math.h>
#include <stdio.h>
#include "base_types.h"

extern long ft_render_configure_software_render_target(unsigned long target,
    unsigned long width, unsigned long height, unsigned long parameter4,
    unsigned long parameter5);

extern void ft_app_render_main_menu_screen(void);
extern void ft_app_render_race_results(void);
extern void ft_app_advance_and_submit_software_render_frame(void);
extern void ft_app_render_menu_world_object_preview(long object_key, long angle_delta,
    double preview_scale, long x_offset, long y_offset);

extern void ft_gfx_reset_region_node_chain(void);
extern void ft_gfx_append_region_node(int x, int logical_row, int width,
    int vertical_offset, int remap_mode);
extern void ft_gfx_render_region_node_chain_to_buffer(unsigned char *target_base,
    int row_stride_bytes);

extern FtAddress32 g_FtRendererSavedCurrentObject4C5320;

extern unsigned char g_FtObservedDataBlock_00404A40_004BE768[100];

extern uint8_t g_FtObservedAbsoluteData_004BE5F4[28];


extern FtAddress32 g_FtColorLookupTableByOffset525E64;

extern FtAddress32 g_FtActiveColorLookupTableByOffset5C80A8;

extern int32_t g_app_system_font_handles[8];

extern uint8_t g_FtObservedInitializedBlock_0047E4D8[128];

#define g_FtRendererSavedMode4C5334 (*(int16_t *)&g_FtRendererSavedMode4C5334)
#define g_FtObservedAbsoluteData_004BE844 ((uint8_t *)&g_FtObservedAbsoluteData_004BE844)
#define g_FtSoftwareFramebufferByOffset4BE840 (*(FtAddress32 *)&g_FtSoftwareFramebufferByOffset4BE840)
#define g_display_dimensions ((uint8_t *)&g_display_dimensions)
/* Language text records: 200 bytes per language, base 0x0047DFE0. */

#undef g_FtRendererSavedMode4C5334
#undef g_FtObservedAbsoluteData_004BE844
#undef g_FtSoftwareFramebufferByOffset4BE840
#undef g_display_dimensions

/*
 * Rendu logiciel du menu principal, regions de legendes et textes animes.
 *
 * Original routine range: 0x0040B6F0-0x0040C0A1
 * Original compilation unit: not established.
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include <string.h>

#include "base_types.h"

extern uint8_t g_FtObservedAbsoluteData_004BE8B0[16];

/* Keep this measured order: the current caption paths emit FLD timer /
 * FCOMP limit in all four tests. See historical/0040B6F0, unit_main_menu_20261017.
 * The required order depends on earlier declarations: since 00409F90 declares
 * the 0047DFE0 text table, the limit must come first here. */
extern uint8_t g_FtObservedAbsoluteData_004BE594[16];


extern unsigned char g_keyboard_scan_code_names[];

extern uint8_t g_FtObservedAbsoluteData_004BF550[24];

 /* 0x00403E40 */
       /* 0x004010F0 */
 /* 0x00401140 */
   /* 0x00401190 */
extern void ft_app_submit_script_player_render_placements(void);    /* 0x00410A30 */

            /* 0x00456600 */
     /* 0x00456790 */
 /* 0x00456DF0 */
/* The selected display record contains two consecutive signed dwords. */
#define FT_U32_AT(a) (*(unsigned long *)(unsigned long)(a))
#define FT_S32_AT(a) (*(long *)(unsigned long)(a))
#define FT_S16_AT(a) (*(short *)(unsigned long)(a))
#define FT_DWORD(base, off) (*(long *)(unsigned long)((base) + (off)))
#define FT_WORD(base, off) (*(short *)(unsigned long)((base) + (off)))
#define FT_BYTE(base, off) (*(unsigned char *)(unsigned long)((base) + (off)))

/* Signed /2 retains the original CDQ/SUB/SAR rounding toward zero. */
#define FtSignedHalf(value) ((value) / 2)
#define FtMenuTextBaseIndex() (FT_S32_AT((unsigned long)(g_FtObservedAbsoluteData_004BE5F4 + 24)) * 25)

#define g_FtDisplayModeIndexByOffset4BE730 (*(unsigned long *)&g_FtDisplayModeIndexByOffset4BE730)
#define g_FtColorLookupTableByOffset525E64 (*(unsigned long *)&g_FtColorLookupTableByOffset525E64)
#define g_FtActiveColorLookupTableByOffset5C80A8 (*(unsigned long *)&g_FtActiveColorLookupTableByOffset5C80A8)
#define g_display_dimensions ((unsigned char *)&g_display_dimensions)
#define g_FtObservedInitializedBlock_0047E4D8 ((unsigned char *)&g_FtObservedInitializedBlock_0047E4D8)
#define g_FtSoftwareFramebufferByOffset4BE840 ((unsigned char *)&g_FtSoftwareFramebufferByOffset4BE840)
#define g_gfx_active_level_shadow_data ((unsigned char *)&g_gfx_active_level_shadow_data)
#define g_FtRendererSavedCurrentObject4C5320 ((unsigned char *)&g_FtRendererSavedCurrentObject4C5320)
#define g_FtRendererSavedMode4C5334 ((unsigned char *)&g_FtRendererSavedMode4C5334)
#define g_FtPromptFontSlot (g_app_system_font_handles + 4)
#define g_app_system_font_handles ((unsigned char *)&g_app_system_font_handles)
#define g_FtMiniFontHandle (g_app_system_font_handles + 24)
/* Origine : 0x0040B6F0 RenderMainMenuScreen. */
/*
 * Renders the main menu screen into the software framebuffer, including the
 * object-entry captions, animated prompt rows and option-specific text blocks.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_render_main_menu_screen(void)
{
    /* Original ESP+18 holds the object count, then the first saved text. */
    union {
        long object_count;
        long saved_row_text[3];
    } row_storage;
    long object_offset;
    long display_offset;
    long selected_caption;
    long height;
    long text_width;
    long table_index;
    long row_y;
    long base_index;
    long value;
    long y_divisor;
    short text_id;
    long x;
    unsigned long object_base;
    unsigned long object_table;
    unsigned long text_pointer;
    unsigned long object_entry;
    const char *text;
    unsigned long stored_text;
    long half_width;
    long ordinal;
    /* This order restores the first caption address in ESI. Keep the real
     * caption locals together; no artificial compiler declarations are used. */
    long phase_index;
    long title_or_offset;

    phase_index = 0;
    ft_gfx_process_sound_queue_if_enabled();
    memset((void *)(unsigned long)(*(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 0x8)), 0, 64000);

    if ((*(double *)(g_FtObservedAbsoluteData_004BE844 + 12)) != 0.0) {
        goto finished;
    }

    ft_render_configure_software_render_target((*(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 0x8)), ((FtMenuDisplayDimensions *)g_display_dimensions)[g_FtDisplayModeIndexByOffset4BE730].width, ((FtMenuDisplayDimensions *)g_display_dimensions)[g_FtDisplayModeIndexByOffset4BE730].width, ((FtMenuDisplayDimensions *)g_display_dimensions)[g_FtDisplayModeIndexByOffset4BE730].height, 8);
    g_FtActiveColorLookupTableByOffset5C80A8 = g_FtColorLookupTableByOffset525E64;

    if (!((*(double *)(g_FtObservedAbsoluteData_004BE594 + 0x4)) >= 1080.0)) {
        ft_gfx_reset_region_node_chain();
        /* MSVC 4.2: order this initial store before the current-object read.
         * Later count uses stay ordinary: the original reuses incremented ECX. */
        *(long *)&row_storage.object_count = 0;
        /* Lecture ordonnee apres le compteur ; les captures suivantes sont ordinaires. */
        object_base = *(unsigned long *)g_FtRendererSavedCurrentObject4C5320;
        if (FT_DWORD(object_base, 12) > 0) {
            title_or_offset = 0;
            do {
                object_base = FT_U32_AT((unsigned long)g_FtRendererSavedCurrentObject4C5320);
                object_table = FT_U32_AT(object_base + 16);
                object_entry = FT_DWORD(object_table, title_or_offset + 12);
                if (object_entry != 0) {
                    {
                        long half_dimension, coordinate_field;
                        /* MSVC 4.2: these field snapshots and empty switches retain
                         * measured codegen; declaration order fixes the LEA operands.
                         * No switch code is emitted. See the 0040B6F0 history,
                         * caption_switch_checkpoint_20261016. */
                        text = (const char *)(unsigned long)FT_DWORD(object_entry, 14);
                        if (text != 0) {
                            table_index = FT_WORD(object_entry, 22);
                            display_offset = ((long)g_FtDisplayModeIndexByOffset4BE730) << 3;
                            half_dimension = FtSignedHalf(FT_S32_AT((unsigned long)g_display_dimensions + display_offset));
                            coordinate_field = FT_WORD(object_entry,18);
                            switch(coordinate_field) { default: ; }
                            x = coordinate_field + half_dimension - 13;
                            half_dimension = FT_S32_AT((unsigned long)g_display_dimensions + display_offset+4);
                            coordinate_field = FT_WORD(object_entry,20);
                            switch(coordinate_field){default: ;}
                            half_dimension = FtSignedHalf(half_dimension);
                            switch(object_entry){default: ;}
                            object_entry = coordinate_field + half_dimension;
                            switch(coordinate_field){default: ;}
                            y_divisor = 19;
                            
                            ft_gfx_append_region_node(x, (long)object_entry / y_divisor, ft_render_measure_lft_text_width(text, FT_S32_AT((unsigned long)g_app_system_font_handles + table_index * 4)), (long)object_entry % y_divisor - 12, 0);
                        }
                    }

                    object_base = FT_U32_AT((unsigned long)g_FtRendererSavedCurrentObject4C5320);
                    object_entry = FT_U32_AT(object_base + 16) + title_or_offset;
                    if ((object_table = FT_DWORD(object_entry,0)) != 0) {
                        long selected_row_height;
                        /* Measured register reuse: selected_caption is the entry,
                         * object_offset its X and text_width the display offset then Y. */
                        text_pointer = FT_DWORD(object_table,0);
                        selected_caption = (text_pointer - FT_DWORD(object_entry, 4)) << 4;
                        selected_caption = selected_caption + selected_caption * 2 + FT_DWORD(object_entry, 12);
                        text_width = ((long)g_FtDisplayModeIndexByOffset4BE730) << 3;
                        table_index = FT_WORD(selected_caption,70);
                        switch(row_y = FT_WORD(selected_caption,68)){default: ;}
                        object_offset = FT_WORD(selected_caption, 66) + FtSignedHalf(FT_S32_AT((unsigned long)g_display_dimensions + text_width)) - 13;
                        text_width = row_y + FtSignedHalf(FT_S32_AT((unsigned long)g_display_dimensions + text_width+4));
                        switch(row_y){default: ;}
                        selected_row_height = 19;
                        
                        ft_gfx_append_region_node(object_offset, text_width / selected_row_height, ft_render_measure_lft_text_width((const char *)(unsigned long)FT_DWORD(selected_caption, 62), FT_S32_AT((unsigned long)g_app_system_font_handles + table_index * 4)), text_width % selected_row_height - 12, 1);
                    } else {
                        object_entry = FT_DWORD(object_entry, 22);
                        if (object_entry != 0) {
                            if (FT_WORD(object_entry, 20) == 3) {
                                base_index = FT_BYTE(FT_DWORD(object_entry, 4), 0);
                                text = (const char *)(unsigned long)FT_U32_AT((unsigned long)g_keyboard_scan_code_names + base_index * 4);
                            } else {
                                text = (const char *)(unsigned long)FT_DWORD(object_entry, 4);
                            }
                            /* X reuses object_offset and the font index reuses value:
                             * this restores the original EDI/ECX allocation. */
                            display_offset = ((long)g_FtDisplayModeIndexByOffset4BE730) << 3;
                            object_offset = FT_WORD(object_entry, 8) + FtSignedHalf(FT_S32_AT((unsigned long)g_display_dimensions + display_offset)) - 13;
                            row_y = FT_WORD(object_entry, 10) + FtSignedHalf(FT_S32_AT(((unsigned long)g_display_dimensions + 4) + display_offset));
                            value = FT_WORD(object_entry, 12);
                            /* The caption address is consumed. Keep its numeric Y
                             * through the two measurement paths, as in the ASM;
                             * this prevents MSVC from folding their calls together. */
                            object_entry = row_y;
                            if (FT_S16_AT((unsigned long)g_FtRendererSavedMode4C5334) == 1) {
                                long alternate_row_height;
                                alternate_row_height = 19;
                                ft_gfx_append_region_node(object_offset, (long)object_entry / alternate_row_height, ft_render_measure_lft_text_width("WWW|",FT_S32_AT((unsigned long)g_app_system_font_handles + value * 4)), (long)object_entry % alternate_row_height - 12, 1);
                            } else {
                                long regular_row_height;
                                regular_row_height = 19;
                                ft_gfx_append_region_node(object_offset, (long)object_entry / regular_row_height, ft_render_measure_lft_text_width(text, FT_S32_AT((unsigned long)g_app_system_font_handles + value * 4)), (long)object_entry % regular_row_height - 12, 1);
                            }
                        }
                    }
                }
                title_or_offset += 28;
                ++row_storage.object_count;
            } while (FT_DWORD(FT_U32_AT((unsigned long)g_FtRendererSavedCurrentObject4C5320), 12) > row_storage.object_count);
        }
        goto after_object_list;
    }

    /* The original truncates before signed integer division. */
    phase_index = (long)((*(double *)(g_FtObservedAbsoluteData_004BE594 + 0x4)) - 1080.0) / 168;
    ft_gfx_reset_region_node_chain();
    text_id = FT_S16_AT((unsigned long)g_FtObservedInitializedBlock_0047E4D8 + phase_index * 8);
    if (text_id >= 0) {
        base_index = FT_S32_AT((unsigned long)(g_FtObservedAbsoluteData_004BE5F4 + 24));
        base_index += base_index * 4;
        base_index += base_index * 4;
        value = (long)text_id + base_index * 2;
        ft_gfx_append_region_node(11, 3, ft_render_measure_lft_text_width((const char *)(unsigned long)(title_or_offset = FT_U32_AT((unsigned long)((unsigned char *)&g_menu_texts_by_language) + value * 4)), FT_S32_AT((unsigned long)g_FtPromptFontSlot)), 5, 0);
    }

    row_y = 123;
    stored_text = (unsigned long)&row_storage.saved_row_text[2];
    table_index = phase_index * 8 + ((unsigned long)g_FtObservedInitializedBlock_0047E4D8 + 6);
    do {
        text_id = FT_S16_AT(table_index);
        if (text_id >= 0) {
            text = (const char *)(unsigned long)FT_U32_AT((unsigned long)((unsigned char *)((unsigned char *)&g_menu_texts_by_language + 0x4b0)) + (long)text_id * 4);
            *(long *)(unsigned long)stored_text = (long)(unsigned long)text;
            text_width = ft_render_measure_lft_text_width(text, FT_S32_AT((unsigned long)g_app_system_font_handles + 12));
            ft_gfx_append_region_node(283 - text_width, row_y / 19, text_width, row_y % 19 - 12, 1);
        }
        row_y += 19;
        stored_text -= 4;
        table_index -= 2;
    } while (row_y != 180);
    ft_gfx_render_region_node_chain_to_buffer((*(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 0x8)), FT_U32_AT((unsigned long)g_display_dimensions + ((long)g_FtDisplayModeIndexByOffset4BE730) * 8));

after_object_list:
    if (FT_S32_AT((unsigned long)(g_FtObservedAbsoluteData_004BF550 + 20)) == 0) {
        if (!((*(double *)(g_FtObservedAbsoluteData_004BE594 + 0x4)) >= 1080.0)) {
            ft_gfx_render_region_node_chain_to_buffer((*(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 0x8)), FT_U32_AT((unsigned long)g_display_dimensions + ((long)g_FtDisplayModeIndexByOffset4BE730) * 8));
            ft_app_submit_script_player_render_placements();
            goto prompt_blocks;
        }
    }
    if ((*(double *)(g_FtObservedAbsoluteData_004BE594 + 0x4)) >= 1080.0) {
        if (FT_S16_AT((unsigned long)g_FtObservedInitializedBlock_0047E4D8 + phase_index * 8) >= 0) {
            ft_render_lft_text((const char *)(unsigned long)title_or_offset, FT_S32_AT((unsigned long)g_FtPromptFontSlot), 24, 74);
        }
        /* The saved-row cursor reuses object_entry and the row text reuses
         * text_pointer: this keeps the original EDI/EBX/EBP/ESI allocation. */
        row_y = 123;
        object_entry = (unsigned long)&row_storage.saved_row_text[2];
        table_index = phase_index * 8 + ((unsigned long)g_FtObservedInitializedBlock_0047E4D8 + 6);
        do {
            if (FT_S16_AT(table_index) >= 0) {
                text_pointer = *(unsigned long *)(unsigned long)object_entry;
                text_width = ft_render_measure_lft_text_width((const char *)text_pointer, FT_S32_AT((unsigned long)g_app_system_font_handles + 12));
                ft_render_lft_text((const char *)text_pointer, FT_S32_AT((unsigned long)g_app_system_font_handles + 12), 296 - text_width, row_y);
            }
            row_y += 19;
            object_entry -= 4;
            table_index -= 2;
        } while (row_y != 180);
        text_width = ft_render_measure_lft_text_width((const char *)(unsigned long)FT_U32_AT((unsigned long)((unsigned char *)((unsigned char *)&g_menu_texts_by_language + 0x4)) + FtMenuTextBaseIndex() * 8), FT_S32_AT((unsigned long)g_FtMiniFontHandle));
        ft_render_lft_text((const char *)(unsigned long)FT_U32_AT((unsigned long)((unsigned char *)((unsigned char *)&g_menu_texts_by_language + 0x4)) + FtMenuTextBaseIndex() * 8), FT_S32_AT((unsigned long)g_FtMiniFontHandle), 160 - FtSignedHalf(text_width), 191);
    }

prompt_blocks:
    if (!((*(double *)(g_FtObservedAbsoluteData_004BE594 + 0x4)) >= 1080.0)) {
        if (FT_S32_AT((unsigned long)(g_FtObservedAbsoluteData_004BF550 + 20)) != 0) {
            ft_gfx_reset_region_node_chain();
            text_width = ft_render_measure_lft_text_width((const char *)(unsigned long)FT_U32_AT((unsigned long)((unsigned char *)&g_menu_texts_by_language) + FtMenuTextBaseIndex() * 8), FT_S32_AT((unsigned long)g_FtPromptFontSlot));
            half_width = FtSignedHalf(text_width);
            ft_gfx_append_region_node(147 - half_width, 4, text_width, 2, 0);
            ft_gfx_render_region_node_chain_to_buffer((*(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 0x8)), FT_U32_AT((unsigned long)g_display_dimensions + ((long)g_FtDisplayModeIndexByOffset4BE730) * 8));
            ft_render_lft_text((const char *)(unsigned long)FT_U32_AT((unsigned long)((unsigned char *)&g_menu_texts_by_language) + FtMenuTextBaseIndex() * 8), FT_S32_AT((unsigned long)g_FtPromptFontSlot), 160 - half_width, 90);
        }
        if (FT_U32_AT((g_FtObservedDataBlock_00404A40_004BE768 + 64) + 24) == FT_U32_AT((unsigned long)g_FtRendererSavedCurrentObject4C5320)) {
            ft_gfx_reset_region_node_chain();
            text_width = ft_render_measure_lft_text_width((const char *)(unsigned long)FT_U32_AT((unsigned long)((unsigned char *)((unsigned char *)&g_menu_texts_by_language + 0xbc)) + FtMenuTextBaseIndex() * 8), FT_S32_AT((unsigned long)g_app_system_font_handles + 12));
            half_width = FtSignedHalf(text_width);
            ft_gfx_append_region_node(147 - half_width, 3, text_width, 1, 1);
            ft_gfx_render_region_node_chain_to_buffer((*(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 0x8)), FT_U32_AT((unsigned long)g_display_dimensions + ((long)g_FtDisplayModeIndexByOffset4BE730) * 8));
            ft_render_lft_text((const char *)(unsigned long)FT_U32_AT((unsigned long)((unsigned char *)((unsigned char *)&g_menu_texts_by_language + 0xbc)) + FtMenuTextBaseIndex() * 8), FT_S32_AT((unsigned long)g_app_system_font_handles + 12), 160 - half_width, 70);
        } else if (FT_U32_AT((g_FtObservedDataBlock_00404A40_004BE768 + 64) + 28) == FT_U32_AT((unsigned long)g_FtRendererSavedCurrentObject4C5320)) {
            ft_gfx_reset_region_node_chain();
            text_width = ft_render_measure_lft_text_width((const char *)(unsigned long)FT_U32_AT((unsigned long)((unsigned char *)((unsigned char *)&g_menu_texts_by_language + 0xc0)) + FtMenuTextBaseIndex() * 8), FT_S32_AT((unsigned long)g_app_system_font_handles + 12));
            half_width = FtSignedHalf(text_width);
            ft_gfx_append_region_node(147 - half_width, 3, text_width, 1, 1);
            ft_gfx_render_region_node_chain_to_buffer((*(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 0x8)), FT_U32_AT((unsigned long)g_display_dimensions + ((long)g_FtDisplayModeIndexByOffset4BE730) * 8));
            ft_render_lft_text((const char *)(unsigned long)FT_U32_AT((unsigned long)((unsigned char *)((unsigned char *)&g_menu_texts_by_language + 0xc0)) + FtMenuTextBaseIndex() * 8), FT_S32_AT((unsigned long)g_app_system_font_handles + 12), 160 - half_width, 70);
        } else if (FT_U32_AT((g_FtObservedDataBlock_00404A40_004BE768 + 64) + 32) == FT_U32_AT((unsigned long)g_FtRendererSavedCurrentObject4C5320)) {
            ft_gfx_reset_region_node_chain();
            text_width = ft_render_measure_lft_text_width((const char *)(unsigned long)FT_U32_AT((unsigned long)((unsigned char *)((unsigned char *)&g_menu_texts_by_language + 0xc4)) + FtMenuTextBaseIndex() * 8), FT_S32_AT((unsigned long)g_app_system_font_handles + 12));
            half_width = FtSignedHalf(text_width);
            ft_gfx_append_region_node(147 - half_width, 3, text_width, 1, 1);
            ft_gfx_render_region_node_chain_to_buffer((*(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 0x8)), FT_U32_AT((unsigned long)g_display_dimensions + ((long)g_FtDisplayModeIndexByOffset4BE730) * 8));
            ft_render_lft_text((const char *)(unsigned long)FT_U32_AT((unsigned long)((unsigned char *)((unsigned char *)&g_menu_texts_by_language + 0xc4)) + FtMenuTextBaseIndex() * 8), FT_S32_AT((unsigned long)g_app_system_font_handles + 12), 160 - half_width, 70);
        }
        /* The menu records are read through their data block (direct loads),
         * each ordinal is used before its increment (original INC + LEA -1)
         * and the text base is read inside each call, as in the ASM. */
        if (FT_U32_AT((g_FtObservedDataBlock_00404A40_004BE768 + 64) + 4) ==FT_U32_AT((unsigned long)g_FtRendererSavedCurrentObject4C5320) ||
            FT_U32_AT((g_FtObservedDataBlock_00404A40_004BE768 + 64) + 8) == FT_U32_AT((unsigned long)g_FtRendererSavedCurrentObject4C5320)) {
            ordinal = 0;
            ft_gfx_reset_region_node_chain();
            row_y = 70;
            do {
                text_width = ft_render_measure_lft_text_width((const char *)(unsigned long)FT_U32_AT((unsigned long)((unsigned char *)((unsigned char *)&g_menu_texts_by_language + 0x78)) + (ordinal + FtMenuTextBaseIndex() * 2) * 4), FT_S32_AT((unsigned long)g_app_system_font_handles + 12));
                ft_gfx_append_region_node(147 - FtSignedHalf(text_width), row_y / 19, text_width, row_y % 19 - 12, 1);
                ++ordinal;
                row_y += 19;
            } while (row_y < 146);
            ft_gfx_render_region_node_chain_to_buffer((*(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 0x8)), FT_U32_AT((unsigned long)g_display_dimensions + ((long)g_FtDisplayModeIndexByOffset4BE730) * 8));
            ordinal = 0;
            row_y = 70;
            do {
                text_width = ft_render_measure_lft_text_width((const char *)(unsigned long)FT_U32_AT((unsigned long)((unsigned char *)((unsigned char *)&g_menu_texts_by_language + 0x78)) + (ordinal + FtMenuTextBaseIndex() * 2) * 4), FT_S32_AT((unsigned long)g_app_system_font_handles + 12));
                ft_render_lft_text((const char *)(unsigned long)FT_U32_AT((unsigned long)((unsigned char *)((unsigned char *)&g_menu_texts_by_language + 0x78)) + (ordinal + FtMenuTextBaseIndex() * 2) * 4), FT_S32_AT((unsigned long)g_app_system_font_handles + 12), 160 - FtSignedHalf(text_width), row_y);
                ++ordinal;
                row_y += 19;
            } while (row_y < 146);
        }
        if (FT_U32_AT((g_FtObservedDataBlock_00404A40_004BE768 + 64) + 12) == FT_U32_AT((unsigned long)g_FtRendererSavedCurrentObject4C5320) ||
            FT_U32_AT((g_FtObservedDataBlock_00404A40_004BE768 + 64) + 16) == FT_U32_AT((unsigned long)g_FtRendererSavedCurrentObject4C5320)) {
            ordinal = 0;
            ft_gfx_reset_region_node_chain();
            row_y = 70;
            do {
                text_width = ft_render_measure_lft_text_width((const char *)(unsigned long)FT_U32_AT((unsigned long)((unsigned char *)((unsigned char *)&g_menu_texts_by_language + 0xa0)) + (ordinal + FtMenuTextBaseIndex() * 2) * 4), FT_S32_AT((unsigned long)g_app_system_font_handles + 12));
                ft_gfx_append_region_node(147 - FtSignedHalf(text_width), row_y / 19, text_width, row_y % 19 - 12, 1);
                ++ordinal;
                row_y += 19;
            } while (row_y < 165);
            ft_gfx_render_region_node_chain_to_buffer((*(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 0x8)), FT_U32_AT((unsigned long)g_display_dimensions + ((long)g_FtDisplayModeIndexByOffset4BE730) * 8));
            ordinal = 0;
            row_y = 70;
            do {
                text_width = ft_render_measure_lft_text_width((const char *)(unsigned long)FT_U32_AT((unsigned long)((unsigned char *)((unsigned char *)&g_menu_texts_by_language + 0xa0)) + (ordinal + FtMenuTextBaseIndex() * 2) * 4), FT_S32_AT((unsigned long)g_app_system_font_handles + 12));
                ft_render_lft_text((const char *)(unsigned long)FT_U32_AT((unsigned long)((unsigned char *)((unsigned char *)&g_menu_texts_by_language + 0xa0)) + (ordinal + FtMenuTextBaseIndex() * 2) * 4), FT_S32_AT((unsigned long)g_app_system_font_handles + 12), 160 - FtSignedHalf(text_width), row_y);
                ++ordinal;
                row_y += 19;
            } while (row_y < 165);
        }
    }

restore_target:
    g_FtActiveColorLookupTableByOffset5C80A8 = FT_U32_AT((unsigned long)g_gfx_active_level_shadow_data);
    ft_render_configure_software_render_target(FT_U32_AT((unsigned long)g_FtSoftwareFramebufferByOffset4BE840), ((FtMenuDisplayDimensions *)g_display_dimensions)[g_FtDisplayModeIndexByOffset4BE730].width, ((FtMenuDisplayDimensions *)g_display_dimensions)[g_FtDisplayModeIndexByOffset4BE730].width, ((FtMenuDisplayDimensions *)g_display_dimensions)[g_FtDisplayModeIndexByOffset4BE730].height, 8);
finished:
    return;
}

#undef FT_U32_AT
#undef FT_S32_AT
#undef FT_S16_AT
#undef FT_DWORD
#undef FT_WORD
#undef FT_BYTE
#undef FtSignedHalf
#undef FtMenuTextBaseIndex
#undef g_FtDisplayModeIndexByOffset4BE730
#undef g_FtColorLookupTableByOffset525E64
#undef g_FtActiveColorLookupTableByOffset5C80A8
#undef g_display_dimensions
#undef g_FtObservedInitializedBlock_0047E4D8
#undef g_FtSoftwareFramebufferByOffset4BE840
#undef g_gfx_active_level_shadow_data
#undef g_FtRendererSavedCurrentObject4C5320
#undef g_FtRendererSavedMode4C5334
#undef g_FtPromptFontSlot
#undef g_app_system_font_handles
#undef g_FtMiniFontHandle

/*
 * Draws the five race result rows into the software framebuffer.
 *
 * Probable original compilation unit: 0x0040C0B0-0x0040C3E3
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include "base_types.h"

extern int32_t g_FtLftFontSlotLoadedByOffset5C80B0[13093];
extern void (__cdecl *g_render_default_transition_callbacks[5])(long unused, unsigned char code);

extern long ft_render_lft_text(const char *text, long font_slot, long x, long y);
extern char *ft_app_format_duration_for_race_results(double elapsed_seconds);

#define g_display_dimensions ((unsigned long (*)[2])&g_display_dimensions)
#define g_FtDisplayModeIndexByOffset4BE730 (*(unsigned long *)&g_FtDisplayModeIndexByOffset4BE730)
#define g_FtSoftwareFramebufferByOffset4BE840 (*(unsigned long *)&g_FtSoftwareFramebufferByOffset4BE840)
#define g_FtColorLookupTableByOffset525E64 (*(unsigned long *)&g_FtColorLookupTableByOffset525E64)
#define g_FtActiveColorLookupTableByOffset5C80A8 (*(unsigned long *)&g_FtActiveColorLookupTableByOffset5C80A8)
#define g_gfx_active_level_shadow_data (*(unsigned long *)&g_gfx_active_level_shadow_data)
#define g_FtBlueDarkFontHandle (*(unsigned long *)&g_app_system_font_handles[2])
/* Origine : 0x0040C0B0 RenderRaceResults. */
/*
 * Draws the five race result ranks, names and elapsed times using the
 * selected result record set.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_render_race_results(void)
{
    const char *rank_labels[5] = {
        "1",
        "2",
        "3",
        "4",
        "5"
    };
    /* Rank before ordinate preserves the original EBX/ESI allocation. */
    int row_index;
    int row_y;
    int row_number;
    int row_height;
    int next_row_y;
    unsigned long display_mode;

    /* Capture the mode once, as in the original. Keeping the dimension
     * reads in the arguments preserves MSVC 4.2's buffer load and the
     * second text-loop preheader; separate width/height locals reorder it. */
    display_mode = g_FtDisplayModeIndexByOffset4BE730;
    ft_render_configure_software_render_target((*(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 0x8)),
                                  (int)g_display_dimensions[display_mode][0],
                                  (int)g_display_dimensions[display_mode][0],
                                  g_display_dimensions[(long)display_mode][1], 8);
    g_FtActiveColorLookupTableByOffset5C80A8 = g_FtColorLookupTableByOffset525E64;

    /* Seven 120-byte result sets live in the serialized configuration.
     * Each variant has five four-byte names followed by five doubles.
     * Keep a fresh selector and font read for each text call. */
    if ((*(uint32_t *)&g_settings_menu.records_view_kind) == 0) {
        ft_gfx_reset_region_node_chain();
        row_y = 77;
        do {
            row_height = row_y % 19 - 12;
            next_row_y = row_y + 19;
            row_number = row_y / 19;
            ft_gfx_append_region_node(39, row_number, 15, row_height, 1);
            ft_gfx_append_region_node(81, row_number, 45, row_height, 1);
            ft_gfx_append_region_node(153, row_number, 102, row_height, 1);
            row_y = next_row_y;
        } while (row_y < 172);

        ft_gfx_render_region_node_chain_to_buffer((unsigned char *)((*(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 0x8))),
                                      g_display_dimensions[g_FtDisplayModeIndexByOffset4BE730][0]);
        for (row_index = 0; row_index < 5; ++row_index) {
            row_y = 77 + row_index * 19;
            ((long *)&(*(unsigned long *)((unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0 + 0x4)))[g_FtBlueDarkFontHandle * 400] = 1;
            ft_render_lft_text(rank_labels[row_index], g_FtBlueDarkFontHandle, 59, row_y);
            ft_render_lft_text(g_settings_menu.track_records[g_settings_menu.records_view_track].race.names[row_index],
                          g_FtBlueDarkFontHandle, 116, row_y);
            ft_render_lft_text(ft_app_format_duration_for_race_results(
                              g_settings_menu.track_records[g_settings_menu.records_view_track].race.times_s[row_index]),
                          g_FtBlueDarkFontHandle, 217, row_y);
            ((long *)&(*(unsigned long *)((unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0 + 0x4)))[g_FtBlueDarkFontHandle * 400] = 0;
        }
    } else {
        ft_gfx_reset_region_node_chain();
        row_y = 77;
        do {
            row_height = row_y % 19 - 12;
            next_row_y = row_y + 19;
            row_number = row_y / 19;
            ft_gfx_append_region_node(39, row_number, 15, row_height, 1);
            ft_gfx_append_region_node(81, row_number, 45, row_height, 1);
            ft_gfx_append_region_node(153, row_number, 102, row_height, 1);
            row_y = next_row_y;
        } while (row_y < 172);

        ft_gfx_render_region_node_chain_to_buffer((unsigned char *)((*(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 0x8))),
                                      g_display_dimensions[g_FtDisplayModeIndexByOffset4BE730][0]);
        for (row_index = 0; row_index < 5; ++row_index) {
            row_y = 77 + row_index * 19;
            ((long *)&(*(unsigned long *)((unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0 + 0x4)))[g_FtBlueDarkFontHandle * 400] = 1;
            ft_render_lft_text(rank_labels[row_index], g_FtBlueDarkFontHandle, 59, row_y);
            ft_render_lft_text(g_settings_menu.track_records[g_settings_menu.records_view_track].lap.names[row_index],
                          g_FtBlueDarkFontHandle, 116, row_y);
            ft_render_lft_text(ft_app_format_duration_for_race_results(
                              g_settings_menu.track_records[g_settings_menu.records_view_track].lap.times_s[row_index]),
                          g_FtBlueDarkFontHandle, 217, row_y);
            ((long *)&(*(unsigned long *)((unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0 + 0x4)))[g_FtBlueDarkFontHandle * 400] = 0;
        }
    }

    g_FtActiveColorLookupTableByOffset5C80A8 = g_gfx_active_level_shadow_data;
    display_mode = g_FtDisplayModeIndexByOffset4BE730;
    ft_render_configure_software_render_target(g_FtSoftwareFramebufferByOffset4BE840,
                                  g_display_dimensions[display_mode][0],
                                  g_display_dimensions[display_mode][0],
                                  g_display_dimensions[(long)display_mode][1], 8);
}

#undef g_display_dimensions
#undef g_FtDisplayModeIndexByOffset4BE730
#undef g_FtSoftwareFramebufferByOffset4BE840
#undef g_FtColorLookupTableByOffset525E64
#undef g_FtActiveColorLookupTableByOffset5C80A8
#undef g_gfx_active_level_shadow_data
#undef g_FtBlueDarkFontHandle

extern int sprintf(char *destination, const char *format, ...);

extern char g_race_result_time_text_buffer[32];
#define FT_RACE_RESULT_TIME_TEXT_BUFFER g_race_result_time_text_buffer
/* Origine : 0x0040C3F0 FormatDurationForRaceResults. */
char *ft_app_format_duration_for_race_results(double elapsed_seconds)
{
    int32_t minutes;
    int32_t whole_seconds;
    int32_t seconds_in_minute;
    int32_t centiseconds;

    minutes = (int32_t)(elapsed_seconds * 0.016666666666666666);
    if (minutes > 99) {
        minutes = 99;
    }

    whole_seconds = (int32_t)elapsed_seconds;
    seconds_in_minute = whole_seconds - minutes * 60;
    centiseconds = (int32_t)(
        (elapsed_seconds - (double)whole_seconds) *
        100.0);

    sprintf(
        FT_RACE_RESULT_TIME_TEXT_BUFFER,
        "%.2d:%.2d:%.2d",
        minutes,
        seconds_in_minute,
        centiseconds);
    return FT_RACE_RESULT_TIME_TEXT_BUFFER;
}

#undef FT_RACE_RESULT_TIME_TEXT_BUFFER


/*
 * Isolated menu world-object preview renderer.
 *
 * Probable original compilation unit: 0x0040C470-0x0040C5E2
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include "base_types.h"

/* This existing declaration order preserves the preview's final SIB byte. */
extern FtAddress32 g_menu_world_object_records;
extern void ft_scene_render_current_world_scene(void);

extern FtAddress32 g_world_record_pool_base;


extern long ft_scene_move_world_object(void *object_record);

extern FtAddress32 g_game_main_render_state_address;

extern FtAddress32 g_world_dword_pool1500;

#define g_FtAlias_g_FtObservedAbsoluteData_004BE5F4_004BE604 \
    (*(FtAddress32 *)(void *)(g_FtObservedAbsoluteData_004BE5F4 + 16))

#define FT_SOFTWARE_RENDER_STATE \
    ((FtMenuPreviewRenderState *)&g_software_render_parameters.world_record_pool_base)

#define g_FtSoftwareRasterizerCoordinateLimit (*(long *)&g_FtRendererClipMaximumXFixed)
#define g_FtSoftwareFramebufferByOffset4BE840 (*(FtAddress32 *)&g_FtSoftwareFramebufferByOffset4BE840)
#define g_FtDisplayModeIndexByOffset4BE730 (*(unsigned long *)&g_FtDisplayModeIndexByOffset4BE730)
#define g_FtObservedAbsoluteData_004BE5F4 ((unsigned char *)&g_FtObservedAbsoluteData_004BE5F4)
/* Origine : 0x0040C470 RenderMenuWorldObjectPreview. */
/*
 * Selects a menu world-object slot, prepares a centered software-render
 * viewport, updates the preview object transform and submits one render pass.
 *
 * Parameters:
 *   object_key: key searched in the menu preview table.
 *   angle_delta: value added to the selected object field at offset 20.
 *   preview_scale: divisor used for the two render-state double fields.
 *   x_offset: framebuffer byte offset added after centering.
 *   y_offset: framebuffer row multiplier before centering.
 * Returns: nothing.
 */
void ft_app_render_menu_world_object_preview(
    long object_key,
    long angle_delta,
    double preview_scale,
    long x_offset,
    long y_offset)
{
    /* Local order preserves the original lookup registers in MSVC 4.2. */
    long slot_index;
    int display_width;
    FtAddress32 object_records;
    long converted_value;
    int selected_slot;
    FtAddress32 search_cursor;
    FtAddress32 framebuffer_offset;
    FtAddress32 object_offset;
    long display_height;

    slot_index = 0;
    search_cursor = g_FtAlias_g_FtObservedAbsoluteData_004BE5F4_004BE604 + 8;
    do {
        if (*(long *)(uintptr_t)search_cursor == object_key) {
            selected_slot = slot_index;
            break;
        }
        search_cursor += 20;
        ++slot_index;
    } while (slot_index < 11);

    if (slot_index == 11) {
        selected_slot = 0;
    }

    g_software_render_parameters.world_record_pool_base = g_world_record_pool_base;
    display_width =
        (long)((FtDisplayDimensions *)g_display_dimensions)[g_FtDisplayModeIndexByOffset4BE730].width;
    display_height =
        (long)((FtDisplayDimensions *)g_display_dimensions)[g_FtDisplayModeIndexByOffset4BE730].height;
    framebuffer_offset = display_width * y_offset;
    framebuffer_offset -= (display_height * display_width) / 2;
    framebuffer_offset -= display_width / 2;
    framebuffer_offset += g_FtSoftwareFramebufferByOffset4BE840;
    /* Keep the final X addition in the publications, and the viewport fields
     * in address order: MSVC 4.2 then retains the original store schedule. */
    --display_height;
    g_software_render_parameters.workspace_a = x_offset + framebuffer_offset;
    g_software_render_parameters.level_shadow_data = g_gfx_active_level_shadow_data;
    --display_width;
    g_software_render_parameters.workspace_b = x_offset + framebuffer_offset;

    /* The literals at 00479290/00479298 let MSVC overlap the second division
     * with the first conversion; byte-block views inhibit that schedule. */
    converted_value =
        (long)(240.0 / preview_scale +
               1000.0);
    g_software_render_parameters.viewport_left = 0;
    g_software_render_parameters.viewport_top = 0;
    g_software_render_parameters.viewport_right = display_width;
    g_software_render_parameters.viewport_bottom = display_height;
    *(double *)(uintptr_t)(g_game_main_render_state_address + 8) =
        (double)converted_value;

    converted_value =
        (long)(-460.0 / preview_scale + 1000.0);
    *(double *)(uintptr_t)(g_game_main_render_state_address + 16) =
        (double)converted_value;

    object_offset = (FtAddress32)(selected_slot << 5);
    object_records = g_menu_world_object_records;
    *(long *)(uintptr_t)(object_records + object_offset + 20) += angle_delta;
    object_records = g_menu_world_object_records;
    if (*(long *)(uintptr_t)(object_records + object_offset + 20) >= 3600) {
        *(long *)(uintptr_t)(object_records + object_offset + 20) -= 3600;
    }

    ft_scene_move_world_object((void *)(uintptr_t)(g_menu_world_object_records + object_offset));
    *(FtAddress32 *)(uintptr_t)g_world_dword_pool1500 =
        *(FtAddress32 *)(uintptr_t)(g_menu_world_object_records + object_offset);
    *(long *)(uintptr_t)(g_game_main_render_state_address + 96) = 1;
    g_FtSoftwareRasterizerCoordinateLimit = 76800;
    ft_scene_render_current_world_scene();
    SubmitSoftwareRenderState40C5F0((FtAddress32 *)FT_SOFTWARE_RENDER_STATE);
}

extern int FtSoftwareRenderDispatcherEntry44F219(void);

// FUNCTION: FUNWIN 0x0040C5F0
/* Submit a software-render state to the rasterizer dispatcher, which takes
 * it in ESI and returns its result in EAX. A C function with an __asm block:
 * the compiler's EBP frame, its ESI/EDI saves and the reload of the result
 * are the original bytes, and like the original it has no FPO record. */
int SubmitSoftwareRenderState40C5F0(FtAddress32 *state)
{
    int result;

    __asm {
        push esi
        push edi
        mov esi, state
        call FtSoftwareRenderDispatcherEntry44F219
        mov result, eax
        pop edi
        pop esi
    }
    return result;
}

#undef g_FtAlias_g_FtObservedAbsoluteData_004BE5F4_004BE604
#undef FT_SOFTWARE_RENDER_STATE
#undef g_FtSoftwareRasterizerCoordinateLimit
#undef g_FtSoftwareFramebufferByOffset4BE840
#undef g_FtDisplayModeIndexByOffset4BE730
#undef g_FtObservedAbsoluteData_004BE5F4

#include "reconstruction/absolute_symbols.h"

/*
 * Advance the active render sequence and submit its software-render state.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "reconstruction/absolute_symbols.h"

extern FtAddress32 ft_app_build_software_render_command_stream_by_index(
    int32_t command_index);

extern uint32_t g_FtDisplayModeIndexByOffset4BE730;
extern int32_t g_FtRendererClipMaximumXFixed;
extern int32_t g_render_sequence_record_index;
extern FtAddress32 g_gfx_active_level_shadow_data;
extern FtAddress32 g_render_sequence_record_table;
extern int32_t g_render_sequence_frame_index;
extern int32_t g_render_sequence_record_table_byte_size;
extern FtAddress32 g_software_render_shared_workspace;

#define FT_DISPLAY_DIMENSIONS ((FtDisplayDimensions *)g_display_dimensions)
#define FT_DISPLAY_MODE_INDEX g_FtDisplayModeIndexByOffset4BE730
#define FT_SOFTWARE_RENDER_STATE \
    ((FtSoftwareRenderState *)&g_software_render_parameters.world_record_pool_base)
#define FT_VIEWPORT_LEFT (*(volatile int32_t *)&g_software_render_parameters.viewport_left)
#define FT_VIEWPORT_TOP (*(volatile int32_t *)&g_software_render_parameters.viewport_top)
#define FT_RASTERIZER_COORDINATE_LIMIT \
    (*(volatile int32_t *)&g_FtRendererClipMaximumXFixed)
#define FT_SEQUENCE_RECORD_INDEX g_render_sequence_record_index
#define FT_ACTIVE_LEVEL_SHADOW_DATA g_gfx_active_level_shadow_data
#define FT_SEQUENCE_RECORD_TABLE g_render_sequence_record_table
#define FT_SEQUENCE_FRAME_INDEX g_render_sequence_frame_index
#define FT_SEQUENCE_RECORD_TABLE_BYTE_SIZE \
    g_render_sequence_record_table_byte_size
#define FT_RENDER_SHARED_WORKSPACE \
    (*(FtAddress32 *)&g_software_render_shared_workspace)
/* Origine : 0x0040C610 AdvanceAndSubmitSoftwareRenderFrame. */
/* Advance one frame, wrap the sequence, then submit the viewport and buffers.
 * Parameters: none. Returns: nothing.
 */
void ft_app_advance_and_submit_software_render_frame(void)
{
    long *record_table;
    long *record;
    long record_index;
    long record_offset;
    long frame_index;
    long command_index;
    unsigned long mode_index;
    FtAddress32 workspace;

    (void)ft_gfx_process_sound_queue_if_enabled();

    record_index = FT_SEQUENCE_RECORD_INDEX;
    record_table = (long *)(uintptr_t)FT_SEQUENCE_RECORD_TABLE;
    frame_index = FT_SEQUENCE_FRAME_INDEX;
    record_offset = record_index * 3;
    record = &record_table[record_offset];
    command_index = record[0] + frame_index;

    ++FT_SEQUENCE_FRAME_INDEX;
    if (record[1] == FT_SEQUENCE_FRAME_INDEX) {
        FT_SEQUENCE_FRAME_INDEX = 0;
        ++FT_SEQUENCE_RECORD_INDEX;
        if ((FT_SEQUENCE_RECORD_TABLE_BYTE_SIZE / 12) ==
            FT_SEQUENCE_RECORD_INDEX) {
            FT_SEQUENCE_RECORD_INDEX = 0;
        }
    }

    FT_SOFTWARE_RENDER_STATE->command_stream =
        ft_app_build_software_render_command_stream_by_index(command_index);
    /* Preserve the workspace read after the command/shadow stores. */
    workspace = *(FtAddress32 *)&FT_RENDER_SHARED_WORKSPACE;
    FT_SOFTWARE_RENDER_STATE->workspace_a = workspace;
    FT_SOFTWARE_RENDER_STATE->workspace_b = workspace;
    FT_SOFTWARE_RENDER_STATE->level_shadow_data = FT_ACTIVE_LEVEL_SHADOW_DATA;
    FT_VIEWPORT_LEFT = 0;
    FT_VIEWPORT_TOP = 0;
    mode_index = FT_DISPLAY_MODE_INDEX;
    FT_SOFTWARE_RENDER_STATE->viewport_right =
        (long)FT_DISPLAY_DIMENSIONS[mode_index].width - 1;
    FT_SOFTWARE_RENDER_STATE->viewport_bottom =
        (long)FT_DISPLAY_DIMENSIONS[mode_index].height - 1;
    /* This source position preserves MSVC 4.2 scheduling of the final push. */
    FT_RASTERIZER_COORDINATE_LIMIT = 81664;
    SubmitSoftwareRenderState40C5F0((FtAddress32 *)FT_SOFTWARE_RENDER_STATE);
}

#undef FT_DISPLAY_DIMENSIONS
#undef FT_DISPLAY_MODE_INDEX
#undef FT_SOFTWARE_RENDER_STATE
#undef FT_VIEWPORT_LEFT
#undef FT_VIEWPORT_TOP
#undef FT_RASTERIZER_COORDINATE_LIMIT
#undef FT_SEQUENCE_RECORD_INDEX
#undef FT_ACTIVE_LEVEL_SHADOW_DATA
#undef FT_SEQUENCE_RECORD_TABLE
#undef FT_SEQUENCE_FRAME_INDEX
#undef FT_SEQUENCE_RECORD_TABLE_BYTE_SIZE
#undef FT_RENDER_SHARED_WORKSPACE

#include "application/record_bank_initialization.h"
#include "application/record_bank_initialization_symbols.h"

#undef g_display_dimensions


/* Origine : 0x0040C6E0 InitializeInputDefaults. */
/*
 * Remet les réglages des menus (g_settings_menu) à leurs valeurs par défaut : options, voitures,
 * noms PL1 et PL2, touches des deux joueurs, langue française.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_initialize_input_defaults(void)
{
    long index;
    g_settings_menu.version = 31;
    g_settings_menu.is_two_players = 0;
    g_settings_menu.game_mode = 0;
    g_settings_menu.difficulty = 0;
    g_settings_menu.is_ghost_car_enabled = 1;
    g_settings_menu.has_obstacles = 1;
    g_settings_menu.unused_after_obstacles = 1;
    g_settings_menu.participant_cars[0] = 0;
    g_settings_menu.participant_cars[1] = 2;
    g_settings_menu.participant_cars[2] = 3;
    g_settings_menu.participant_cars[3] = 4;
    g_settings_menu.participant_cars[4] = 5;
    g_settings_menu.participant_cars[5] = 7;
    g_settings_menu.participant_cars[6] = 8;
    g_settings_menu.participant_cars[7] = 8;
    g_settings_menu.unused_after_cars = 0;
    g_settings_menu.player_cars[0] = 0;
    g_settings_menu.player_cars[1] = 0;
    /* Neuf mots à 1 dans l'original : les huit boîtes de vitesses, puis celle du joueur 2. */
    for (index = 0; index < FT_SETTINGS_PARTICIPANT_COUNT_MAX; ++index) {
        g_settings_menu.participant_gearboxes[index] = 1;
    }
    g_settings_menu.player2_gearbox = 1;
    g_settings_menu.participant_names[0][0] = 'P';
    g_settings_menu.participant_names[0][1] = 'L';
    g_settings_menu.participant_names[0][2] = '1';
    g_settings_menu.participant_names[0][3] = 0;
    g_settings_menu.player2_name[0] = 'P';
    g_settings_menu.player2_name[1] = 'L';
    g_settings_menu.player2_name[2] = '2';
    g_settings_menu.player2_name[3] = 0;
    g_settings_menu.track_index = 0;
    g_settings_menu.cd_track = 0;
    g_settings_menu.is_cd_music_enabled = 1;
    g_settings_menu.sfx_volume = 10;
    g_settings_menu.screen_size = 3;
    g_settings_menu.view_size_index = 0;
    g_settings_menu.resolution = 0;
    g_settings_menu.is_mip_mapping_enabled = 0;
    g_settings_menu.has_perspective_polygons = 0;
    g_settings_menu.has_skid_marks = 1;
    g_settings_menu.has_smoke = 1;
    g_settings_menu.unused_after_smoke[0] = 2;
    g_settings_menu.unused_after_smoke[1] = 2;
    g_settings_menu.player_controls[0] = 0;
    g_settings_menu.player_controls[1] = 0;
    g_settings_menu.player_auto_accelerate[0] = 0;
    g_settings_menu.player_auto_accelerate[1] = 0;
    for (index = 0; index < FT_SETTINGS_PARTICIPANT_COUNT_MAX; ++index) {
        g_settings_menu.participant_order[index] = index;
    }
    g_settings_menu.unused_after_participant_count = 0;
    g_settings_menu.participant_controls[0] = 0;
    g_settings_menu.participant_count = 1;
    for (index = 1; index < FT_SETTINGS_PARTICIPANT_COUNT_MAX; ++index) {
        g_settings_menu.participant_controls[index] = 1;
    }
    g_settings_menu.key_bindings[0][0] = 0xcb; /* joueur 1, gauche : flèche gauche */
    g_settings_menu.key_bindings[0][1] = 0xcd; /* joueur 1, droite : flèche droite */
    g_settings_menu.key_bindings[0][2] = 0xc8; /* joueur 1, accélérer : flèche haut */
    g_settings_menu.key_bindings[0][3] = 0xd0; /* joueur 1, freiner : flèche bas */
    g_settings_menu.key_bindings[0][4] = 0x35; /* joueur 1, rapport + : / */
    g_settings_menu.key_bindings[0][5] = 0x34; /* joueur 1, rapport - : . */
    g_settings_menu.key_bindings[0][6] = 0x36; /* joueur 1, turbo : Maj droite */
    g_settings_menu.key_bindings[0][7] = 0x28; /* joueur 1, rétroviseur : ' */
    g_settings_menu.key_bindings[1][0] = 0x2e; /* joueur 2, gauche : C */
    g_settings_menu.key_bindings[1][1] = 0x30; /* joueur 2, droite : B */
    g_settings_menu.key_bindings[1][2] = 0x21; /* joueur 2, accélérer : F */
    g_settings_menu.key_bindings[1][3] = 0x2f; /* joueur 2, freiner : V */
    g_settings_menu.key_bindings[1][4] = 0x2a; /* joueur 2, rapport + : Maj gauche */
    g_settings_menu.key_bindings[1][5] = 0x1d; /* joueur 2, rapport - : Ctrl gauche */
    g_settings_menu.key_bindings[1][6] = 0x2c; /* joueur 2, turbo : Z */
    g_settings_menu.key_bindings[1][7] = 0x1f; /* joueur 2, rétroviseur : S */
    g_settings_menu.unused_after_key_bindings[0] = 0;
    g_settings_menu.unused_after_key_bindings[1] = 0;
    g_settings_menu.unused_texts[0][0] = 'G';
    g_settings_menu.unused_texts[0][1] = '1';
    g_settings_menu.unused_texts[0][2] = 0;
    g_settings_menu.unused_texts[1][0] = '1';
    g_settings_menu.unused_texts[1][1] = '2';
    g_settings_menu.unused_texts[1][2] = 0;
    g_settings_menu.records_view_track = 0;
    g_settings_menu.records_view_kind = 0;
    g_settings_menu.unlocked_bonus_car_count = 0;
    g_settings_menu.is_last_bonus_car_unlocked = 0;
    g_settings_menu.cleared_on_menu_reset = 0;
    g_settings_menu.language = 5;
}

