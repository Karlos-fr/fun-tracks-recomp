/*
 * Main-menu frame update and software resource drawing (0x00409F90-0x0040B6E2).
 *
 * Original file proven by its constant pool, 0x004791B0-0x00479267
 * (1080.0, 0.0, 1278.0 ... 240.0, with a float 0.0f): 1080.0, 0.0 and 1278.0
 * are also kept by the preceding file, 0.0, 1080.0 and 240.0 by the next one.
 * 0040B670 and 0040B6A0 use no constant and stay with 00409F90.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "application/update_and_render_main_menu.h"
#include "settings/game_settings.h"
#include "application/process_main_menu_input_and_state.h"
#include "application/render_main_menu_screen.h"
#include "audio/cd_audio.h"
#include "application/menu_text_tables.h"

#include "base_types.h"

#include "base_types.h"

extern int sprintf(char *destination, const char *format, ...);

#include "reconstruction/absolute_symbols.h"

extern int32_t g_FtCheatStateDirtyFlagByOffset4BE58C;
extern int32_t g_FtCheatIndexOrderByOffset4BE6E0[11];
extern int32_t g_FtCheatSelectionRefreshFlagByOffset4BE728;
extern int32_t g_FtCheatIndexCountByOffset4BE858;

/*
 * Advance the active render sequence and submit its software-render state.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "reconstruction/absolute_symbols.h"

extern int32_t ft_gfx_process_sound_queue_if_enabled(void);

extern uint32_t g_FtDisplayModeIndexByOffset4BE730;
extern FtAddress32 g_gfx_active_level_shadow_data;
extern FtAddress32 g_software_render_shared_workspace;

/*
 * Processes runtime input for the main menu and related menu states.
 *
 * Probable original compilation unit: 0x004095F0-0x00409ED0
 * Compiler profile: MSVC 4.2 /O2
 */

extern unsigned char g_FtObservedAbsoluteData_004BE594[16];
extern unsigned char g_FtObservedAbsoluteData_004BE844[20];
/* Storage owners referenced by address (no original number left in code).
 * MSVC 4.2 allocates registers from the count of names declared before a
 * routine: each new name here is balanced by a removed unused one or by a
 * parameter of FtRaceResultsCompilationContext (see the unit manifest). */
extern unsigned char g_FtObservedDataBlock_00404A40_004BE768[100];
/* This declaration order restores the menu-gate loads and the secondary-list
 * owner reload under MSVC 4.2 /O2 /G5; all neighboring bodies stay unchanged. */

extern unsigned char * g_FtSoftwareFramebufferByOffset4BE840;
extern unsigned short g_FtRendererSavedMode4C5334;

extern unsigned char g_FtObservedAbsoluteData_004BE578[20];


 /* 00403D10 */
extern int __cdecl ft_render_measure_lft_text_width(const char *text, int font); /* 00456600 */
extern long __cdecl ft_render_lft_text(const char *text, long font, long x, long y); /* 00456790 */

#define g_FtCheatStateDirtyFlagByOffset4BE58C (*(int *)&g_FtCheatStateDirtyFlagByOffset4BE58C)
#define g_FtCheatIndexCountByOffset4BE858 (*(int *)&g_FtCheatIndexCountByOffset4BE858)
#define g_FtCheatSelectionRefreshFlagByOffset4BE728 (*(int *)&g_FtCheatSelectionRefreshFlagByOffset4BE728)

#undef g_FtCheatStateDirtyFlagByOffset4BE58C
#undef g_FtCheatIndexCountByOffset4BE858
#undef g_FtCheatSelectionRefreshFlagByOffset4BE728

#include <math.h>
#include <stdio.h>
#include "base_types.h"

/*
 * Mise a jour et rendu de l'ecran principal de menu.
 *
 * Probable original compilation unit: 0x00409F90-0x0040B6A0
 * Known local compiler profile: MSVC 4.2 /O2 /G5
 */
#define FT_I(addr) (*(long *)(uintptr_t)(addr))
#define FT_U(addr) (*(unsigned long *)(uintptr_t)(addr))
#define FT_S(addr) (*(short *)(uintptr_t)(addr))
#define FT_US(addr) (*(unsigned short *)(uintptr_t)(addr))
#define FT_B(addr) (*(unsigned char *)(uintptr_t)(addr))

extern long ft_render_configure_software_render_target(unsigned long target,
    unsigned long width, unsigned long height, unsigned long parameter4,
    unsigned long parameter5);

extern int32_t ft_app_draw_software_resource_at_pixel_position(unsigned long resource,
    long x, long y);
extern int32_t ft_app_draw_software_resource_at_pixel_position_with_transform(
    unsigned long resource, long x, long y, float scale, float angle);
extern void ft_app_render_main_menu_screen(void);
extern void ft_app_render_race_results(void);
extern void ft_app_advance_and_submit_software_render_frame(void);
extern long ft_render_software_renderer_dispatch20(unsigned long descriptor, unsigned long resource);
extern void ft_app_render_menu_world_object_preview(long object_key, long angle_delta,
    double preview_scale, long x_offset, long y_offset);
extern void ft_sys_reset_menu_input_and_selection_state(void);

extern void ft_sys_set_input_counter_and_rate_b_on_code6(long a, long b);
extern void ft_gfx_reset_region_node_chain(void);
extern void ft_gfx_append_region_node(int x, int logical_row, int width,
    int vertical_offset, int remap_mode);
extern void ft_gfx_render_region_node_chain_to_buffer(unsigned char *target_base,
    int row_stride_bytes);
extern void ft_gfx_composite_indexed_rect_with_lookup(unsigned long source,
    int source_x, int source_y, int source_right, int source_bottom,
    unsigned long destination, int destination_x, int destination_y,
    unsigned long color_lookup, int source_stride, int destination_stride);
extern int ft_app_exchange_direct_play_session(int *state, unsigned char *record);
extern void ft_app_process_multiplayer_sync_stage2(void *state, void *record);

extern FtAddress32 g_FtRendererSavedCurrentObject4C5320;

extern double g_frame_delta_time;

extern int32_t g_application_clock_milliseconds;

extern int32_t g_net_active_direct_play_player_count;

extern uint8_t g_FtObservedAbsoluteData_004BA9E8[264];
extern uint8_t g_FtObservedAbsoluteData_004C5336[4];
extern uint8_t g_FtObservedAbsoluteData_004BF550[24];
extern uint8_t g_menu_resource_descriptor[32];

extern uint8_t g_FtObservedAbsoluteData_004BE820[12];

extern uint8_t g_FtObservedAbsoluteData_004BF570[12];
extern uint8_t g_FtObservedAbsoluteData_004BE8B0[16];
extern uint8_t g_FtObservedAbsoluteData_004BE878[32];
extern uint8_t g_FtObservedAbsoluteData_004BE800[4];
extern uint8_t g_FtObservedDataBlock_00404A40_004BE768[100];
extern uint8_t g_FtObservedAbsoluteData_004BE5F4[28];
extern uint8_t g_FtObservedAbsoluteData_004BE720[8];

extern uint8_t g_FtObservedAbsoluteData_004BE560[16];
extern uint8_t g_FtObservedAbsoluteData_004BE710[4];
extern uint8_t g_FtObservedAbsoluteData_004BE718[4];
extern uint8_t g_FtObservedAbsoluteData_00563C58[8];
/* Track abbreviation table (0x0047DFA0), referenced by address. */
extern uint8_t g_FtObservedDataBlock_00404A40_0047DFA0[32];

extern double g_FtInputRateBField4BE8A0;
extern FtAddress32 g_input_state_byte_table_base;
extern int32_t g_FtNetworkModeByOffset50F9E4;
extern FtAddress32 g_FtColorLookupTableByOffset525E64;

extern FtAddress32 g_FtActiveColorLookupTableByOffset5C80A8;

extern int32_t g_app_system_font_handles[8];
extern uint8_t g_FtObservedByteLookup_0047DC68[256];
extern uint8_t g_FtObservedByteLookup_0047DD68[256];
extern uint32_t g_app_shutdown_renderer_handles[4];

extern int32_t g_menu_renderer_offsets[8];
extern uint8_t g_FtObservedInitializedBlock_0047E4D8[128];
extern uint8_t g_FtOpaqueZeroFillRegion_004BE7D0[48];

#define g_FtRendererSavedMode4C5334 (*(int16_t *)&g_FtRendererSavedMode4C5334)
#define g_FtObservedAbsoluteData_004BE844 ((uint8_t *)&g_FtObservedAbsoluteData_004BE844)
#define g_FtObservedAbsoluteData_004BE594 ((uint8_t *)&g_FtObservedAbsoluteData_004BE594)
#define g_FtObservedAbsoluteData_004BE578 ((uint8_t *)&g_FtObservedAbsoluteData_004BE578)
#define g_FtSoftwareFramebufferByOffset4BE840 (*(FtAddress32 *)&g_FtSoftwareFramebufferByOffset4BE840)
#define g_display_dimensions ((uint8_t *)&g_display_dimensions)
/* Language text records: 200 bytes per language, base 0x0047DFE0. */
/* Origine : 0x00409F90 UpdateAndRenderMainMenu. */
/*
 * Runs the main menu state update and submits the visible menu rendering work.
 * All branches are drafted; source-order/x87 precision audit is still pending.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_update_and_render_main_menu(void)
{
    /* Measured MSVC 4.2 layout workaround, not a recovered game structure:
     * width and eligible count occupy ESP+0x14 and ESP+0x18. Keeping this
     * pair together and the index ordinary preserves the 352-byte frame.
     * Volatile width preserves the separate measurement paths below. */
    long participant_index;
    struct {
        long title_width;
        long local_008;
    } counters;
    long position_index;
    long clock_remainder;
    unsigned long reset_byte_offset;
    char formatted_name[52];
    FtMenuUpdateScratch scratch;
    double preview_sine, preview_scale;
    long preview_x, resource_index;
    unsigned long eax;
    /* Declaration order affects /G5 allocation; copy-loop registers still differ. */
    unsigned long edx;
    unsigned long ecx;
    unsigned long ebx;
    unsigned long esi;
    unsigned long edi;
    unsigned long ebp;

    eax = 0;
    g_FtObservedByteLookup_0047DD68[14] = (unsigned char)eax;
    counters.local_008 = eax;
    if ((unsigned short)g_FtRendererSavedMode4C5334 == (unsigned short)eax) {
        g_FtObservedByteLookup_0047DD68[14] = 250;
    }

    eax = g_settings_menu.participant_names[0][0];
    if ((unsigned char)eax == 0) {
        g_settings_menu.participant_names[0][0] = 32;
        g_settings_menu.participant_names[0][1] = 0;
    }
    eax = g_settings_menu.participant_names[1][0];
    if ((unsigned char)eax == 0) {
        g_settings_menu.participant_names[1][0] = 32;
        g_settings_menu.participant_names[1][1] = 0;
    }

    /* Keep the original menu-pointer load before the target-record load.
     * An ordinary view reverses these reads under the measured /G5 profile. */
    eax = *(unsigned long *)&g_FtRendererSavedCurrentObject4C5320;
    ecx = (*(FtAddress32 *)(g_FtObservedDataBlock_00404A40_004BE768 + 0x14));
    if (ecx == eax) {
        eax = g_settings_menu.key_bindings[1][0];
        eax += ((unsigned long)(uintptr_t)g_FtObservedByteLookup_0047DD68);
        if (FT_B(eax) == 0) {
            FT_B(eax) = 253;
        }
        eax = g_settings_menu.key_bindings[1][1];
        eax += ((unsigned long)(uintptr_t)g_FtObservedByteLookup_0047DD68);
        if (FT_B(eax) == 0) {
            FT_B(eax) = 3;
        }
        eax = g_settings_menu.key_bindings[1][2];
        eax += ((unsigned long)(uintptr_t)g_FtObservedByteLookup_0047DD68);
        if (FT_B(eax) == 0) {
            FT_B(eax) = 255;
        }
        eax = g_settings_menu.key_bindings[1][3];
        eax += ((unsigned long)(uintptr_t)g_FtObservedByteLookup_0047DD68);
        if (FT_B(eax) == 0) {
            FT_B(eax) = 1;
        }
    } else {
        eax = 0;
        ecx = 0;
        do {
            /* This equivalent index form emits XOR before INC under /G5. */
            ecx = g_settings_menu.key_bindings[1][eax];
            ++eax;
            edx = g_FtObservedByteLookup_0047DC68[ecx];
            g_FtObservedByteLookup_0047DD68[ecx] = (unsigned char)edx;
        } while ((long)eax < 4);
    }

    /* Distinct owner slots retain CMP node,current under MSVC 4.2 /G5.
     * Scoped redeclarations preserve this measured compiler context. */
    {
        /* Keep this owner read before the three node reads, as in the ASM. */
        eax = *(unsigned long *)&g_FtRendererSavedCurrentObject4C5320;
        ecx = (*(unsigned long *)(g_FtObservedDataBlock_00404A40_004BE768 + 0x58));
        if (ecx != eax) {
            ecx = (*(unsigned long *)(g_FtObservedDataBlock_00404A40_004BE768 + 0x5c));
            if (ecx != eax) {
                ecx = (*(unsigned long *)(g_FtObservedDataBlock_00404A40_004BE768 + 0x60));
                if (ecx != eax) {
                    eax = (*(unsigned long *)(g_FtObservedDataBlock_00404A40_004BE768 + 0x58));
                    ecx = 1;
                    FT_I(eax + 20) = ecx;
                    edx = (*(unsigned long *)(g_FtObservedDataBlock_00404A40_004BE768 + 0x5c));
                    FT_I(edx + 20) = ecx;
                    eax = (*(unsigned long *)(g_FtObservedDataBlock_00404A40_004BE768 + 0x60));
                    FT_I(eax + 20) = ecx;
                }
            }
        }
    }

    if ((*(int32_t *)((unsigned char *)&g_cd_audio_state_storage + 0x124)) > 0) {
        ecx = (*(int32_t *)((unsigned char *)&g_cd_audio_state_storage + 0x124));
        eax = (*(unsigned long *)((g_FtObservedDataBlock_00404A40_004BE768 + 24) + 16));
        edx = FT_U(eax + 16);
        FT_I(edx + 64) = ecx;
        eax = (*(unsigned long *)((g_FtObservedDataBlock_00404A40_004BE768 + 24) + 16));
        eax = FT_U(eax + 16);
        ebx = FT_I(eax + 64);
        eax += 64;
        if ((long)ebx > 25) {
            FT_I(eax) = 25;
        }
        eax = (*(unsigned long *)((g_FtObservedDataBlock_00404A40_004BE768 + 24) + 16));
        ecx = g_settings_menu.cd_track;
        edx = FT_U(eax + 16);
        if (FT_I(edx + 64) < (long)ecx) {
            eax = FT_U((uintptr_t)&g_input_state_byte_table_base);
            FT_B(eax + 205) = 1;
        }
    }

    (*(long *)(g_FtObservedAbsoluteData_004BA9E8 + 4)) = 1;
    eax = g_settings_menu.player_controls[0];
    if ((long)eax <= 0) {
        (*(long *)(g_FtObservedAbsoluteData_004BA9E8 + 4)) = 0;
    }
    (*(long *)((g_FtObservedAbsoluteData_004BA9E8 + 64) + 8)) = 1;
    eax = g_settings_menu.player_controls[1];
    if ((long)eax <= 0) {
        (*(long *)((g_FtObservedAbsoluteData_004BA9E8 + 64) + 8)) = 0;
    }

    eax = (*(long *)(g_FtObservedAbsoluteData_004C5336 + 0));
    if (eax == 0) {
        eax = (*(long *)(g_FtObservedAbsoluteData_004BF550 + 4));
        if (eax == 0) {
            goto label_0040A1EA;
        }
    }
    /* Preserve the same load order for the paired menu-record gate. */
    eax = *(unsigned long *)&g_FtRendererSavedCurrentObject4C5320;
    ecx = (*(FtAddress32 *)(g_FtObservedDataBlock_00404A40_004BE768 + 0x10));
    if (ecx != eax) {
        ecx = (*(FtAddress32 *)(g_FtObservedDataBlock_00404A40_004BE768 + 0x14));
        if (ecx != eax) {
            goto label_0040A1EA;
        }
    }
    (*(long *)(g_FtObservedAbsoluteData_004BF550 + 4)) = 0;
    eax = 186;
    edx = g_FtRendererSavedCurrentObject4C5320;
    (*(long *)(g_menu_resource_descriptor + 4)) = eax;
    (*(long *)(g_menu_resource_descriptor + 20)) = eax;
    (*(long *)(g_menu_resource_descriptor + 8)) = 61;
    (*(long *)(g_menu_resource_descriptor + 24)) = 23808;
    (*(long *)(g_menu_resource_descriptor + 28)) = 7808;
    /* Natural entry stride and a separate resource index preserve the
     * decoded-key/result lifetimes required by MSVC 4.2 /G5. */
    ecx = FT_I(edx + 20) * 28;
    eax = FT_U(edx + 16);
    ecx = FT_U(eax + ecx);
    edx = FT_U(ecx);
    resource_index = g_FtCheatIndexOrderByOffset4BE6E0[edx];
    (*(long *)(g_menu_resource_descriptor + 16)) =
        (*(long *)(g_FtObservedAbsoluteData_004BE844 + 8)) + resource_index * 11346;
    (*(long *)(g_FtObservedAbsoluteData_004BE844 + 4)) =
        ft_render_software_renderer_dispatch20((unsigned long)(uintptr_t)g_menu_resource_descriptor,
            (*(long *)(g_FtObservedAbsoluteData_004BE844 + 4)));

label_0040A1EA:
    if (((*(long *)g_FtObservedAbsoluteData_004C5336 != 0) &&
         ((*(unsigned char **)&g_FtRendererSavedCurrentObject4C5320) == (*(unsigned char * *)(g_FtObservedDataBlock_00404A40_004BE768 + 0x18)))) ||
        g_FtCheatSelectionRefreshFlagByOffset4BE728 != 0) {
        eax = (*(unsigned long *)((g_FtObservedDataBlock_00404A40_004BE768 + 24) + 0));
        ecx = 1;
        edx = FT_U(eax + 16);
        FT_US(edx + 166) = (unsigned short)ecx;
        eax = (*(unsigned long *)((g_FtObservedDataBlock_00404A40_004BE768 + 24) + 0));
        edx = FT_U(eax + 16);
        FT_US(edx + 194) = (unsigned short)ecx;
        ecx = 0;
        edx = 2;
        eax = (*(FtAddress32 *)(g_FtObservedDataBlock_00404A40_004BE768 + 0x3c));
        ebx = FT_U(eax + 16);
        edx -= FT_I(ebx + 8);
        if ((long)edx > 0) {
            reset_byte_offset = 0;
            edx = 0;
            do {
                eax = (*(unsigned long *)((g_FtObservedDataBlock_00404A40_004BE768 + 24) + 0));

                edi = 2;
                eax = FT_U(eax + 16);
                eax -= reset_byte_offset;
                reset_byte_offset += 28;
                FT_US(eax + 194) = (unsigned short)edx;
                eax = (*(FtAddress32 *)(g_FtObservedDataBlock_00404A40_004BE768 + 0x3c));
                ebx = FT_U(eax + 16);
                edi -= FT_I(ebx + 8);
            } while ((long)edi > (long)++ecx);
        }
        g_FtCheatSelectionRefreshFlagByOffset4BE728 = 0;
        (*(long *)(g_menu_resource_descriptor + 8)) = 99;
        eax = 115;
        ecx = (*(unsigned long *)((g_FtObservedDataBlock_00404A40_004BE768 + 24) + 0));
        (*(long *)(g_menu_resource_descriptor + 4)) = eax;
        (*(long *)(g_menu_resource_descriptor + 20)) = eax;
        eax = 14720;
        ebx = (*(long *)(g_FtObservedAbsoluteData_004BE820 + 0));
        (*(long *)(g_menu_resource_descriptor + 24)) = eax;
        (*(long *)(g_menu_resource_descriptor + 28)) = eax;
        edx = FT_I(ecx + 20);
        ecx = (*(long *)(g_FtObservedAbsoluteData_004BF550 + 12));
        eax = FT_I(((unsigned long)(uintptr_t)g_menu_renderer_offsets) + edx * 4);
        eax += ebx;
        (*(long *)(g_menu_resource_descriptor + 16)) = eax;
        eax = ft_render_software_renderer_dispatch20((unsigned long)(uintptr_t)g_menu_resource_descriptor, ecx);
        (*(long *)(g_FtObservedAbsoluteData_004BF550 + 12)) = eax;

    }
label_0040A2DD:
    eax = g_FtCheatStateDirtyFlagByOffset4BE58C;
    if (eax != 0) {
        g_FtCheatStateDirtyFlagByOffset4BE58C = 0;
        ft_app_render_main_menu_screen();
        if ((*(unsigned char **)&g_FtRendererSavedCurrentObject4C5320) == *(unsigned char **)(g_FtObservedDataBlock_00404A40_004BE768 + 64)) {
            /* File-scope declarations regress the exact prefix under /G5. */
            if ((*(double *)(g_FtObservedAbsoluteData_004BE594 + 4)) < 1080.0) {
                ft_app_render_race_results();
            }
        }
    }

    if ((*(double *)(g_FtObservedAbsoluteData_004BE844 + 12)) != 0.0) {
        if ((*(double *)(g_FtObservedAbsoluteData_004BE844 + 12)) < 1278.0) {
            goto label_0040A3DE;
        }
    }

    if ((*(unsigned char **)&g_FtRendererSavedCurrentObject4C5320) == (*(unsigned char * *)(g_FtObservedDataBlock_00404A40_004BE768 + 0x54))) {
        edi = FT_U((uintptr_t)&g_FtSoftwareFramebufferByOffset4BE840);
        eax = 0;
        ecx = 16000;
        do {
            FT_I(edi) = eax;
            edi += 4;
            --ecx;
        } while (ecx != 0);
        goto label_0040A3DE;
    }

    /* The fresh captured operand preserves FLD period / FADD frame delta. */
    preview_sine = (*(double *)(g_FtObservedAbsoluteData_004BF570 + 0));
    (*(double *)(g_FtObservedAbsoluteData_004BF570 + 0)) = preview_sine + g_frame_delta_time;
    if ((*(double *)(g_FtObservedAbsoluteData_004BF570 + 0)) >= 2.1176470588235294) {
        while ((*(double *)(g_FtObservedAbsoluteData_004BF570 + 0)) >= 2.1176470588235294) {
            (*(double *)(g_FtObservedAbsoluteData_004BF570 + 0)) = (*(double *)(g_FtObservedAbsoluteData_004BF570 + 0)) - 2.1176470588235294;
        }
        ft_app_advance_and_submit_software_render_frame();
    }
    eax = g_software_render_shared_workspace;
    ecx = g_FtSoftwareFramebufferByOffset4BE840;
    edx = 16000;
    do {
        FT_I(ecx) = FT_I(eax);
        eax += 4;
        ecx += 4;
        --edx;
    } while (edx != 0);

label_0040A3DE:
    eax = (unsigned long)(*(unsigned char **)&g_FtRendererSavedCurrentObject4C5320);
    ecx = (unsigned long)(*(unsigned char * *)(g_FtObservedDataBlock_00404A40_004BE768 + 0x54));
    if (ecx == eax) {
        goto label_0040A44E;
    }
    ecx = (unsigned long)(*(unsigned char * *)(g_FtObservedDataBlock_00404A40_004BE768 + 0x34));
    if (ecx == eax) {
        goto label_0040A44E;
    }
    ecx = (unsigned long)(*(unsigned char * *)(g_FtObservedDataBlock_00404A40_004BE768 + 0x38));
    if (ecx == eax) {
        goto label_0040A44E;
    }
    /* A fresh slot read preserves CMP node,current under MSVC 4.2 /G5. */
    ecx = (*(unsigned long *)((g_FtObservedDataBlock_00404A40_004BE768 + 64) + 0));
    if (ecx == eax) {
        goto label_0040A44E;
    }
    ecx = (unsigned long)(*(unsigned char * *)(g_FtObservedDataBlock_00404A40_004BE768 + 0x20));
    if (ecx == eax) {
        goto label_0040A44E;
    }
    eax = (*(unsigned long *)(g_FtObservedAbsoluteData_004BE844 + 16));
    ecx = (*(unsigned long *)(g_FtObservedAbsoluteData_004BE844 + 12));
    eax &= 0x7fffffffUL;
    eax |= ecx;
    if (eax != 0) {
        /* Scalar view keeps FLD phase before FCOMP limit. */
        if ((*(double *)(g_FtObservedAbsoluteData_004BE844 + 12)) < 1306.8) {
            goto label_0040A44E;
        }
    }

    ft_app_draw_software_resource_at_pixel_position((*(unsigned long *)(g_FtObservedAbsoluteData_004BF550 + 8)), 54, 2);
label_0040A44E:
    eax = (unsigned long)((long)((*(double *)(g_FtObservedAbsoluteData_004BE594 + 4)) - 1080.0));
    ecx = 168;
    eax = (long)eax / (long)ecx;
    {
        /* Keep the cue 16-bit: a long adds a spurious zero-extension. */
        short animation_cue;
        animation_cue = FT_US(((unsigned long)(uintptr_t)g_FtObservedInitializedBlock_0047E4D8) + eax * 8);
        if (animation_cue == -2) {
            ft_app_draw_software_resource_at_pixel_position((*(unsigned long *)(g_FtObservedAbsoluteData_004BE820 + 4)), 160, 125);
        } else if (animation_cue == -3) {
            ft_app_draw_software_resource_at_pixel_position((*(unsigned long *)(g_FtObservedAbsoluteData_004BE844 + 0)), 160, 125);
        }
    }
    if ((*(unsigned char **)&g_FtRendererSavedCurrentObject4C5320) == *(unsigned char **)(g_FtObservedDataBlock_00404A40_004BE768 + 64)) {
        eax = (*(long *)(g_FtObservedAbsoluteData_004C5336 + 0));
        if (eax != 0) {
            ft_app_render_race_results();
        }
    }
    ft_gfx_process_sound_queue_if_enabled();

    {
        /* Native timer view preserves FLD timer / FCOMP limit. */
        /* Keep argument loads inside each branch: common temporaries hoist them
         * before IDIV and change the measured register allocation. */
        if ((*(double *)(g_FtObservedAbsoluteData_004BE594 + 0x4)) > 1080.0) {
            if ((long)g_application_clock_milliseconds % 809 < 500) {
                ft_gfx_composite_indexed_rect_with_lookup(
                    (*(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 8)),
                    10, 68, 319, 199, g_FtSoftwareFramebufferByOffset4BE840,
                    10, 68, g_gfx_active_level_shadow_data,
                    FT_U((unsigned long)g_display_dimensions + g_FtDisplayModeIndexByOffset4BE730 * 8),
                    FT_U((unsigned long)g_display_dimensions + g_FtDisplayModeIndexByOffset4BE730 * 8));
            } else {
                ft_gfx_composite_indexed_rect_with_lookup(
                    (*(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 8)),
                    10, 68, 319, 191, g_FtSoftwareFramebufferByOffset4BE840,
                    10, 68, g_gfx_active_level_shadow_data,
                    FT_U((unsigned long)g_display_dimensions + g_FtDisplayModeIndexByOffset4BE730 * 8),
                    FT_U((unsigned long)g_display_dimensions + g_FtDisplayModeIndexByOffset4BE730 * 8));
            }
            goto label_0040A7A7;
        }
    }

    if ((*(unsigned char **)&g_FtRendererSavedCurrentObject4C5320) == *(unsigned char **)(g_FtObservedDataBlock_00404A40_004BE768 + 64)) {
        eax = FT_I((uintptr_t)&g_FtDisplayModeIndexByOffset4BE730);
        ecx = g_gfx_active_level_shadow_data;
        edx = FT_U((uintptr_t)&g_FtSoftwareFramebufferByOffset4BE840);
        eax = FT_U(((unsigned long)(uintptr_t)(g_display_dimensions + 0)) + eax * 8);
        ft_gfx_composite_indexed_rect_with_lookup((*(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 8)), 8, 0, 319, 180, edx, 8, 0, ecx, eax, eax);
        goto label_0040A7A7;
    }
    eax = g_FtRendererSavedCurrentObject4C5320;
    ecx = (*(unsigned long *)((g_FtObservedDataBlock_00404A40_004BE768 + 24) + 8));
    if (ecx == eax) {
        eax = FT_I((uintptr_t)&g_FtDisplayModeIndexByOffset4BE730);
        ecx = g_gfx_active_level_shadow_data;
        edx = FT_U((uintptr_t)&g_FtSoftwareFramebufferByOffset4BE840);
        eax = FT_U(((unsigned long)(uintptr_t)(g_display_dimensions + 0)) + eax * 8);
        ft_gfx_composite_indexed_rect_with_lookup((*(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 8)), 10, 0, 319, 199, edx, 10, 0, ecx, eax, eax);
        goto label_0040A7A7;
    }
    eax = g_FtRendererSavedCurrentObject4C5320;
    ecx = (*(unsigned long *)((g_FtObservedDataBlock_00404A40_004BE768 + 64) + 24));
    if (ecx == eax) goto label_0040A76B;
    ecx = (*(unsigned long *)((g_FtObservedDataBlock_00404A40_004BE768 + 64) + 28));
    if (ecx == eax) goto label_0040A76B;
    ecx = (*(unsigned long *)((g_FtObservedDataBlock_00404A40_004BE768 + 64) + 32));
    if (ecx == eax) goto label_0040A76B;
    ecx = (*(unsigned long *)((g_FtObservedDataBlock_00404A40_004BE768 + 64) + 4));
    if (ecx == eax) {
        eax = FT_I((uintptr_t)&g_FtDisplayModeIndexByOffset4BE730);
        ecx = g_gfx_active_level_shadow_data;
        edx = FT_U((uintptr_t)&g_FtSoftwareFramebufferByOffset4BE840);
        eax = FT_U(((unsigned long)(uintptr_t)(g_display_dimensions + 0)) + eax * 8);
        ft_gfx_composite_indexed_rect_with_lookup((*(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 8)), 0, 65, 320, 168, edx, 0, 65, ecx, eax, eax);
        goto label_0040A7A7;
    }
    eax = g_FtRendererSavedCurrentObject4C5320;
    ecx = (*(unsigned long *)((g_FtObservedDataBlock_00404A40_004BE768 + 64) + 8));
    if (ecx == eax) {
        eax = FT_I((uintptr_t)&g_FtDisplayModeIndexByOffset4BE730);
        ecx = g_gfx_active_level_shadow_data;
        edx = FT_U((uintptr_t)&g_FtSoftwareFramebufferByOffset4BE840);
        eax = FT_U(((unsigned long)(uintptr_t)(g_display_dimensions + 0)) + eax * 8);
        ft_gfx_composite_indexed_rect_with_lookup((*(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 8)), 0, 65, 320, 168, edx, 0, 65, ecx, eax, eax);
        goto label_0040A7A7;
    }
    eax = g_FtRendererSavedCurrentObject4C5320;
    ecx = (*(unsigned long *)((g_FtObservedDataBlock_00404A40_004BE768 + 64) + 12));
    if (ecx == eax) {
        eax = FT_I((uintptr_t)&g_FtDisplayModeIndexByOffset4BE730);
        ecx = g_gfx_active_level_shadow_data;
        edx = FT_U((uintptr_t)&g_FtSoftwareFramebufferByOffset4BE840);
        eax = FT_U(((unsigned long)(uintptr_t)(g_display_dimensions + 0)) + eax * 8);
        ft_gfx_composite_indexed_rect_with_lookup((*(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 8)), 0, 65, 320, 188, edx, 0, 65, ecx, eax, eax);
        goto label_0040A7A7;
    }
    eax = g_FtRendererSavedCurrentObject4C5320;
    ecx = (*(unsigned long *)((g_FtObservedDataBlock_00404A40_004BE768 + 64) + 16));
    if (ecx == eax) {
        eax = FT_I((uintptr_t)&g_FtDisplayModeIndexByOffset4BE730);
        ecx = g_gfx_active_level_shadow_data;
        edx = FT_U((uintptr_t)&g_FtSoftwareFramebufferByOffset4BE840);
        eax = FT_U(((unsigned long)(uintptr_t)(g_display_dimensions + 0)) + eax * 8);
        ft_gfx_composite_indexed_rect_with_lookup((*(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 8)), 0, 65, 320, 188, edx, 0, 65, ecx, eax, eax);
        goto label_0040A7A7;
    }
    eax = g_FtRendererSavedCurrentObject4C5320;
    edx = FT_U(eax + 16);
    ecx = FT_U(edx + 12);
    if (ecx != 0) {
        eax = (*(unsigned long *)(g_FtObservedAbsoluteData_004BE844 + 16));
        edx = (*(unsigned long *)(g_FtObservedAbsoluteData_004BE844 + 12));
        eax &= 0x7fffffffUL;
        eax |= edx;
        if (eax == 0 || !((*(double *)(g_FtObservedAbsoluteData_004BE844 + 12)) < 1306.8)) {
            esi = FT_I((uintptr_t)&g_FtDisplayModeIndexByOffset4BE730) << 3;
            ecx = (long)FT_S(ecx + 6);
            eax = FT_I(esi + ((unsigned long)(uintptr_t)(g_display_dimensions + 4)));
            eax = (long)eax / 2;
            edx = ecx + eax - 4;
            ft_gfx_composite_indexed_rect_with_lookup(
                *(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 8),
                0, edx, 319, *(long *)((*(unsigned char **)&g_FtRendererSavedCurrentObject4C5320) + 12) * 19 + edx + 5,
                g_FtSoftwareFramebufferByOffset4BE840, 0, edx, g_gfx_active_level_shadow_data,
                FT_U(esi + (unsigned long)g_display_dimensions),
                FT_U(esi + (unsigned long)g_display_dimensions));
        }
    }
    goto label_0040A7A7;

label_0040A76B:
    eax = FT_I((uintptr_t)&g_FtDisplayModeIndexByOffset4BE730);
    ecx = g_gfx_active_level_shadow_data;
    edx = FT_U((uintptr_t)&g_FtSoftwareFramebufferByOffset4BE840);
    eax = FT_U(((unsigned long)(uintptr_t)(g_display_dimensions + 0)) + eax * 8);
    ft_gfx_composite_indexed_rect_with_lookup((*(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 8)), 0, 64, 319, 159, edx, 0, 64, ecx, eax, eax);

label_0040A7A7:
    if ((*(double *)(g_FtObservedAbsoluteData_004BE594 + 4)) >= 1080.0) {
        goto label_0040AE0E;
    }
    eax = g_FtRendererSavedCurrentObject4C5320;
    ecx = (*(FtAddress32 *)(g_FtObservedDataBlock_00404A40_004BE768 + 0x10));
    if (ecx != eax) {
        ecx = (*(FtAddress32 *)(g_FtObservedDataBlock_00404A40_004BE768 + 0x14));
        if (ecx != eax) {
            goto label_0040A8EB;
        }
    }
    scratch.scale = (double)(*(long *)(g_FtObservedAbsoluteData_004BE878 + 4)) * -0.00625 + 1.0;
    if ((double)scratch.scale < 0.0) {
        scratch.scale = -scratch.scale;
    }
    if (1.0 < (double)scratch.scale) {
        scratch.scale = 1;
    }
    eax = (*(long *)(g_FtObservedAbsoluteData_004BE878 + 4));
    if (eax == 0) {
        ft_app_draw_software_resource_at_pixel_position((*(long *)(g_FtObservedAbsoluteData_004BE844 + 4)), 160, 90);
    } else {
        ft_app_draw_software_resource_at_pixel_position_with_transform((*(long *)(g_FtObservedAbsoluteData_004BE844 + 4)), 160, 90,
            (float)(double)scratch.scale, 0.0f);
    }
    ft_app_draw_software_resource_at_pixel_position((*(long *)(g_FtObservedAbsoluteData_004BE800 + 0)), 32, 122);
    eax = (*(unsigned long *)(g_FtObservedDataBlock_00404A40_004BE768 + 0));
    ecx = FT_I(eax + 20);
    if (ecx == 1) {
        eax = (*(unsigned long *)(g_FtObservedDataBlock_00404A40_004BE768 + 8));
        ecx = FT_I(eax + 20);
        if (ecx == 0) {
            if ((*(FtAddress32 *)(g_FtObservedDataBlock_00404A40_004BE768 + 0x10)) == g_FtRendererSavedCurrentObject4C5320) {
                edi = FT_U((uintptr_t)((unsigned char *)&g_menu_texts_by_language) + 0x14u + (*(long *)(g_FtObservedAbsoluteData_004BE5F4 + 24)) * 25 * 8);
            } else {
                edi = FT_U((uintptr_t)((unsigned char *)&g_menu_texts_by_language) + 0x18u + (*(long *)(g_FtObservedAbsoluteData_004BE5F4 + 24)) * 25 * 8);
            }
            ft_render_lft_text((const char *)(uintptr_t)edi, FT_I((uintptr_t)&g_app_system_font_handles[6]),
                160 - (long)ft_render_measure_lft_text_width((const char *)(uintptr_t)edi, FT_I((uintptr_t)&g_app_system_font_handles[6])) / 2, 192);
        }
    }

label_0040A8EB:
    eax = g_FtRendererSavedCurrentObject4C5320;
    ecx = (*(unsigned long *)((g_FtObservedDataBlock_00404A40_004BE768 + 24) + 0));
    if (ecx == eax) {
        scratch.scale = (double)(*(long *)(g_FtObservedAbsoluteData_004BE720 + 4)) * -0.005 + 1.0;
        if ((double)scratch.scale < 0.0) {
            scratch.scale = -scratch.scale;
        }
        if (1.0 < (double)scratch.scale) {
            scratch.scale = 1;
        }
        eax = (*(long *)(g_FtObservedAbsoluteData_004BE720 + 4));
        if (eax == 0) {
            ft_app_draw_software_resource_at_pixel_position((*(long *)(g_FtObservedAbsoluteData_004BF550 + 12)), 251, 136);
        } else {
            ft_app_draw_software_resource_at_pixel_position_with_transform((*(long *)(g_FtObservedAbsoluteData_004BF550 + 12)), 251, 136,
                (float)(double)scratch.scale, 0.0f);
        }
        eax = (*(long *)(g_FtObservedAbsoluteData_004C5336 + 0));
        if (eax != 0) {
            eax = (*(unsigned long *)(g_FtObservedDataBlock_00404A40_004BE768 + 0));
            ecx = FT_I(eax + 20);
            if (ecx == 1) {
                eax = (*(unsigned long *)(g_FtObservedDataBlock_00404A40_004BE768 + 8));
                ecx = FT_I(eax + 20);
                if (ecx == 0) {
                    (*(long *)(g_FtObservedAbsoluteData_004BE578 + 16)) = 1;
                    goto label_0040A9C7;
                }
            }
            (*(long *)(g_FtObservedAbsoluteData_004BE594 + 0)) = 1;
        }
    }

label_0040A9C7:
    eax = g_FtRendererSavedCurrentObject4C5320;
    ecx = (*(FtAddress32 *)(g_FtObservedDataBlock_00404A40_004BE768 + 0x10));
    if (ecx != eax) {
        ecx = (*(FtAddress32 *)(g_FtObservedDataBlock_00404A40_004BE768 + 0x14));
        if (ecx != eax) {
            goto label_0040AE0E;
        }
    }
    eax = g_FtRendererSavedCurrentObject4C5320;
    ecx = (*(FtAddress32 *)(g_FtObservedDataBlock_00404A40_004BE768 + 0x10));
    if (ecx == eax) {
        eax = 0;
    } else {
        eax = 1;
        ecx = (*(long *)(g_FtObservedAbsoluteData_004C5336 + 0));
        if (ecx != 0) {
            (*(long *)(g_FtObservedAbsoluteData_004BE578 + 16)) = eax;
        }
    }
    /* Preview carousel: 004791F0 holds the double factors; every scale and
     * X position is computed inside its call, as in the ASM (the Y push comes
     * first). preview_x and preview_scale stay declared: removing them
     * changes the 0040B6F0 allocation (measured 2026-10-19). */
#define FT_PREVIEW_PHASE_SINE sin((double)(*(long *)(g_FtObservedAbsoluteData_004BE878 + 4)) * 0.00392699081698725)
#define FT_PREVIEW_TURN(factor) ((long)((g_frame_delta_time * 27.777777777777775) * (factor)))
    /* The original reads the count separately for wrap-add and upper bound.
     * Narrow views keep those reads in their branch/order; the global
     * storage and its declaration remain unchanged. */
    ecx = (*(long *)(g_FtObservedAbsoluteData_004BE878 + 4));
    if ((long)ecx > 0) {
        ecx = (*(long *)(g_FtObservedAbsoluteData_004BE5F4 + 8));
        if ((long)ecx < 0) {
            /* Selection index is captured once; only the relative key advances. */
            edx = 0;
            ecx = FT_I(((unsigned long)(uintptr_t)&g_settings_menu.player_cars[0]) + eax * 4);
            do {
                eax = ecx + edx - 1;
                if ((long)eax < 0)
                    eax += *(long *)&g_FtCheatIndexCountByOffset4BE858;
                ebx = *(long *)&g_FtCheatIndexCountByOffset4BE858;
                if ((long)eax >= (long)ebx)
                    eax -= ebx;
                eax = g_FtCheatIndexOrderByOffset4BE6E0[eax];
                ++edx;
                scratch.preview_keys[edx - 1] = eax;
            } while ((long)edx < 4);

            /* Keep the angle conversion in the call argument: the original pushes
             * the double scale before __ftol consumes the angle value. The literal
             * factor preserves FLD frame / FMUL constant at 00479208. */
            ft_app_render_menu_world_object_preview(scratch.preview_keys[0], FT_PREVIEW_TURN(1.0588235294117647),
                FT_PREVIEW_PHASE_SINE + 0.01, 78, 158);

            ft_app_render_menu_world_object_preview(scratch.preview_keys[3], FT_PREVIEW_TURN(1.0588235294117647),
                1.01 - FT_PREVIEW_PHASE_SINE, 240, 158);

            preview_sine = FT_PREVIEW_PHASE_SINE;
            ft_app_render_menu_world_object_preview(scratch.preview_keys[1], FT_PREVIEW_TURN(1.0588235294117647),
                preview_sine * 0.6000000000000001 + 1.01, (long)(81.0 * preview_sine + 78.0), 158);

            preview_sine = FT_PREVIEW_PHASE_SINE;
            ft_app_render_menu_world_object_preview(scratch.preview_keys[2], FT_PREVIEW_TURN(1.894736842105263),
                preview_sine * -0.6000000000000001 + 1.61, (long)(81.0 * preview_sine + 159.0), 158);

        } else {
            edx = 0;
            ecx = FT_I(((unsigned long)(uintptr_t)&g_settings_menu.player_cars[0]) + eax * 4);
            do {
                eax = ecx + edx - 2;
                if ((long)eax < 0)
                    eax += *(long *)&g_FtCheatIndexCountByOffset4BE858;
                ebx = *(long *)&g_FtCheatIndexCountByOffset4BE858;
                if ((long)eax >= (long)ebx)
                    eax -= ebx;
                eax = g_FtCheatIndexOrderByOffset4BE6E0[eax];
                ++edx;
                scratch.preview_keys[edx - 1] = eax;
            } while ((long)edx < 4);

            ft_app_render_menu_world_object_preview(scratch.preview_keys[3], FT_PREVIEW_TURN(1.0588235294117647),
                FT_PREVIEW_PHASE_SINE + 0.01, 240, 158);

            preview_sine = FT_PREVIEW_PHASE_SINE;
            ft_app_render_menu_world_object_preview(scratch.preview_keys[2], FT_PREVIEW_TURN(1.0588235294117647),
                preview_sine * 0.6000000000000001 + 1.01, (long)(-81.0 * preview_sine + 240.0), 158);

            ft_app_render_menu_world_object_preview(scratch.preview_keys[0], FT_PREVIEW_TURN(1.0588235294117647),
                1.01 - FT_PREVIEW_PHASE_SINE, 78, 158);

            preview_sine = FT_PREVIEW_PHASE_SINE;
            ft_app_render_menu_world_object_preview(scratch.preview_keys[1], FT_PREVIEW_TURN(1.894736842105263),
                preview_sine * -0.6000000000000001 + 1.61, (long)(-81.0 * preview_sine + 159.0), 158);

        }
    } else {
        edx = 0;
        ecx = FT_I(((unsigned long)(uintptr_t)&g_settings_menu.player_cars[0]) + eax * 4);
        do {
            eax = ecx + edx - 1;
            if ((long)eax < 0)
                eax += *(long *)&g_FtCheatIndexCountByOffset4BE858;
            ebx = *(long *)&g_FtCheatIndexCountByOffset4BE858;
            if ((long)eax >= (long)ebx)
                eax -= ebx;
            eax = g_FtCheatIndexOrderByOffset4BE6E0[eax];
            ++edx;
            scratch.preview_keys[edx - 1] = eax;
        } while ((long)edx < 3);

        ft_app_render_menu_world_object_preview(scratch.preview_keys[0], FT_PREVIEW_TURN(1.0588235294117647),
                1.01, 78, 158);
        ft_app_render_menu_world_object_preview(scratch.preview_keys[2], FT_PREVIEW_TURN(1.0588235294117647),
                1.01, 240, 158);
        ft_app_render_menu_world_object_preview(scratch.preview_keys[1], FT_PREVIEW_TURN(1.894736842105263),
                1.61, 159, 158);

    }

#undef FT_PREVIEW_PHASE_SINE
#undef FT_PREVIEW_TURN

label_0040AE0E:
    if ((*(unsigned char **)&g_FtRendererSavedCurrentObject4C5320) == (*(unsigned char * *)(g_FtObservedDataBlock_00404A40_004BE768 + 0x20))) {
        eax = (*(long *)(g_FtObservedAbsoluteData_004BE560 + 8));
        ecx = FT_I((uintptr_t)&g_FtNetworkModeByOffset50F9E4);
        ++eax;
        (*(long *)(g_FtObservedAbsoluteData_004BE710 + 0)) = ecx;
        (*(long *)(g_FtObservedAbsoluteData_004BE560 + 8)) = eax;
        if (eax == 1)
            ft_sys_reset_menu_input_and_selection_state();
        eax = 0;
        do {
            ecx = (*(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 8));
            ++eax;
            FT_B(ecx + eax - 1) = 0;
        } while ((long)eax < 64000);
        eax = FT_I((uintptr_t)&g_FtDisplayModeIndexByOffset4BE730) * 8;
        ecx = FT_I(((unsigned long)(uintptr_t)(g_display_dimensions + 0)) + eax);
        edx = FT_I(((unsigned long)(uintptr_t)(g_display_dimensions + 4)) + eax);
        ft_render_configure_software_render_target((*(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 8)), ecx, ecx, edx, 8);
        ecx = FT_U((uintptr_t)&g_FtColorLookupTableByOffset525E64);
        eax = (*(long *)(g_FtObservedAbsoluteData_004BE710 + 0));
        FT_U((uintptr_t)&g_FtActiveColorLookupTableByOffset5C80A8) = ecx;
        if (eax != 2) {
            eax = g_settings_menu.game_mode;
            if (eax == 2) {
                eax = g_net_active_direct_play_player_count;
                ++eax;
                g_settings_menu.participant_count = eax;
            }
        }
        ft_gfx_reset_region_node_chain();
        counters.title_width = ft_render_measure_lft_text_width((const char *)(uintptr_t)FT_U((uintptr_t)((unsigned char *)&g_menu_texts_by_language) + 0x1Cu + (*(long *)(g_FtObservedAbsoluteData_004BE5F4 + 24)) * 25 * 8), FT_I((uintptr_t)&g_app_system_font_handles[1]));
        edi = ft_render_measure_lft_text_width((const char *)(uintptr_t)FT_U((uintptr_t)((unsigned char *)&g_menu_texts_by_language) + 0x20u + (*(long *)(g_FtObservedAbsoluteData_004BE5F4 + 24)) * 25 * 8), FT_I((uintptr_t)&g_app_system_font_handles[1]));
        esi = 0;
        ebx = counters.title_width / 2;
        ft_gfx_append_region_node(147 - ebx, 0, counters.title_width, -2, 0);
        ft_gfx_append_region_node(11, 1, edi, -2, 0);
        ft_gfx_append_region_node(edi + 38, 1, ft_render_measure_lft_text_width((const char *)(uintptr_t)FT_U(g_FtObservedDataBlock_00404A40_0047DFA0 + g_settings_menu.track_index * 4), FT_I((uintptr_t)&g_app_system_font_handles[1])), -2, 1);
        ft_gfx_render_region_node_chain_to_buffer((*(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 8)), FT_I(((unsigned long)(uintptr_t)(g_display_dimensions + 0)) + FT_I((uintptr_t)&g_FtDisplayModeIndexByOffset4BE730) * 8));
        ft_render_lft_text((const char *)(uintptr_t)FT_U((uintptr_t)((unsigned char *)&g_menu_texts_by_language) + 0x1Cu + (*(long *)(g_FtObservedAbsoluteData_004BE5F4 + 24)) * 25 * 8), FT_I((uintptr_t)&g_app_system_font_handles[1]), 160 - ebx, 10);
        edi += 51;
        ft_render_lft_text((const char *)(uintptr_t)FT_U((uintptr_t)((unsigned char *)&g_menu_texts_by_language) + 0x20u + (*(long *)(g_FtObservedAbsoluteData_004BE5F4 + 24)) * 25 * 8), g_app_system_font_handles[0], 24, 29);
        ft_render_lft_text((const char *)(uintptr_t)FT_U(g_FtObservedDataBlock_00404A40_0047DFA0 + g_settings_menu.track_index * 4), FT_I((uintptr_t)&g_app_system_font_handles[2]), edi, 29);

        scratch.participant_positions[0] = 0;
        scratch.participant_positions[1] = 0;
        scratch.participant_positions[2] = -1;
        scratch.participant_positions[3] = -1;
        scratch.participant_positions[4] = -1;
        scratch.participant_positions[5] = -1;
        scratch.participant_positions[6] = -1;
        scratch.participant_positions[7] = -1;
        scratch.participant_positions[8] = -1;
        scratch.participant_positions[9] = -1;
        scratch.participant_positions[10] = -1;
        scratch.participant_positions[11] = -1;
        scratch.participant_positions[12] = -30;
        scratch.participant_positions[13] = 0;
        scratch.participant_positions[14] = 30;
        scratch.participant_positions[15] = 0;
        scratch.participant_positions[16] = -1;
        scratch.participant_positions[17] = -1;
        scratch.participant_positions[18] = -1;
        scratch.participant_positions[19] = -1;
        scratch.participant_positions[20] = -1;
        scratch.participant_positions[21] = -1;
        scratch.participant_positions[22] = -1;
        scratch.participant_positions[23] = -1;
        scratch.participant_positions[24] = -60;
        scratch.participant_positions[25] = 0;
        scratch.participant_positions[26] = 0;
        scratch.participant_positions[27] = 0;
        scratch.participant_positions[28] = 60;
        scratch.participant_positions[29] = 0;
        scratch.participant_positions[30] = -1;
        scratch.participant_positions[31] = -1;
        scratch.participant_positions[32] = -1;
        scratch.participant_positions[33] = -1;
        scratch.participant_positions[34] = -1;
        scratch.participant_positions[35] = -1;
        scratch.participant_positions[36] = -30;
        scratch.participant_positions[37] = -30;
        scratch.participant_positions[38] = 30;
        scratch.participant_positions[39] = -30;
        scratch.participant_positions[40] = -30;
        scratch.participant_positions[41] = 30;
        scratch.participant_positions[42] = 30;
        scratch.participant_positions[43] = 30;
        scratch.participant_positions[44] = -1;
        scratch.participant_positions[45] = -1;
        scratch.participant_positions[46] = -1;
        scratch.participant_positions[47] = -1;
        scratch.participant_positions[48] = -60;
        scratch.participant_positions[49] = -30;
        scratch.participant_positions[50] = 60;
        scratch.participant_positions[51] = -30;
        scratch.participant_positions[52] = 0;
        scratch.participant_positions[53] = 0;
        scratch.participant_positions[54] = -60;
        scratch.participant_positions[55] = 30;
        scratch.participant_positions[56] = 60;
        scratch.participant_positions[57] = 30;
        scratch.participant_positions[58] = -1;
        scratch.participant_positions[59] = -1;
        scratch.participant_positions[60] = -60;
        scratch.participant_positions[61] = -30;
        scratch.participant_positions[62] = 0;
        scratch.participant_positions[63] = -30;
        scratch.participant_positions[64] = 60;
        scratch.participant_positions[65] = -30;
        scratch.participant_positions[66] = -60;
        scratch.participant_positions[67] = 30;
        scratch.participant_positions[68] = 0;
        scratch.participant_positions[69] = 30;
        scratch.participant_positions[70] = 60;
        scratch.participant_positions[71] = 30;

        ft_gfx_reset_region_node_chain();
        if (g_settings_menu.participant_count > 0) {
            ecx = (uintptr_t)&g_settings_menu.participant_controls[0]; /* participant statuses, 0x004BF6DF */
            eax = g_settings_menu.participant_count;
            do {
                edx = FT_I(ecx);
                if (edx == 0 || edx == 2)
                    ++counters.local_008;
                ecx += 4;
                --eax;
            } while (eax != 0);
        }
        eax = FT_I((uintptr_t)&g_app_system_font_handles[7]) * 25 * 64;
        edx = g_settings_menu.participant_count;
        participant_index = 0;
        FT_I(0x005C80B4u + eax) = 1;
        if ((long)edx > 0) {
            /* Integer offset avoids forming a pointer before the array when no
             * statuses are eligible; only eligible entries consume coordinates. */
            position_index = counters.local_008 * 12 - 11;
            edi = (uintptr_t)&g_settings_menu.participant_names[0]; /* participant names, 0x004BF5EC */
            esi = (uintptr_t)&g_settings_menu.participant_controls[0]; /* participant statuses, 0x004BF6DF */
            do {
                eax = FT_I(esi);
                if (eax == 0 || eax == 2) {
                    ebp = scratch.participant_positions[position_index - 1] + 160;
                    eax = scratch.participant_positions[position_index] + 105;
                    ecx = FT_I(esi - 323);
                    position_index += 2;
                    edx = FT_I(((unsigned long)(uintptr_t)g_FtOpaqueZeroFillRegion_004BE7D0) + ecx * 4);
                    ft_app_draw_software_resource_at_pixel_position(edx, ebp, eax);
                    sprintf(formatted_name, "%s", (const char *)(uintptr_t)edi);
                    eax = scratch.participant_positions[position_index - 2] + 127;
                    ft_render_lft_text(formatted_name, FT_I((uintptr_t)&g_app_system_font_handles[7]), ebp, eax);
                }
                edi += 15;
                esi += 4;
            } while (g_settings_menu.participant_count > ++participant_index);
        }
        eax = FT_I((uintptr_t)&g_app_system_font_handles[7]);
        ecx = eax + eax * 4;
        eax = (ecx + ecx * 4) * 64;
        ecx = FT_I((uintptr_t)&g_FtDisplayModeIndexByOffset4BE730);
        FT_I(0x005C80B4u + eax) = 0;
        ft_gfx_render_region_node_chain_to_buffer((*(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 8)), FT_I(((unsigned long)(uintptr_t)(g_display_dimensions + 0)) + ecx * 8));
        if ((*(long *)(g_FtObservedAbsoluteData_004BE718 + 0)) != 0)
            goto label_0040B46A;
        ft_gfx_reset_region_node_chain();
        eax = (*(long *)(g_FtObservedAbsoluteData_004BE710 + 0));
        if (eax == 3) {
            if ((long)g_net_active_direct_play_player_count > 0)
                counters.title_width = ft_render_measure_lft_text_width((const char *)(uintptr_t)FT_U((uintptr_t)((unsigned char *)&g_menu_texts_by_language) + 0x28u + (*(long *)(g_FtObservedAbsoluteData_004BE5F4 + 24)) * 25 * 8), FT_I((uintptr_t)&g_app_system_font_handles[1]));
            else
                counters.title_width = ft_render_measure_lft_text_width((const char *)(uintptr_t)FT_U((uintptr_t)((unsigned char *)&g_menu_texts_by_language) + 0x30u + (*(long *)(g_FtObservedAbsoluteData_004BE5F4 + 24)) * 25 * 8), FT_I((uintptr_t)&g_app_system_font_handles[1]));
            ft_gfx_append_region_node(147 - counters.title_width / 2, 9, counters.title_width, -9, 0);
    } else {
        eax = (*(long *)(g_FtObservedAbsoluteData_004BE710 + 0));
        if (eax == 4) {
            counters.title_width = ft_render_measure_lft_text_width((const char *)(uintptr_t)FT_U((uintptr_t)((unsigned char *)&g_menu_texts_by_language) + 0x2Cu + (*(long *)(g_FtObservedAbsoluteData_004BE5F4 + 24)) * 25 * 8), FT_I((uintptr_t)&g_app_system_font_handles[1]));
            ft_gfx_append_region_node(147 - counters.title_width / 2, 9, counters.title_width, -9, 0);
        }
    }
    ft_gfx_render_region_node_chain_to_buffer((*(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 8)), FT_I(((unsigned long)(uintptr_t)(g_display_dimensions + 0)) + FT_I((uintptr_t)&g_FtDisplayModeIndexByOffset4BE730) * 8));
    ecx = (*(long *)(g_FtObservedAbsoluteData_004BE710 + 0));
    if (ecx == 3) {
        /* Each arm keeps its own full call, as in the original. */
        if ((long)g_net_active_direct_play_player_count > 0)
            ft_render_lft_text((const char *)(uintptr_t)FT_U((uintptr_t)((unsigned char *)&g_menu_texts_by_language) + 0x28u + (*(long *)(g_FtObservedAbsoluteData_004BE5F4 + 24)) * 25 * 8), FT_I((uintptr_t)&g_app_system_font_handles[1]), 160 - counters.title_width / 2, 174);
        else
            ft_render_lft_text((const char *)(uintptr_t)FT_U((uintptr_t)((unsigned char *)&g_menu_texts_by_language) + 0x30u + (*(long *)(g_FtObservedAbsoluteData_004BE5F4 + 24)) * 25 * 8), FT_I((uintptr_t)&g_app_system_font_handles[1]), 160 - counters.title_width / 2, 174);
    } else {
        eax = (*(long *)(g_FtObservedAbsoluteData_004BE710 + 0));
        if (eax == 4) {
            ft_render_lft_text((const char *)(uintptr_t)FT_U((uintptr_t)((unsigned char *)&g_menu_texts_by_language) + 0x2Cu + (*(long *)(g_FtObservedAbsoluteData_004BE5F4 + 24)) * 25 * 8), FT_I((uintptr_t)&g_app_system_font_handles[1]), 160 - counters.title_width / 2, 174);
        }
    }
    ft_app_exchange_direct_play_session((int *)g_FtObservedAbsoluteData_004BE710, (unsigned char *)&g_settings_menu);

label_0040B46A:
    if ((*(long *)(g_FtObservedAbsoluteData_004BE718 + 0)) != 1)
        goto label_0040B52B;
    ft_gfx_reset_region_node_chain();
    if ((*(long *)(g_FtObservedAbsoluteData_004BE710 + 0)) == 4) {
        ecx = ft_render_measure_lft_text_width((const char *)(uintptr_t)FT_U((uintptr_t)((unsigned char *)&g_menu_texts_by_language) + 0x30u + (*(long *)(g_FtObservedAbsoluteData_004BE5F4 + 24)) * 25 * 8), FT_I((uintptr_t)&g_app_system_font_handles[1]));
        esi = (long)ecx / 2;
        ft_gfx_append_region_node(147 - esi, 9, ecx, -9, 0);
        ft_gfx_render_region_node_chain_to_buffer((*(unsigned long *)(g_FtObservedAbsoluteData_004BE8B0 + 8)), FT_I(((unsigned long)(uintptr_t)(g_display_dimensions + 0)) + FT_I((uintptr_t)&g_FtDisplayModeIndexByOffset4BE730) * 8));
        ft_render_lft_text((const char *)(uintptr_t)FT_U((uintptr_t)((unsigned char *)&g_menu_texts_by_language) + 0x30u + (*(long *)(g_FtObservedAbsoluteData_004BE5F4 + 24)) * 25 * 8), FT_I((uintptr_t)&g_app_system_font_handles[1]), 160 - esi, 174);
    }
    ft_app_process_multiplayer_sync_stage2(g_FtObservedAbsoluteData_004BE710, &g_settings_menu);

label_0040B52B:
    if ((*(long *)(g_FtObservedAbsoluteData_004BE718 + 0)) == 2) {
        eax = FT_U((uintptr_t)&g_FtInputRateBField4BE8A0 + 4) & 0x7fffffff;
        ecx = FT_U((uintptr_t)&g_FtInputRateBField4BE8A0);
        if ((eax | ecx) == 0)
            ft_sys_set_input_counter_and_rate_b_on_code6(0, 6);
    }
    eax = g_gfx_active_level_shadow_data;
    FT_U((uintptr_t)&g_FtActiveColorLookupTableByOffset5C80A8) = eax;
    eax = FT_I((uintptr_t)&g_FtDisplayModeIndexByOffset4BE730) * 8;
    ecx = FT_I(((unsigned long)(uintptr_t)(g_display_dimensions + 0)) + eax);
    edx = FT_I(((unsigned long)(uintptr_t)(g_display_dimensions + 4)) + eax);
    ft_render_configure_software_render_target(FT_U((uintptr_t)&g_FtSoftwareFramebufferByOffset4BE840), ecx, ecx, edx, 8);
    } else {
        (*(long *)(g_FtObservedAbsoluteData_004BE710 + 0)) = 2;
        (*(long *)(g_FtObservedAbsoluteData_004BE560 + 8)) = 0;
    }
label_0040B59C:
    eax = (*(unsigned long *)(g_FtObservedAbsoluteData_004BE844 + 16)) & 0x7fffffff;
    ecx = (*(unsigned long *)(g_FtObservedAbsoluteData_004BE844 + 12));
    if ((eax | ecx) != 0) {
        if ((*(double *)(g_FtObservedAbsoluteData_004BE844 + 12)) < 1306.8)
            return;
    }
    ft_app_draw_software_resource_at_pixel_position(g_app_shutdown_renderer_handles[0], 0, 0);
    /* Corner overlays: the right and bottom positions are computed inside
     * each call, as in the ASM. */
#define FT_MODE_WIDTH FT_I(((unsigned long)(uintptr_t)(g_display_dimensions + 0)) + FT_I((uintptr_t)&g_FtDisplayModeIndexByOffset4BE730) * 8)
#define FT_MODE_HEIGHT FT_I(((unsigned long)(uintptr_t)(g_display_dimensions + 4)) + FT_I((uintptr_t)&g_FtDisplayModeIndexByOffset4BE730) * 8)
#define FT_SHUTDOWN_LAYOUT_FIELD_08 FT_I((*(unsigned long *)(g_FtObservedAbsoluteData_00563C58 + 0)) + 8)
#define FT_SHUTDOWN_LAYOUT_FIELD_0C FT_I((*(unsigned long *)(g_FtObservedAbsoluteData_00563C58 + 0)) + 12)
    ft_app_draw_software_resource_at_pixel_position(g_app_shutdown_renderer_handles[1], FT_MODE_WIDTH - FT_SHUTDOWN_LAYOUT_FIELD_08, 0);
    ft_app_draw_software_resource_at_pixel_position(g_app_shutdown_renderer_handles[2], 0, FT_MODE_HEIGHT - FT_SHUTDOWN_LAYOUT_FIELD_0C);
    ft_app_draw_software_resource_at_pixel_position(g_app_shutdown_renderer_handles[3], FT_MODE_WIDTH - FT_SHUTDOWN_LAYOUT_FIELD_08,
                                        FT_MODE_HEIGHT - FT_SHUTDOWN_LAYOUT_FIELD_0C);
#undef FT_MODE_WIDTH
#undef FT_MODE_HEIGHT
#undef FT_SHUTDOWN_LAYOUT_FIELD_08
#undef FT_SHUTDOWN_LAYOUT_FIELD_0C
}

#undef FT_I
#undef FT_U
#undef FT_S
#undef FT_US
#undef FT_B
#undef g_FtRendererSavedMode4C5334
#undef g_FtObservedAbsoluteData_004BE844
#undef g_FtObservedAbsoluteData_004BE594
#undef g_FtObservedAbsoluteData_004BE578
#undef g_FtSoftwareFramebufferByOffset4BE840
#undef g_display_dimensions

extern int32_t ft_render_software_renderer_dispatch1c(
    uint32_t resource,
    FtFixedScreenPositionPartial *position,
    void *transform);
/* Origine : 0x0040B670 DrawSoftwareResourceAtPixelPosition. */
int32_t ft_app_draw_software_resource_at_pixel_position(
    uint32_t resource,
    int32_t x,
    int32_t y)
{
    FtFixedScreenPositionPartial position;

    position.x_00 = x << 8;
    position.y_04 = y << 8;
    return ft_render_software_renderer_dispatch1c(resource, &position, NULL);
}

#include "base_types.h"

/* Origine : 0x0040B6A0 DrawSoftwareResourceAtPixelPositionWithTransform. */
int32_t ft_app_draw_software_resource_at_pixel_position_with_transform(
    uint32_t resource,
    int32_t x,
    int32_t y,
    float scale,
    float angle)
{
    FtFixedScreenPositionPartial position;
    FtSoftwareRenderTransform transform;

    position.x_00 = x << 8;
    position.y_04 = y << 8;
    transform.scale_00 = scale;
    transform.angle_04 = angle;
    return ft_render_software_renderer_dispatch1c(resource, &position, &transform);
}

/*
 * Rendu logiciel du menu principal, regions de legendes et textes animes.
 *
 * Original routine range: 0x0040B6F0-0x0040C0A1
 * Original compilation unit: not established.
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include <string.h>

#include "base_types.h"

/* Keep this measured order: the current caption paths emit FLD timer /
 * FCOMP limit in all four tests. See historical/0040B6F0, unit_main_menu_20261017.
 * The required order depends on earlier declarations: since 00409F90 declares
 * the 0047DFE0 text table, the limit must come first here. */


#define g_FtDisplayModeIndexByOffset4BE730 (*(unsigned long *)&g_FtDisplayModeIndexByOffset4BE730)
#define g_FtColorLookupTableByOffset525E64 (*(unsigned long *)&g_FtColorLookupTableByOffset525E64)
#define g_FtActiveColorLookupTableByOffset5C80A8 (*(unsigned long *)&g_FtActiveColorLookupTableByOffset5C80A8)
#define g_display_dimensions ((unsigned char *)&g_display_dimensions)
#define g_FtObservedInitializedBlock_0047E4D8 ((unsigned char *)&g_FtObservedInitializedBlock_0047E4D8)
#define g_FtSoftwareFramebufferByOffset4BE840 ((unsigned char *)&g_FtSoftwareFramebufferByOffset4BE840)
#define g_gfx_active_level_shadow_data ((unsigned char *)&g_gfx_active_level_shadow_data)
#define g_FtRendererSavedCurrentObject4C5320 ((unsigned char *)&g_FtRendererSavedCurrentObject4C5320)
#define g_FtRendererSavedMode4C5334 ((unsigned char *)&g_FtRendererSavedMode4C5334)
#define g_app_system_font_handles ((unsigned char *)&g_app_system_font_handles)

#undef g_FtDisplayModeIndexByOffset4BE730
#undef g_FtColorLookupTableByOffset525E64
#undef g_FtActiveColorLookupTableByOffset5C80A8
#undef g_display_dimensions
#undef g_FtObservedInitializedBlock_0047E4D8
#undef g_FtSoftwareFramebufferByOffset4BE840
#undef g_gfx_active_level_shadow_data
#undef g_FtRendererSavedCurrentObject4C5320
#undef g_FtRendererSavedMode4C5334
#undef g_app_system_font_handles

/*
 * Draws the five race result rows into the software framebuffer.
 *
 * Probable original compilation unit: 0x0040C0B0-0x0040C3E3
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include "base_types.h"

extern void (__cdecl *g_render_default_transition_callbacks[5])(long unused, unsigned char code);

#define g_display_dimensions ((unsigned long (*)[2])&g_display_dimensions)
#define g_FtDisplayModeIndexByOffset4BE730 (*(unsigned long *)&g_FtDisplayModeIndexByOffset4BE730)
#define g_FtSoftwareFramebufferByOffset4BE840 (*(unsigned long *)&g_FtSoftwareFramebufferByOffset4BE840)
#define g_FtColorLookupTableByOffset525E64 (*(unsigned long *)&g_FtColorLookupTableByOffset525E64)
#define g_FtActiveColorLookupTableByOffset5C80A8 (*(unsigned long *)&g_FtActiveColorLookupTableByOffset5C80A8)
#define g_gfx_active_level_shadow_data (*(unsigned long *)&g_gfx_active_level_shadow_data)

#undef g_display_dimensions
#undef g_FtDisplayModeIndexByOffset4BE730
#undef g_FtSoftwareFramebufferByOffset4BE840
#undef g_FtColorLookupTableByOffset525E64
#undef g_FtActiveColorLookupTableByOffset5C80A8
#undef g_gfx_active_level_shadow_data

/*
 * Isolated menu world-object preview renderer.
 *
 * Probable original compilation unit: 0x0040C470-0x0040C5E2
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include "base_types.h"

#define g_FtSoftwareFramebufferByOffset4BE840 (*(FtAddress32 *)&g_FtSoftwareFramebufferByOffset4BE840)
#define g_FtDisplayModeIndexByOffset4BE730 (*(unsigned long *)&g_FtDisplayModeIndexByOffset4BE730)
#define g_FtObservedAbsoluteData_004BE5F4 ((unsigned char *)&g_FtObservedAbsoluteData_004BE5F4)

#undef g_FtSoftwareFramebufferByOffset4BE840
#undef g_FtDisplayModeIndexByOffset4BE730
#undef g_FtObservedAbsoluteData_004BE5F4

#include "application/record_bank_initialization.h"
#include "application/record_bank_initialization_symbols.h"

#undef g_display_dimensions
#undef g_input_state_byte_table_base

extern uint8_t g_FtObservedByteLookup_0047DD68[256];


/* Origine : 0x004BF580 g_FtObservedAbsoluteData_004BF580. */
FtSettings g_settings_menu;

/* Mutable cheat state belongs to the menu routines above. The shared
 * cheat-string table retains its existing external storage owner. */
#undef g_FtCheatStateDirtyFlagByOffset4BE58C

#undef g_FtCheatIndexOrderByOffset4BE6E0

#undef g_FtCheatSelectionRefreshFlagByOffset4BE728
// GLOBAL: FUNWIN 0x004BE710
uint8_t g_FtObservedAbsoluteData_004BE710[4];

// GLOBAL: FUNWIN 0x004BE718
uint8_t g_FtObservedAbsoluteData_004BE718[4];

// GLOBAL: FUNWIN 0x004BE720
uint8_t g_FtObservedAbsoluteData_004BE720[8];


#undef g_FtCheatIndexCountByOffset4BE858
