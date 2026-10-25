/*
 * Front-end sequence frame, menu scene setup and shutdown (0x00402970-0x00403AD1).
 *
 * Original file proven by its constant pool, 0x00479058-0x00479107 (1.0 ... 10.0):
 * the next file keeps its own copy of 1.0 at 0x00479108. 004038C0 and 00403AD0
 * use no constant and stay with the preceding routines.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */

#include <stdlib.h>
#include "settings/game_settings.h"
#include "renderer/software_render_parameters.h"
#include <string.h>

/* Compiled as C++ for operator new and delete (0x004695E0, 0x004695F0,
 * called by the original routines); every name keeps C linkage. */
extern "C" {

#include "renderer/update_frontend_sequence_frame.h"
#include "application/menu_pages.h"
#include "renderer/configure_current_display_mode.h"
#include "renderer/initialize_menu_resources_and_state.h"
#include "renderer/apply_animated_menu_framebuffer_ripple.h"
#include "audio/cd_audio.h"
#include "application/menu_text_tables.h"

/* Field accessors over the observed data blocks. */
#define FT_LONG_IN(block, offset) (*(long *)(void *)((block) + (offset)))
#define FT_WORD_IN(block, offset) (*(short *)(void *)((block) + (offset)))
#define FT_ADDRESS_IN(block, offset) (*(FtAddress32 *)(void *)((block) + (offset)))
#define FT_DOUBLE_IN(block, offset) (*(double *)(void *)((block) + (offset)))


/* Front-end sequence state. The scalar double view of 0x004BE850 keeps the
 * original FPU operand order; literal doubles emit the proven .rdata pool. */
/* Double view of owner 0x004BE844 + 12; no separate storage is defined here.
 * A scalar declaration preserves the original FPU operand order. */
#define FT_FRONTEND_PALETTE_PHASE FT_LONG_IN(g_FtObservedAbsoluteData_0047DC40, 0)
#define FT_FRONTEND_CD_OVERRIDE FT_LONG_IN(g_FtObservedAbsoluteData_0047DC60, 0)
#define FT_FRONTEND_PAD_RECORD ((unsigned char *)(void *)(g_FtObservedAbsoluteData_004BA9E8 + 16))

/* Shutdown resources, released in the original fixed order. */
#define g_ShutdownState g_gfx_is_sound_queue_enabled
#define g_GraphicsResourceGroupA \
    (g_menu_palette_resources.sprite_handles)
#define g_GraphicsResourceGroupB \
    ((unsigned long *)(void *)g_FtOpaqueZeroFillRegion_004BE7D0)

/* Owned data, in original address order. */

/* Origine : 0x0047E920 g_FtMenuTablePath. */
char g_menu_table_path[23] = "baltazar\\data\\menu.tab";

/** Chemin du fichier des couleurs des menus (palette au décalage 8). */
/* Origine : 0x0047E938 g_FtString0047E938. */
char g_menu_color_file_path[23] = "baltazar\\data\\menu.col";

/* The 352-byte menu world-object block is allocated by the C++ dynamic
 * initializer of this global: MSVC emits $E2 (0x00402970, jmp $E1) and $E1
 * (0x00402980, operator new and store) and registers $E2 in .CRT$XCU, the
 * single entry the original holds at 0x0047C004 between __xc_a and __xc_z. */
/* Origine : 0x004BE570 g_FtMenuWorldObjectRecords. */
FtAddress32 g_menu_world_object_records = (FtAddress32)(uintptr_t)operator new(352);

extern long g_menu_sound_output_level;

extern long g_menu_local_ready_state;
extern double g_menu_credits_time;
extern long g_menu_frontend_result;

extern double g_menu_ripple_in_time;
extern FtAddress32 g_menu_palette;

extern FtCdpDecoder g_menu_intro_decoder;



extern long g_menu_sound_available;

extern FtAddress32 g_menu_car_mesh_file;
extern FtAddress32 g_menu_script_file;
extern long g_menu_car_carousel_direction;
extern long g_menu_skip_frontend_update;
extern FtAddress32 g_menu_car_placement_file;
extern long g_menu_cd_check_timer;
extern long g_menu_language_index;


extern long g_menu_pending_network_role_selection;

extern FtAddress32 g_menu_car_texture_allocation;

extern long g_game_skip_display_mode_prepass_once;


extern FtAddress32 g_game_main_render_state_address;

extern FtAddress32 g_menu_track_sprites;
extern FtAddress32 g_menu_credits_first_sprite;
extern long g_menu_is_settings_saved;



extern int32_t g_gfx_is_sound_queue_enabled;

extern long g_menu_frame_tick;
extern long g_menu_car_spin_time;
extern FtAddress32 g_menu_intro_videos[6];

extern double g_menu_start_race_fade_time;



extern FtAddress32 g_game_active_palette_buffer_address;

extern double g_frame_delta_time;


extern long g_menu_is_loaded;
extern long g_menu_is_track_picture_dirty;
extern FtAddress32 g_menu_title_sprite;
extern long g_menu_track_picture_sprite;
extern FtAddress32 g_menu_car_select_pictures;
extern long g_menu_is_key_conflict_shown;

/* Origine : 0x004029A0 InitializeMenuSceneResources. */
/*
 * Allocates menu scene buffers, loads menu color/table resources, initializes
 * the software framebuffer, draws the initial menu label, then starts menu
 * input/sound/resource state.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_gfx_initialize_menu_scene_resources(void)
{
    FtAddress32 render_target;
    long text_width;
    FtAddress32 entry_offset;

    g_menu_skip_frontend_update = 0;
    g_gfx_display_mode_index = 0;

    g_menu_palette_resources.palette =
        (FtAddress32)(uintptr_t)operator new(0x300);
    ft_file_read_exact_file_slice_at_offset(
        g_menu_color_file_path,
        (void *)(uintptr_t)g_menu_palette_resources.palette,
        0x300,
        8);
    g_menu_palette =
        g_menu_palette_resources.palette;

    g_gfx_software_framebuffer =
        (FtAddress32)(uintptr_t)operator new(0xfb41);
    render_target = ft_scene_initialize_world_memory_pools();
    g_game_skip_display_mode_prepass_once = 1;
    g_game_main_render_state_address = render_target;
    ft_gfx_configure_current_display_mode();
    ft_render_graphics_backend_dispatch30(g_menu_palette);

    if (*(FtAddress32 *)(uintptr_t)g_FtObservedAbsoluteData_0047DC60 != 0) {
        FtAddress32 cursor;

        g_menu_language_index = 5;
        cursor = (FtAddress32)((unsigned char *)&(*(unsigned long *)((unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0 + 0x4)) + 8);
        do {
            *(FtAddress32 *)(uintptr_t)cursor = 1;
            cursor += 0x640;
            *(FtAddress32 *)(uintptr_t)(cursor - 0x63c) = 0;
        } while (cursor < (FtAddress32)((unsigned char *)&(*(unsigned long *)((unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0 + 0x4)) + 16008));
    }

    g_menu_color_table.allocation =
        (FtAddress32)(uintptr_t)operator new(0x1ffff);
    g_menu_color_table.table =
        (g_menu_color_table.allocation + 0xffff) &
        0xffff0000;
    ft_file_read_exact_file_slice_at_offset(
        g_menu_table_path,
        (void *)(uintptr_t)g_menu_color_table.table,
        0x10000,
        0);
    g_gfx_active_level_shadow_data = g_menu_color_table.table;
    g_FtActiveColorLookupTableByOffset5C80A8 = g_menu_color_table.table;

    entry_offset = g_gfx_display_mode_index << 3;
    ft_render_configure_software_render_target(
        g_gfx_software_framebuffer,
        g_display_dimensions[g_gfx_display_mode_index].width,
        g_display_dimensions[g_gfx_display_mode_index].width,
        g_display_dimensions[g_gfx_display_mode_index].height,
        8);

    render_target = g_gfx_software_framebuffer;
    for (entry_offset = 0; entry_offset < 0xfa00; entry_offset += 4) {
        *(FtAddress32 *)(uintptr_t)(render_target + entry_offset) = 0;
    }

    text_width = ft_render_measure_lft_text_width(
        (const char *)(uintptr_t)*(FtAddress32 *)(uintptr_t)(
            (FtAddress32)(uintptr_t)((FtAddress32 *)((unsigned char *)&g_menu_texts_by_language + 0xb8)) +
            ((g_menu_language_index +
              g_menu_language_index * 4) +
             (g_menu_language_index +
              g_menu_language_index * 4) * 4) * 8),
        g_app_system_font_handles[7]);
    ft_render_lft_text(
        (const char *)(uintptr_t)*(FtAddress32 *)(uintptr_t)(
            (FtAddress32)(uintptr_t)((FtAddress32 *)((unsigned char *)&g_menu_texts_by_language + 0xb8)) +
            ((g_menu_language_index +
              g_menu_language_index * 4) +
             (g_menu_language_index +
              g_menu_language_index * 4) * 4) * 8),
        g_app_system_font_handles[7],
        160 - text_width / 2,
        94);

    ft_gfx_present_software_framebuffer();
    ft_scene_initialize_world_spatial_index(0x7d0, 0x7d0, 0xb);
    *(FtAddress32 *)(uintptr_t)(g_game_main_render_state_address + 0x3c) = 0;
    g_software_render_parameters.workspace_a = g_gfx_software_framebuffer;

    entry_offset = g_gfx_display_mode_index << 3;
    ft_gfx_initialize_software_rasterizer(
        g_display_dimensions[g_gfx_display_mode_index].width,
        g_display_dimensions[g_gfx_display_mode_index].height,
        0);
    ft_gfx_initialize_menu_sound_and_warn_if_unavailable();
    ft_platform_poll_direct_input_events();
    ft_gfx_initialize_menu_resources_and_state();
}

/*
 * ABI bridge contract:
 *   EAX = width, EBX = height, ESI = context. The caller cleans the stack;
 *   EBX and ESI are preserved. The wrapper ignores the kernel result and
 *   returns 1.
 */
// ABI BRIDGE: FUNWIN 0x00402b90
/* Origine : 0x00402B90 InitializeSoftwareRasterizer. */
int ft_gfx_initialize_software_rasterizer(
    unsigned long width,
    unsigned long height,
    FtAddress32 context)
{
#if defined(_MSC_VER) && defined(_M_IX86)
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov eax, width
        mov ebx, height
        mov esi, context
        call InitializeSoftwareRasterizerRegisterKernel
        mov edi, edi
    }
#else
    InitializeSoftwareRasterizerRegisterKernel(width, height, context);
#endif
    return 1;
}

/* Origine : 0x00402BB0 UpdateFrontendSequenceFrame. */
/*
 * Advances the front-end sequence one frame: polls input, advances transition
 * timers, updates media, prepares the palette and presents the frame.
 *
 * Parameters: none.
 * Returns: current front-end result code.
 * The existing shared-exit labels preserve the individually proven body.
 */
long ft_gfx_update_frontend_sequence_frame(void)
{
    unsigned char *input_record;
    long pad_index;
    long tick_index;
    short axis_value;
    long converted_value;
    long palette_blend;
    long random_track;
    FtAddress32 voice;
    FtAddress32 *resource_cursor;
    double overlay_position;

    if (g_menu_skip_frontend_update != 0) {
        goto finish;
    }

    ft_render_restore_graphics_surfaces();
    g_frame_delta_time = ft_gfx_update_and_read_clamped_application_time_delta();
    ft_platform_poll_joystick_input_state();
    g_menu_frame_tick = 0;

    if ((long)g_frame_delta_time >= 0) {
        do {
            if ((long)g_frame_delta_time == g_menu_frame_tick) {
                g_menu_frame_time_step = g_frame_delta_time - (double)g_menu_frame_tick;
            } else {
                g_menu_frame_time_step = 1.0;
            }

            pad_index = 0;
            input_record = FT_FRONTEND_PAD_RECORD;
            do {
                if (input_record == FT_FRONTEND_PAD_RECORD) {
                    if (g_menu_pages[FT_MENU_PAGE_PLAYER2_CAR] == g_menu_snapshot_page) goto next_input_record;
                }
                if (input_record == FT_FRONTEND_PAD_RECORD + 68) {
                    if (g_menu_pages[FT_MENU_PAGE_PLAYER1_CAR] == g_menu_snapshot_page) goto next_input_record;
                }
                if (*(long *)(void *)(input_record - 16) == 0 ||
                    *(long *)(void *)(input_record - 12) == 0) {
                    goto next_input_record;
                }

                if (input_record[16] != 0) {
                    if (g_menu_pad_button_latches.is_confirm_held[pad_index] == 0) {
                        ((unsigned char *)(uintptr_t)g_input_state_byte_table_base)[28] = 1;
                        g_menu_pad_button_latches.is_confirm_held[pad_index] = 1;
                    }
                } else {
                    g_menu_pad_button_latches.is_confirm_held[pad_index] = 0;
                }
                if (input_record[17] != 0) {
                    if (g_menu_pad_button_latches.is_back_held[pad_index] == 0) {
                        ((unsigned char *)(uintptr_t)g_input_state_byte_table_base)[1] = 1;
                        g_menu_pad_button_latches.is_back_held[pad_index] = 1;
                    }
                } else {
                    g_menu_pad_button_latches.is_back_held[pad_index] = 0;
                }

                axis_value = *(short *)(void *)input_record;
                converted_value = abs((int)axis_value);
                if (converted_value > FT_MENU_PAD_AXIS_THRESHOLD) {
                    if (g_menu_pad_axis_latches.is_horizontal_held[pad_index] == 0) {
                        if (axis_value < 0) {
                            ((unsigned char *)(uintptr_t)g_input_state_byte_table_base)[203] = 1;
                            g_menu_pad_axis_latches.is_horizontal_held[pad_index] = 1;
                        } else {
                            ((unsigned char *)(uintptr_t)g_input_state_byte_table_base)[205] = 1;
                            g_menu_pad_axis_latches.is_horizontal_held[pad_index] = 1;
                        }
                    }
                } else {
                    g_menu_pad_axis_latches.is_horizontal_held[pad_index] = 0;
                }

                axis_value = *(short *)(void *)(input_record + 2);
                converted_value = abs((int)axis_value);
                if (converted_value > FT_MENU_PAD_AXIS_THRESHOLD) {
                    if (g_menu_pad_axis_latches.is_vertical_held[pad_index] == 0) {
                        if (axis_value < 0) {
                            ((unsigned char *)(uintptr_t)g_input_state_byte_table_base)[200] = 1;
                            g_menu_pad_axis_latches.is_vertical_held[pad_index] = 1;
                        } else {
                            ((unsigned char *)(uintptr_t)g_input_state_byte_table_base)[208] = 1;
                            g_menu_pad_axis_latches.is_vertical_held[pad_index] = 1;
                        }
                    }
                } else {
                    g_menu_pad_axis_latches.is_vertical_held[pad_index] = 0;
                }
next_input_record:
                ++pad_index;
                input_record += 68;
            } while (input_record < FT_FRONTEND_PAD_RECORD + 136);

            ft_platform_poll_direct_input_events();
            ft_gfx_no_op_after_direct_input_poll();

            /* Literal doubles emit the original contiguous .rdata block at
             * 0x00479058; extern byte-array casts change FPU scheduling. */
            if (g_menu_voice_timer != 0.0) {
                g_menu_voice_timer = g_menu_frame_time_step + g_menu_voice_timer;
                if (g_menu_voice_timer <= 28.8) goto decoder_finished;
                if (!(g_menu_voice_timer < 1278.0)) goto decoder_finished;
                {
                    g_menu_intro_frame_time = g_menu_frame_time_step + g_menu_intro_frame_time;
                    if (g_menu_intro_frame_time >= 2.393103448275862) {
                        while (g_menu_intro_frame_time >= 2.393103448275862) {
                            g_menu_intro_frame_time = g_menu_intro_frame_time - 2.393103448275862;
                        }
                        ft_gfx_process_sound_queue_if_enabled();
                        if (ft_gfx_decode_next_cdp_frame(&g_menu_intro_decoder) == 0) {
                            g_menu_intro_frame_index = g_menu_intro_frame_index + 1;
                            if (g_menu_intro_frame_index == 6) {
                                g_menu_voice_timer = 1278.0;
                            } else {
                                g_menu_intro_decoder.file_data = g_menu_intro_videos[g_menu_intro_frame_index];
                                ft_gfx_initialize_cdp_decoder_from_file_data(&g_menu_intro_decoder);
                            }
                        }
                        if (g_menu_intro_decoder.frame_index == 2) {
                            ft_gfx_upload_cdp_palette(&g_menu_intro_decoder);
                        }
                    }
                }
decoder_finished:
                if (g_menu_voice_timer > 1312.56) {
                    ft_app_set_menu_input_lock_time(0);
                }
                if (g_menu_voice_timer >= 1335.6) {
                    g_menu_voice_timer = 0.0;
                    ft_render_graphics_backend_dispatch30(g_menu_palette);
                    voice = ft_audio_resolve_sound_voice_handle((*(unsigned long *)&g_menu_voice_first_handle));
                    g_menu_last_voice = voice;
                    if (voice != 0) {
                        ((long *)(uintptr_t)voice)[4] = 0;
                    }
                    voice = ft_audio_resolve_sound_voice_handle((*(unsigned long *)&g_menu_voice_second_handle));
                    g_menu_last_voice = voice;
                    if (voice != 0) {
                        ((long *)(uintptr_t)voice)[4] = 0;
                    }
                    ft_audio_clear_direct_sound_output_buffer_forwarder();
                    ft_audio_release_sound_resource_allocation_by_index(0, 0, 3);
                    g_menu_credits_time = 1079.9;
                }
            }

            if (g_menu_voice_timer == 0.0 &&
                g_menu_pages[FT_MENU_PAGE_LANGUAGE] != g_menu_snapshot_page &&
                g_menu_pages[FT_MENU_PAGE_NETWORK_SESSION] != g_menu_snapshot_page) {
                g_menu_credits_time = g_menu_credits_time + g_menu_frame_time_step;
                if (g_menu_credits_time >= 3780.0) {
                    g_menu_credits_time = 1080.0;
                }
                if (g_menu_credits_time >= 1080.0) {
                    converted_value = (long)(g_menu_credits_time - 1080.0);
                    if (converted_value % 168 == 0 && converted_value / 168 < 16) {
                        g_menu_needs_redraw = 1;
                    }
                }
            }

            if (g_menu_ripple_in_time != 0.0) {
                g_menu_ripple_in_time = g_menu_ripple_in_time + g_menu_frame_time_step;
                if (g_menu_ripple_in_time >= 28.8) {
                    g_menu_ripple_in_time = 0.0;
                }
            }
            if (g_menu_quit_fade_time != 0.0) {
                g_menu_quit_fade_time = g_menu_quit_fade_time + g_menu_frame_time_step;
                if (g_menu_quit_fade_time >= 28.8) {
                    ft_sys_reset_menu_input_and_selection_state();
                    ft_file_write_exact_file_contents("fun_win.btz", ((void *)&g_settings_menu), 1431);
                    g_menu_is_settings_saved = 1;
                    g_menu_frontend_result = 3;
                }
            }
            if (g_menu_start_race_fade_time != 0.0) {
                g_menu_start_race_fade_time = g_menu_frame_time_step + g_menu_start_race_fade_time;
                if (g_menu_start_race_fade_time >= 28.8) {
                    if (g_menu_network_session.role == 2) {
                        ft_sys_reset_menu_input_and_selection_state();
                    }
                    if (g_menu_network_session.role != 2 && g_menu_network_session.sync_stage < 1) {
                        g_menu_network_session.sync_stage = 1;
                    }
                    if (g_menu_network_session.sync_stage == 1) {
                        ft_app_process_multiplayer_sync_stage2((void *)&g_menu_network_session, ((void *)&g_settings_menu));
                    }
                    ft_file_write_exact_file_contents("fun_win.btz", ((void *)&g_settings_menu), 1431);
                    FT_FRONTEND_CD_OVERRIDE = 0;
                    g_menu_is_settings_saved = 1;
                    g_menu_frontend_result = 2;
                }
            }

            if (g_menu_car_spin_time > 0) {
                g_menu_car_spin_time += 27;
            }
            if (g_menu_pages[FT_MENU_PAGE_PLAYER1_CAR] == g_menu_snapshot_page ||
                g_menu_pages[FT_MENU_PAGE_PLAYER2_CAR] == g_menu_snapshot_page) {
                if ((double)g_menu_car_spin_time >= 160.0 &&
                    (double)g_menu_car_spin_time < 187.0) {
                    g_menu_is_track_picture_dirty = 1;
                } else if (g_menu_car_spin_time >= 400) {
                    g_menu_car_spin_time = 0;
                    g_menu_car_carousel_direction = 0;
                }
            } else {
                g_menu_car_spin_time = 0;
                g_menu_car_carousel_direction = 0;
            }
            if (g_menu_local_ready_state > 0) g_menu_local_ready_state += 27;
            if (g_menu_local_ready_state >= 600) g_menu_local_ready_state = 0;
            if (g_menu_network_ready_state > 0) g_menu_network_ready_state += 27;
            if (g_menu_network_ready_state >= 600) g_menu_network_ready_state = 0;
            if (g_menu_selector_spin_time > 0) g_menu_selector_spin_time += 27;
            if (g_menu_pages[FT_MENU_PAGE_TRACK] == g_menu_snapshot_page) {
                if ((double)g_menu_selector_spin_time >= 200.0 &&
                    (double)g_menu_selector_spin_time < 227.0) {
                    g_menu_is_track_picture_refresh_requested = 1;
                } else if (g_menu_selector_spin_time >= 400) {
                    g_menu_selector_spin_time = 0;
                }
            } else {
                g_menu_selector_spin_time = 0;
            }

            if (g_settings_menu.is_cd_music_enabled != 0 &&
                (g_menu_voice_timer == 0.0 || g_menu_voice_timer >= 1278.0) &&
                g_menu_pages[FT_MENU_PAGE_LANGUAGE] != g_menu_snapshot_page) {
                g_menu_cd_check_timer += 27;
                if (g_menu_cd_check_timer > 2000) {
                    g_menu_cd_check_timer = 0;
                    if (ft_audio_is_cd_audio_playing() == 0) {
                        ft_audio_clear_direct_sound_output_buffer_forwarder();
                        ft_audio_update_cd_audio_status();
                        if ((*(long *)&g_cd_audio_state_storage) == 1) {
                            ReadCdAudioDiscTrackInformation();
                            if (g_settings_menu.cd_track == -1) {
                                random_track = rand();
                                ft_audio_play_cd_audio_track((random_track * (*(long *)((unsigned char *)&g_cd_audio_state_storage + 0x124))) / 32768 + 1);
                            } else if (g_settings_menu.cd_track == 0) {
                                ft_audio_play_cd_audio_track(7);
                            } else {
                                ft_audio_play_cd_audio_track(g_settings_menu.cd_track);
                            }
                        }
                    }
                }
            }
            if (g_menu_is_key_conflict_shown != 0) {
                g_menu_is_key_conflict_shown += 27;
                if ((double)g_menu_is_key_conflict_shown > 1100.0) {
                    g_menu_needs_redraw = 1;
                    g_menu_is_key_conflict_shown = 0;
                }
            }
            if (g_menu_is_settings_saved != 0) goto finish;
            if (g_menu_skip_frontend_update != 0) goto finish;

            g_menu_frame_tick = g_menu_frame_tick + 1;
        } while (g_menu_frame_tick <= (long)g_frame_delta_time);
    }

    if (g_menu_voice_timer != 0.0) {
        if (g_menu_voice_timer >= 28.8 && g_menu_voice_timer < 57.6) {
            palette_blend = (long)((g_menu_voice_timer - 28.8) * 9.375);
            ft_gfx_blend_rgb_palette_bytes(g_menu_white_palette, g_menu_intro_decoder.palette,
                g_menu_blend_palette, palette_blend);
            ft_render_graphics_backend_dispatch30(g_menu_blend_palette);
        } else if (g_menu_voice_timer >= 1249.2 && g_menu_voice_timer < 1278.0) {
            palette_blend = (long)((g_menu_voice_timer - 1249.2) * 9.375);
            ft_gfx_blend_rgb_palette_bytes(g_menu_intro_decoder.palette, g_menu_white_palette,
                g_menu_blend_palette, palette_blend);
            ft_render_graphics_backend_dispatch30(g_menu_blend_palette);
        }
        if (g_menu_voice_timer < 28.8) {
            palette_blend = (long)(g_menu_voice_timer * 9.375);
            ft_gfx_blend_rgb_palette_bytes(g_game_active_palette_buffer_address, g_menu_white_palette,
                g_menu_blend_palette, palette_blend);
            ft_render_graphics_backend_dispatch30(g_menu_blend_palette);
        } else if (g_menu_voice_timer >= 1306.8) {
            palette_blend = (long)((g_menu_voice_timer - 1306.8) * 9.375);
            ft_gfx_blend_rgb_palette_bytes(g_menu_white_palette, g_menu_palette,
                g_menu_blend_palette, palette_blend);
            ft_render_graphics_backend_dispatch30(g_menu_blend_palette);
        } else {
            if (FT_FRONTEND_PALETTE_PHASE != 0) {
                FT_FRONTEND_PALETTE_PHASE = 0;
                {
                    unsigned long *pixels = (unsigned long *)(uintptr_t)g_menu_back_buffer;
                    for (tick_index = 16000; tick_index != 0; --tick_index) *pixels++ = 0;
                }
                {
                    unsigned long *pixels = (unsigned long *)(uintptr_t)g_gfx_software_framebuffer;
                    for (tick_index = 16000; tick_index != 0; --tick_index) *pixels++ = 0;
                }
                (*(unsigned long *)&g_menu_voice_first_handle) = (FtAddress32)ft_gfx_start_non_positional_sound(0, 3, 65000, 22050);
                (*(unsigned long *)&g_menu_voice_second_handle) = (FtAddress32)ft_gfx_start_non_positional_sound(0, 3, 65000, 22050);
            }
        }
    }

    if (g_menu_applied_cd_volume != g_settings_menu.is_cd_music_enabled) {
        g_menu_applied_cd_volume = g_settings_menu.is_cd_music_enabled;
        ft_audio_set_cd_audio_output_for_level((long)((double)g_menu_applied_cd_volume * 25.5));
    }
    if (g_settings_menu.is_cd_music_enabled != 0 &&
        (g_menu_voice_timer == 0.0 || g_menu_voice_timer > 1278.0) &&
        g_menu_pages[FT_MENU_PAGE_LANGUAGE] != g_menu_snapshot_page &&
        g_menu_applied_cd_track_setting != g_settings_menu.cd_track) {
        g_menu_applied_cd_track_setting = g_settings_menu.cd_track;
        ft_audio_clear_direct_sound_output_buffer_forwarder();
        ft_audio_update_cd_audio_status();
        if ((*(long *)&g_cd_audio_state_storage) == 1) {
            ReadCdAudioDiscTrackInformation();
            if (g_settings_menu.cd_track == -1) {
                random_track = rand();
                ft_audio_play_cd_audio_track((random_track * (*(long *)((unsigned char *)&g_cd_audio_state_storage + 0x124))) / 32768 + 1);
            } else if (g_settings_menu.cd_track == 0) {
                ft_audio_play_cd_audio_track(7);
            } else {
                ft_audio_play_cd_audio_track(g_settings_menu.cd_track);
            }
        }
    }

    converted_value = g_settings_menu.sfx_volume * 6553;
    if (converted_value != g_menu_sound_output_level) {
        g_menu_sound_output_level = converted_value;
        if (converted_value == 0) {
            g_gfx_is_sound_queue_enabled = 0;
        } else if (g_menu_sound_available != 0) {
            g_gfx_is_sound_queue_enabled = 1;
        }
        if (g_gfx_is_sound_queue_enabled != 0 && g_menu_sound_available != 0) {
            ft_audio_set_sound_output_level(converted_value);
        }
    }

    if (g_menu_pages[FT_MENU_PAGE_LANGUAGE] == g_menu_snapshot_page) {
        if (FT_FRONTEND_CD_OVERRIDE == 0) {
            ((unsigned char *)(uintptr_t)g_input_state_byte_table_base)[28] = 1;
        }
        ((unsigned char *)(uintptr_t)g_input_state_byte_table_base)[28] = 1;
    }
    if (g_menu_voice_timer >= 1278.0 && g_menu_is_loaded != 0) {
        g_menu_is_loaded = 0;
        resource_cursor = g_menu_intro_videos;
        do {
            operator delete((void *)(uintptr_t)*resource_cursor);
            ++resource_cursor;
        } while (resource_cursor < g_menu_intro_videos + 6);
        ft_app_initialize_menu_canada_scene_resources();
        ft_render_graphics_backend_dispatch30(g_menu_white_palette);
    }

    if (ft_app_advance_script_player_frame() == -1) {
        ft_sys_set_input_counter_and_rate_a_on_code6(0, 6);
finish:
        /* Keep the shared early epilogue before the remaining frame work. */
        return g_menu_frontend_result;
    }
    if (g_menu_pages[FT_MENU_PAGE_NETWORK_ROLE] == g_menu_snapshot_page) {
        if (g_menu_pending_network_role_selection != 0) {
            ((long *)(uintptr_t)g_menu_snapshot_page)[5] = g_menu_pending_network_role_selection - 1;
            ((unsigned char *)(uintptr_t)g_input_state_byte_table_base)[28] = 1;
            ft_app_advance_script_player_frame();
            g_menu_pending_network_role_selection = 0;
        } else {
            ((unsigned char *)(uintptr_t)g_input_state_byte_table_base)[1] = 1;
        }
    }

    if (g_menu_ripple_in_time != 0.0) {
        overlay_position = g_menu_ripple_in_time * 1.7361111111111112 - 10.0;
        if (overlay_position < 0.0) overlay_position = 0.0;
        ft_gfx_apply_animated_menu_framebuffer_ripple(overlay_position);
    }
    if (g_menu_quit_fade_time != 0.0) {
        overlay_position = (28.8 - g_menu_quit_fade_time) *
            1.7361111111111112 - 10.0;
        if (overlay_position < 0.0) overlay_position = 0.0;
        ft_gfx_apply_animated_menu_framebuffer_ripple(overlay_position);
    }
    if (g_menu_start_race_fade_time != 0.0) {
        overlay_position = (28.8 - g_menu_start_race_fade_time) *
            1.7361111111111112 - 10.0;
        if (overlay_position < 0.0) overlay_position = 0.0;
        ft_gfx_apply_animated_menu_framebuffer_ripple(overlay_position);
    }
    ft_gfx_draw_timed_text_messages();
    ft_gfx_present_software_framebuffer();
    ++g_menu_frame_count;
    return g_menu_frontend_result;
}

/* Origine : 0x004038C0 ShutdownGameRuntimeResources. */
/*
 * Stops audio and renderer subsystems, releases renderer handles, then frees
 * owned shutdown allocations in the original fixed order.
 *
 * Parameters: none.
 * Returns: 1 after all release calls have been issued.
 */
int ft_gfx_shutdown_game_runtime_resources(void)
{
    unsigned long *resource;

    ft_audio_clear_direct_sound_output_buffer_forwarder();
    ft_audio_stop_cd_audio_playback();
    ft_render_graphics_backend_dispatch30((unsigned long)g_graphics_backend_config_block);
    ft_app_release_renderer_resource_pair_table();
    ft_audio_shutdown_sound_system();
    g_ShutdownState = 0;
    ft_app_release_script_player_memory_arena();
    ft_scene_shutdown_world_memory_pools();

    if ((*(unsigned long *)&g_menu_car_picture_sprite) != 0) ft_render_software_renderer_dispatch20(0, (*(unsigned long *)&g_menu_car_picture_sprite));
    if ((*(unsigned long *)&g_menu_track_picture_sprite) != 0) ft_render_software_renderer_dispatch20(0, (*(unsigned long *)&g_menu_track_picture_sprite));
    if (g_menu_title_sprite != 0) ft_render_software_renderer_dispatch20(0, g_menu_title_sprite);
    if (g_menu_credits_first_sprite != 0) ft_render_software_renderer_dispatch20(0, g_menu_credits_first_sprite);
    if (g_menu_credits_second_sprite != 0) ft_render_software_renderer_dispatch20(0, g_menu_credits_second_sprite);
    if (g_menu_car_select_sprite != 0) ft_render_software_renderer_dispatch20(0, g_menu_car_select_sprite);

    resource = g_GraphicsResourceGroupA;
    do {
        if (*resource != 0) ft_render_software_renderer_dispatch20(0, *resource);
        ++resource;
    } while (resource < g_GraphicsResourceGroupA + 5);

    resource = g_GraphicsResourceGroupB;
    do {
        if (*resource != 0) ft_render_software_renderer_dispatch20(0, *resource);
        ++resource;
    } while (resource < g_GraphicsResourceGroupB + 12);

    operator delete((void *)g_game_active_palette_buffer_address);
    operator delete((void *)g_menu_white_palette);
    operator delete((void *)g_menu_blend_palette);
    operator delete((void *)g_gfx_software_framebuffer);
    operator delete((void *)g_software_render_shared_workspace);
    operator delete((void *)g_menu_back_buffer);
    operator delete((void *)g_menu_palette_resources.palette);
    operator delete((void *)g_menu_script_file);
    operator delete((void *)g_render_sequence_record_table);
    operator delete((void *)g_app_canada_texture_load_buffer);
    operator delete((void *)g_app_canada_shadow_workspace_allocation);
    operator delete((void *)g_menu_car_placement_file);
    operator delete((void *)g_menu_car_mesh_file);
    operator delete((void *)g_menu_car_texture_allocation);
    operator delete((void *)g_menu_car_pictures);
    operator delete((void *)g_menu_track_sprites);
    operator delete((void *)g_menu_ign_logo_picture);
    operator delete((void *)g_menu_car_select_pictures);
    operator delete((void *)g_menu_flags_picture);
    operator delete((void *)g_menu_color_table.allocation);

    return 1;
}

/* Origine : 0x00403AD0 NoOpAfterDirectInputPoll. */
void ft_gfx_no_op_after_direct_input_poll(void)
{
}

} /* extern "C" */
