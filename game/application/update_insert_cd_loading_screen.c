/**
 * @file update_insert_cd_loading_screen.c
 * @brief Écran « insérez le CD », fin de l'initialisation et choix du mode graphique
 * (0x00418270-0x004185D3).
 *
 * Fichier d'origine : sa réserve 0x00479800-0x00479817 (0,45, 0,5, 0,55) répète 0,45 et 0,5 de
 * ft_app_run_game_frame, les deux routines étaient donc dans deux fichiers.
 */
#include "game/application/update_insert_cd_loading_screen.h"
#include "game/text/ft_text.h"
#include "platform/ft_input.h"
#include "render/software/graphics_dispatch.h"
#include "game/audio/cd_audio.h"
#include "game/application/application_main_window.h"
#include "game/application/finalize_game_initialization.h"
#include "game/application/race_session_loading.h"
#include "game/application/system_graphics_loading.h"
#include "game/application/track_asset_names.h"


/* Origine : 0x00418270 UpdateInsertCdLoadingScreen. */
/** Écran « insérez le CD » : l'affiche tant que le disque manque, puis termine l'initialisation. */
void ft_app_update_insert_cd_loading_screen(void)
{
    char text[52];
    int32_t i;

    g_render_active_color_lookup_table = g_race_color_lookup_table;
    g_render_lft_font_slots[g_app_system_font_handles[6]].horizontal_alignment = 1;

    /* La version française affichait toujours la langue 5. */
    sprintf(text, "%s", ft_text(FT_TEXT_INSERT_CD_LINE1, ft_language_current()));
    ft_render_lft_text(text, g_app_system_font_handles[6],
        (int32_t)((double)((int32_t)g_frame_width) * 0.5),
        (int32_t)((double)((int32_t)g_frame_height) * 0.45));

    sprintf(text, "%s", ft_text(FT_TEXT_INSERT_CD_LINE2, ft_language_current()));
    ft_render_lft_text(text, g_app_system_font_handles[6],
        (int32_t)((double)((int32_t)g_frame_width) * 0.5),
        (int32_t)((double)((int32_t)g_frame_height) * 0.55));

    g_render_lft_font_slots[g_app_system_font_handles[6]].horizontal_alignment = 0;
    ft_gfx_present_frame_impl();
    ft_platform_poll_direct_input_events();

    if (ft_platform_get_keyboard_key_state(FT_KEY_RETURN) == 1) {
        ft_app_finalize_game_initialization();
    }
    if (ft_platform_get_keyboard_key_state(FT_KEY_ESCAPE) == 1) {
        g_application_lifecycle_phase = 2;
        g_game_initialization_ready = 0;
        g_game_lifecycle_state = 0;
    }

    if (g_game_initialization_ready == 1) {
        i = 0;
        while (i < ((int32_t)g_frame_width) * ((int32_t)g_frame_height)) {
            (*(uint8_t **)(void *)&g_frame_buffer)[i] = 0;
            ++i;
        }

        g_render_lft_font_slots[g_app_system_font_handles[6]].horizontal_alignment = 1;
        sprintf(text, "LOADING");
        ft_render_lft_text(text, g_app_system_font_handles[6],
            (int32_t)((double)((int32_t)g_frame_width) * 0.5),
            (int32_t)((double)((int32_t)g_frame_height) * 0.5));
        g_render_lft_font_slots[g_app_system_font_handles[6]].horizontal_alignment = 0;
        ft_gfx_present_frame_impl();
    }
}


/* Origine : 0x00418450 FinalizeGameInitialization. */
/**
 * @brief Fin de l'initialisation : lit les pistes du CD audio s'il est présent et prépare les menus
 *        (voir game_lifecycle_graphics.h).
 */
int32_t ft_app_finalize_game_initialization(void)
{
    int32_t byte_offset;

    ft_audio_update_cd_audio_status();
    if (g_audio_cd_state.is_media_present == 1) {
        ft_audio_read_cd_audio_disc_track_information();
    }

    byte_offset = 8;
    do {
        g_game_unread_cd_audio_word =
            *(int32_t *)((char *)g_audio_cd_state.track_lengths_frames + byte_offset);
        byte_offset += 4;
    } while (byte_offset < 16);

    g_game_initialization_ready = 1;
    g_game_lifecycle_state = 1;
    return 1;
}

/* Origine : 0x00418490 ApplySelectedGraphicsMode. */
/**
 * @brief Applique le mode graphique choisi (0 : 320 × 200 en 8 bits...) aux dimensions de l'affichage
 *        (voir game_lifecycle_graphics.h).
 */
int32_t ft_app_apply_selected_graphics_mode(void)
{
    int32_t mode;

    mode = g_graphics_mode_selection;
    if (mode == 0) {
        g_graphics_width = 320;
        g_graphics_height = 200;
        g_graphics_color_depth = 8;
        g_graphics_back_buffer_count = 1;
        if (ft_render_reinitialize_graphics_backend() != 0) {
            goto done;
        }
        sprintf((g_graphics_error_buffer_anchor), "Cannot use this graphics mode.\n");
        g_game_unread_graphics_error_flag = 1;
        return 0;
    }

    if (mode == 1) {
        g_graphics_width = 640;
        g_graphics_height = 480;
        g_graphics_color_depth = 8;
        g_graphics_back_buffer_count = 1;
        if (ft_render_reinitialize_graphics_backend() != 0) {
            goto done;
        }
        sprintf((g_graphics_error_buffer_anchor), "Cannot use this graphics mode.\n");
        g_game_unread_graphics_error_flag = 1;
        return 0;
    }

    if (mode == 2) {
        g_graphics_width = 800;
        g_graphics_height = 600;
        g_graphics_color_depth = 8;
        g_graphics_back_buffer_count = 1;
        if (ft_render_reinitialize_graphics_backend() != 0) {
            goto done;
        }
        sprintf((g_graphics_error_buffer_anchor), "Cannot use this graphics mode.\n");
        g_game_unread_graphics_error_flag = 1;
        return 0;
    }
done:
    return 0;
}

/* Origine : 0x004185A0 ConfigureDefault320x200RenderTarget. */
/** @brief Cible de rendu par défaut : l'image de 320 × 200 en 8 bits (voir game_lifecycle_graphics.h). */
int32_t ft_app_configure_default_320x200_render_target(void)
{
    g_frame_width = 320u;
    g_frame_height = 200u;
    return ft_render_configure_software_render_target(g_frame_buffer, 320u, 320u, 200u, 8u);
}
