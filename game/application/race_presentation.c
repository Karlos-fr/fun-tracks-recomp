/**
 * @file race_presentation.c
 * @brief Présentation de la course : image de course, surimpressions et résultats (0x00436990-0x0043CA13).
 *
 * Fichier d'origine de ft_app_render_race_frame, ft_app_apply_framebuffer_warp_blend et
 * ft_app_update_race_results_presentation : aucune valeur ne se répète entre leurs réserves de
 * constantes (0x0047A578-0x0047A6BF) ; le fichier finit avant car_simulation_runtime (0x0043CA20).
 * race_presentation.h garde les déclarations de tous les anciens fichiers de présentation.
 */
#include "game/application/race_presentation.h"
#include "game/text/ft_text.h"
#include "platform/ft_math.h"
#include "game/renderer/region_rendering.h"
#include "game/simulation/world_object_records.h"
#include "game/simulation/dynamic_world_object_update.h"
#include "game/application/pause_render_options.h"
#include "game/players/players_menu.h"
#include "render/ft_render.h"
#include "render/ft_render_scene.h"
#include "game/players/race_humans.h"
#include "game/views/race_view_director.h"
#include "game/simulation/car.h"
#include "render/software/raster/software_rasterizer_command_list.h"
#include "game/application/race_participant.h"
#include "game/data/global_data_links.h"
#include "game/settings/game_settings.h"
#include "render/software/software_render_parameters.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/race_session_loading.h"
#include "game/application/render_race_hud_status.h"
#include "game/application/system_graphics_loading.h"
#include "render/software/lft_font.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_script_player_object_transforms.h"
#include "game/application/world_asset_loading.h"
#include "game/data/unresolved_absolute_tables.h"
#include "game/renderer/byte_band_lookup.h"
#include "game/renderer/empty_render_submission.h"
#include "game/renderer/renderer_byte_lookup.h"
#include "game/simulation/active_car_auxiliary_position.h"
#include "game/simulation/active_car_ghost_recording.h"
#include "game/simulation/active_car_sound_response.h"
#include "game/simulation/car_physics_initialization.h"
#include "game/simulation/dynamic_world_object_insert.h"
#include "game/simulation/eligible_car_race_times.h"
#include "game/simulation/race_participant_vehicles.h"
#include "game/simulation/race_render_configuration.h"
#include "game/simulation/race_timing_reset.h"
#include "game/simulation/race_world_initialization.h"
#include "game/ui/confirmation_prompt_overlay.h"
#include "game/ui/pause_menu_overlay.h"

/* Race frame; MSVC4.2 /O2, original 0x00436990. */


#define FT_FRAME_PTR(a) ((unsigned char *)(uintptr_t)(a))
#define FT_FRAME_CARS FT_FRAME_PTR(g_car_state_base)
#define FT_FRAME_CAR(i) (FT_FRAME_CARS+(i)*(int32_t)sizeof(FtSimCar))
#define FT_FRAME_AUX(i) (FT_FRAME_PTR(((uint8_t *)g_sim_car_camera_base))+(i)*200)
#define FT_FRAME_PART(i) (((FtRaceParticipant *)(uintptr_t)g_race_participant_base)+(i))
#define FT_FRAME_RENDERER FT_FRAME_PTR(g_world_renderer_state)
#define FT_FRAME_PIXEL_BUFFER FT_FRAME_PTR(g_frame_buffer)
#define FT_FRAME_WIDTH ((int32_t)g_frame_width)
#define FT_FRAME_HEIGHT ((int32_t)g_frame_height)
#define FT_FRAME_SINGLE g_race_is_single_view
#define FT_FRAME_COUNTDOWN g_race_end_fade_countdown
#define FT_FRAME_PULSE g_race_presentation_pulse
#define FT_FRAME_CHEAT_PULSE g_keyboard_cheat_toggle_flags[3]
#define FT_FRAME_CHEAT_OVERHEAD g_keyboard_cheat_toggle_flags[5]
#define FT_FRAME_ELIM(i) g_race_finish_banner_timers[i]
#define FT_FRAME_VIEWED g_app_observed_car_index
#define FT_FRAME_TRACK g_app_selected_track_index
#define FT_FRAME_VARIANT g_race_is_two_players
#define FT_FRAME_CYCLE g_sim_trackside_camera_index
#define FT_FRAME_TIMER g_dynamic_world_object_distance_gate_value
#define FT_FRAME_CONTROL_TIME g_race_start_countdown_time
#define FT_FRAME_EDITOR g_dynamic_world_object_distance_gate_flag
#define FT_FRAME_EDITOR_MODE g_race_editor_mode
#define FT_FRAME_EDITOR_CAR g_race_editor_car_index
#define FT_FRAME_EXTRA_OBJECT(i) (&g_race_car_name_objects[i])
#define FT_FRAME_FILTER g_render_world_object_filter
#define FT_FRAME_SELECTION g_race_observed_car_index
/* Camera records: 20-byte entries indexed by track*3 + cycle. */
#define FT_FRAME_CAMERA(i) (g_car_sound_track_references[i])
#define FT_FRAME_FILL_COLOUR (*(uint8_t *)&g_race_track_fill_colours[FT_FRAME_TRACK])


#undef HVAL
#undef g_frame_width

/*
 * Dessin du menu pause dans une cible logicielle temporaire, puis composition
 * au centre du framebuffer et restauration de la cible de rendu principale.
 *
 * Original routine range: 0x00438480-0x0043894E
 * Original compilation unit: not established.
 * Compiler profile: MSVC 4.2 /O2 /G5
 */

/** Recomp : hauteur du panneau du menu pause (100 dans le jeu), assez pour ses lignes OPTIONS et
 *  JOUEURS. */
#define FT_PAUSE_PANEL_HEIGHT 131
#define FT_PAUSE_PERCENT_STRING_FORMAT "%s"
#define FT_PAUSE_DECIMAL_INTEGER_FORMAT "%d"
#define FT_PAUSE_TWO_DIGIT_PLACEHOLDER "00"
#define FT_PAUSE_COLOR_LOOKUP g_race_color_lookup_table
#define FT_PAUSE_CD_TRACK_SELECTION g_race_game_mode
#define FT_PAUSE_MARKER_RESOURCE g_race_resource_handles[130]
#define FT_PAUSE_SELECTED_CD_TRACK_NUMBER g_race_cd_track_number
#define FT_PAUSE_RACE_MODE_STATE g_race_network_mode
#define FT_PAUSE_RACE_PARTICIPANT_COUNT g_race_championship_retries_left
#define FT_PAUSE_SYSTEM_FONT_HANDLES g_app_system_font_handles
#define FT_PAUSE_PROMPT_FONT g_app_system_font_handles[1]
#define FT_PAUSE_BLUE_LIGHT_FONT g_app_system_font_handles[3]
#define FT_PAUSE_RACE_SETUP_STATE g_race_results_screen_step
#define FT_PAUSE_PAUSE_MENU_SELECTION g_race_pause_menu_selection
#define FT_PAUSE_RACE_WORK_BUFFER g_race_large_work_buffer
#define FT_PAUSE_RACE_STATE_FLAG_A g_race_is_results_retry_taken
#define FT_PAUSE_RACE_STATE_FLAG_B g_race_pause_restart_ticks
#define FT_PAUSE_RENDERER_STATE g_race_color_blend_table
#define FT_PAUSE_CD_TRACK_CHOICE g_settings_race.cd_track
#define FT_PAUSE_LANGUAGE_INDEX g_settings_race.language
#define FT_PAUSE_ACTIVE_COLOR_LOOKUP g_render_active_color_lookup_table


/* confirmation prompt overlay. */
#define FT_PROMPT_COLOR_LOOKUP_TABLE g_race_color_lookup_table
#define FT_PROMPT_PROMPT_FONT_SLOT g_app_system_font_handles[1]
#define FT_PROMPT_FRAME_WIDTH g_frame_width
#define FT_PROMPT_FRAME_HEIGHT g_frame_height
#define FT_PROMPT_RACE_LARGE_WORK_BUFFER g_race_large_work_buffer
#define FT_PROMPT_FRAME_BUFFER g_frame_buffer
#define FT_PROMPT_RENDERER_STATE g_race_color_blend_table
#define FT_PROMPT_CONFIRMATION_PROMPT_MODE g_ui_confirmation_prompt_mode
#define FT_PROMPT_LANGUAGE_INDEX g_settings_race.language
#define FT_PROMPT_ACTIVE_COLOR_LOOKUP_TABLE \
    g_render_active_color_lookup_table
#define FT_PROMPT_FONT_HORIZONTAL_ALIGNMENT(slot) \
    (g_render_lft_font_slots[slot].horizontal_alignment)
#define FT_PROMPT_PROMPT_MODE_READ FT_PROMPT_CONFIRMATION_PROMPT_MODE
#define FT_PROMPT_PROMPT_FONT_SLOT_READ FT_PROMPT_PROMPT_FONT_SLOT

/* update race results presentation 00438b30. */
/* 0x527F28 */
            /* 0x5A20C0 */
      /* 0x552FFC */
             /* 0x563DC0 */
               /* 0x563C10 */
                /* 0x553000 */
            /* 0x5530A8 */
                /* 0x553280 */
        /* 0x553070 */
             /* 0x5C2703 */
                /* 0x552FD4 */
                     /* 0x552FE8 */
                     /* 0x552FEC */
                  /* 0x552F10 */
              /* 0x527F6C */
         /* 0x553068 */
            /* 0x563D40 */
               /* 0x563DB0 */
               /* 0x525E64 */
             /* 0x568C34 */
         /* 0x5C80A8 */
          /* 0x5C80B4 */
           /* 0x5285C8 */
               /* 0x5C2263, role not fully named */
               /* 0x5C217C, role not fully named */
               /* 0x55306C, role not fully named */
        /* 0x563D68 */
              /* 0x552FC4 */
            /* 0x5A20E0 */
          /* 0x563D00 */
       /* 0x55303C */
 /* 0x553040, state-8 one-based view */
    /* 0x553010 */
             /* 0x5C21DC, 15-byte stride */
               /* 0x5C232B */
             /* 0x5C233B */
                /* 0x5C2367 */
              /* 0x5C2377 */
       /* 0x525E6C/70 view */
 /* 0x525E70, state-8 one-based view */
           /* 0x492A14 */
 /* 0x5A2070 */
 /* 0x5A2098 */
      /* 0x5C26F7 */
  /* 0x5C26FB */
          /* 0x494984 */
      /* 0x58A434 */
    /* 0x525E44 */
       /* 0x52870C */
       /* 0x528738 */
           /* 0x58A450 */
     /* 0x5286F4 */
            /* 0x495450 */
              /* 0x495508 */
              /* 0x4955C0 */
     /* 0x495F50 */
               /* 0x4961A8 */
          /* 0x495788 */
               /* 0x495678 */
             /* 0x495840 */
          /* 0x4920F0 */
         /* 0x493C58 */
        /* 0x47A630 = 0.01 */
       /* 0x552FC0 */
          /* 0x563CE8, neutral role */
      /* 0x5287B8, neutral role */
              /* 0x563D70 */
           /* 0x563D74 */
              /* 0x496928 = "%d PTS" */
       /* 0x552F28 */
       /* 0x563C60, neutral role */
             /* 0x563DA8 */
    /* 0x552F68 */
    /* 0x528794 */
             /* 0x54F988 */
                 /* 0x552FD0 */
      /* 0x5287E8 */
    /* 0x496400 */
    /* 0x496432 */
                   /* 0x494DB0 */
                    /* 0x494D74 */
        /* 0x563CE0 */
          /* 0x496988 */
    /* 0x4969AB */
               /* 0x496658, 30-byte names */
           /* 0x4969CE = "%s CHAMPIONSHIP" */
               /* 0x4969F1 */
              /* 0x496A14 */
               /* 0x496A37 */
            /* 0x496A5A */
              /* 0x497038 */
               /* 0x49705B */
           /* 0x496676 */
             /* 0x496F48 */
 /* 0x5A2070 */
     /* 0x552D90 */
     /* 0x552DF0 */
           /* 0x54F978, neutral role */
               /* 0x54F9D0, neutral role */
        /* 0x563E08, neutral role */
     /* 0x553090, neutral role */
          /* 0x5C538C */
              /* 0x563BE4 */
        /* 0x498710 */
           /* 0x498714 */
           /* 0x498718 */
       /* 0x49871C */
              /* 0x498720 */
              /* 0x498724 */
              /* 0x498728 */
              /* 0x49872C */


#define FT_RESULTS_FONT_ALIGN(slot) (g_render_lft_font_slots[slot].horizontal_alignment)


/* Ligne d'un tableau de meilleurs temps (FtSettingsRecordTable), numérotée de 1 à 5 comme dans
 * l'original ; un temps se déplace en deux mots de 32 bits. */
#define FT_RESULTS_RECORD_TIME_AT(table, slot) ((table)->times_s[(slot) - 1])
#define FT_RESULTS_RECORD_WORD_AT(table, slot, word) (((uint32_t *)&(table)->times_s[(slot) - 1])[word])
#define FT_RESULTS_RECORD_NAME_AT(table, slot) ((table)->names[(slot) - 1])

#define FT_RESULTS_INSERT_RECORD_DIRECT(time_expr, table, source_name) do { \
    if ((time_expr) < FT_RESULTS_RECORD_TIME_AT((table), 5)) { \
        FT_RESULTS_RECORD_TIME_AT((table), 5) = (time_expr); \
        sprintf(FT_RESULTS_RECORD_NAME_AT((table), 5), \
            "%s", (source_name)); \
        car_index = 4; \
        do { \
            if (FT_RESULTS_RECORD_TIME_AT((table), car_index) > \
                FT_RESULTS_RECORD_TIME_AT((table), car_index + 1)) { \
                local.car_map[1] = (int32_t)FT_RESULTS_RECORD_WORD_AT((table), car_index, 1); \
                local.car_map[0] = (int32_t)FT_RESULTS_RECORD_WORD_AT((table), car_index, 0); \
                sprintf(local.swap_name, "%s", \
                    FT_RESULTS_RECORD_NAME_AT((table), car_index)); \
                FT_RESULTS_RECORD_WORD_AT((table), car_index, 1) = \
                    FT_RESULTS_RECORD_WORD_AT((table), car_index + 1, 1); \
                FT_RESULTS_RECORD_WORD_AT((table), car_index, 0) = \
                    FT_RESULTS_RECORD_WORD_AT((table), car_index + 1, 0); \
                sprintf(FT_RESULTS_RECORD_NAME_AT((table), car_index), \
                    "%s", \
                    FT_RESULTS_RECORD_NAME_AT((table), car_index + 1)); \
                FT_RESULTS_RECORD_WORD_AT((table), car_index + 1, 1) = \
                    (uint32_t)local.car_map[1]; \
                FT_RESULTS_RECORD_WORD_AT((table), car_index + 1, 0) = \
                    (uint32_t)local.car_map[0]; \
                sprintf(FT_RESULTS_RECORD_NAME_AT((table), car_index + 1), \
                    "%s", local.swap_name); \
            } \
            --car_index; \
        } while (car_index != 0); \
    } \
} while (0)










/* Defined by game_lifecycle_graphics.c (0x00496432). */


/* Defined by game_lifecycle_graphics.c (0x00496676). */



/* Defined by game_lifecycle_graphics.c (0x004969AB). */

/* Defined by game_lifecycle_graphics.c (0x004969CE). */

/* Defined by game_lifecycle_graphics.c (0x004969F1). */

/* Defined by game_lifecycle_graphics.c (0x00496A14). */

/* Defined by game_lifecycle_graphics.c (0x00496A37). */

/* Defined by game_lifecycle_graphics.c (0x00496A5A). */



/* Defined by game_lifecycle_graphics.c (0x0049705B). */









/* Origine : 0x0054F9D8 g_FtObservedAbsoluteData_0054F9D8. */
int32_t g_race_editor_saved_camera_position[3];

/* Origine : 0x00553040 g_FtObservedAbsoluteData_0055303C. */
int32_t g_race_result_scores[9];

/* Origine : 0x00553070 g_FtObservedAbsoluteData_00553070. */
int32_t g_race_revealed_result_rows;
/* Origine : 0x00553074 g_FtObservedAbsoluteData_00553070. */
int32_t g_track_relevant_section_count;
/* Origine : 0x00553078 g_FtObservedAbsoluteData_00553070. */
FtSimWorldObjectSound *g_sim_world_object_sound_table;

/* Origine : 0x00553098 g_FtObservedAbsoluteData_00553098. */
int32_t g_race_editor_saved_camera_angles[3];

/* Origine : 0x00563BEC g_FtObservedAbsoluteData_00563BEC. */
int32_t g_race_editor_camera_roll;

/* Origine : 0x00563C40 g_FtObservedAbsoluteData_00563C40. */
double g_race_editor_camera_offset_y;

/* Origine : 0x00563C48 g_FtObservedAbsoluteData_00563C48. */
double g_race_editor_camera_offset_x;

/* Origine : 0x00563C50 g_FtObservedAbsoluteData_00563C50. */
double g_race_editor_camera_offset_z;







/**
 * @brief Recomp (docs/TEXTURE_PACKS_PLAN.md) : oublie les images HD des menus posées dans une zone que le
 *        jeu vient d'effacer. Le code d'origine vide ses tampons sans rien dire : sans cet oubli, les
 *        capsules et les lettres d'avant restaient affichées sous les nouvelles avec un pack de textures.
 * @param pixels Premier octet effacé.
 * @param pitch Octets d'une ligne.
 * @param rows Lignes effacées.
 * @return Rien.
 */
static void forget_cleared_menu_sprites(const void *pixels, int pitch, int rows)
{
    ft_render_drop_menu_sprites((const unsigned char *)pixels, pitch, pitch, rows);
}

/* Recomp (étape 8.2) : liste du décor d'une vue. En mode 3D, la carte graphique trace la scène :
 * seul le fond (commandes de remplissage) est tracé en logiciel, sur la vue d'abord vidée (l'image
 * garde la vue précédente, que le décor recouvrait ; l'interface d'avant passerait sinon pour du
 * décor dans le calque d'interface). */
static void draw_world_commands(void)
{
    if (ft_render_is_scene_3d()) {
        int32_t row;

        for (row = g_software_render_parameters.viewport_top; row <= g_software_render_parameters.viewport_bottom;
             ++row) {
            memset((unsigned char *)(uintptr_t)g_frame_buffer + row * (int32_t)g_frame_width +
                       g_software_render_parameters.viewport_left,
                   0, (size_t)(g_software_render_parameters.viewport_right - g_software_render_parameters.viewport_left + 1));
        }
        ft_raster_draw_command_list(&g_software_render_parameters, 1);
        return;
    }
    ft_raster_draw_command_list(&g_software_render_parameters, 0);
}

/* Recomp (étape 7) : garde l'image juste après le décor de la vue, avant l'interface ; le
 * moteur 3D pose sur sa scène ce que le jeu dessine ensuite (calque d'interface). */
static void mark_world_image(void)
{
    ft_render_mark_world_image((const unsigned char *)(uintptr_t)g_frame_buffer, (int)g_frame_width,
                               g_software_render_parameters.viewport_left,
                               g_software_render_parameters.viewport_top,
                               g_software_render_parameters.viewport_right,
                               g_software_render_parameters.viewport_bottom);
}

/**
 * @brief Profondeur de décor de la vue d'une voiture selon son circuit et l'endroit (passages couverts) :
 *        le réglage du jeu d'origine, partagé par les vues de la recomp (docs/MULTIPLAYER_PLAN.md).
 * @param car Voiture suivie par la vue.
 * @param current Valeur en service, gardée sur les circuits sans réglage (2, 6).
 * @return Profondeur à poser dans g_world_renderer_state->view_cell_span.
 */
static int32_t track_view_cell_span(int32_t car, int32_t current)
{
    int32_t state = ((FtSimCar *)(FT_FRAME_CAR(car)))->track_segment;

    if (FT_FRAME_TRACK == 5) {
        return state > 27 && state < 70 ? 30 : 0;
    } else if (FT_FRAME_TRACK == 3) {
        if (state > 0 && state < 30)
            return 25;
        else if (state > 187 && state < 197)
            return 30;
        return 0;
    } else if (FT_FRAME_TRACK == 1) {
        return state > -124 && state < -113 ? 30 : 0;
    } else if (FT_FRAME_TRACK == 0) {
        if (state > 36 && state < 46)
            return 30;
        else if (state > 124 && state < 140)
            return 35;
        return 0;
    } else if (FT_FRAME_TRACK == 4) {
        return state > 6 && state < 14 ? 35 : 0;
    }
    return current;
}

/**
 * @brief Circuit 2 : bande de ciel du haut de la fenêtre d'un participant (couleur 114), comme le jeu
 *        d'origine.
 * @param participant Participant dont la fenêtre est remplie.
 */
static void fill_track_band(int32_t participant)
{
    int32_t x;
    int32_t y;

    y = FT_FRAME_PART(participant)->view_top;
    while (y < FT_FRAME_PART(participant)->view_top + (FT_FRAME_HEIGHT / 200) * 25) {
        x = FT_FRAME_PART(participant)->view_left;
        while (x < FT_FRAME_PART(participant)->view_right) {
            FT_FRAME_PIXEL_BUFFER[y * FT_FRAME_WIDTH + x] = 114;
            x++;
        }
        y++;
    }
}

/** Fenêtres d'origine des joueurs du poste, gardées pendant les vues du réalisateur (fin de course). */
static int32_t s_original_views[FT_RACE_VIEW_MAX][4];
static int s_has_original_views;
/** Course de ces fenêtres (ft_race_view_director_generation). */
static uint32_t s_original_views_generation;

/**
 * @brief Recomp (docs/MULTIPLAYER_PLAN.md, étape 4) : dit si les vues de la course viennent du
 *        réalisateur des vues : moteur 3D, au moins deux joueurs du poste encore en course. Le moteur
 *        logiciel garde les deux moitiés d'origine ; la fin de course garde les vues d'origine.
 * @return 1 si oui, 0 sinon.
 */
static int are_views_directed(void)
{
    return ft_render_active_engine() != FT_RENDER_ENGINE_SOFTWARE && ft_race_human_count() >= 2 &&
           FT_FRAME_SINGLE == 0 && FT_FRAME_EDITOR == 0 && !ft_race_humans_finished() &&
           FT_FRAME_TIMER < 120.0;
}

/**
 * @brief Remet les fenêtres d'origine des joueurs du poste après les vues du réalisateur.
 */
static void restore_original_views(void)
{
    int32_t car;

    if (!s_has_original_views || s_original_views_generation != ft_race_view_director_generation()) {
        s_has_original_views = 0;
        return;
    }
    for (car = 0; car < FT_RACE_VIEW_MAX && car < g_sim_active_car_count; ++car) {
        FT_FRAME_PART(car)->view_left = s_original_views[car][0];
        FT_FRAME_PART(car)->view_top = s_original_views[car][1];
        FT_FRAME_PART(car)->view_right = s_original_views[car][2];
        FT_FRAME_PART(car)->view_bottom = s_original_views[car][3];
    }
    s_has_original_views = 0;
}

/**
 * @brief Projette un point du monde dans la vue en cours (caméra et fenêtre posées dans
 *        g_world_renderer_state), comme le tracé 3D.
 * @param point Point du monde.
 * @param screen_x Reçoit sa colonne dans l'image du jeu.
 * @param screen_y Reçoit sa ligne.
 * @param depth Reçoit sa profondeur devant la caméra, en unités du monde.
 * @return 1 s'il est devant la caméra, 0 sinon.
 */
static int project_view_point(const double point[3], int32_t *screen_x, int32_t *screen_y, double *depth)
{
    double pitch = -g_world_renderer_state->angles[0] * 0.0017453292519943333;
    double yaw = -g_world_renderer_state->angles[1] * 0.0017453292519943333;
    double cp = cos(pitch), sp = sin(pitch), cy = cos(yaw), sy = sin(yaw);
    double rel[3];
    double x;
    double y;
    double z;

    rel[0] = point[0] - g_world_renderer_state->position[0];
    rel[1] = point[1] - g_world_renderer_state->position[1];
    rel[2] = point[2] - g_world_renderer_state->position[2];
    x = cy * rel[0] + sy * rel[2];
    y = sp * sy * rel[0] + cp * rel[1] - sp * cy * rel[2];
    z = -sy * cp * rel[0] + sp * rel[1] + cy * cp * rel[2] + g_world_renderer_state->combined_dimension_scale;
    if (z <= 10.0) {
        return 0;
    }
    *screen_x = g_world_renderer_state->half_width - (int32_t)(g_world_renderer_state->scaled_width * x / z);
    *screen_y = g_world_renderer_state->half_height - (int32_t)(g_world_renderer_state->scaled_height * y / z);
    *depth = z;
    return 1;
}

/** Image d'un repère de joueur (« J1 ») à sa taille d'origine, et la même agrandie ou réduite. */
#define MARKER_MAX_WIDTH 64
#define MARKER_MAX_HEIGHT 32
/** Hauteur d'un repère dans le monde, en unités (une voiture en fait une soixantaine de long). */
#define MARKER_WORLD_HEIGHT 40.0
/** Bornes de l'échelle d'un repère : lisible au loin, discret de près. */
#define MARKER_MIN_SCALE 0.55
#define MARKER_MAX_SCALE 0.8

/**
 * @brief Recomp (docs/MULTIPLAYER_PLAN.md, étape 6) : pose un repère de joueur à l'échelle de la
 *        perspective : son texte, écrit à sa taille dans une petite image, y est recopié réduit
 *        (point le plus proche), rogné à la vue, et marqué comme interface pour rester opaque sur la
 *        scène 3D.
 * @param text Texte du repère.
 * @param font Police.
 * @param x Colonne du milieu du bas du repère.
 * @param y Ligne du bas du repère.
 * @param scale Échelle (MARKER_MIN_SCALE à MARKER_MAX_SCALE).
 * @param left Colonne de gauche de la vue.
 * @param top Ligne du haut de la vue.
 * @param right Colonne de droite de la vue (exclue).
 * @param bottom Ligne du bas de la vue (exclue).
 */
static void draw_scaled_marker(const char *text, int32_t font, int32_t x, int32_t y, double scale, int32_t left,
                               int32_t top, int32_t right, int32_t bottom)
{
    static uint8_t s_source[MARKER_MAX_WIDTH * MARKER_MAX_HEIGHT];
    static uint8_t s_scaled[MARKER_MAX_WIDTH * MARKER_MAX_HEIGHT];
    int32_t width = ft_render_measure_lft_text_width(text, font) + 2;
    int32_t height = 8 * (FT_FRAME_HEIGHT / 200 > 0 ? FT_FRAME_HEIGHT / 200 : 1) + 2;
    int32_t scaled_width;
    int32_t scaled_height;
    int32_t x0;
    int32_t y0;
    int32_t column;
    int32_t row;

    if (width > MARKER_MAX_WIDTH) {
        width = MARKER_MAX_WIDTH;
    }
    if (height > MARKER_MAX_HEIGHT) {
        height = MARKER_MAX_HEIGHT;
    }
    scaled_width = (int32_t)(width * scale + 0.5);
    scaled_height = (int32_t)(height * scale + 0.5);
    if (scaled_width <= 0 || scaled_height <= 0) {
        return;
    }
    /* Le texte à sa taille, puis l'image du jeu reprend sa place de cible. */
    memset(s_source, 0, sizeof(s_source));
    ft_render_configure_software_render_target(s_source, MARKER_MAX_WIDTH, MARKER_MAX_WIDTH, MARKER_MAX_HEIGHT, 8);
    ft_render_lft_text(text, font, 1, 1);
    ft_render_configure_software_render_target(FT_FRAME_PIXEL_BUFFER, FT_FRAME_WIDTH, FT_FRAME_WIDTH, FT_FRAME_HEIGHT, 8);
    ft_render_set_software_viewport(left, top, right, bottom);

    /* Réduction au point le plus proche, rognée à la vue. */
    x0 = x - scaled_width / 2;
    y0 = y - scaled_height;
    memset(s_scaled, 0, sizeof(s_scaled));
    for (row = 0; row < scaled_height; ++row) {
        const uint8_t *source_row = s_source + (int32_t)(row / scale) * MARKER_MAX_WIDTH;

        for (column = 0; column < scaled_width; ++column) {
            s_scaled[row * MARKER_MAX_WIDTH + column] = source_row[(int32_t)(column / scale)];
        }
    }
    for (row = 0; row < scaled_height; ++row) {
        if (y0 + row < top || y0 + row >= bottom) {
            memset(s_scaled + row * MARKER_MAX_WIDTH, 0, (size_t)scaled_width);
            continue;
        }
        for (column = 0; column < scaled_width; ++column) {
            if (x0 + column < left || x0 + column >= right) {
                s_scaled[row * MARKER_MAX_WIDTH + column] = 0;
            } else if (s_scaled[row * MARKER_MAX_WIDTH + column] != 0) {
                FT_FRAME_PIXEL_BUFFER[(y0 + row) * FT_FRAME_WIDTH + x0 + column] =
                    s_scaled[row * MARKER_MAX_WIDTH + column];
            }
        }
    }
    /* Opaque au-dessus de la scène 3D, accroché au milieu de la vue comme le reste de son interface. */
    {
        int32_t first_row = y0 < top ? top - y0 : 0;
        int32_t first_column = x0 < left ? left - x0 : 0;
        int32_t rows = (y0 + scaled_height > bottom ? bottom - y0 : scaled_height) - first_row;
        int32_t columns = (x0 + scaled_width > right ? right - x0 : scaled_width) - first_column;

        if (rows > 0 && columns > 0) {
            ft_render_set_interface_anchor(FT_RENDER_ANCHOR_CENTER);
            ft_render_mark_interface_pixels(FT_FRAME_PIXEL_BUFFER + (y0 + first_row) * FT_FRAME_WIDTH + x0 + first_column,
                                            FT_FRAME_WIDTH, s_scaled + first_row * MARKER_MAX_WIDTH + first_column,
                                            MARKER_MAX_WIDTH, columns, rows);
            ft_render_set_interface_anchor(FT_RENDER_ANCHOR_NONE);
        }
    }
}

/**
 * @brief Recomp (docs/MULTIPLAYER_PLAN.md, étapes 4 et 6) : repère au-dessus de la voiture de chaque
 *        joueur du poste visible dans la vue (« J1 » à « J6 »), pour se retrouver dans une vue commune ;
 *        discret, et à l'échelle de la perspective (plus petit au loin), comme posé dans la scène.
 * @param left Colonne de gauche de la vue.
 * @param top Ligne du haut.
 * @param right Colonne de droite (exclue).
 * @param bottom Ligne du bas (exclue).
 */
static void draw_player_markers(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
    int32_t font = g_app_system_font_handles[g_race_display_mode_code];
    int32_t car;

    for (car = 0; car < ft_race_human_count(); ++car) {
        const FtSimCar *state = (const FtSimCar *)FT_FRAME_CAR(car);
        double point[3];
        double depth;
        double scale;
        int32_t x;
        int32_t y;
        char text[8];

        /* Au-dessus du toit : la hauteur du monde croît vers le haut. */
        point[0] = state->position_x;
        point[1] = state->position_y + 50.0;
        point[2] = state->position_z;
        if (!project_view_point(point, &x, &y, &depth) || x < left || x >= right || y < top || y >= bottom) {
            continue;
        }
        sprintf(text, "J%d", (int)car + 1);
        /* Hauteur à l'écran d'un repère de MARKER_WORLD_HEIGHT à cette profondeur, bornée. */
        scale = g_world_renderer_state->scaled_height * MARKER_WORLD_HEIGHT / depth /
                (8.0 * (FT_FRAME_HEIGHT / 200 > 0 ? FT_FRAME_HEIGHT / 200 : 1));
        scale = scale < MARKER_MIN_SCALE ? MARKER_MIN_SCALE : scale > MARKER_MAX_SCALE ? MARKER_MAX_SCALE : scale;
        draw_scaled_marker(text, font, x, y, scale, left, top, right, bottom);
    }
}

/**
 * @brief Recomp (docs/MULTIPLAYER_PLAN.md, étape 4) : dans une vue de groupe, les compteurs des autres
 *        joueurs (sa voiture de référence a l'interface complète) : numéro, place, tour, vitesse, une
 *        ligne chacun en bas au milieu de la vue.
 * @param view Vue du réalisateur.
 * @param left Colonne de gauche de la vue.
 * @param right Colonne de droite (exclue).
 * @param bottom Ligne du bas (exclue).
 */
static void draw_group_counters(const FtRaceView *view, int32_t left, int32_t right, int32_t bottom)
{
    int32_t font = g_app_system_font_handles[g_race_display_mode_code];
    /* Une ligne de texte : 8 pixels pour une image de 200 lignes. */
    int32_t line_height = 8 * (FT_FRAME_HEIGHT / 200 > 0 ? FT_FRAME_HEIGHT / 200 : 1);
    int32_t line = 0;
    int32_t index;

    for (index = view->car_count - 1; index >= 0; --index) {
        int32_t car = view->cars[index];
        const FtSimCar *state = (const FtSimCar *)FT_FRAME_CAR(car);
        int32_t lap = state->laps_completed + 1 < 3 ? state->laps_completed + 1 : 3;
        char text[48];

        if (car == view->primary_car) {
            continue;
        }
        sprintf(text, "J%d  %d  %d/3  %d", (int)car + 1, (int)state->race_position, (int)lap, (int)state->speed_kmh);
        ft_render_set_interface_anchor(FT_RENDER_ANCHOR_CENTER);
        g_render_lft_font_slots[font].horizontal_alignment = 1;
        ft_render_lft_text(text, font, (left + right) / 2, bottom - line_height * (line + 2));
        g_render_lft_font_slots[font].horizontal_alignment = 0;
        ft_render_set_interface_anchor(FT_RENDER_ANCHOR_NONE);
        ++line;
    }
}

/**
 * @brief Recomp (docs/MULTIPLAYER_PLAN.md, étape 4) : trace les vues du réalisateur : pour chacune, sa
 *        caméra (poursuite du jeu pour une voiture seule, caméra de groupe sinon), sa fenêtre et sa
 *        focale (selon sa hauteur, sans déformation), le décor du circuit, puis l'interface de sa
 *        voiture de référence ; enfin les lignes qui séparent les vues.
 */
static void render_directed_views(void)
{
    const FtRaceView *views;
    int32_t view_count;
    int32_t view_index;
    int32_t index;
    int32_t saved_half_width = g_world_renderer_state->half_width;
    int32_t saved_half_height = g_world_renderer_state->half_height;
    int32_t saved_scaled_width = g_world_renderer_state->scaled_width;
    int32_t saved_scaled_height = g_world_renderer_state->scaled_height;
    int32_t saved_depth = g_world_renderer_state->combined_dimension_scale;

    if (s_has_original_views && s_original_views_generation != ft_race_view_director_generation()) {
        s_has_original_views = 0;
    }
    if (!s_has_original_views) {
        s_original_views_generation = ft_race_view_director_generation();
        for (index = 0; index < FT_RACE_VIEW_MAX && index < g_sim_active_car_count; ++index) {
            s_original_views[index][0] = FT_FRAME_PART(index)->view_left;
            s_original_views[index][1] = FT_FRAME_PART(index)->view_top;
            s_original_views[index][2] = FT_FRAME_PART(index)->view_right;
            s_original_views[index][3] = FT_FRAME_PART(index)->view_bottom;
        }
        s_has_original_views = 1;
    }
    ft_race_view_director_update(FT_FRAME_WIDTH, FT_FRAME_HEIGHT);
    views = ft_race_view_director_views(&view_count);
    for (view_index = 0; view_index < view_count; ++view_index) {
        const FtRaceView *view = &views[view_index];
        int32_t car = view->primary_car;
        const FtSimCarCamera *camera = FT_SIM_CAR_CAMERA(car);
        const FtSimCar *state = (const FtSimCar *)FT_FRAME_CAR(car);
        int32_t left = (int32_t)(view->rect[0] * FT_FRAME_WIDTH + 0.5);
        int32_t top = (int32_t)(view->rect[1] * FT_FRAME_HEIGHT + 0.5);
        int32_t right = (int32_t)((view->rect[0] + view->rect[2]) * FT_FRAME_WIDTH + 0.5);
        int32_t bottom = (int32_t)((view->rect[1] + view->rect[3]) * FT_FRAME_HEIGHT + 0.5);
        /* Focale selon la hauteur de la vue, celle de l'écran entier gardée (comme
         * ft_scene_configure_world_renderer_dimensions pour toute l'image). */
        double focal_y = (double)(bottom - top) * 0.005 * 207.45999999999998;
        double focal_x = focal_y * ((double)FT_FRAME_WIDTH * 0.003125 * 253.0) /
                         ((double)FT_FRAME_HEIGHT * 0.005 * 207.45999999999998);
        int32_t segment;
        int32_t record;

        /* Fenêtre de chaque joueur de la vue : son interface et ses messages s'y placent. */
        for (index = 0; index < view->car_count; ++index) {
            FT_FRAME_PART(view->cars[index])->view_left = left;
            FT_FRAME_PART(view->cars[index])->view_top = top;
            FT_FRAME_PART(view->cars[index])->view_right = right;
            FT_FRAME_PART(view->cars[index])->view_bottom = bottom;
        }
        g_world_renderer_state->stage_enabled[0] = 0;
        if (!view->is_own_camera) {
            g_world_renderer_state->position[0] = view->camera.position[0];
            g_world_renderer_state->position[1] = view->camera.position[1];
            g_world_renderer_state->position[2] = view->camera.position[2];
            g_world_renderer_state->angles[0] = view->camera.pitch_tenth;
            g_world_renderer_state->angles[1] = view->camera.yaw_tenth;
        } else if (state->is_second_button_held == 0) {
            g_world_renderer_state->position[0] = camera->chase_x;
            g_world_renderer_state->position[1] = camera->extra_height + camera->height;
            g_world_renderer_state->position[2] = camera->chase_z;
            g_world_renderer_state->angles[0] = camera->pitch_tenth_deg + camera->base_pitch_tenth_deg + camera->recovery_tilt_tenth_deg;
            g_world_renderer_state->angles[1] = camera->yaw_tenth_deg;
        } else {
            g_world_renderer_state->position[0] = camera->rear_view_x;
            g_world_renderer_state->position[1] = camera->extra_height + camera->height;
            g_world_renderer_state->position[2] = camera->rear_view_z;
            g_world_renderer_state->angles[0] = camera->pitch_tenth_deg + camera->base_pitch_tenth_deg + camera->recovery_tilt_tenth_deg;
            g_world_renderer_state->angles[1] = camera->rear_yaw_tenth_deg;
        }
        g_world_renderer_state->angles[2] = 0.0;
        g_world_renderer_state->roll = 0;
        g_world_renderer_state->scaled_width = (int32_t)focal_x;
        g_world_renderer_state->scaled_height = (int32_t)focal_y;
        g_world_renderer_state->combined_dimension_scale = (int32_t)camera->depth_bias;
        g_world_renderer_state->half_width = (left + right) / 2;
        g_world_renderer_state->half_height = (top + bottom) / 2;
        if (FT_FRAME_TRACK == 2) {
            fill_track_band(car);
        } else {
            g_world_renderer_state->view_cell_span = track_view_cell_span(car, g_world_renderer_state->view_cell_span);
        }
        g_software_render_parameters.command_list = g_world_record_pool_base;
        g_software_render_parameters.level_shadow_data = g_level_shadow_data;
        g_software_render_parameters.workspace_a = g_frame_buffer;
        g_software_render_parameters.workspace_b = g_frame_buffer;
        g_software_render_parameters.viewport_left = left;
        g_software_render_parameters.viewport_top = top;
        g_software_render_parameters.viewport_right = right - 1;
        g_software_render_parameters.viewport_bottom = bottom - 1;
        segment = state->track_segment;
        if (segment >= 0) record = g_race_track_segments[segment].forward_placement;
        else record = g_race_track_segments[abs(segment)].reverse_placement;
        FT_FRAME_FILTER = (int32_t)g_world_object_component_table[record].component_12_15;
        ft_scene_render_current_world_scene();
        draw_world_commands();
        mark_world_image();
        /* Textes ajoutés : tracés dans la fenêtre de la vue (le jeu les rogne à sa fenêtre de tracé). */
        ft_render_set_software_viewport(left, top, right, bottom);
        draw_player_markers(left, top, right, bottom);
        draw_group_counters(view, left, right, bottom);
        ft_app_render_race_hud_status(car, (void *)(intptr_t)view_index);
    }
    g_world_renderer_state->half_width = saved_half_width;
    g_world_renderer_state->half_height = saved_half_height;
    g_world_renderer_state->scaled_width = saved_scaled_width;
    g_world_renderer_state->scaled_height = saved_scaled_height;
    g_world_renderer_state->combined_dimension_scale = saved_depth;
    /* Lignes de partage : le bord droit et le bord bas de chaque vue intérieure, en noir, comme la
     * ligne de l'écran partagé d'origine (de l'interface). */
    for (view_index = 0; view_index < view_count; ++view_index) {
        const FtRaceView *view = &views[view_index];
        int32_t right = (int32_t)((view->rect[0] + view->rect[2]) * FT_FRAME_WIDTH + 0.5);
        int32_t bottom = (int32_t)((view->rect[1] + view->rect[3]) * FT_FRAME_HEIGHT + 0.5);
        int32_t left = (int32_t)(view->rect[0] * FT_FRAME_WIDTH + 0.5);
        int32_t top = (int32_t)(view->rect[1] * FT_FRAME_HEIGHT + 0.5);
        int32_t x;
        int32_t y;

        if (right < FT_FRAME_WIDTH) {
            for (y = top; y < bottom; ++y) {
                for (x = right - 1; x < right + 1; ++x) {
                    FT_FRAME_PIXEL_BUFFER[y * FT_FRAME_WIDTH + x] = 0;
                }
            }
            ft_render_mark_interface_rect((const unsigned char *)FT_FRAME_PIXEL_BUFFER + top * FT_FRAME_WIDTH + right - 1,
                                          FT_FRAME_WIDTH, 2, bottom - top);
        }
        if (bottom < FT_FRAME_HEIGHT) {
            for (y = bottom - 1; y < bottom + 1; ++y) {
                for (x = left; x < right; ++x) {
                    FT_FRAME_PIXEL_BUFFER[y * FT_FRAME_WIDTH + x] = 0;
                }
            }
            ft_render_mark_interface_rect((const unsigned char *)FT_FRAME_PIXEL_BUFFER + (bottom - 1) * FT_FRAME_WIDTH + left,
                                          FT_FRAME_WIDTH, right - left, 2);
        }
    }
}

/* Origine : 0x00436990 RenderRaceFrame. */
/**
 * @brief Dessine une image de course : vues des voitures, interface, messages et surimpressions (pause,
 *        question, résultats) (voir race_presentation.h).
 */
void ft_app_render_race_frame(double delta)
{
    double camera_x, camera_y, camera_z, camera_pitch, camera_yaw;
    double secondary_x, secondary_y, secondary_z, secondary_pitch, secondary_yaw;
    double pulse, bob, scratch_x, scratch_y, scratch_z, scratch_pitch, scratch_yaw;
    int32_t x, y, state, record, right, bottom;
    /* Renderer position has a third word, left untouched by this caller. */
    int32_t position[3];
    unsigned char *car;
    FtSimCarCamera *auxiliary;
    FtAnimatedObjectTransform *object;

    /* Recomp (docs/WIDESCREEN_PLAN.md, étape 2) : vues de course, élargies par le moteur 3D en
     * écran large. */
    ft_render_scene_begin_race_views();
    /* Recomp : voitures des joueurs du poste (secousses de la caméra, ft_render_camera_shake.h). */
    ft_render_scene_set_player_car_count(ft_race_human_count());
    /* Recomp (docs/GRAPHICS_PLAN.md, étape 8) : toutes les voitures, vues ou non (leurs phares
     * éclairent la route même hors de l'écran), et leurs feux stop quand elles freinent (poussée
     * négative). */
    for (x = 0; x < g_sim_active_car_count; ++x) {
        const FtSpatialObject *spatial = ((FtAnimatedObjectTransform *)(uintptr_t)g_car_world_object_base)[x].spatial_object;
        FtRenderObject body;

        if (spatial == NULL) {
            continue;
        }
        body.mesh = (const int *)spatial->mesh_04;
        body.position[0] = spatial->coord_0c;
        body.position[1] = spatial->coord_10;
        body.position[2] = spatial->coord_14;
        body.angles[0] = spatial->angle_x;
        body.angles[1] = spatial->angle_y;
        body.angles[2] = spatial->angle_z;
        body.tag = (short)(100 + x);
        body.texture_set = NULL;
        ft_render_scene_set_car(x, &body, FT_SIM_CAR_BODY(x)->drive_force < 0.0,
                                g_car_state_base[x].turbo_mode != 0);
    }
    /* Recomp (docs/GRAPHICS_PLAN.md, étape 8) : les plots lumineux (obstacles de genre 154) éclairent ;
     * leur éclat (sprite posé 20 unités au-dessus pendant le premier cinquième de leur période, voir
     * update_collision_object.c) éclaire davantage. */
    for (x = 0; x < g_sim_collision_object_count; ++x) {
        const FtSimCollisionObject *obstacle = &g_sim_collision_object_table[x];
        int lamp[3];

        if (obstacle->kind != 4) {
            continue;
        }
        lamp[0] = (int)obstacle->position_x;
        lamp[1] = (int)(obstacle->position_y + 20.0);
        lamp[2] = (int)obstacle->position_z;
        ft_render_scene_add_beacon(lamp, obstacle->smoke_frame < (float)(obstacle->smoke_period_frames / 5) ? 1.0f : 0.0f);
    }
    if (FT_FRAME_CHEAT_PULSE == 1) {
        /* FST float does not consume the extended value used by FSIN. */
        pulse = FT_FRAME_PULSE;
        pulse += 0.1;
        FT_FRAME_PULSE = (float)pulse;
        g_world_renderer_state->projection_scale = ft_sin(pulse);
    }
    if (g_game_paused == 1) {
        x = 0;
        while (x < FT_FRAME_WIDTH * FT_FRAME_HEIGHT) {
            FT_FRAME_PIXEL_BUFFER[x] = 0;
            x++;
        }
    }
    if (FT_FRAME_TRACK == 2) {
        fill_track_band(FT_FRAME_VIEWED);
        if (FT_FRAME_VARIANT == 1 && FT_FRAME_SINGLE == 0) {
            fill_track_band(1);
        }
        /* Track2 leaves rendererA4 as it was. */
    } else {
        g_world_renderer_state->view_cell_span = track_view_cell_span(FT_FRAME_VIEWED, g_world_renderer_state->view_cell_span);
    }
    if (FT_FRAME_CHEAT_OVERHEAD == 1) {
        y = FT_FRAME_PART(FT_FRAME_VIEWED)->view_top;
        while (y < FT_FRAME_PART(FT_FRAME_VIEWED)->view_bottom) {
            x = FT_FRAME_PART(FT_FRAME_VIEWED)->view_left;
            while (x < FT_FRAME_PART(FT_FRAME_VIEWED)->view_right) {
                FT_FRAME_PIXEL_BUFFER[y * FT_FRAME_WIDTH + x] = FT_FRAME_FILL_COLOUR;
                x++;
            }
            y++;
        }
        if (FT_FRAME_VARIANT == 1 && FT_FRAME_SINGLE == 0) {
            y = FT_FRAME_PART(1)->view_top;
            while (y < FT_FRAME_PART(1)->view_bottom) {
                x = FT_FRAME_PART(1)->view_left;
                while (x < FT_FRAME_PART(1)->view_right) {
                    FT_FRAME_PIXEL_BUFFER[y * FT_FRAME_WIDTH + x] = FT_FRAME_FILL_COLOUR;
                    x++;
                }
                y++;
            }
        }
    }

    car = FT_FRAME_CAR(FT_FRAME_VIEWED);
    auxiliary = FT_SIM_CAR_CAMERA(FT_FRAME_VIEWED);
    if (((FtSimCar *)(car))->is_second_button_held == 0) {
        camera_x = auxiliary->chase_x;
        camera_y = auxiliary->extra_height + auxiliary->height;
        camera_z = auxiliary->chase_z;
        camera_pitch = auxiliary->pitch_tenth_deg + auxiliary->base_pitch_tenth_deg + auxiliary->recovery_tilt_tenth_deg;
        camera_yaw = auxiliary->yaw_tenth_deg;
    } else {
        camera_x = auxiliary->rear_view_x;
        camera_y = auxiliary->extra_height + auxiliary->height;
        camera_z = auxiliary->rear_view_z;
        camera_pitch = auxiliary->pitch_tenth_deg + auxiliary->base_pitch_tenth_deg + auxiliary->recovery_tilt_tenth_deg;
        camera_yaw = auxiliary->rear_yaw_tenth_deg;
    }
    if (FT_FRAME_CHEAT_OVERHEAD == 1) {
        camera_x = ft_cos(((FtSimCar *)(car))->heading_rad) * (-150.0) + ((FtSimCar *)(car))->position_x;
        camera_y = ((FtSimCar *)(car))->position_y + 100.0;
        camera_z = ft_sin(((FtSimCar *)(car))->heading_rad) * (-150.0) + ((FtSimCar *)(car))->position_z;
        camera_pitch = 150.0;
        camera_yaw = ((FtSimCar *)(car))->heading_rad * (-572.957795130822) + 900.0;
        while (!(camera_yaw >= 0.0)) camera_yaw += 3600.0;
        while (camera_yaw > 3599.0) camera_yaw -= 3600.0;
    }
    if (FT_FRAME_VARIANT == 1 && FT_FRAME_SINGLE == 0) {
        auxiliary = FT_SIM_CAR_CAMERA(1);
        if (((FtSimCar *)(FT_FRAME_CAR(1)))->is_second_button_held == 0) {
            secondary_y = auxiliary->height + auxiliary->extra_height;
            secondary_x = auxiliary->chase_x;
            secondary_z = auxiliary->chase_z;
            secondary_pitch = auxiliary->pitch_tenth_deg + auxiliary->recovery_tilt_tenth_deg + auxiliary->base_pitch_tenth_deg;
            secondary_yaw = auxiliary->yaw_tenth_deg;
        } else {
            secondary_y = auxiliary->height + auxiliary->extra_height;
            secondary_x = auxiliary->rear_view_x;
            secondary_z = auxiliary->rear_view_z;
            secondary_pitch = auxiliary->pitch_tenth_deg + auxiliary->recovery_tilt_tenth_deg + auxiliary->base_pitch_tenth_deg;
            secondary_yaw = auxiliary->rear_yaw_tenth_deg;
        }
        if (FT_FRAME_CHEAT_OVERHEAD == 1) {
            secondary_x = ft_cos(((FtSimCar *)(FT_FRAME_CAR(1)))->heading_rad) * (-150.0) + ((FtSimCar *)(FT_FRAME_CAR(1)))->position_x;
            secondary_y = ((FtSimCar *)(FT_FRAME_CAR(1)))->position_y + 100.0;
            secondary_z = ft_sin(((FtSimCar *)(FT_FRAME_CAR(1)))->heading_rad) * (-150.0) + ((FtSimCar *)(FT_FRAME_CAR(1)))->position_z;
            secondary_pitch = 150.0;
            secondary_yaw = ((FtSimCar *)(FT_FRAME_CAR(1)))->heading_rad * (-572.957795130822) + 900.0;
            while (!(secondary_yaw >= 0.0)) secondary_yaw += 3600.0;
            while (secondary_yaw > 3599.0) secondary_yaw -= 3600.0;
        }
    }
    if (FT_FRAME_ELIM(0) >= 0 && FT_FRAME_ELIM(0) < 120) FT_FRAME_ELIM(0) = (int32_t)((double)FT_FRAME_ELIM(0) + delta);
    if (FT_FRAME_ELIM(1) >= 0 && FT_FRAME_ELIM(1) < 120) FT_FRAME_ELIM(1) = (int32_t)((double)FT_FRAME_ELIM(1) + delta);

    if ((!(0.0 > FT_FRAME_TIMER) && !(FT_FRAME_TIMER >= 120.0)) || g_race_results_screen_step == 7) {
        FT_FRAME_TIMER += delta;
        car = FT_FRAME_CAR(0);
        if (((FtSimCar *)(car))->has_finished == 1 && ((FtSimCar *)(car))->finish_banner_frames < 25)
            ((FtSimCar *)(car))->finish_banner_frames = (int32_t)((double)((FtSimCar *)(car))->finish_banner_frames + delta);
        car = FT_FRAME_CAR(1);
        if (((FtSimCar *)(car))->has_finished == 1 && ((FtSimCar *)(car))->finish_banner_frames < 25)
            ((FtSimCar *)(car))->finish_banner_frames = (int32_t)((double)((FtSimCar *)(car))->finish_banner_frames + delta);
    } else if (FT_FRAME_TIMER >= 120.0 &&
               ((FT_FRAME_VARIANT == 0 && ((FtSimCar *)(FT_FRAME_CAR(0)))->has_finished == 1) ||
                (FT_FRAME_VARIANT == 1 && ((FtSimCar *)(FT_FRAME_CAR(0)))->has_finished == 1 && ((FtSimCar *)(FT_FRAME_CAR(1)))->has_finished == 1))) {
        if (FT_FRAME_CYCLE != 3) {
            record = FT_FRAME_TRACK * 3 + FT_FRAME_CYCLE;
            camera_x = FT_FRAME_CAMERA(record).x;
            bob = ft_sin(g_ghost_frame_time * 0.05) * 8.0;
            camera_z = FT_FRAME_CAMERA(record).z;
            camera_pitch = FT_FRAME_CAMERA(record).pitch_rad * 1.8e+02f * 3.1830988618379;
            camera_y = bob + FT_FRAME_CAMERA(record).y;
            camera_yaw = FT_FRAME_CAMERA(record).yaw_rad * 1.8e+02f * 3.1830988618379;
            if (FT_FRAME_VARIANT == 1 && FT_FRAME_SINGLE == 0) {
                record = FT_FRAME_TRACK * 3;
                secondary_x = FT_FRAME_CAMERA(record).x;
                secondary_y = FT_FRAME_CAMERA(record).y + bob;
                secondary_z = FT_FRAME_CAMERA(record).z;
                secondary_pitch = FT_FRAME_CAMERA(record).pitch_rad * 1.8e+02f * 3.1830988618379;
                secondary_yaw = FT_FRAME_CAMERA(record).yaw_rad * 1.8e+02f * 3.1830988618379;
            }
        } else {
            FT_FRAME_SELECTION = ft_app_update_observed_car_selection();
            if (g_sim_active_car_count - FT_FRAME_SELECTION == -1) {
                FT_FRAME_CYCLE = 0;
                FT_FRAME_VIEWED = 0;
                record = FT_FRAME_TRACK * 3;
                scratch_x = FT_FRAME_CAMERA(record).x;
                camera_x = scratch_x;
                scratch_y = ft_sin(g_ghost_frame_time * 0.05) * 8.0 + FT_FRAME_CAMERA(record).y;
                scratch_z = FT_FRAME_CAMERA(record).z;
                camera_y = scratch_y;
                camera_z = scratch_z;
                scratch_pitch = FT_FRAME_CAMERA(record).pitch_rad * 1.8e+02f * 3.1830988618379;
                camera_pitch = scratch_pitch;
                scratch_yaw = FT_FRAME_CAMERA(record).yaw_rad * 1.8e+02f * 3.1830988618379;
                camera_yaw = scratch_yaw;
                if (FT_FRAME_VARIANT == 1 && FT_FRAME_SINGLE == 0) {
                    secondary_x = scratch_x; secondary_y = scratch_y; secondary_z = scratch_z;
                    secondary_pitch = scratch_pitch; secondary_yaw = scratch_yaw;
                }
            } else {
                auxiliary = FT_SIM_CAR_CAMERA(FT_FRAME_VIEWED);
                camera_y = auxiliary->extra_height + auxiliary->height;
                camera_x = auxiliary->rear_view_x;
                camera_z = auxiliary->rear_view_z;
                camera_pitch = auxiliary->pitch_tenth_deg + auxiliary->base_pitch_tenth_deg + auxiliary->recovery_tilt_tenth_deg;
                camera_yaw = auxiliary->rear_yaw_tenth_deg;
            }
        }
    }
    if (FT_FRAME_EDITOR == 1) {
        camera_x = g_dynamic_world_reference_position2;
        camera_y = g_dynamic_world_reference_position1;
        camera_z = g_dynamic_world_reference_position0;
        camera_pitch = g_car_physics_accumulator0 * 572.957795130822;
        camera_yaw = g_car_physics_accumulator2 * 572.957795130822;
    }
    /* Recomp (docs/MULTIPLAYER_PLAN.md, étape 4) : à plusieurs en 3D, les vues du réalisateur. */
    if (are_views_directed()) {
        render_directed_views();
    } else {
        restore_original_views();
        g_world_renderer_state->stage_enabled[0] = 0;
        g_world_renderer_state->position[0] = camera_x;
        g_world_renderer_state->position[1] = camera_y;
        g_world_renderer_state->position[2] = camera_z;
        g_world_renderer_state->angles[0] = camera_pitch;
        g_world_renderer_state->angles[1] = camera_yaw;
        g_world_renderer_state->angles[2] = 0.0;
        g_world_renderer_state->roll = 0;
        g_world_renderer_state->scaled_width = FT_SIM_CAR_CAMERA(FT_FRAME_VIEWED)->projection_scale_x;
        g_world_renderer_state->scaled_height = FT_SIM_CAR_CAMERA(FT_FRAME_VIEWED)->projection_scale_y;
        g_world_renderer_state->combined_dimension_scale = (int32_t)FT_SIM_CAR_CAMERA(FT_FRAME_VIEWED)->depth_bias;
        if (FT_FRAME_VARIANT == 0)
            g_world_renderer_state->half_width = FT_FRAME_WIDTH / (FT_FRAME_VARIANT * 2 + 2);
        else if (FT_FRAME_VARIANT == 1)
            g_world_renderer_state->half_width = (FT_FRAME_WIDTH / 4) * 3;
        if (FT_FRAME_SINGLE == 1) g_world_renderer_state->half_width = FT_FRAME_WIDTH / 2;
        if (FT_FRAME_EDITOR == 1) {
            g_world_renderer_state->roll = g_race_editor_camera_roll;
            if (FT_FRAME_EDITOR_MODE == 1) {
                g_world_renderer_state->stage_enabled[0] = 1;
                g_world_renderer_state->target[0] = (int32_t)((FtSimCar *)(FT_FRAME_CAR(FT_FRAME_EDITOR_CAR)))->position_x;
                g_world_renderer_state->target[1] = (int32_t)((FtSimCar *)(FT_FRAME_CAR(FT_FRAME_EDITOR_CAR)))->position_y;
                g_world_renderer_state->target[2] = (int32_t)((FtSimCar *)(FT_FRAME_CAR(FT_FRAME_EDITOR_CAR)))->position_z;
            }
            if (FT_FRAME_EDITOR_MODE == 2) {
                car = FT_FRAME_CAR(FT_FRAME_EDITOR_CAR);
                if (((FtSimCar *)(car))->is_recovering_fall == 0 && ((FtSimCar *)(car))->is_recovering_crash == 0 && ((FtSimCar *)(car))->is_recovering_drowned == 0) {
                    g_world_renderer_state->stage_enabled[0] = 1;
                    g_world_renderer_state->position[0] = ((FtSimCar *)(FT_FRAME_CAR(FT_FRAME_EDITOR_CAR)))->position_x + g_race_editor_camera_offset_x;
                    g_dynamic_world_reference_position2 = g_world_renderer_state->position[0];
                    g_world_renderer_state->position[1] = ((FtSimCar *)(FT_FRAME_CAR(FT_FRAME_EDITOR_CAR)))->position_y + g_race_editor_camera_offset_y;
                    g_dynamic_world_reference_position1 = g_world_renderer_state->position[1];
                    g_world_renderer_state->position[2] = ((FtSimCar *)(FT_FRAME_CAR(FT_FRAME_EDITOR_CAR)))->position_z + g_race_editor_camera_offset_z;
                    g_dynamic_world_reference_position0 = g_world_renderer_state->position[2];
                    g_world_renderer_state->target[0] = (int32_t)((FtSimCar *)(FT_FRAME_CAR(FT_FRAME_EDITOR_CAR)))->position_x;
                    g_world_renderer_state->target[1] = (int32_t)((FtSimCar *)(FT_FRAME_CAR(FT_FRAME_EDITOR_CAR)))->position_y;
                    g_world_renderer_state->target[2] = (int32_t)((FtSimCar *)(FT_FRAME_CAR(FT_FRAME_EDITOR_CAR)))->position_z;
                    g_race_editor_saved_camera_position[0] = (int32_t)g_world_renderer_state->position[0];
                    g_race_editor_saved_camera_position[1] = (int32_t)g_world_renderer_state->position[1];
                    g_race_editor_saved_camera_position[2] = (int32_t)g_world_renderer_state->position[2];
                    /* The original stores renderer70 in all three cached words. */
                    g_race_editor_saved_camera_angles[0] = g_world_renderer_state->target[0];
                    g_race_editor_saved_camera_angles[2] = g_world_renderer_state->target[0];
                    g_race_editor_saved_camera_angles[1] = g_world_renderer_state->target[0];
                } else {
                    g_world_renderer_state->stage_enabled[0] = 1;
                    /* All three doubles use cached X in the original fallback. */
                    g_world_renderer_state->position[0] = (double)(g_race_editor_saved_camera_position[0]);
                    g_world_renderer_state->position[1] = (double)(g_race_editor_saved_camera_position[0]);
                    g_world_renderer_state->position[2] = (double)(g_race_editor_saved_camera_position[0]);
                    g_world_renderer_state->target[0] = g_race_editor_saved_camera_angles[0];
                    g_world_renderer_state->target[1] = g_race_editor_saved_camera_angles[2];
                    g_world_renderer_state->target[2] = g_race_editor_saved_camera_angles[1];
                }
            }
        }

        if (FT_FRAME_CONTROL_TIME >= 60.0 && !(FT_FRAME_CONTROL_TIME >= 130.0) &&
            (int32_t)(FT_FRAME_CONTROL_TIME * 0.125) % 2 == 0) {
            object = FT_FRAME_EXTRA_OBJECT(g_sim_active_car_count);
            if (object->movement_mode == 0) ft_scene_insert_world_spatial_object(object);
        }
        g_software_render_parameters.command_list = g_world_record_pool_base;
        g_software_render_parameters.level_shadow_data = g_level_shadow_data;
        g_software_render_parameters.workspace_b = g_frame_buffer;
        g_software_render_parameters.workspace_a = g_frame_buffer;
        g_software_render_parameters.viewport_left = FT_FRAME_PART(FT_FRAME_VIEWED)->view_left;
        g_software_render_parameters.viewport_top = FT_FRAME_PART(FT_FRAME_VIEWED)->view_top;
        g_software_render_parameters.viewport_right = FT_FRAME_PART(FT_FRAME_VIEWED)->view_right - 1;
        g_software_render_parameters.viewport_bottom = FT_FRAME_PART(FT_FRAME_VIEWED)->view_bottom - 1;
        state = ((FtSimCar *)(FT_FRAME_CAR(FT_FRAME_VIEWED)))->track_segment;
        if (state >= 0) record = g_race_track_segments[state].forward_placement;
        else record = g_race_track_segments[abs(state)].reverse_placement;
        if (!(FT_FRAME_TIMER >= 120.0))
            FT_FRAME_FILTER = (int32_t)g_world_object_component_table[record].component_12_15;
        else FT_FRAME_FILTER = 0;
        ft_scene_render_current_world_scene();
        draw_world_commands();
        mark_world_image();
        object = FT_FRAME_EXTRA_OBJECT(g_sim_active_car_count);
        if (object->movement_mode == 1) ft_scene_remove_world_spatial_object(object);
        if ((((FtSimCar *)(FT_FRAME_CAR(0)))->has_finished == 0 || !(FT_FRAME_TIMER > 120.0)) && FT_FRAME_EDITOR == 0)
            ft_app_render_race_hud_status(FT_FRAME_VIEWED, 0);

        if (FT_FRAME_VARIANT == 1 && FT_FRAME_SINGLE == 0) {
            g_world_renderer_state->stage_enabled[0] = 0;
            g_world_renderer_state->position[0] = secondary_x;
            g_world_renderer_state->position[1] = secondary_y;
            g_world_renderer_state->position[2] = secondary_z;
            g_world_renderer_state->angles[0] = secondary_pitch;
            g_world_renderer_state->angles[1] = secondary_yaw;
            g_world_renderer_state->angles[2] = 0.0;
            g_world_renderer_state->roll = 0;
            g_world_renderer_state->scaled_width = FT_SIM_CAR_CAMERA(1)->projection_scale_x;
            g_world_renderer_state->scaled_height = FT_SIM_CAR_CAMERA(1)->projection_scale_y;
            g_world_renderer_state->combined_dimension_scale = (int32_t)FT_SIM_CAR_CAMERA(1)->depth_bias;
            g_world_renderer_state->half_width = FT_FRAME_WIDTH / (FT_FRAME_VARIANT * 2 + 2);
            g_software_render_parameters.command_list = g_world_record_pool_base;
            g_software_render_parameters.level_shadow_data = g_level_shadow_data;
            g_software_render_parameters.workspace_a = g_frame_buffer;
            g_software_render_parameters.workspace_b = g_frame_buffer;
            g_software_render_parameters.viewport_left = FT_FRAME_PART(1)->view_left;
            g_software_render_parameters.viewport_top = FT_FRAME_PART(1)->view_top;
            g_software_render_parameters.viewport_right = FT_FRAME_PART(1)->view_right - 1;
            g_software_render_parameters.viewport_bottom = FT_FRAME_PART(1)->view_bottom - 1;
            if (FT_FRAME_CONTROL_TIME >= 60.0 && !(FT_FRAME_CONTROL_TIME >= 130.0) &&
                (int32_t)(FT_FRAME_CONTROL_TIME * 0.125) % 2 == 0) {
                object = FT_FRAME_EXTRA_OBJECT(g_sim_active_car_count + 1);
                if (object->movement_mode == 0) ft_scene_insert_world_spatial_object(object);
            }
            state = ((FtSimCar *)(FT_FRAME_CAR(1)))->track_segment;
            if (state >= 0) record = g_race_track_segments[state].forward_placement;
            else record = g_race_track_segments[abs(state)].reverse_placement;
            FT_FRAME_FILTER = (int32_t)g_world_object_component_table[record].component_12_15;
            ft_scene_render_current_world_scene();
            draw_world_commands();
            mark_world_image();
            object = FT_FRAME_EXTRA_OBJECT(g_sim_active_car_count + 1);
            if (object->movement_mode == 1) ft_scene_remove_world_spatial_object(object);
            if (((FtSimCar *)(FT_FRAME_CAR(1)))->has_finished == 0 || !(FT_FRAME_TIMER > 120.0))
                ft_app_render_race_hud_status(1, (void *)1);
        }
    }
    ft_app_draw_car_coordinate_debug_overlay();
    if (!(0.0 > FT_FRAME_CONTROL_TIME) && !(FT_FRAME_CONTROL_TIME >= 100.0))
        ft_app_apply_framebuffer_warp_blend((int32_t)FT_FRAME_CONTROL_TIME);
    if (((FT_FRAME_VARIANT == 0 && ((FtSimCar *)(FT_FRAME_CAR(0)))->has_finished == 1) ||
         (FT_FRAME_VARIANT == 1 && ((FtSimCar *)(FT_FRAME_CAR(0)))->has_finished == 1 && ((FtSimCar *)(FT_FRAME_CAR(1)))->has_finished == 1)) &&
        FT_FRAME_TIMER >= 120.0 && g_app_simulation_threshold_reached == 0 && FT_FRAME_EDITOR == 0)
        ft_app_update_race_results_presentation();
    bottom = FT_FRAME_PART(0)->view_bottom;
    right = FT_FRAME_PART(0)->view_right;
    if (g_race_render_configuration_group == 0 && (FT_FRAME_VARIANT == 0 || FT_FRAME_SINGLE == 1)) {
        /* Recomp (docs/WIDESCREEN_PLAN.md, étape 3) : coins arrondis aux bords de la vue élargie. */
        ft_render_set_interface_anchor(FT_RENDER_ANCHOR_LEFT);
        position[0] = 0;
        position[1] = 0;
        ft_render_draw_software_resource(g_app_shutdown_renderer_handles[0], position, 0);
        ft_render_set_interface_anchor(FT_RENDER_ANCHOR_RIGHT);
        position[0] = (right - g_race_render_target_descriptor->width) << 8;
        position[1] = 0;
        ft_render_draw_software_resource(g_app_shutdown_renderer_handles[1], position, 0);
        ft_render_set_interface_anchor(FT_RENDER_ANCHOR_LEFT);
        position[0] = 0;
        position[1] = (bottom - g_race_render_target_descriptor->height) << 8;
        ft_render_draw_software_resource(g_app_shutdown_renderer_handles[2], position, 0);
        ft_render_set_interface_anchor(FT_RENDER_ANCHOR_RIGHT);
        position[0] = (right - g_race_render_target_descriptor->width) << 8;
        position[1] = (bottom - g_race_render_target_descriptor->height) << 8;
        ft_render_draw_software_resource(g_app_shutdown_renderer_handles[3], position, 0);
        ft_render_set_interface_anchor(FT_RENDER_ANCHOR_NONE);
    }
    if (g_app_simulation_threshold_reached == 1) {
        FT_FRAME_COUNTDOWN = (int32_t)((double)FT_FRAME_COUNTDOWN - delta);
        if (FT_FRAME_COUNTDOWN <= 0) {
            ft_app_save_ghost_car_recording();
            g_race_end_request = 2;
        }
        ft_app_apply_framebuffer_warp_blend(FT_FRAME_COUNTDOWN);
    }
    if (FT_FRAME_VARIANT == 1 && FT_FRAME_SINGLE == 0 && !are_views_directed()) {
        x = FT_FRAME_WIDTH / 2 - 1;
        while (x < FT_FRAME_WIDTH / 2 + 1) {
            y = 0;
            while (y < FT_FRAME_HEIGHT) {
                FT_FRAME_PIXEL_BUFFER[y * FT_FRAME_WIDTH + x] = 0;
                y++;
            }
            x++;
        }
        /* Recomp : la ligne de partage de l'écran est de l'interface. */
        ft_render_mark_interface_rect((const unsigned char *)FT_FRAME_PIXEL_BUFFER + FT_FRAME_WIDTH / 2 - 1,
                                      FT_FRAME_WIDTH, 2, FT_FRAME_HEIGHT);
    }
}

/* Origine : 0x004380D0 ProcessSoftwareRenderCommandStream. */
/* Run a software-render command stream through the rasterizer dispatcher.
 * Recomp (étape 8.2) : distributeur en C (raster/renderer/software_rasterizer_command_list.c). */
/**
 * @brief Passe une liste de commandes de rendu logiciel au distributeur du rastériseur
 *        (render/software/raster/software_rasterizer_command_list.c) (voir race_presentation.h).
 */
int ft_app_process_software_render_command_stream(void *state)
{
    return ft_raster_draw_command_list(state, 0);
}

/* Origine : 0x004380F0 UpdateObservedCarSelection. */
/**
 * @brief Choisit la voiture suivie par la caméra quand la voiture observée ne court plus
 *        (voir race_presentation.h).
 */
int32_t ft_app_update_observed_car_selection(void)
{
    int32_t selected_index;
    int32_t best_order;
    FtSimCar *cars;
    int32_t car_index;

    /* Aucune voiture ne convient : selected_index reste inchangé (comme l'original). */
    if (g_race_game_mode != 3) {
        best_order = g_sim_active_car_count + 1;
        cars = (FtSimCar *)(uintptr_t)g_car_state_base;
        for (car_index = 0; car_index < g_sim_active_car_count; car_index++) {
            if (cars[car_index].has_finished == 0 && cars[car_index].race_position < best_order) {
                best_order = cars[car_index].race_position;
                selected_index = car_index;
            }
        }
        if (selected_index != g_app_observed_car_index) {
            g_app_observed_car_switch_delay++;
            if (g_app_observed_car_switch_delay > 20)
                g_app_observed_car_index = selected_index;
            return best_order;
        }
        g_app_observed_car_switch_delay = 0;
        return best_order;
    }

    best_order = 1;
    cars = (FtSimCar *)(uintptr_t)g_car_state_base;
    for (car_index = 0; car_index < g_sim_active_car_count; car_index++) {
        if (cars[car_index].has_finished == 0 && cars[car_index].race_position > best_order) {
            best_order = cars[car_index].race_position;
            selected_index = car_index;
        }
    }
    if (best_order == 1)
        best_order = g_sim_active_car_count + 1;
    if (selected_index != g_app_observed_car_index) {
        g_app_observed_car_switch_delay++;
        if (g_app_observed_car_switch_delay > 20)
            g_app_observed_car_index = selected_index;
        return best_order;
    }
    g_app_observed_car_switch_delay = 0;
    return best_order;
}


#define g_frame_width (*(int32_t *)&g_frame_width)
#define HVAL (((FtHeightBox *)&g_frame_height)->value)
/* Origine : 0x004382F0 ApplyFramebufferWarpBlend. */
/** @brief Déforme et fond l'image de la course (effet de transition) (voir race_presentation.h). */
void ft_app_apply_framebuffer_warp_blend(int32_t amount)
{
    int32_t y;
    double scale_y;
    double end_y;
    double normalized;

    /* Recomp (écran large) : l'effet couvre toute l'image ; il n'est accroché à aucun bord. */
    ft_render_set_interface_anchor(FT_RENDER_ANCHOR_NONE);
    scale_y = (double)(g_frame_width / 320);
    amount = (int32_t)((double)(amount * 4) * scale_y);
    y = (int32_t)(-100.0 * scale_y);
    end_y = 300.0 * scale_y;

    while ((double)y < end_y) {
        int32_t x, inset;
        int32_t source_x;

        if (y > HVAL / 2 - amount && y < HVAL / 2 + amount) {
            normalized = ((double)(y - HVAL / 2 + amount) / ((double)amount * 2.0) - 0.5) * 2.0;
            inset = (int32_t)((double)amount * (double)g_frame_width * ft_cos(ft_asin(normalized)) / (double)HVAL * 0.75);
        } else {
            inset = 0;
        }
        if (inset < 0) inset = 0;

        if (inset <= g_frame_width / 2 + 4 && y >= 0 && y < HVAL) {
            x = 0;
            /* Recomp : en mode 3D, le rendu applique cet assombrissement à toute l'image. */
            if (g_frame_width > x &&
                !ft_render_effect_shade_row(y, (*(uint8_t * *)(unsigned char *)&g_gfx_byte_band_lookup_base) + inset * 800,
                                            400 - g_frame_width / 2, 800,
                                            (*(uint8_t * *)(unsigned char *)&g_race_color_blend_table))) {
                inset *= 800;
                do {
                    uint8_t *dst;
                    uint8_t *src;
                    uint8_t source;
                    uint8_t current;
                    /* Recomp (étape 3) : adresses calculées par index, sans pointeur hors de son
                     * tampon (l'original partait d'un entier, puis reculait avant la table). */
                    dst = (uint8_t *)(uintptr_t)g_frame_buffer + (g_frame_width * y + x);
                    src = (*(uint8_t * *)(unsigned char *)&g_gfx_byte_band_lookup_base);
                    source_x = g_frame_width / 2;
                    current = *dst;
                    source = src[400 - source_x + x + inset];
                    ++x;
                    *dst = (*(uint8_t * *)(unsigned char *)&g_race_color_blend_table)[((uint32_t)source << 8) + current];
                } while (g_frame_width > x);
            }
        }
        ++y;
    }
}

/* Origine : 0x00438480 RenderPauseMenuOverlay. */
/*
 * Efface la cible temporaire et dessine les quatre lignes du menu pause,
 * leur selection, la valeur du choix CD et les marqueurs des participants.
 * Compose ensuite cette cible au centre du framebuffer et restaure le rendu.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_render_pause_menu_overlay(void)
{
    uint32_t *temporary;
    int32_t i;
    int32_t normal_restart_font_index;
    int32_t selected_restart_font_index;
    int32_t text_width;
    int32_t cd_label_width;
    /* L original stocke la largeur puis la recharge avant ft_gfx_append_region_node. */
    int32_t cd_value_width;
    int32_t race_mode;
    int32_t position[3];
    char cd_value[12];

    temporary = (uint32_t *)(uintptr_t)(FT_PAUSE_RACE_WORK_BUFFER + 153600u);
    ft_render_configure_software_render_target((uint8_t *)temporary, 320, 320, 480, 8);
    FT_PAUSE_ACTIVE_COLOR_LOOKUP = FT_PAUSE_COLOR_LOOKUP;
    /* Recomp : panneau de 320 × 112 (ligne OPTIONS en cinquième, pause_render_options.h) au lieu de
     * 320 × 100. */
    for (i = 0; i < 320 * FT_PAUSE_PANEL_HEIGHT / 4; ++i) {
        temporary[i] = 0;
    }
    forget_cleared_menu_sprites(temporary, 320, FT_PAUSE_PANEL_HEIGHT);

    /* Recomp : réglages d'un joueur ouverts, à la place des lignes du menu pause. */
    if (ft_players_menu_is_settings_open()) {
        ft_players_menu_update_pause_settings(g_frame_buffer, (int32_t)g_frame_width, (int32_t)g_frame_height);
        ft_render_configure_software_render_target(g_frame_buffer, (int32_t)g_frame_width, (int32_t)g_frame_width,
                                                   (int32_t)g_frame_height, 8);
        FT_PAUSE_ACTIVE_COLOR_LOOKUP = FT_PAUSE_RENDERER_STATE;
        return;
    }

    /* Recomp : page OPTIONS ouverte, à la place des lignes du menu pause. */
    if (ft_pause_render_options_is_open()) {
        ft_pause_render_options_draw(g_frame_buffer, (int32_t)g_frame_width, (int32_t)g_frame_height);
        ft_render_configure_software_render_target(g_frame_buffer, (int32_t)g_frame_width, (int32_t)g_frame_width,
                                                   (int32_t)g_frame_height, 8);
        FT_PAUSE_ACTIVE_COLOR_LOOKUP = FT_PAUSE_RENDERER_STATE;
        return;
    }

    race_mode = FT_PAUSE_RACE_MODE_STATE;
    if ((race_mode == 2 || race_mode == 3) &&
        FT_PAUSE_RACE_STATE_FLAG_A != 1 && FT_PAUSE_RACE_STATE_FLAG_B != 1 &&
        FT_PAUSE_RACE_PARTICIPANT_COUNT > 0 && FT_PAUSE_RACE_SETUP_STATE <= 5) {
        selected_restart_font_index = 1;
        normal_restart_font_index = 0;
    } else {
        selected_restart_font_index = 4;
        normal_restart_font_index = 4;
    }

    text_width = ft_render_measure_lft_text_width(
        ft_text(FT_TEXT_PAUSE_CONTINUE, FT_PAUSE_LANGUAGE_INDEX), FT_PAUSE_PROMPT_FONT);
    ft_gfx_append_region_node(57, 0, text_width, 0, 0);
    text_width = ft_render_measure_lft_text_width(
        ft_text(FT_TEXT_PAUSE_RESTART, FT_PAUSE_LANGUAGE_INDEX), FT_PAUSE_PROMPT_FONT);
    ft_gfx_append_region_node(57, 1, text_width, 0, 0);
    text_width = ft_render_measure_lft_text_width(
        ft_text(FT_TEXT_PAUSE_QUIT, FT_PAUSE_LANGUAGE_INDEX), FT_PAUSE_PROMPT_FONT);
    ft_gfx_append_region_node(57, 2, text_width, 0, 0);
    cd_label_width = ft_render_measure_lft_text_width(
        ft_text(FT_TEXT_PAUSE_CD_TRACK, FT_PAUSE_LANGUAGE_INDEX), FT_PAUSE_PROMPT_FONT);
    ft_gfx_append_region_node(57, 3, cd_label_width, 0, 0);
    /* Recomp : cinquième ligne OPTIONS (pause_render_options.h). */
    text_width = ft_render_measure_lft_text_width(
        ft_text(FT_TEXT_MENU_OPTIONS, FT_PAUSE_LANGUAGE_INDEX), FT_PAUSE_PROMPT_FONT);
    ft_gfx_append_region_node(57, FT_PAUSE_MENU_OPTIONS_LINE, text_width, 0, 0);
    /* Recomp : sixième ligne JOUEURS, quand les réglages tiennent dans l'image. */
    if (ft_players_menu_settings_fit((int32_t)g_frame_width, (int32_t)g_frame_height)) {
        text_width = ft_render_measure_lft_text_width(
            ft_text(FT_TEXT_PLAYERS_TITLE, FT_PAUSE_LANGUAGE_INDEX), FT_PAUSE_PROMPT_FONT);
        ft_gfx_append_region_node(57, FT_PAUSE_MENU_PLAYERS_LINE, text_width, 0, 0);
    }
    ft_gfx_render_region_node_chain_to_buffer((uint8_t *)temporary, 320);
    ft_gfx_reset_region_node_chain();

    /* Les appels restent dans les branches pour conserver les pushes ASM. */
    cd_value_width = FT_PAUSE_CD_TRACK_CHOICE == 0 ?
        ft_render_measure_lft_text_width(ft_text(FT_TEXT_PAUSE_DEFAULT, FT_PAUSE_LANGUAGE_INDEX), FT_PAUSE_BLUE_LIGHT_FONT) :
        FT_PAUSE_CD_TRACK_CHOICE == -1 ?
        ft_render_measure_lft_text_width(ft_text(FT_TEXT_PAUSE_RANDOM, FT_PAUSE_LANGUAGE_INDEX), FT_PAUSE_BLUE_LIGHT_FONT) :
        ft_render_measure_lft_text_width(FT_PAUSE_TWO_DIGIT_PLACEHOLDER, FT_PAUSE_BLUE_LIGHT_FONT);
    ft_gfx_append_region_node(cd_label_width + 87, 3, cd_value_width, 0, 1);
    ft_gfx_render_region_node_chain_to_buffer((uint8_t *)temporary, 320);
    ft_gfx_reset_region_node_chain();

    if (FT_PAUSE_PAUSE_MENU_SELECTION == 0) {
        ft_render_lft_text(
            ft_text(FT_TEXT_PAUSE_CONTINUE, FT_PAUSE_LANGUAGE_INDEX), FT_PAUSE_PROMPT_FONT, 70, 12);
    } else {
        ft_render_lft_text(ft_text(FT_TEXT_PAUSE_CONTINUE, FT_PAUSE_LANGUAGE_INDEX),
            FT_PAUSE_SYSTEM_FONT_HANDLES[0], 70, 12);
    }
    if (FT_PAUSE_PAUSE_MENU_SELECTION == 1) {
        ft_render_lft_text(ft_text(FT_TEXT_PAUSE_RESTART, FT_PAUSE_LANGUAGE_INDEX),
            FT_PAUSE_SYSTEM_FONT_HANDLES[selected_restart_font_index], 70, 31);
    } else {
        ft_render_lft_text(ft_text(FT_TEXT_PAUSE_RESTART, FT_PAUSE_LANGUAGE_INDEX),
            FT_PAUSE_SYSTEM_FONT_HANDLES[normal_restart_font_index], 70, 31);
    }
    if (FT_PAUSE_PAUSE_MENU_SELECTION == 2) {
        ft_render_lft_text(
            ft_text(FT_TEXT_PAUSE_QUIT, FT_PAUSE_LANGUAGE_INDEX), FT_PAUSE_PROMPT_FONT, 70, 50);
    } else {
        ft_render_lft_text(ft_text(FT_TEXT_PAUSE_QUIT, FT_PAUSE_LANGUAGE_INDEX),
            FT_PAUSE_SYSTEM_FONT_HANDLES[0], 70, 50);
    }
    if (FT_PAUSE_PAUSE_MENU_SELECTION == 3) {
        ft_render_lft_text(
            ft_text(FT_TEXT_PAUSE_CD_TRACK, FT_PAUSE_LANGUAGE_INDEX), FT_PAUSE_PROMPT_FONT, 70, 69);
    } else {
        ft_render_lft_text(ft_text(FT_TEXT_PAUSE_CD_TRACK, FT_PAUSE_LANGUAGE_INDEX),
            FT_PAUSE_SYSTEM_FONT_HANDLES[0], 70, 69);
    }

    ft_render_lft_text(ft_text(FT_TEXT_MENU_OPTIONS, FT_PAUSE_LANGUAGE_INDEX),
                       FT_PAUSE_PAUSE_MENU_SELECTION == FT_PAUSE_MENU_OPTIONS_LINE ? FT_PAUSE_PROMPT_FONT :
                                                                                 FT_PAUSE_SYSTEM_FONT_HANDLES[0],
                       70, 88);
    if (ft_players_menu_settings_fit((int32_t)g_frame_width, (int32_t)g_frame_height)) {
        ft_render_lft_text(ft_text(FT_TEXT_PLAYERS_TITLE, FT_PAUSE_LANGUAGE_INDEX),
                           FT_PAUSE_PAUSE_MENU_SELECTION == FT_PAUSE_MENU_PLAYERS_LINE ? FT_PAUSE_PROMPT_FONT :
                                                                                     FT_PAUSE_SYSTEM_FONT_HANDLES[0],
                           70, 107);
    }

    if (FT_PAUSE_CD_TRACK_CHOICE == 0) {
        /* DÉFAUT est quatre cases de 30 octets après RECOMMENCER dans chaque ligne de sept cases. */
        sprintf(cd_value, FT_PAUSE_PERCENT_STRING_FORMAT,
                 ft_text(FT_TEXT_PAUSE_DEFAULT, FT_PAUSE_LANGUAGE_INDEX));
    } else if (FT_PAUSE_CD_TRACK_CHOICE == -1) {
        sprintf(cd_value, FT_PAUSE_PERCENT_STRING_FORMAT,
                 ft_text(FT_TEXT_PAUSE_RANDOM, FT_PAUSE_LANGUAGE_INDEX));
    } else {
        sprintf(cd_value, FT_PAUSE_DECIMAL_INTEGER_FORMAT,
                 FT_PAUSE_SELECTED_CD_TRACK_NUMBER);
    }
    g_render_lft_font_slots[FT_PAUSE_BLUE_LIGHT_FONT].horizontal_alignment = 1;
    ft_render_lft_text(cd_value, FT_PAUSE_BLUE_LIGHT_FONT,
                 cd_value_width / 2 + cd_label_width + 100, 69);
    g_render_lft_font_slots[FT_PAUSE_BLUE_LIGHT_FONT].horizontal_alignment = 0;

    if (FT_PAUSE_CD_TRACK_SELECTION == 0) {
        int32_t marker_x;

        marker_x = ft_render_measure_lft_text_width(
            ft_text(FT_TEXT_PAUSE_RESTART, FT_PAUSE_LANGUAGE_INDEX), FT_PAUSE_PROMPT_FONT);
        if (FT_PAUSE_RACE_PARTICIPANT_COUNT > 0) {
            marker_x = (marker_x + 103) << 8;
            /* Reuse the finished clear-loop counter: a separate local changes
             * MSVC 4.2's allocation in the following routines. */
            i = 0;
            do {
                position[0] = marker_x;
                position[1] = 6912;
                ft_render_draw_software_resource(FT_PAUSE_MARKER_RESOURCE, position, 0);
                marker_x += 6656;
                ++i;
            } while (i < FT_PAUSE_RACE_PARTICIPANT_COUNT);
        }
    }

    ft_gfx_composite_indexed_rect_with_lookup((uint8_t *)temporary, 0, 0, 320, FT_PAUSE_PANEL_HEIGHT, g_frame_buffer,
                 (int32_t)g_frame_width / 2 - 160,
                 (int32_t)g_frame_height / 2 - FT_PAUSE_PANEL_HEIGHT / 2,
                 FT_PAUSE_RENDERER_STATE, 320, (*(int32_t *)(unsigned char *)&g_frame_width));
    ft_render_configure_software_render_target(
        g_frame_buffer,
        (int32_t)g_frame_width,
        (int32_t)g_frame_width,
        (int32_t)g_frame_height,
        8);
    FT_PAUSE_ACTIVE_COLOR_LOOKUP = FT_PAUSE_RENDERER_STATE;
}

/* Origine : 0x00438950 RenderConfirmationPromptOverlay. */
/** Dessine la question « recommencer ? » ou « quitter ? » (O/N) de la
 *  langue choisie par-dessus l'image de la course. */
void ft_app_render_confirmation_prompt_overlay(void)
{
    uint8_t *overlay_buffer;
    int32_t prompt_width;
    int32_t font_slot;
    int32_t prompt_mode;

    overlay_buffer = (uint8_t *)(
        FT_PROMPT_RACE_LARGE_WORK_BUFFER + FT_PROMPT_OVERLAY_BUFFER_OFFSET);
    ft_render_configure_software_render_target(
        overlay_buffer,
        FT_PROMPT_OVERLAY_WIDTH,
        FT_PROMPT_OVERLAY_WIDTH,
        480,
        8);

    FT_PROMPT_ACTIVE_COLOR_LOOKUP_TABLE = FT_PROMPT_COLOR_LOOKUP_TABLE;
    memset((void *)overlay_buffer, 0, FT_PROMPT_OVERLAY_WIDTH * FT_PROMPT_OVERLAY_HEIGHT);
    forget_cleared_menu_sprites(overlay_buffer, FT_PROMPT_OVERLAY_WIDTH, FT_PROMPT_OVERLAY_HEIGHT);

    prompt_mode = FT_PROMPT_CONFIRMATION_PROMPT_MODE;
    if (prompt_mode == FT_PROMPT_PROMPT_RESTART) {
        prompt_width = ft_render_measure_lft_text_width(
            ft_text(FT_TEXT_RESTART_PROMPT, FT_PROMPT_LANGUAGE_INDEX),
            FT_PROMPT_PROMPT_FONT_SLOT);
    } else {
        if (FT_PROMPT_PROMPT_MODE_READ == FT_PROMPT_PROMPT_QUIT) {
            prompt_width = ft_render_measure_lft_text_width(
                ft_text(FT_TEXT_QUIT_PROMPT, FT_PROMPT_LANGUAGE_INDEX),
                FT_PROMPT_PROMPT_FONT_SLOT);
        }
    }

    ft_gfx_append_region_node(148 - prompt_width / 2, 0, prompt_width, 0, 0);
    ft_gfx_render_region_node_chain_to_buffer(
        overlay_buffer,
        FT_PROMPT_OVERLAY_WIDTH);
    ft_gfx_reset_region_node_chain();

    font_slot = FT_PROMPT_PROMPT_FONT_SLOT;
    prompt_mode = FT_PROMPT_PROMPT_MODE_READ;
    FT_PROMPT_FONT_HORIZONTAL_ALIGNMENT(FT_PROMPT_PROMPT_FONT_SLOT_READ) = 1;
    if (prompt_mode == FT_PROMPT_PROMPT_RESTART) {
        ft_render_lft_text(
            ft_text(FT_TEXT_RESTART_PROMPT, FT_PROMPT_LANGUAGE_INDEX),
            font_slot,
            160,
            12);
    } else {
        if (FT_PROMPT_PROMPT_MODE_READ == FT_PROMPT_PROMPT_QUIT) {
            ft_render_lft_text(
                ft_text(FT_TEXT_QUIT_PROMPT, FT_PROMPT_LANGUAGE_INDEX),
                FT_PROMPT_PROMPT_FONT_SLOT,
                160,
                12);
        }
    }

    font_slot = FT_PROMPT_PROMPT_FONT_SLOT;
    FT_PROMPT_FONT_HORIZONTAL_ALIGNMENT(font_slot) = 0;
    ft_gfx_composite_indexed_rect_with_lookup(
        overlay_buffer,
        0,
        0,
        FT_PROMPT_OVERLAY_WIDTH,
        34,
        FT_PROMPT_FRAME_BUFFER,
        (int32_t)FT_PROMPT_FRAME_WIDTH / 2 - 160,
        (int32_t)FT_PROMPT_FRAME_HEIGHT / 2 - 15,
        FT_PROMPT_RENDERER_STATE,
        FT_PROMPT_OVERLAY_WIDTH,
        (int32_t)FT_PROMPT_FRAME_WIDTH);

    ft_render_configure_software_render_target(
        FT_PROMPT_FRAME_BUFFER,
        FT_PROMPT_FRAME_WIDTH,
        FT_PROMPT_FRAME_WIDTH,
        FT_PROMPT_FRAME_HEIGHT,
        8);
    FT_PROMPT_ACTIVE_COLOR_LOOKUP_TABLE = FT_PROMPT_RENDERER_STATE;
}

/* Origine : 0x00438B30 UpdateRaceResultsPresentation. */
/** Fait avancer les écrans de fin de course : résultats, scores,
 *  records, passage au championnat et questions. */
void ft_app_update_race_results_presentation(void)
{
    /* Local widths and independent store order retain the measured MSVC schedule. */
    int32_t i;
    int frame_pad;
    int car_index;
    FtResultsLocals local;
    int32_t tail_y;
    int32_t other_car;
    /* Pas remis à zéro entre les deux recherches de l'état 8 : une voiture non trouvée garde la
     * position précédente (comme l'original). */
    int32_t order_pos;

    if (g_race_render_configuration_group != 0) {
        g_race_render_configuration_group = 0;
        ft_gfx_configure_race_graphics_mode();
    }

    car_index = 0;
    if (g_sim_active_car_count > car_index) {
        const FtSimCar *car_flag = (const FtSimCar *)g_car_state_base;
        unsigned char *participant_field = (unsigned char *)g_race_participant_base + 4;
        do {
            if (car_flag->has_finished == 0 && *(int32_t *)participant_field == 0)
                return;
            participant_field += 76;
            ++car_flag;
            ++car_index;
        } while (g_sim_active_car_count > car_index);
    }

    for (i = 0; i < 8; ++i)
        local.car_map[i] = 100;

    ft_render_set_software_viewport(0, 0, (uint32_t)(*(int32_t *)(unsigned char *)&g_frame_width), (uint32_t)(*(int32_t *)(unsigned char *)&g_frame_height));

    if (g_race_results_screen_step == 0) {
        int32_t text_width;
        int32_t row;
        int32_t marker_y;
        int32_t marker_x;
        int32_t marker_resource_index;

        g_race_results_screen_step = 1;

        /* Build participant -> car mapping by car field +0x3A0 matching row+1. */
        row = 0;
        while (g_race_result_row_count > row) {
            for (car_index = 0; car_index < g_sim_active_car_count; ++car_index) {
                int32_t value = ((FtSimCar *)g_car_state_base)[car_index].finish_position;
                if (value - row == 1)
                    break;
            }
            if (car_index < g_sim_active_car_count)
                local.car_map[row] = car_index;
            ++row;
        }

        text_width = ft_render_measure_lft_text_width(ft_text(FT_TEXT_TRACK_RESULTS, g_settings_race.language), g_app_system_font_handles[1]);

        for (i = 0; i < 153600; ++i)
            ((unsigned char *)g_race_large_work_buffer)[i] = 0;

        forget_cleared_menu_sprites(g_race_large_work_buffer, 320, 153600 / 320);

        ft_render_configure_software_render_target(g_race_large_work_buffer, 320, 320, 480, 8);
        g_render_active_color_lookup_table = g_race_color_lookup_table;

        ft_gfx_append_region_node(147 - text_width / 2, 0, text_width, 1, 0);
        ft_gfx_render_region_node_chain_to_buffer(g_race_large_work_buffer, 320);
        ft_gfx_reset_region_node_chain();
        FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
        ft_render_lft_text(ft_text(FT_TEXT_TRACK_RESULTS, g_settings_race.language), g_app_system_font_handles[1], 160, 13);
        FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;

        if (g_race_network_mode == 4) {
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 1;
            ft_render_lft_text(ft_text(FT_TEXT_WAITING_FOR_HOST, g_settings_race.language), g_app_system_font_handles[6], 160, 412);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 0;
            ft_render_configure_software_render_target(g_race_large_work_buffer, 640, 640, 240, 8);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 1;
            ft_render_lft_text(ft_text(FT_TEXT_WAITING_FOR_HOST, g_settings_race.language), g_app_system_font_handles[7], 320, 211);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 0;
            ft_render_configure_software_render_target(g_race_large_work_buffer, 320, 320, 480, 8);
        } else if (g_race_game_mode != 0) {
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 1;
            ft_render_lft_text(ft_text(FT_TEXT_PLAY_TRACK_AGAIN, g_settings_race.language), g_app_system_font_handles[6], 160, 412);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 0;
            ft_render_configure_software_render_target(g_race_large_work_buffer, 640, 640, 240, 8);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 1;
            ft_render_lft_text(ft_text(FT_TEXT_PLAY_TRACK_AGAIN, g_settings_race.language), g_app_system_font_handles[7], 320, 211);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 0;
            ft_render_configure_software_render_target(g_race_large_work_buffer, 320, 320, 480, 8);
            g_race_is_prompt_active = 1;
        } else {
            text_width = ft_render_measure_lft_text_width(ft_text(FT_TEXT_PRESS_RETURN_TO_CONTINUE, g_settings_race.language), g_app_system_font_handles[6]);
            (void)text_width;
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 1;
            ft_render_lft_text(ft_text(FT_TEXT_PRESS_RETURN_TO_CONTINUE, g_settings_race.language), g_app_system_font_handles[6], 160, 412);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 0;
            ft_render_configure_software_render_target(g_race_large_work_buffer, 640, 640, 240, 8);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 1;
            ft_render_lft_text(ft_text(FT_TEXT_PRESS_RETURN_TO_CONTINUE, g_settings_race.language), g_app_system_font_handles[7], 320, 211);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 0;
            ft_render_configure_software_render_target(g_race_large_work_buffer, 320, 320, 480, 8);
        }

        marker_resource_index = 0;
        marker_x = 13312;
        marker_y = 12288;
        for (car_index = 0; car_index < g_sim_active_car_count; ++car_index) {
            int32_t region_y;
            region_y = 40 + car_index * 60;

            if (g_race_game_mode != 3) {
                local.position_x = marker_x;
                local.position_y = marker_y;
                ft_render_draw_software_resource(
                    g_race_resource_handles[marker_resource_index + 69],
                    &local.position_x, 0);

                ft_gfx_append_region_node(79, 0, 40, region_y, 0);
                ft_gfx_render_region_node_chain_to_buffer(g_race_large_work_buffer, 320);
                ft_gfx_reset_region_node_chain();
                ft_gfx_append_region_node(146, 0, 95, region_y, 0);
                ft_gfx_render_region_node_chain_to_buffer(g_race_large_work_buffer, 320);
                ft_gfx_reset_region_node_chain();

                if (g_race_is_ghost_car_enabled == 1) {
                    local.position_x = 13312;
                    local.position_y = marker_y + 15360;
                    ft_render_draw_software_resource(
                        g_race_resource_handles[marker_resource_index + 70],
                        &local.position_x, 0);
                    ft_gfx_append_region_node(79, 0, 40, region_y + 60, 0);
                    ft_gfx_render_region_node_chain_to_buffer(g_race_large_work_buffer, 320);
                    ft_gfx_reset_region_node_chain();
                    ft_gfx_append_region_node(146, 0, 95, region_y + 60, 0);
                    ft_gfx_render_region_node_chain_to_buffer(g_race_large_work_buffer, 320);
                    ft_gfx_reset_region_node_chain();
                }
            } else {
                local.position_x = 28672;
                local.position_y = marker_y;
                ft_render_draw_software_resource(
                    g_race_resource_handles[marker_resource_index + 69],
                    &local.position_x, 0);
                ft_gfx_append_region_node(139, 0, 40, region_y, 0);
                ft_gfx_render_region_node_chain_to_buffer(g_race_large_work_buffer, 320);
                ft_gfx_reset_region_node_chain();
            }

            marker_y += 15360;
            marker_resource_index++;
        }

        ft_render_configure_software_render_target(g_frame_buffer, (*(int32_t *)(unsigned char *)&g_frame_width), (*(int32_t *)(unsigned char *)&g_frame_width), (*(int32_t *)(unsigned char *)&g_frame_height), 8);
        g_render_active_color_lookup_table = g_race_color_blend_table;
    }
    if (g_race_results_screen_step == 2) {
        int text_width;
        int32_t row;
        int32_t marker_x;
        int marker_y;
        int32_t marker_resource_index;

        g_race_results_screen_step = 3;
        row = 0;
        while (row < g_race_result_row_count) {
            for (car_index = 0; car_index < g_sim_active_car_count; ++car_index) {
                int32_t value = ((FtSimCar *)g_car_state_base)[car_index].finish_position;
                if (value - row == 1)
                    break;
            }
            if (car_index < g_sim_active_car_count)
                local.car_map[row] = car_index;
            row += 1;
        }

        text_width = ft_render_measure_lft_text_width(ft_text(FT_TEXT_TRACK_SCORE, g_settings_race.language), g_app_system_font_handles[1]);
        for (i = 0; i < 153600; ++i)
            ((unsigned char *)g_race_large_work_buffer)[i] = 0;
        forget_cleared_menu_sprites(g_race_large_work_buffer, 320, 153600 / 320);

        ft_render_configure_software_render_target(g_race_large_work_buffer, 320, 320, 480, 8);
        g_render_active_color_lookup_table = g_race_color_lookup_table;
        ft_gfx_append_region_node(147 - text_width / 2, 0, text_width, 1, 0);
        ft_gfx_render_region_node_chain_to_buffer(g_race_large_work_buffer, 320);
        ft_gfx_reset_region_node_chain();
        FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
        ft_render_lft_text(ft_text(FT_TEXT_TRACK_SCORE, g_settings_race.language), g_app_system_font_handles[1], 160, 13);
        FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;

        (void)ft_render_measure_lft_text_width(ft_text(FT_TEXT_PRESS_RETURN_TO_CONTINUE, g_settings_race.language), g_app_system_font_handles[6]);
        FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 1;
        ft_render_lft_text(ft_text(FT_TEXT_PRESS_RETURN_TO_CONTINUE, g_settings_race.language), g_app_system_font_handles[6], 160, 412);
        FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 0;
        ft_render_configure_software_render_target(g_race_large_work_buffer, 640, 640, 240, 8);
        FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 1;
        ft_render_lft_text(ft_text(FT_TEXT_PRESS_RETURN_TO_CONTINUE, g_settings_race.language), g_app_system_font_handles[7], 320, 211);
        FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 0;
        ft_render_configure_software_render_target(g_race_large_work_buffer, 320, 320, 480, 8);

        marker_resource_index = 0;
        marker_x = 22016;
        marker_y = 12288;
        for (car_index = 0; car_index < g_sim_active_car_count; ++car_index) {
            local.position_x = marker_x;
            local.position_y = marker_y;
            ft_render_draw_software_resource(g_race_resource_handles[marker_resource_index + 69], &local.position_x, 0);
            ++marker_resource_index;
            marker_y += 15360;

            ft_gfx_append_region_node(115, 0, 40, 40 + car_index * 60, 0);
            ft_gfx_render_region_node_chain_to_buffer(g_race_large_work_buffer, 320);
            ft_gfx_reset_region_node_chain();
            ft_gfx_append_region_node(183, 0, 22, 40 + car_index * 60, 0);
            ft_gfx_render_region_node_chain_to_buffer(g_race_large_work_buffer, 320);
            ft_gfx_reset_region_node_chain();
        }

        ft_render_configure_software_render_target(g_frame_buffer, (*(int32_t *)(unsigned char *)&g_frame_width), (*(int32_t *)(unsigned char *)&g_frame_width), (*(int32_t *)(unsigned char *)&g_frame_height), 8);
        g_render_active_color_lookup_table = g_race_color_blend_table;
    }
    if (4 == g_race_results_screen_step) {
        int32_t row;
        int32_t text_width;
        int32_t marker_y;
        int32_t marker_resource_index;
        int32_t qualifies;

        g_race_results_screen_step = 5;
        row = 0;
        while (row < g_race_result_row_count) {
            for (car_index = 0; car_index < g_sim_active_car_count; ++car_index) {
                int32_t value = ((FtSimCar *)g_car_state_base)[car_index].finish_position;
                if (value - row == 1)
                    break;
            }
            if (car_index < g_sim_active_car_count)
                local.car_map[row] = car_index;
            ++row;
        }

        text_width = ft_render_measure_lft_text_width(ft_text(FT_TEXT_TOTAL_SCORE, g_settings_race.language), g_app_system_font_handles[1]);
        for (i = 0; i < 153600; ++i)
            ((unsigned char *)g_race_large_work_buffer)[i] = 0;
        forget_cleared_menu_sprites(g_race_large_work_buffer, 320, 153600 / 320);
        ft_render_configure_software_render_target(g_race_large_work_buffer, 320, 320, 480, 8);
        g_render_active_color_lookup_table = g_race_color_lookup_table;
        ft_gfx_append_region_node(147 - text_width / 2, 0, text_width, 1, 0);
        ft_gfx_render_region_node_chain_to_buffer(g_race_large_work_buffer, 320);
        ft_gfx_reset_region_node_chain();
        FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
        ft_render_lft_text(ft_text(FT_TEXT_TOTAL_SCORE, g_settings_race.language), g_app_system_font_handles[1], 160, 13);
        FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;

        qualifies = 0;
        if (g_sim_active_car_count > 0) {
            int32_t repeat = g_sim_active_car_count;
            int32_t first_rank = ((FtSimCar *)g_car_state_base)->finish_position;
            do {
                if (first_rank < 4 ||
                    (*(int32_t *)((unsigned char *)g_car_state_base + (int32_t)sizeof(FtSimCar) + offsetof(FtSimCar, finish_position)) < 4 &&
                     g_race_is_two_players == 1)) {
                    qualifies = 1;
                }
            } while (--repeat != 0);
        }

        if (qualifies == 1) {
            if ((g_settings_race.track_index == 4 && g_settings_race.difficulty == 0) ||
                (g_settings_race.track_index == 5 && g_settings_race.difficulty == 1) ||
                (g_settings_race.track_index == 6 && g_settings_race.difficulty == 2) ||
                (g_settings_race.track_index == 6 && g_settings_race.difficulty == 3)) {
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 1;
                ft_render_lft_text(ft_text(FT_TEXT_DIFFICULTY_COMPLETED, g_settings_race.language),
                    g_app_system_font_handles[6], 160, 412);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 0;
                ft_render_configure_software_render_target(
                    g_race_large_work_buffer, 640, 640, 240, 8);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 1;
                ft_render_lft_text(ft_text(FT_TEXT_DIFFICULTY_COMPLETED, g_settings_race.language),
                    g_app_system_font_handles[7], 320, 211);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 0;
                ft_render_configure_software_render_target(
                    g_race_large_work_buffer, 320, 320, 480, 8);
                g_game_mode7_confirm_enabled = 0;
            } else {
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 1;
                ft_render_lft_text(ft_text(FT_TEXT_NEXT_TRACK, g_settings_race.language),
                    g_app_system_font_handles[6], 160, 412);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 0;
                ft_render_configure_software_render_target(
                    g_race_large_work_buffer, 640, 640, 240, 8);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 1;
                ft_render_lft_text(ft_text(FT_TEXT_NEXT_TRACK, g_settings_race.language),
                    g_app_system_font_handles[7], 320, 211);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 0;
                ft_render_configure_software_render_target(
                    g_race_large_work_buffer, 320, 320, 480, 8);
                g_race_next_track_index = g_app_selected_track_index + 1;
                g_game_mode7_confirm_enabled = 1;
            }
        } else {
            sprintf(local.message, ft_text(FT_TEXT_PRESS_RETURN_TO_CONTINUE, g_settings_race.language));
            (void)ft_render_measure_lft_text_width(local.message, g_app_system_font_handles[6]);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 1;
            ft_render_lft_text(local.message, g_app_system_font_handles[6], 160, 412);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 0;
            ft_render_configure_software_render_target(g_race_large_work_buffer, 640, 640, 240, 8);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 1;
            ft_render_lft_text(local.message, g_app_system_font_handles[7], 320, 211);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 0;
            ft_render_configure_software_render_target(g_race_large_work_buffer, 320, 320, 480, 8);
            g_race_is_prompt_active = 0;
            g_game_mode7_confirm_enabled = 0;
        }

        marker_y = 12288;
        marker_resource_index = 0;
        for (car_index = 0; car_index < g_sim_active_car_count; ++car_index) {
            local.position_x = 22016;
            local.position_y = marker_y;
            ft_render_draw_software_resource(g_race_resource_handles[marker_resource_index + 69], &local.position_x, 0);
            marker_resource_index++;
            marker_y += 15360;
            ft_gfx_append_region_node(115, 0, 40, 40 + car_index * 60, 0);
            ft_gfx_render_region_node_chain_to_buffer(g_race_large_work_buffer, 320);
            ft_gfx_reset_region_node_chain();
            ft_gfx_append_region_node(183, 0, 22, 40 + car_index * 60, 0);
            ft_gfx_render_region_node_chain_to_buffer(g_race_large_work_buffer, 320);
            ft_gfx_reset_region_node_chain();
        }
        ft_render_configure_software_render_target(g_frame_buffer, (*(int32_t *)(unsigned char *)&g_frame_width), (*(int32_t *)(unsigned char *)&g_frame_width), (*(int32_t *)(unsigned char *)&g_frame_height), 8);
        g_render_active_color_lookup_table = g_race_color_blend_table;
    }
    if (g_race_results_screen_step == 6) {
        int32_t qualifies;
        int32_t score_index;
        int32_t pass;

        for (i = 0; i < 153600; ++i)
            ((unsigned char *)g_race_large_work_buffer)[i] = 0;

        forget_cleared_menu_sprites(g_race_large_work_buffer, 320, 153600 / 320);

        g_race_results_screen_step = 7;
        g_game_mode7_confirm_enabled = 1;

        qualifies = 0;
        if (g_sim_active_car_count > 0) {
            int32_t repeat = g_sim_active_car_count;
            int32_t first_rank = ((FtSimCar *)g_car_state_base)->finish_position;
            do {
                if (first_rank < 4 ||
                    (*(int32_t *)((unsigned char *)g_car_state_base + (int32_t)sizeof(FtSimCar) + offsetof(FtSimCar, finish_position)) < 4 &&
                     g_race_is_two_players == 1)) {
                    qualifies = 1;
                }
            } while (--repeat != 0);
        }

        if (qualifies == 1) {
            ((FtSimCar *)g_car_state_base)[0].finish_banner_frames = 0;
            *(int32_t *)((unsigned char *)g_car_state_base + (int32_t)sizeof(FtSimCar) + offsetof(FtSimCar, finish_banner_frames)) = 0;
            g_game_mode7_confirm_enabled = 0;
            g_race_observed_car_index = 0;
            g_app_observed_car_index = 0;
            *(int32_t *)((unsigned char *)g_car_state_base + offsetof(FtSimCar, is_qualified)) = qualifies;
            if (g_race_is_two_players == qualifies)
                *(int32_t *)((unsigned char *)g_car_state_base + (int32_t)sizeof(FtSimCar) + offsetof(FtSimCar, is_qualified)) = qualifies;

            /* Remet à zéro les six premiers seuils des deux niveaux. */
            {
                int32_t *threshold;
                threshold = ((int32_t (*)[10])g_race_hud_slot_timers)[0];
                do {
                    threshold[0] = 100;
                    threshold[10] = 100;
                    threshold++;
                } while (threshold < ((int32_t (*)[10])g_race_hud_slot_timers)[0] + 6);
            }

            /* L'original range les scores un mot après la base de la table. */
            for (score_index = 0; score_index < g_sim_active_car_count; ++score_index) {
                int rank = ((FtSimCar *)g_car_state_base)[score_index].finish_position;
                g_race_result_order[score_index] = score_index;
                g_race_result_scores[score_index] =
                    g_race_points_by_place[rank - 1] + g_race_track_scores[score_index];
            }

            /* Stable bubble sort in descending score order, swapping order indices. */
            pass = g_sim_active_car_count;
            while (pass >= 0) {
                if (g_sim_active_car_count > 1) {
                    int32_t j;
                    for (j = 1; g_sim_active_car_count > j; ++j) {
                        if (g_race_result_scores[j - 1] < g_race_result_scores[j]) {
                            int tmp_score = g_race_result_scores[j - 1];
                            int32_t tmp_order = g_race_result_order[j];
                            g_race_result_scores[j - 1] = g_race_result_scores[j];
                            g_race_result_scores[j] = tmp_score;
                            g_race_result_order[j] = g_race_result_order[j - 1];
                            g_race_result_order[j - 1] = tmp_order;
                        }
                    }
                }
                --pass;
            }

            if (g_race_result_order[0] == 0 && g_race_is_two_players == 0) {
                if (g_settings_race.track_index == 6 && g_settings_race.difficulty == 3)
                    g_settings_race.is_last_bonus_car_unlocked = 1;
                if (g_settings_race.track_index == 6 && g_settings_race.difficulty <= 2) {
                    if (g_settings_race.unlocked_bonus_car_count < 3)
                        g_settings_race.unlocked_bonus_car_count = 3;
                    g_settings_race.difficulty = 3;
                }
                if (g_settings_race.track_index == 5 && 1 >= g_settings_race.difficulty) {
                    if (g_settings_race.unlocked_bonus_car_count < 2)
                        g_settings_race.unlocked_bonus_car_count = 2;
                    g_settings_race.difficulty = 2;
                }
                if (g_settings_race.track_index == 4 && g_settings_race.difficulty == 0) {
                    if (g_settings_race.unlocked_bonus_car_count < 1)
                        g_settings_race.unlocked_bonus_car_count = 1;
                    g_settings_race.difficulty = 1;
                }
            }
        }
    }


    /* Odd presentation states render newly available participant rows. */
    if (g_race_results_screen_step > 0 && g_race_result_row_count > g_race_revealed_result_rows) {
        int32_t row;
        int32_t score_index;

        /* Build local score/order arrays. */
        for (score_index = 0; score_index < g_sim_active_car_count; ++score_index) {
            int32_t rank = ((FtSimCar *)g_car_state_base)[score_index].finish_position;
            local.scores[score_index] =
                g_race_points_by_place[rank - 1] + g_race_track_scores[score_index];
            local.car_map[score_index] = score_index;
        }

        if (g_race_result_row_count > g_race_revealed_result_rows && g_race_results_screen_step == 5) {
            int32_t pass;
            pass = g_sim_active_car_count;
            while (pass >= 0) {
                if (g_sim_active_car_count > 1) {
                    int32_t byte_offset;
                    int32_t inner;
                    byte_offset = 4;
                    inner = g_sim_active_car_count - 1;
                    do {
                        if (*(int32_t *)((unsigned char *)local.scores + byte_offset - 4) <
                            *(int32_t *)((unsigned char *)local.scores + byte_offset)) {
                            int score_tmp;
                            int32_t car_tmp;
                            score_tmp = *(int32_t *)((unsigned char *)local.scores + byte_offset - 4);
                            car_tmp = *(int32_t *)((unsigned char *)local.car_map + byte_offset);
                            *(int32_t *)((unsigned char *)local.scores + byte_offset - 4) =
                                *(int32_t *)((unsigned char *)local.scores + byte_offset);
                            *(int32_t *)((unsigned char *)local.scores + byte_offset) = score_tmp;
                            *(int32_t *)((unsigned char *)local.car_map + byte_offset) =
                                *(int32_t *)((unsigned char *)local.car_map + byte_offset - 4);
                            *(int32_t *)((unsigned char *)local.car_map + byte_offset - 4) = car_tmp;
                        }
                        byte_offset += 4;
                        --inner;
                    } while (inner != 0);
                }
                pass--;
            }
        }

        row = 0;
        while (row < g_sim_active_car_count) {
            int y;
            int32_t participant_offset;
            int32_t selected_car;

            /* A failed search leaves selected_car == g_sim_active_car_count. */
            if (g_race_game_mode != 3) {
                for (selected_car = 0; selected_car < g_sim_active_car_count; ++selected_car) {
                    int32_t order = ((FtSimCar *)g_car_state_base)[selected_car].finish_position;
                    if (order - row == 1)
                        break;
                }
                if (g_sim_active_car_count <= selected_car && g_race_is_ghost_car_enabled != 1) {
                    ++row;
                    continue;
                }

                ft_render_configure_software_render_target(
                    g_race_large_work_buffer, 320, 320, 480, 8);
                g_render_active_color_lookup_table = g_race_color_lookup_table;
            if (g_race_results_screen_step == 1) {
                if (g_race_is_ghost_car_enabled == 0) {
                    participant_offset = selected_car * 76;
                    /* Le repère lit ce mot x. */
                    local.position_x = 256;
                    if (row & 1) local.position_x = 68864;
                    local.position_y = row * 15360 + 9472;
                    ft_render_draw_software_resource(
                        g_race_resource_handles[*(int32_t *)((unsigned char *)
                            ((uint8_t *)g_race_participant_base) + participant_offset) + 75],
                        &local.position_x, 0);
                    sprintf(local.message, "%s",
                        (char *)g_race_participant_base +
                        participant_offset + 60);
                    FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
                    y = row * 60 + 52;
                    ft_render_lft_text(local.message, g_app_system_font_handles[1], 113, y);
                    FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;
                    sprintf(local.message, "%s",
                        ft_app_format_race_time(((FtSimCar *)g_car_state_base)[selected_car].race_time_s));
                    FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
                    ft_render_lft_text(local.message, g_app_system_font_handles[1], 206, y);
                } else {
                    /* Comparaison avec le fantôme : la ligne elle-même décide de l'ordre (0 ou 1). */
                    row = 0;
                    if ((double)(g_race_ghost_time_cs) * 0.01 <=
                        ((FtSimCar *)g_car_state_base)->race_time_s)
                        row = 1;

                    local.position_x = 256;
                    if (row & 1)
                        local.position_x = 68864;
                    local.position_y = row * 15360 + 9472;
                    ft_render_draw_software_resource(
                        g_race_resource_handles[*(int32_t *)
                            ((uint8_t *)g_race_participant_base) + 75], &local.position_x, 0);
                    sprintf(local.message, "%s",
                        (char *)g_race_participant_base + 60);
                    y = row * 60 + 52;
                    FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
                    ft_render_lft_text(local.message, g_app_system_font_handles[1], 113, y);
                    FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;
                    sprintf(local.message, "%s",
                        ft_app_format_race_time(((FtSimCar *)g_car_state_base)->race_time_s));
                    FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
                    ft_render_lft_text(local.message, g_app_system_font_handles[1], 206, y);
                    FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;

                    row ^= 1;
                    local.position_x = 256;
                    if (row & 1)
                        local.position_x = 68864;
                    local.position_y = row * 15360 + 9472;
                    ft_render_draw_software_resource(
                        g_race_resource_handles[86], &local.position_x, 0);
                    sprintf(local.message, "%s",
                        g_race_ghost_driver_name);
                    FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
                    y = row * 60 + 52;
                    ft_render_lft_text(local.message, g_app_system_font_handles[1], 113, y);
                    FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;
                    sprintf(local.message, "%s",
                        ft_app_format_race_time((double)(g_race_ghost_time_cs) *
                            0.01));
                    FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
                    ft_render_lft_text(local.message, g_app_system_font_handles[1], 206, y);
                }
                /* Chaque état rétablit lui-même la cible de l'image ; un état autre que 1, 3 ou 5 laisse la
                 * zone de travail choisie (comme l'original). */
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;
                ft_render_configure_software_render_target(g_frame_buffer, (*(int32_t *)(unsigned char *)&g_frame_width),
                    (*(int32_t *)(unsigned char *)&g_frame_width), (*(int32_t *)(unsigned char *)&g_frame_height), 8);
                g_render_active_color_lookup_table = g_race_color_blend_table;
            } else if (g_race_results_screen_step == 3) {
                int32_t rank;
                local.position_x = 8704;
                if (row & 1)
                    local.position_x = 60160;
                local.position_y = row * 15360 + 9472;
                participant_offset = 76 * selected_car;
                ft_render_draw_software_resource(
                    g_race_resource_handles[*(int32_t *)((unsigned char *)g_race_participant_base + participant_offset) + 75],
                    &local.position_x, 0);
                sprintf(local.message, "%s",
                    (char *)g_race_participant_base + participant_offset + 60);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
                y = row * 60 + 52;
                ft_render_lft_text(local.message, g_app_system_font_handles[1], 147, y);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;
                rank = ((FtSimCar *)g_car_state_base)[selected_car].finish_position;
                sprintf(local.message, "%d", g_race_points_by_place[rank - 1]);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
                ft_render_lft_text(local.message, g_app_system_font_handles[1], 207, y);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;
                ft_render_configure_software_render_target(g_frame_buffer, (*(int32_t *)(unsigned char *)&g_frame_width),
                    (*(int32_t *)(unsigned char *)&g_frame_width), (*(int32_t *)(unsigned char *)&g_frame_height), 8);
                g_render_active_color_lookup_table = g_race_color_blend_table;
            } else if (g_race_results_screen_step == 5) {
                int32_t mapped_car;
                local.position_x = 8704;
                if (row & 1)
                    local.position_x = 60160;
                local.position_y = row * 15360 + 9472;
                mapped_car = local.car_map[row];
                participant_offset = mapped_car * 76;
                ft_render_draw_software_resource(
                    g_race_resource_handles[*(int32_t *)((unsigned char *)g_race_participant_base + participant_offset) + 75],
                    &local.position_x, 0);
                sprintf(local.message, "%s",
                    (char *)g_race_participant_base + participant_offset + 60);
                y = row * 60 + 52;
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
                ft_render_lft_text(local.message, g_app_system_font_handles[1], 147, y);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;
                sprintf(local.message, "%d", local.scores[row]);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
                ft_render_lft_text(local.message, g_app_system_font_handles[1], 207, y);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;
                ft_render_configure_software_render_target(g_frame_buffer, (*(int32_t *)(unsigned char *)&g_frame_width),
                    (*(int32_t *)(unsigned char *)&g_frame_width), (*(int32_t *)(unsigned char *)&g_frame_height), 8);
                g_render_active_color_lookup_table = g_race_color_blend_table;
            }
            } else {
                for (selected_car = 0; selected_car < g_sim_active_car_count; ++selected_car) {
                    int32_t order = ((FtSimCar *)g_car_state_base)[selected_car].finish_position;
                    if (order + row == 6)
                        break;
                }
                if (g_sim_active_car_count <= selected_car) {
                    ++row;
                    continue;
                }

                ft_render_configure_software_render_target(
                    g_race_large_work_buffer, 320, 320, 480, 8);
                g_render_active_color_lookup_table = g_race_color_lookup_table;
                local.position_x = 15104;
                if ((row & 1) == 0)
                    local.position_x = 54016;
                local.position_y = 86272 - row * 15360;
                participant_offset = selected_car * 76;
                ft_render_draw_software_resource(
                    g_race_resource_handles[*(int32_t *)((unsigned char *)
                        ((uint8_t *)g_race_participant_base) + participant_offset) + 75],
                    &local.position_x, 0);
                sprintf(local.message, "%s",
                    (char *)g_race_participant_base +
                    participant_offset + 60);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
                ft_render_lft_text(local.message, g_app_system_font_handles[1],
                    173, 352 - row * 60);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;
                ft_render_configure_software_render_target(g_frame_buffer, (*(int32_t *)(unsigned char *)&g_frame_width),
                    (*(int32_t *)(unsigned char *)&g_frame_width), (*(int32_t *)(unsigned char *)&g_frame_height), 8);
                g_render_active_color_lookup_table = g_race_color_blend_table;
            }

            ++row;
        }
        g_race_revealed_result_rows = g_race_result_row_count;
    }


    /* Maintain per-track race/lap record tables for eligible local cars. */
    local.scores[0] = 0;
    i = 0; /* car byte offset, held in a in the original */
    while (local.scores[0] < g_sim_active_car_count) {
        int32_t record_car = local.scores[0];
        if (((FtSimCar *)((unsigned char *)g_car_state_base + i))->has_finished == 1 &&
            0 == g_race_is_best_time_recorded[record_car] &&
            FT_SIM_PARTICIPANT(0)->driver_kind == 0 &&
            (record_car == 0 || (record_car == 1 && g_race_is_two_players == 1))) {
            char *record_name = ((char *)&g_settings_race.participant_names[0][0]) + record_car * 15;
            g_race_is_best_time_recorded[record_car] = 1;
            FT_RESULTS_INSERT_RECORD_DIRECT(
                ((FtSimCar *)((unsigned char *)g_car_state_base + i))->race_time_s,
                &g_settings_race.track_records[g_app_selected_track_index].race, record_name);
            FT_RESULTS_INSERT_RECORD_DIRECT(
                ((FtSimCar *)((unsigned char *)g_car_state_base + i))->lap_times_s[1],
                &g_settings_race.track_records[g_app_selected_track_index].lap, record_name);
            FT_RESULTS_INSERT_RECORD_DIRECT(
                ((FtSimCar *)((unsigned char *)g_car_state_base + i))->lap_times_s[2],
                &g_settings_race.track_records[g_app_selected_track_index].lap, record_name);
            FT_RESULTS_INSERT_RECORD_DIRECT(
                ((FtSimCar *)((unsigned char *)g_car_state_base + i))->lap_times_s[3],
                &g_settings_race.track_records[g_app_selected_track_index].lap, record_name);
        }
        ++local.scores[0];
        i += (int32_t)sizeof(FtSimCar);
    }

    /* Choix de la mise en page : ces valeurs servent pendant les états 7 et 8, puis à la
     * composition commune des cartes, à la fin. */
    if (g_graphics_mode_selection == 0) {
        local.scores[0] = 25;
        tail_y = 45;
    } else {
        local.scores[0] = 40;
        tail_y = 80;
    }

    if (g_race_results_screen_step > 0 && g_race_results_screen_step < 6 &&
        g_race_is_score_table_visible == 1) {
        ft_gfx_composite_indexed_rect_with_lookup(
            g_race_large_work_buffer, 0, 8, 320, 37,
            g_frame_buffer, (*(int32_t *)(unsigned char *)&g_frame_width) / 2 - 160, 0,
            g_race_color_blend_table, 320, (*(int32_t *)(unsigned char *)&g_frame_width));

        if (g_graphics_mode_selection == 0) {
            ft_gfx_composite_indexed_rect_with_lookup(
                g_race_large_work_buffer, 0, 412, 320, 420,
                g_frame_buffer, (*(int32_t *)(unsigned char *)&g_frame_width) / 2 - 160,
                (*(int32_t *)(unsigned char *)&g_frame_height) - 8,
                g_race_color_blend_table, 320, (*(int32_t *)(unsigned char *)&g_frame_width));
        } else {
            ft_gfx_composite_indexed_rect_with_lookup(
                g_race_large_work_buffer, 0, 211, 640, 227,
                g_frame_buffer, (*(int32_t *)(unsigned char *)&g_frame_width) / 2 - 320,
                (*(int32_t *)(unsigned char *)&g_frame_height) - 16,
                g_race_color_blend_table, 640, (*(int32_t *)(unsigned char *)&g_frame_width));
        }
    }

    if (g_race_results_screen_step > 5 && g_race_results_screen_step < 8) {
        /* État 7 : passage au championnat. À partir de la 4e place, rejouer ou quitter ; dans les trois
         * premiers, la fête du championnat. */
        int32_t top_three;

        top_three = 0;
        if (((FtSimCar *)g_car_state_base)->finish_position < 4)
            top_three = 1;
        if (top_three == 0) {
            if (0 >= g_race_championship_retries_left &&
                g_app_simulation_threshold_reached == 0 && g_race_is_results_retry_taken == 0) {
                local.position_x = ((*(int32_t *)(unsigned char *)&g_frame_width) / 2 - 76) << 8;
                local.position_y = (int32_t)(
                    (ft_sin(g_race_results_panel_angle_rad) * (double)(*(int32_t *)(unsigned char *)&g_frame_height) * 0.6 - 51.0) *
                    256.0);
                ft_render_draw_software_resource(
                    g_race_resource_handles[109], &local.position_x, 0);
            } else {
                char *quit_buffer;
                char *retry_buffer;

                /* Seule la bande centrale de 320 × 110 est effacée. */
                i = 9600;
                while (i < 44800) {
                    car_index = 0;
                    while (car_index < 320) {
                        ((unsigned char *)g_race_large_work_buffer)[i + car_index] = 0;
                        ++car_index;
                    }
                    i += 320;
                }
                forget_cleared_menu_sprites((unsigned char *)g_race_large_work_buffer + 9600, 320, (44800 - 9600) / 320);

                ft_render_configure_software_render_target(
                    g_race_large_work_buffer, 320, 320, (*(int32_t *)(unsigned char *)&g_frame_height), 8);
                g_render_active_color_lookup_table = g_race_color_lookup_table;

                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 1;
                sprintf(local.message, ft_text(FT_TEXT_PLACE_REQUIRED_LINE1, g_settings_race.language));
                ft_render_lft_text(local.message, g_app_system_font_handles[7], 160, 40);
                sprintf(local.message, ft_text(FT_TEXT_PLACE_REQUIRED_LINE2, g_settings_race.language));
                ft_render_lft_text(local.message, g_app_system_font_handles[7], 160, 55);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 0;

                retry_buffer = local.retry_text;
                quit_buffer = local.quit_text;
                sprintf(retry_buffer, ft_text(FT_TEXT_PAUSE_RETRY, g_settings_race.language));
                i = ft_render_measure_lft_text_width(retry_buffer, g_app_system_font_handles[1]);
                ft_gfx_append_region_node(50, 0, i, 80, 0);
                sprintf(quit_buffer, ft_text(FT_TEXT_PAUSE_QUIT, g_settings_race.language));
                i = ft_render_measure_lft_text_width(quit_buffer, g_app_system_font_handles[1]);
                ft_gfx_append_region_node(50, 1, i, 80, 0);
                ft_gfx_render_region_node_chain_to_buffer(g_race_large_work_buffer, 320);
                ft_gfx_reset_region_node_chain();

                ft_render_lft_text(retry_buffer,
                    g_race_retry_or_quit_choice == 0 ? g_app_system_font_handles[1] : g_app_system_font_handles[0],
                    64, 92);
                ft_render_lft_text(quit_buffer,
                    g_race_retry_or_quit_choice == 1 ? g_app_system_font_handles[1] : g_app_system_font_handles[0],
                    64, 111);

                /* Participant choice markers follow the retry-label width. */
                i = ft_render_measure_lft_text_width(retry_buffer, g_app_system_font_handles[1]);
                car_index = 0;
                while (car_index < g_race_championship_retries_left) {
                    local.position_x = (i + 90 + car_index * 25) << 8;
                    local.position_y = 22528;
                    ft_render_draw_software_resource(
                        g_race_resource_handles[130], &local.position_x, 0);
                    ++car_index;
                }

                ft_render_configure_software_render_target(
                    g_frame_buffer, (*(int32_t *)(unsigned char *)&g_frame_width), (*(int32_t *)(unsigned char *)&g_frame_width), (*(int32_t *)(unsigned char *)&g_frame_height), 8);
                g_render_active_color_lookup_table = g_race_color_blend_table;
                ft_gfx_composite_indexed_rect_with_lookup(
                    g_race_large_work_buffer, 0, 30, 319, 140,
                    g_frame_buffer,
                    (*(int32_t *)(unsigned char *)&g_frame_width) / 2 - 160,
                    (*(int32_t *)(unsigned char *)&g_frame_height) / 2 - 70,
                    g_race_color_blend_table, 320, (*(int32_t *)(unsigned char *)&g_frame_width));
            }
        } else if (top_three == 1) {
            /* Top-three qualification / championship celebration. */
            local.position_x = ((*(int32_t *)(unsigned char *)&g_frame_width) / 2 - 108) << 8;
            local.position_y = (int32_t)((double)(*(int32_t *)(unsigned char *)&g_frame_height) * 102.4);
            g_race_sprite_transform.scale_00 = (float)(
                ((FtSimCar *)g_car_state_base)[0].finish_banner_frames * 0.04);
            g_race_sprite_transform.angle_04 = 0.0f;

            if (g_race_render_configuration_index_table[24] == 0) {
                ft_audio_play_cd_audio_track(8);
                g_race_render_configuration_index_table[24] = 1;
            }

            if (g_race_result_order[0] == 0 ||
                (g_race_result_order[0] == 1 && g_race_is_two_players == 1)) {
                if (((FtSimCar *)g_car_state_base)[0].finish_banner_frames < 25) {
                    ft_render_draw_software_resource(
                        g_race_resource_handles[g_sim_opponent_configuration_index * 3 + 118],
                        &local.position_x, &g_race_sprite_transform);
                } else {
                    ft_render_draw_software_resource(
                        g_race_resource_handles[g_sim_opponent_configuration_index * 3 + 118],
                        &local.position_x, 0);
                }
            } else if (g_race_result_order[1] == 0 ||
                (g_race_result_order[1] == 1 && g_race_is_two_players == 1)) {
                if (((FtSimCar *)g_car_state_base)[0].finish_banner_frames < 25) {
                    ft_render_draw_software_resource(
                        g_race_resource_handles[g_sim_opponent_configuration_index * 3 + 119],
                        &local.position_x, &g_race_sprite_transform);
                } else {
                    ft_render_draw_software_resource(
                        g_race_resource_handles[g_sim_opponent_configuration_index * 3 + 119],
                        &local.position_x, 0);
                }
            } else if (g_race_result_order[2] == 0 ||
                (g_race_result_order[2] == 1 && g_race_is_two_players == 1)) {
                if (((FtSimCar *)g_car_state_base)[0].finish_banner_frames < 25) {
                    ft_render_draw_software_resource(
                        g_race_resource_handles[g_sim_opponent_configuration_index * 3 + 120],
                        &local.position_x, &g_race_sprite_transform);
                } else {
                    ft_render_draw_software_resource(
                        g_race_resource_handles[g_sim_opponent_configuration_index * 3 + 120],
                        &local.position_x, 0);
                }
            }

            sprintf(local.message, ft_text(FT_TEXT_CHAMPIONSHIP_CONGRATULATIONS, g_settings_race.language));
            ft_render_lft_text(local.message, g_app_system_font_handles[7],
                (*(int32_t *)(unsigned char *)&g_frame_width) / 2 - 68,
                (int32_t)((double)(*(int32_t *)(unsigned char *)&g_frame_height) * 0.4 - 45.0));

            sprintf(local.message, ft_text(FT_TEXT_CHAMPIONSHIP_COMPLETED_THE, g_settings_race.language));
            ft_render_lft_text(local.message, g_app_system_font_handles[7],
                (*(int32_t *)(unsigned char *)&g_frame_width) / 2 - 68,
                (int32_t)((double)(*(int32_t *)(unsigned char *)&g_frame_height) * 0.4 - 22.0));

            sprintf(local.message,
                ft_text(FT_TEXT_CHAMPIONSHIP_CHAMPIONSHIP_NAME, g_settings_race.language),
                ft_text(FT_TEXT_DIFFICULTY_NOVICE + g_sim_opponent_configuration_index, g_settings_race.language));
            ft_render_lft_text(local.message, g_app_system_font_handles[7],
                (*(int32_t *)(unsigned char *)&g_frame_width) / 2 - 68,
                (int32_t)((double)(*(int32_t *)(unsigned char *)&g_frame_height) * 0.4 - 5.0));

            i = g_race_points_by_place[((FtSimCar *)g_car_state_base)->finish_position - 1] +
                g_race_track_scores[0];
            if (g_race_result_order[0] == 0)
                sprintf(local.message, ft_text(FT_TEXT_CHAMPIONSHIP_FIRST_PLACE, g_settings_race.language), i);
            else if (g_race_result_order[1] == 0)
                sprintf(local.message, ft_text(FT_TEXT_CHAMPIONSHIP_SECOND_PLACE, g_settings_race.language), i);
            else if (g_race_result_order[2] == 0)
                sprintf(local.message, ft_text(FT_TEXT_CHAMPIONSHIP_THIRD_PLACE, g_settings_race.language), i);
            ft_render_lft_text(local.message, g_app_system_font_handles[7],
                (*(int32_t *)(unsigned char *)&g_frame_width) / 2 - 68,
                (int32_t)((double)(*(int32_t *)(unsigned char *)&g_frame_height) * 0.4 + 15.0));

            sprintf(local.message, ft_text(FT_TEXT_CHAMPIONSHIP_SCORE, g_settings_race.language), i);
            ft_render_lft_text(local.message, g_app_system_font_handles[7],
                (*(int32_t *)(unsigned char *)&g_frame_width) / 2 - 68,
                (int32_t)((double)(*(int32_t *)(unsigned char *)&g_frame_height) * 0.4 + 35.0));

            if (g_race_is_two_players == 0) {
                if (g_race_result_order[0] != 0 &&
                    !(g_race_result_order[0] == 1 && g_race_is_two_players == 1)) {
                    FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 1;
                    sprintf(local.message, ft_text(FT_TEXT_GOLD_STATUE_LINE1, g_settings_race.language));
                    ft_render_lft_text(local.message, g_app_system_font_handles[7],
                        (*(int32_t *)(unsigned char *)&g_frame_width) / 2,
                        (int32_t)((double)(*(int32_t *)(unsigned char *)&g_frame_height) * 0.4 + 65.0));
                    sprintf(local.message, ft_text(FT_TEXT_GOLD_STATUE_LINE2, g_settings_race.language));
                    ft_render_lft_text(local.message, g_app_system_font_handles[7],
                        (*(int32_t *)(unsigned char *)&g_frame_width) / 2,
                        (int32_t)((double)(*(int32_t *)(unsigned char *)&g_frame_height) * 0.4 + 80.0));
                    FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 0;
                } else if (g_sim_opponent_configuration_index < 3) {
                    FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 1;
                    sprintf(local.message,
                        ft_text(FT_TEXT_TRY_LEAGUE, g_settings_race.language),
                        ft_text(FT_TEXT_DIFFICULTY_NOVICE + 1 + g_sim_opponent_configuration_index, g_settings_race.language));
                    ft_render_lft_text(local.message, g_app_system_font_handles[7],
                        (*(int32_t *)(unsigned char *)&g_frame_width) / 2,
                        (int32_t)((double)(*(int32_t *)(unsigned char *)&g_frame_height) * 0.4 + 75.0));
                    FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 0;
                }
            }

            if (g_graphics_mode_selection == 0) {
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 1;
                ft_render_lft_text(ft_text(FT_TEXT_PRESS_RETURN_TO_CONTINUE, g_settings_race.language), g_app_system_font_handles[6],
                    (*(int32_t *)(unsigned char *)&g_frame_width) / 2, (*(int32_t *)(unsigned char *)&g_frame_height) - 10);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 0;
            } else {
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 1;
                ft_render_lft_text(ft_text(FT_TEXT_PRESS_RETURN_TO_CONTINUE, g_settings_race.language), g_app_system_font_handles[7],
                    (*(int32_t *)(unsigned char *)&g_frame_width) / 2, (*(int32_t *)(unsigned char *)&g_frame_height) - 20);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 0;
            }

            /* Six particules de la fête : leur état avance ici, mais cette boucle ne les dessine pas. */
            i = 0;
            while (i < 6) {
                if (12 < ((int32_t *)g_race_hud_slot_timers)[i] &&
                    ((FtSimCar *)g_car_state_base)[0].finish_banner_frames < 20) {
                    local.car_map[0] =
                        (FT_SIM_PARTICIPANT(0)->viewport_right -
                         FT_SIM_PARTICIPANT(0)->viewport_left) / 2 +
                        FT_SIM_PARTICIPANT(0)->viewport_left;
                    g_race_hud_slot_x[i] = (int32_t)(
                        (ft_math_draw_random_unit() * 90.0 - 45.0) *
                        g_race_sprite_transform.scale_00 + (double)local.car_map[0]);

                    local.car_map[0] =
                        (FT_SIM_PARTICIPANT(0)->viewport_bottom -
                         FT_SIM_PARTICIPANT(0)->viewport_top) / 2;
                    g_race_hud_slot_y[i] = (int32_t)(
                        (ft_math_draw_random_unit() * 90.0 - 45.0) *
                        g_race_sprite_transform.scale_00 + (double)local.car_map[0]);

                    if (((int32_t *)g_race_hud_slot_timers)[i] >= 100)
                        ((int32_t *)g_race_hud_slot_timers)[i] =
                            (int32_t)(ft_math_draw_random_unit() * 12.0);
                    else
                        ((int32_t *)g_race_hud_slot_timers)[i] = 0;
                }

                if (13 > ((int32_t *)g_race_hud_slot_timers)[i]) {
                    g_race_sprite_transform.angle_04 = 0.0f;
                    local.position_x = g_race_hud_slot_x[i] << 8;
                    g_race_sprite_transform.scale_00 = 0.5f;
                    local.position_y = g_race_hud_slot_y[i] << 8;
                }
                i++;
            }
        }
    }

    if (g_race_results_screen_step == 8) {
        /* Autre présentation du SCORE TOTAL, pour deux joueurs. */
        for (i = 0; i < 153600; ++i)
            ((unsigned char *)g_race_large_work_buffer)[i] = 0;
        forget_cleared_menu_sprites(g_race_large_work_buffer, 320, 153600 / 320);

        ft_render_configure_software_render_target(g_race_large_work_buffer, 320, 320, 480, 8);
        g_render_active_color_lookup_table = g_race_color_lookup_table;

        i = ft_render_measure_lft_text_width(ft_text(FT_TEXT_TOTAL_SCORE, g_settings_race.language), g_app_system_font_handles[1]);
        ft_gfx_append_region_node(147 - i / 2, 0, i, 1, 0);
        ft_gfx_render_region_node_chain_to_buffer(g_race_large_work_buffer, 320);
        ft_gfx_reset_region_node_chain();
        FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
        ft_render_lft_text(ft_text(FT_TEXT_TOTAL_SCORE, g_settings_race.language), g_app_system_font_handles[1], 160, 13);
        FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;

        /* Build a score array and a parallel car-order array. */
        car_index = 0;
        while (car_index < g_sim_active_car_count) {
            int32_t rank;
            rank = ((FtSimCar *)g_car_state_base)[car_index].finish_position;
            g_race_result_order[car_index] = car_index;
            g_race_result_scores[car_index] =
                g_race_points_by_place[rank - 1] + g_race_track_scores[car_index];
            ++car_index;
        }

        /* Tri à bulles décroissant et stable des deux tableaux parallèles. */
        i = g_sim_active_car_count;
        while (i >= 0) {
            car_index = g_sim_active_car_count;
            if (car_index > 1) {
                int32_t byte_offset;
                byte_offset = 4;
                --car_index;
                do {
                    if (*(int32_t *)((unsigned char *)g_race_result_scores + byte_offset - 4) <
                        *(int32_t *)((unsigned char *)g_race_result_scores + byte_offset)) {
                        int32_t score_tmp;
                        int32_t order_tmp;
                        order_tmp = *(int32_t *)((unsigned char *)g_race_result_order + byte_offset);
                        score_tmp = *(int32_t *)((unsigned char *)g_race_result_scores + byte_offset - 4);
                        *(int32_t *)((unsigned char *)g_race_result_scores + byte_offset - 4) =
                            *(int32_t *)((unsigned char *)g_race_result_scores + byte_offset);
                        *(int32_t *)((unsigned char *)g_race_result_scores + byte_offset) = score_tmp;
                        *(int32_t *)((unsigned char *)g_race_result_order + byte_offset) =
                            *(int32_t *)((unsigned char *)g_race_result_order + byte_offset - 4);
                        *(int32_t *)((unsigned char *)g_race_result_order + byte_offset - 4) = order_tmp;
                    }
                    byte_offset += 4;
                    --car_index;
                } while (car_index != 0);
            }
            --i;
        }

        /* Repères tirés de la hauteur de l'image. */
        local.center_y = (*(int32_t *)(unsigned char *)&g_frame_height) / 2;
        *(int32_t *)&local.swap_name[4] = (*(int32_t *)(unsigned char *)&g_frame_height) / 8;

        /* La voiture (0 ou 1) au plus haut score s'affiche en premier. */
        {
            int32_t rank0;
            int32_t rank1;
            rank0 = ((FtSimCar *)g_car_state_base)[0].finish_position;
            rank1 = ((FtSimCar *)g_car_state_base)[1].finish_position;
            if (g_race_points_by_place[rank0 - 1] + g_race_track_scores[0] >=
                g_race_points_by_place[rank1 - 1] + g_race_track_scores[1]) {
                car_index = 0;
                other_car = 1;
            } else {
                car_index = 1;
                other_car = 0;
            }
        }

        /* L'original a deux copies de ce chemin de présentation. */
        {
            int32_t display_car;
            int32_t participant_offset;
            int32_t text_width;
            int y_anchor;

            display_car = car_index;
            if (g_race_result_order[0] == display_car) order_pos = 0;
            else if (g_race_result_order[1] == display_car) order_pos = 1;
            else if (g_race_result_order[2] == display_car) order_pos = 2;
            else if (g_race_result_order[3] == display_car) order_pos = 3;
            else if (g_race_result_order[4] == display_car) order_pos = 4;
            else if (g_race_result_order[5] == display_car) order_pos = 5;

            y_anchor = local.center_y - *(int32_t *)&local.swap_name[4];
            local.position_x = 10240;
            local.position_y = (y_anchor - 13) << 8;
            g_race_sprite_transform.scale_00 = (g_graphics_mode_selection == 0) ? 0.5f : 1.0f;
            g_race_sprite_transform.angle_04 = 0.0f;
            if (3 > order_pos) {
                ft_render_draw_software_resource(
                    g_race_resource_handles[g_sim_opponent_configuration_index * 3 + order_pos + 118],
                    &local.position_x, &g_race_sprite_transform);
            }
            /* Le repère de voiture se place à droite de celui de la place, deux pixels plus haut. */
            local.position_x = 17920;
            local.position_y = (y_anchor - 15) << 8;
            ft_render_draw_software_resource(
                g_race_resource_handles[order_pos + 69], &local.position_x, 0);

            ft_gfx_append_region_node(100, 0, 45, y_anchor - 23, 0);
            ft_gfx_render_region_node_chain_to_buffer(g_race_large_work_buffer, 320);
            ft_gfx_reset_region_node_chain();

            participant_offset = display_car * 76;
            sprintf(local.message, "%s",
                (char *)g_race_participant_base + participant_offset + 60);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
            ft_render_lft_text(local.message, g_app_system_font_handles[1], 135, y_anchor - 11);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;

            sprintf(local.message, ft_text(FT_TEXT_POINTS_FORMAT, FT_LANGUAGE_ENGLISH),
                g_race_points_by_place[((FtSimCar *)g_car_state_base)[display_car].finish_position - 1] + g_race_track_scores[display_car]);
            text_width = ft_render_measure_lft_text_width(local.message, g_app_system_font_handles[1]);
            ft_gfx_append_region_node(175, 0, text_width, y_anchor - 23, 0);
            ft_gfx_render_region_node_chain_to_buffer(g_race_large_work_buffer, 320);
            ft_gfx_reset_region_node_chain();
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
            ft_render_lft_text(local.message, g_app_system_font_handles[1],
                188 + text_width / 2, y_anchor - 11);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;
        }

        {
            int display_car;
            int32_t participant_offset;
            int32_t text_width;

            display_car = other_car;
            if (g_race_result_order[0] == display_car) order_pos = 0;
            else if (g_race_result_order[1] == display_car) order_pos = 1;
            else if (g_race_result_order[2] == display_car) order_pos = 2;
            else if (g_race_result_order[3] == display_car) order_pos = 3;
            else if (g_race_result_order[4] == display_car) order_pos = 4;
            else if (g_race_result_order[5] == display_car) order_pos = 5;

            local.position_x = 10240;
            local.position_y = (local.center_y + *(int32_t *)&local.swap_name[4] + 25) << 8;
            g_race_sprite_transform.scale_00 = (g_graphics_mode_selection == 0) ? 0.5f : 1.0f;
            g_race_sprite_transform.angle_04 = 0.0f;
            if (order_pos < 3) {
                ft_render_draw_software_resource(
                    g_race_resource_handles[g_sim_opponent_configuration_index * 3 + order_pos + 118],
                    &local.position_x, &g_race_sprite_transform);
            }
            local.position_x = 17920;
            local.position_y = (local.center_y + *(int32_t *)&local.swap_name[4] + 15) << 8;
            ft_render_draw_software_resource(
                g_race_resource_handles[order_pos + 69], &local.position_x, 0);

            ft_gfx_append_region_node(100, 0, 45, local.center_y + *(int32_t *)&local.swap_name[4] + 7, 0);
            ft_gfx_render_region_node_chain_to_buffer(g_race_large_work_buffer, 320);
            ft_gfx_reset_region_node_chain();

            participant_offset = 76 * display_car;
            sprintf(local.message, "%s",
                (char *)g_race_participant_base + participant_offset + 60);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
            ft_render_lft_text(local.message, g_app_system_font_handles[1], 135, local.center_y + *(int32_t *)&local.swap_name[4] + 19);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;

            sprintf(local.message, ft_text(FT_TEXT_POINTS_FORMAT, FT_LANGUAGE_ENGLISH),
                g_race_track_scores[display_car] + g_race_points_by_place[((FtSimCar *)g_car_state_base)[display_car].finish_position - 1]);
            text_width = ft_render_measure_lft_text_width(local.message, g_app_system_font_handles[1]);
            ft_gfx_append_region_node(175, 0, text_width, local.center_y + *(int32_t *)&local.swap_name[4] + 7, 0);
            ft_gfx_render_region_node_chain_to_buffer(g_race_large_work_buffer, 320);
            ft_gfx_reset_region_node_chain();
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
            ft_render_lft_text(local.message, g_app_system_font_handles[1],
                188 + text_width / 2, local.center_y + *(int32_t *)&local.swap_name[4] + 19);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;
        }

        ft_render_configure_software_render_target(g_frame_buffer, (*(int32_t *)(unsigned char *)&g_frame_width),
            (*(int32_t *)(unsigned char *)&g_frame_width), (*(int32_t *)(unsigned char *)&g_frame_height), 8);
        g_render_active_color_lookup_table = g_race_color_blend_table;
        ft_gfx_composite_indexed_rect_with_lookup(
            g_race_large_work_buffer, 0, 0, 320, (*(int32_t *)(unsigned char *)&g_frame_height),
            g_frame_buffer, (*(int32_t *)(unsigned char *)&g_frame_width) / 2 - 160, 0,
            g_race_color_blend_table, 320, (*(int32_t *)(unsigned char *)&g_frame_width));

        if (g_graphics_mode_selection == 0) {
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 1;
            ft_render_lft_text(ft_text(FT_TEXT_PRESS_RETURN_TO_CONTINUE, g_settings_race.language), g_app_system_font_handles[6],
                160, (*(int32_t *)(unsigned char *)&g_frame_height) - 10);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 0;
        } else {
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 1;
            ft_render_lft_text(ft_text(FT_TEXT_PRESS_RETURN_TO_CONTINUE, g_settings_race.language), g_app_system_font_handles[7],
                (*(int32_t *)(unsigned char *)&g_frame_width) / 2, (*(int32_t *)(unsigned char *)&g_frame_height) - 16);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 0;
        }
    }


    /* Fin commune : composition des cartes de résultat des états 1, 3 et 5. */
    local.car_map[1] = g_sim_active_car_count;
    if (g_race_is_ghost_car_enabled == 1) {
        local.car_map[0] = g_race_ghost_time_cs / 100;
        if ((double)local.car_map[0] <= g_race_elapsed_seconds)
            ++local.car_map[1];
    }

    car_index = 0;
    if (local.car_map[1] > 0) {
        frame_pad = 87;  /* source bottom, original EDI */
        tail_y -= 26;            /* destination Y, original ESI */
        do {
            /* Locate the car whose race-order field is row+1. */
            local.car_map[0] = 0;
            while (local.car_map[0] < g_sim_active_car_count) {
                if (((FtSimCar *)g_car_state_base)[local.car_map[0]].finish_position - car_index == 1)
                    break;
                ++local.car_map[0];
            }

            if (g_race_is_ghost_car_enabled == 1 &&
                local.car_map[0] == g_sim_active_car_count)
                local.car_map[0] = 0;

            if (local.car_map[0] < g_sim_active_car_count &&
                g_race_results_screen_step > 0 && g_race_results_screen_step < 6 &&
                g_race_is_score_table_visible == 1) {
                if (g_race_game_mode != 3) {
                    if (g_race_result_reveal_row == car_index) {
                        ft_gfx_composite_indexed_rect_with_lookup(
                            g_race_large_work_buffer,
                            0,
                            frame_pad - 54,
                            g_race_result_reveal_width,
                            frame_pad,
                            g_frame_buffer,
                            (*(int32_t *)(unsigned char *)&g_frame_width) / 2 - 160,
                            tail_y,
                            g_race_color_blend_table,
                            320,
                            (*(int32_t *)(unsigned char *)&g_frame_width));
                    } else if (g_race_result_reveal_row > car_index) {
                        if (g_race_results_screen_step == 1) {
                            if ((car_index & 1) == 0) {
                                ft_gfx_composite_indexed_rect_with_lookup(
                                    g_race_large_work_buffer, 0,
                                    frame_pad - 54, 50,
                                    frame_pad, g_frame_buffer,
                                    (*(int32_t *)(unsigned char *)&g_frame_width) / 2 - 160, tail_y,
                                    g_race_color_blend_table, 320, (*(int32_t *)(unsigned char *)&g_frame_width));
                            } else {
                                ft_gfx_composite_indexed_rect_with_lookup(
                                    g_race_large_work_buffer, 270,
                                    frame_pad - 54, 320,
                                    frame_pad, g_frame_buffer,
                                    (*(int32_t *)(unsigned char *)&g_frame_width) / 2 + 110, tail_y,
                                    g_race_color_blend_table, 320, (*(int32_t *)(unsigned char *)&g_frame_width));
                            }
                            ft_gfx_composite_indexed_rect_with_lookup(
                                g_race_large_work_buffer, 50,
                                frame_pad - 39, 270,
                                frame_pad - 15, g_frame_buffer,
                                (*(int32_t *)(unsigned char *)&g_frame_width) / 2 - 110, tail_y + 15,
                                g_race_color_blend_table, 320, (*(int32_t *)(unsigned char *)&g_frame_width));
                        } else if (3 == g_race_results_screen_step ||
                                   g_race_results_screen_step == 5) {
                            if ((car_index & 1) == 0) {
                                ft_gfx_composite_indexed_rect_with_lookup(
                                    g_race_large_work_buffer, 30,
                                    frame_pad - 54, 80,
                                    frame_pad, g_frame_buffer,
                                    (*(int32_t *)(unsigned char *)&g_frame_width) / 2 - 130, tail_y,
                                    g_race_color_blend_table, 320, (*(int32_t *)(unsigned char *)&g_frame_width));
                            } else {
                                ft_gfx_composite_indexed_rect_with_lookup(
                                    g_race_large_work_buffer, 237,
                                    frame_pad - 54, 290,
                                    frame_pad, g_frame_buffer,
                                    (*(int32_t *)(unsigned char *)&g_frame_width) / 2 + 77, tail_y,
                                    g_race_color_blend_table, 320, (*(int32_t *)(unsigned char *)&g_frame_width));
                            }
                            ft_gfx_composite_indexed_rect_with_lookup(
                                g_race_large_work_buffer, 80,
                                frame_pad - 39, 237,
                                frame_pad - 15, g_frame_buffer,
                                (*(int32_t *)(unsigned char *)&g_frame_width) / 2 - 80, tail_y + 15,
                                g_race_color_blend_table, 320, (*(int32_t *)(unsigned char *)&g_frame_width));
                        }
                    }
                } else {
                    if (g_race_result_reveal_row == car_index) {
                        ft_gfx_composite_indexed_rect_with_lookup(
                            g_race_large_work_buffer, 0,
                            frame_pad - 54,
                            g_race_result_reveal_width,
                            frame_pad, g_frame_buffer,
                            (*(int32_t *)(unsigned char *)&g_frame_width) / 2 - 160, tail_y,
                            g_race_color_blend_table, 320, (*(int32_t *)(unsigned char *)&g_frame_width));
                    } else if (g_race_result_reveal_row < car_index) {
                        if ((car_index & 1) == 0) {
                            ft_gfx_composite_indexed_rect_with_lookup(
                                g_race_large_work_buffer, 55,
                                frame_pad - 54, 115,
                                frame_pad, g_frame_buffer,
                                (*(int32_t *)(unsigned char *)&g_frame_width) / 2 - 105, tail_y,
                                g_race_color_blend_table, 320, (*(int32_t *)(unsigned char *)&g_frame_width));
                        } else {
                            ft_gfx_composite_indexed_rect_with_lookup(
                                g_race_large_work_buffer, 205,
                                frame_pad - 54, 265,
                                frame_pad, g_frame_buffer,
                                (*(int32_t *)(unsigned char *)&g_frame_width) / 2 + 45, tail_y,
                                g_race_color_blend_table, 320, (*(int32_t *)(unsigned char *)&g_frame_width));
                        }
                        ft_gfx_composite_indexed_rect_with_lookup(
                            g_race_large_work_buffer, 105,
                            frame_pad - 39, 215,
                            frame_pad - 15, g_frame_buffer,
                            (*(int32_t *)(unsigned char *)&g_frame_width) / 2 - 55, tail_y + 15,
                            g_race_color_blend_table, 320, (*(int32_t *)(unsigned char *)&g_frame_width));
                    }
                }
            }

            frame_pad += 60;
            tail_y += local.scores[0];
            ++car_index;
        } while (car_index < local.car_map[1]);
    }

    if (g_race_network_mode != 2)
        ft_app_render_race_results_screen();

    /* Restore the renderer/world context consumed by the next frame. */
    g_software_render_parameters.command_list = g_world_record_pool_base;
    g_software_render_parameters.level_shadow_data = g_level_shadow_data;
    g_software_render_parameters.workspace_a = g_frame_buffer;
    g_software_render_parameters.workspace_b = g_frame_buffer;
    g_software_render_parameters.viewport_left = 0;
    g_software_render_parameters.viewport_right = (*(int32_t *)(unsigned char *)&g_frame_width) - 1;
    g_software_render_parameters.viewport_top = 0;
    g_software_render_parameters.viewport_bottom = (*(int32_t *)(unsigned char *)&g_frame_height) - 1;

}

/* Origine : 0x0043C4D0 RenderRaceResultsScreen. */
/** Dessine les libellés des résultats et les images des participants dans
 *  la zone de travail, puis rétablit la cible de l'image. */
void __cdecl ft_app_render_race_results_screen(void)
{
    I32 order[8];
    I32 position[3];
    I32 j, i;
    /* Build the original local rank-to-car map (not consumed later here). */
    for (i = 0; g_race_result_row_count > i; ++i) {
        for (j = 0; j < g_sim_active_car_count; ++j) {
            if (((FtSimCar *)(uintptr_t)g_car_state_base)[j].finish_position - i == 1) break;
        }
        if (j < g_sim_active_car_count) order[i] = j;
    }
    /* La valeur mesurée n'est pas gardée (comme l'original). */
    ft_render_measure_lft_text_width(ft_text(FT_TEXT_TRACK_RESULTS, g_settings_race.language), g_app_system_font_handles[1]);
    ft_render_configure_software_render_target(g_race_large_work_buffer, 320, 320, 480, 8);
    g_render_active_color_lookup_table = g_race_color_lookup_table;
    if (g_race_network_mode == 4) {
        g_render_lft_font_slots[g_app_system_font_handles[6]].horizontal_alignment = 1;
        ft_render_lft_text(ft_text(FT_TEXT_WAITING_FOR_HOST, g_settings_race.language), g_app_system_font_handles[6], 160, 412);
        g_render_lft_font_slots[g_app_system_font_handles[6]].horizontal_alignment = 0;
        ft_render_configure_software_render_target(g_race_large_work_buffer, 640, 640, 240, 8);
        g_render_lft_font_slots[g_app_system_font_handles[7]].horizontal_alignment = 1;
        ft_render_lft_text(ft_text(FT_TEXT_WAITING_FOR_HOST, g_settings_race.language), g_app_system_font_handles[7], 320, 211);
        g_render_lft_font_slots[g_app_system_font_handles[7]].horizontal_alignment = 0;
        ft_render_configure_software_render_target(g_race_large_work_buffer, 320, 320, 480, 8);
    } else {
        if (g_race_game_mode != 0) {
            g_render_lft_font_slots[g_app_system_font_handles[6]].horizontal_alignment = 1;
            ft_render_lft_text(ft_text(FT_TEXT_PLAY_TRACK_AGAIN, g_settings_race.language), g_app_system_font_handles[6], 160, 412);
            g_render_lft_font_slots[g_app_system_font_handles[6]].horizontal_alignment = 0;
            ft_render_configure_software_render_target(g_race_large_work_buffer, 640, 640, 240, 8);
            g_render_lft_font_slots[g_app_system_font_handles[7]].horizontal_alignment = 1;
            ft_render_lft_text(ft_text(FT_TEXT_PLAY_TRACK_AGAIN, g_settings_race.language), g_app_system_font_handles[7], 320, 211);
            g_render_lft_font_slots[g_app_system_font_handles[7]].horizontal_alignment = 0;
            ft_render_configure_software_render_target(g_race_large_work_buffer, 320, 320, 480, 8);
            g_race_is_prompt_active = 1;

        } else {
            I32 one, zero;
            ft_render_measure_lft_text_width(ft_text(FT_TEXT_PRESS_RETURN_TO_CONTINUE, g_settings_race.language), g_app_system_font_handles[6]);
            one = 1;
            g_render_lft_font_slots[g_app_system_font_handles[6]].horizontal_alignment = one;
            ft_render_lft_text(ft_text(FT_TEXT_PRESS_RETURN_TO_CONTINUE, g_settings_race.language), g_app_system_font_handles[6], 160, 412);
            zero = 0;
            g_render_lft_font_slots[g_app_system_font_handles[6]].horizontal_alignment = zero;
            ft_render_configure_software_render_target(g_race_large_work_buffer, 640, 640, 240, 8);
            g_render_lft_font_slots[g_app_system_font_handles[7]].horizontal_alignment = one;
            ft_render_lft_text(ft_text(FT_TEXT_PRESS_RETURN_TO_CONTINUE, g_settings_race.language), g_app_system_font_handles[7], 320, 211);
            g_render_lft_font_slots[g_app_system_font_handles[7]].horizontal_alignment = zero;
            ft_render_configure_software_render_target(g_race_large_work_buffer, 320, 320, 480, 8);
        }
    }

    /* Dessine la liste d'images et compose chaque région aussitôt. */
    for (i = 0; i < g_sim_active_car_count; ++i) {
        if (g_race_game_mode != 3) {
            position[0] = 13312;
            position[1] = (48 + i*60)*256;
            ft_render_draw_software_resource(g_race_resource_handles[i + 69], position, 0);
            ft_gfx_append_region_node(79, 0, 40, 40+i*60, 0);
            ft_gfx_render_region_node_chain_to_buffer(g_race_large_work_buffer, 320);
            ft_gfx_reset_region_node_chain();
            ft_gfx_append_region_node(146, 0, 95, 40+i*60, 0);
            ft_gfx_render_region_node_chain_to_buffer(g_race_large_work_buffer, 320);
            ft_gfx_reset_region_node_chain();
            if (g_race_is_ghost_car_enabled == 1) {
                position[0] = 13312;
                position[1] = (108+i*60)*256;
                ft_render_draw_software_resource(g_race_resource_handles[i + 70], position, 0);
                ft_gfx_append_region_node(79, 0, 40, 100+i*60, 0);
                ft_gfx_render_region_node_chain_to_buffer(g_race_large_work_buffer, 320);
                ft_gfx_reset_region_node_chain();
                ft_gfx_append_region_node(146, 0, 95, 100+i*60, 0);
                ft_gfx_render_region_node_chain_to_buffer(g_race_large_work_buffer, 320);
                ft_gfx_reset_region_node_chain();
            }
        } else {
            position[0] = 28672;
            position[1] = (48+i*60)*256;
            ft_render_draw_software_resource(g_race_resource_handles[i + 69], position, 0);
            ft_gfx_append_region_node(139, 0, 40, 40+i*60, 0);
            ft_gfx_render_region_node_chain_to_buffer(g_race_large_work_buffer, 320);
            ft_gfx_reset_region_node_chain();
        }
    }
    ft_render_configure_software_render_target(g_frame_buffer, g_frame_width, g_frame_width, g_frame_height, 8);
    g_render_active_color_lookup_table = g_race_color_blend_table;
}
