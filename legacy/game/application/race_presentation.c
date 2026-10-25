/* Race frame presentation, overlays and results (0x00436990-0x0043CA13).
 * Original file of ft_app_render_race_frame, ft_app_apply_framebuffer_warp_blend and
 * ft_app_update_race_results_presentation: no constant value repeats between their pools
 * (0x0047A578-0x0047A6BF); the file ends before car_simulation_runtime
 * (0x0043CA20). The declarations of all the former race presentation files
 * stay in race_presentation.h.
 */
#include "application/race_presentation.h"
#include "settings/game_settings.h"
#include "renderer/software_render_parameters.h"
extern long g_graphics_mode_selection;
#include <math.h>
#include <string.h>
#include <stdlib.h>

/* render race frame. */
/* Race frame; MSVC4.2 /O2, original0x00436990. */


#define FT_FRAME_LONG(p,o) (*(long *)(void *)((unsigned char *)(p)+(o)))
#define FT_FRAME_DOUBLE(p,o) (*(double *)(void *)((unsigned char *)(p)+(o)))
#define FT_FRAME_FLOAT(p,o) (*(float *)(void *)((unsigned char *)(p)+(o)))
#define FT_FRAME_PTR(a) ((unsigned char *)(uintptr_t)(a))
#define FT_FRAME_CARS FT_FRAME_PTR(g_car_state_base)
#define FT_FRAME_CAR(i) (FT_FRAME_CARS+(i)*18508)
#define FT_FRAME_AUX(i) (FT_FRAME_PTR(g_car_auxiliary_state_base)+(i)*200)
#define FT_FRAME_PART(i) (((FtRaceFrameParticipantPartial *)(uintptr_t)g_race_participant_base)+(i))
#define FT_FRAME_RENDERER FT_FRAME_PTR(g_world_renderer_state)
#define FT_FRAME_PIXEL_BUFFER FT_FRAME_PTR(g_frame_buffer)
#define FT_FRAME_WIDTH ((long)g_frame_width)
#define FT_FRAME_HEIGHT ((long)g_frame_height)
#define FT_FRAME_SINGLE FT_FRAME_LONG(g_track_region_name,24)
#define FT_FRAME_COUNTDOWN FT_FRAME_LONG(g_track_region_name,12)
#define FT_FRAME_PULSE FT_FRAME_FLOAT(g_FtObservedAbsoluteData_00525E18,20)
#define FT_FRAME_CHEAT_PULSE FT_FRAME_LONG(g_keyboard_cheat_toggle_flags,12)
#define FT_FRAME_CHEAT_OVERHEAD FT_FRAME_LONG(g_keyboard_cheat_toggle_flags,20)
#define FT_FRAME_ELIM(i) FT_FRAME_LONG(g_FtObservedAbsoluteData_00527F40,(i)*4)
#define FT_FRAME_VIEWED g_app_observed_car_index
#define FT_FRAME_TRACK g_app_selected_track_index
#define FT_FRAME_VARIANT g_FtRaceModeByOffset55306C
#define FT_FRAME_CYCLE g_car_sound_reference_variant
#define FT_FRAME_TIMER g_dynamic_world_object_distance_gate_value
#define FT_FRAME_CONTROL_TIME g_FtRaceControlTimeValueByOffset552E48
#define FT_FRAME_EDITOR g_dynamic_world_object_distance_gate_flag
#define FT_FRAME_EDITOR_MODE FT_FRAME_LONG(g_FtObservedAbsoluteData_00563C14,0)
#define FT_FRAME_EDITOR_CAR FT_FRAME_LONG(g_FtObservedAbsoluteData_00563C58,4)
#define FT_FRAME_MARKER_DESCRIPTOR FT_FRAME_PTR(FT_FRAME_LONG(g_FtObservedAbsoluteData_00563C58,0))
#define FT_FRAME_EXTRA_OBJECT(i) (FT_FRAME_PTR(FT_FRAME_LONG(g_FtObservedAbsoluteData_00553780,8))+(i)*32)
#define FT_FRAME_FILTER FT_FRAME_LONG(g_FtObservedAbsoluteData_005C53A8,0)
#define FT_FRAME_SELECTION FT_FRAME_LONG(g_FtObservedAbsoluteData_0058A434,0)
/* Camera records: 20-byte entries indexed by track*3 + cycle. */
#define FT_FRAME_CAMERA(i) (g_car_sound_track_references[i])
#define FT_FRAME_FILL_COLOUR ((g_FtObservedAbsoluteData_00497CE8 + 108)[356+FT_FRAME_TRACK*4])


/* race participant region mirror. */
#define FT_MIRROR_RACE_PARTICIPANT_AT(offset) \
    (*(FtRaceParticipantRenderRegion *)(uintptr_t)( \
        g_race_participant_base + (offset)))

#undef HVAL
#undef g_frame_width

/* pause menu overlay. */
/*
 * Dessin du menu pause dans une cible logicielle temporaire, puis composition
 * au centre du framebuffer et restauration de la cible de rendu principale.
 *
 * Original routine range: 0x00438480-0x0043894E
 * Original compilation unit: not established.
 * Compiler profile: MSVC 4.2 /O2 /G5
 */

#define FT_PAUSE_PERCENT_STRING_FORMAT "%s"
#define FT_PAUSE_DECIMAL_INTEGER_FORMAT "%d"
#define FT_PAUSE_CONTINUE_BASE g_app_localized_pause_menu_texts[0][0]
#define FT_PAUSE_RESTART_BASE g_app_localized_pause_menu_texts[0][1]
#define FT_PAUSE_QUIT_BASE g_app_localized_pause_menu_texts[0][2]
#define FT_PAUSE_CD_TRACK_BASE g_app_localized_pause_menu_texts[0][3]
#define FT_PAUSE_DEFAULT_BASE g_app_localized_pause_menu_texts[0][5]
#define FT_PAUSE_RANDOM_BASE g_app_localized_pause_menu_texts[0][6]
#define FT_PAUSE_TWO_DIGIT_PLACEHOLDER "00"
#define FT_PAUSE_COLOR_LOOKUP g_FtColorLookupTableByOffset525E64
#define FT_PAUSE_CD_TRACK_SELECTION g_FtCdTrackSelectionByOffset527F6C
#define FT_PAUSE_MARKER_RESOURCE (*(unsigned long *)(g_FtObservedAbsoluteData_005285E0 + 0x208))
#define FT_PAUSE_SELECTED_CD_TRACK_NUMBER g_FtSelectedCdTrackNumberByOffset552E54
#define FT_PAUSE_RACE_MODE_STATE g_FtRaceModeByOffset552F10
#define FT_PAUSE_RACE_PARTICIPANT_COUNT g_FtRaceParticipantCountByOffset552F28
#define FT_PAUSE_SYSTEM_FONT_HANDLES g_app_system_font_handles
#define FT_PAUSE_PROMPT_FONT g_app_system_font_handles[1]
#define FT_PAUSE_BLUE_LIGHT_FONT g_app_system_font_handles[3]
#define FT_PAUSE_RACE_SETUP_STATE g_FtRaceSetupStateByOffset5530A8
#define FT_PAUSE_PAUSE_MENU_SELECTION g_FtPauseMenuSelectionByOffset563C04
#define FT_PAUSE_RACE_WORK_BUFFER g_FtRaceLargeWorkBufferByOffset563D40
#define FT_PAUSE_RACE_STATE_FLAG_A g_FtRaceStateFlagByOffset563DA8
#define FT_PAUSE_RACE_STATE_FLAG_B g_FtRaceStateFlagByOffset563DB4
#define FT_PAUSE_RENDERER_STATE g_FtRendererStateByOffset568C34
#define FT_PAUSE_CD_TRACK_CHOICE g_settings_race.cd_track
#define FT_PAUSE_LANGUAGE_INDEX g_settings_race.language
#define FT_PAUSE_ACTIVE_COLOR_LOOKUP g_FtActiveColorLookupTableByOffset5C80A8
#define FT_PAUSE_FONT_ALIGNMENT_BASE (*(unsigned long *)((unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0 + 0x4))

#define FT_PAUSE_LOCALIZED(base) ((const char *)(base) + FT_PAUSE_LANGUAGE_INDEX * 210)

/* confirmation prompt overlay. */
#define FT_PROMPT_QUIT_PROMPT_TEXTS g_app_quit_prompt_text_by_language
#define FT_PROMPT_RESTART_PROMPT_TEXTS g_app_restart_prompt_text_by_language
#define FT_PROMPT_COLOR_LOOKUP_TABLE g_FtColorLookupTableByOffset525E64
#define FT_PROMPT_PROMPT_FONT_SLOT g_app_system_font_handles[1]
#define FT_PROMPT_FRAME_WIDTH g_frame_width
#define FT_PROMPT_FRAME_HEIGHT g_frame_height
#define FT_PROMPT_RACE_LARGE_WORK_BUFFER g_FtRaceLargeWorkBufferByOffset563D40
#define FT_PROMPT_FRAME_BUFFER g_frame_buffer
#define FT_PROMPT_RENDERER_STATE g_FtRendererStateByOffset568C34
#define FT_PROMPT_CONFIRMATION_PROMPT_MODE g_ui_confirmation_prompt_mode
#define FT_PROMPT_LANGUAGE_INDEX g_settings_race.language
#define FT_PROMPT_ACTIVE_COLOR_LOOKUP_TABLE \
    g_FtActiveColorLookupTableByOffset5C80A8
#define FT_PROMPT_FONT_ALIGNMENT_BASE \
    ((uint8_t *)&(*(unsigned long *)((unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0 + 0x4)))

#define FT_PROMPT_FONT_HORIZONTAL_ALIGNMENT(slot) \
    (*(int32_t *)(FT_PROMPT_FONT_ALIGNMENT_BASE + (slot) * FT_PROMPT_FONT_SLOT_STRIDE))
#define FT_PROMPT_PROMPT_MODE_READ FT_PROMPT_CONFIRMATION_PROMPT_MODE
#define FT_PROMPT_PROMPT_FONT_SLOT_READ FT_PROMPT_PROMPT_FONT_SLOT
#define FT_PROMPT_LOCALIZED_TEXT(table) \
    ((table) + (uint32_t)FT_PROMPT_LANGUAGE_INDEX * FT_PROMPT_PROMPT_TEXT_STRIDE)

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


#define FT_RESULTS_LOCALIZED30(base) ((base) + g_settings_race.language * 30)
#define FT_RESULTS_LOCALIZED50(base) ((base) + g_settings_race.language * 50)
#define FT_RESULTS_LOCALIZED100(base) ((base) + g_settings_race.language * 100)
#define FT_RESULTS_LOCALIZED210(base) ((base) + g_settings_race.language * 210)
#define FT_RESULTS_LOCALIZED245(base) ((base) + g_settings_race.language * 245)
#define FT_RESULTS_LOCALIZED70(base) ((base) + g_settings_race.language * 70)
#define FT_RESULTS_LOCALIZED40(base) ((base) + g_settings_race.language * 40)
#define FT_RESULTS_LEAGUE_NAME(base, tier) ((base) + g_settings_race.language * 120 + (tier) * 30)
#define FT_RESULTS_FONT_ALIGN(slot) (*(long *)((unsigned char *)&g_FtLftFontSlotLoadedByOffset5C80B0[1] + (slot) * 0x640))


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
                local.car_map[1] = (long)FT_RESULTS_RECORD_WORD_AT((table), car_index, 1); \
                local.car_map[0] = (long)FT_RESULTS_RECORD_WORD_AT((table), car_index, 0); \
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
                    (unsigned long)local.car_map[1]; \
                FT_RESULTS_RECORD_WORD_AT((table), car_index + 1, 0) = \
                    (unsigned long)local.car_map[0]; \
                sprintf(FT_RESULTS_RECORD_NAME_AT((table), car_index + 1), \
                    "%s", local.swap_name); \
            } \
            --car_index; \
        } while (car_index != 0); \
    } \
} while (0)

/* Defined by game_lifecycle_graphics.c (0x00495450). */
extern char g_FtString00495450[184];

/* Defined by game_lifecycle_graphics.c (0x00495508). */
extern char g_FtString00495508[184];

/* Defined by game_lifecycle_graphics.c (0x004955C0). */
extern char g_FtString004955C0[184];

/* Defined by game_lifecycle_graphics.c (0x00495678). */
extern char g_FtString00495678[272];

/* Defined by game_lifecycle_graphics.c (0x00495788). */
extern char g_FtString00495788[184];

/* Defined by game_lifecycle_graphics.c (0x00495840). */
extern char g_app_press_return_to_continue_text[6][50];

/* Defined by game_lifecycle_graphics.c (0x00495F50). */
extern char g_FtString00495F50[600];

/* Defined by game_lifecycle_graphics.c (0x004961A8). */
extern char g_FtString004961A8[600];

/* Defined by game_lifecycle_graphics.c (0x00496400). */
extern char g_FtString00496400[6][2][50];

/* Defined by game_lifecycle_graphics.c (0x00496432). */

/* Defined by game_lifecycle_graphics.c (0x00496658). */
extern char g_FtString00496658[6][4][30];

/* Defined by game_lifecycle_graphics.c (0x00496676). */

/* Defined by game_lifecycle_graphics.c (0x00496928). */
extern char g_FtString00496928[96];

/* Defined by game_lifecycle_graphics.c (0x00496988). */
extern char g_FtString00496988[6][7][35];

/* Defined by game_lifecycle_graphics.c (0x004969AB). */

/* Defined by game_lifecycle_graphics.c (0x004969CE). */

/* Defined by game_lifecycle_graphics.c (0x004969F1). */

/* Defined by game_lifecycle_graphics.c (0x00496A14). */

/* Defined by game_lifecycle_graphics.c (0x00496A37). */

/* Defined by game_lifecycle_graphics.c (0x00496A5A). */

/* Defined by game_lifecycle_graphics.c (0x00496F48). */
extern char g_app_try_league_message_format[240];

/* Defined by game_lifecycle_graphics.c (0x00497038). */
extern char g_app_gold_statue_requirement_line1[6][2][35];

/* Defined by game_lifecycle_graphics.c (0x0049705B). */









// GLOBAL: FUNWIN 0x0054F9D8
uint8_t g_FtObservedAbsoluteData_0054F9D8[12];

// GLOBAL: FUNWIN 0x0055303C
uint8_t g_FtObservedAbsoluteData_0055303C[40];

// GLOBAL: FUNWIN 0x00553070
uint8_t g_FtObservedAbsoluteData_00553070[12];

// GLOBAL: FUNWIN 0x00553098
uint8_t g_FtObservedAbsoluteData_00553098[12];

// GLOBAL: FUNWIN 0x00563BEC
uint8_t g_FtObservedAbsoluteData_00563BEC[4];

// GLOBAL: FUNWIN 0x00563C40
uint8_t g_FtObservedAbsoluteData_00563C40[8];

// GLOBAL: FUNWIN 0x00563C48
uint8_t g_FtObservedAbsoluteData_00563C48[8];

// GLOBAL: FUNWIN 0x00563C50
uint8_t g_FtObservedAbsoluteData_00563C50[8];







/* Origine : 0x00436990 RenderRaceFrame. */
/* Each repeated render path keeps the original global reloads around callbacks. */
void ft_app_render_race_frame(double delta)
{
    double camera_x, camera_y, camera_z, camera_pitch, camera_yaw;
    double secondary_x, secondary_y, secondary_z, secondary_pitch, secondary_yaw;
    double pulse, bob, scratch_x, scratch_y, scratch_z, scratch_pitch, scratch_yaw;
    long x, y, state, record, right, bottom;
    /* Renderer position has a third word, left untouched by this caller. */
    long position[3];
    unsigned char *car, *auxiliary, *object;

    if (FT_FRAME_CHEAT_PULSE == 1) {
        /* FST float does not consume the extended value used by FSIN. */
        pulse = FT_FRAME_PULSE;
        pulse += 0.1;
        FT_FRAME_PULSE = (float)pulse;
        FT_FRAME_DOUBLE(FT_FRAME_RENDERER, 0x30) = sin(pulse);
    }
    if (g_game_paused == 1) {
        x = 0;
        while (x < FT_FRAME_WIDTH * FT_FRAME_HEIGHT) {
            FT_FRAME_PIXEL_BUFFER[x] = 0;
            x++;
        }
    }
    if (FT_FRAME_TRACK == 5) {
        state = FT_FRAME_LONG(FT_FRAME_CAR(FT_FRAME_VIEWED), 0x364);
        FT_FRAME_LONG(FT_FRAME_RENDERER, 0xa4) = state > 27 && state < 70 ? 30 : 0;
    } else if (FT_FRAME_TRACK == 3) {
        state = FT_FRAME_LONG(FT_FRAME_CAR(FT_FRAME_VIEWED), 0x364);
        if (state > 0 && state < 30)
            FT_FRAME_LONG(FT_FRAME_RENDERER, 0xa4) = 25;
        else if (state > 187 && state < 197)
            FT_FRAME_LONG(FT_FRAME_RENDERER, 0xa4) = 30;
        else
            FT_FRAME_LONG(FT_FRAME_RENDERER, 0xa4) = 0;
    } else if (FT_FRAME_TRACK == 2) {
        y = FT_FRAME_PART(FT_FRAME_VIEWED)->viewport_top_30;
        while (y < FT_FRAME_PART(FT_FRAME_VIEWED)->viewport_top_30 + (FT_FRAME_HEIGHT / 200) * 25) {
            x = FT_FRAME_PART(FT_FRAME_VIEWED)->viewport_left_2c;
            while (x < FT_FRAME_PART(FT_FRAME_VIEWED)->viewport_right_34) {
                FT_FRAME_PIXEL_BUFFER[y * FT_FRAME_WIDTH + x] = 0x72;
                x++;
            }
            y++;
        }
        if (FT_FRAME_VARIANT == 1 && FT_FRAME_SINGLE == 0) {
            y = FT_FRAME_PART(1)->viewport_top_30;
            while (y < FT_FRAME_PART(1)->viewport_top_30 + (FT_FRAME_HEIGHT / 200) * 25) {
                x = FT_FRAME_PART(1)->viewport_left_2c;
                while (x < FT_FRAME_PART(1)->viewport_right_34) {
                    FT_FRAME_PIXEL_BUFFER[y * FT_FRAME_WIDTH + x] = 0x72;
                    x++;
                }
                y++;
            }
        }
        /* Track2 leaves rendererA4 as it was. */
    } else if (FT_FRAME_TRACK == 1) {
        state = FT_FRAME_LONG(FT_FRAME_CAR(FT_FRAME_VIEWED), 0x364);
        FT_FRAME_LONG(FT_FRAME_RENDERER, 0xa4) = state > -124 && state < -113 ? 30 : 0;
    } else if (FT_FRAME_TRACK == 0) {
        state = FT_FRAME_LONG(FT_FRAME_CAR(FT_FRAME_VIEWED), 0x364);
        if (state > 36 && state < 46)
            FT_FRAME_LONG(FT_FRAME_RENDERER, 0xa4) = 30;
        else if (state > 124 && state < 140)
            FT_FRAME_LONG(FT_FRAME_RENDERER, 0xa4) = 35;
        else
            FT_FRAME_LONG(FT_FRAME_RENDERER, 0xa4) = 0;
    } else if (FT_FRAME_TRACK == 4) {
        state = FT_FRAME_LONG(FT_FRAME_CAR(FT_FRAME_VIEWED), 0x364);
        FT_FRAME_LONG(FT_FRAME_RENDERER, 0xa4) = state > 6 && state < 14 ? 35 : 0;
    }
    if (FT_FRAME_CHEAT_OVERHEAD == 1) {
        y = FT_FRAME_PART(FT_FRAME_VIEWED)->viewport_top_30;
        while (y < FT_FRAME_PART(FT_FRAME_VIEWED)->viewport_bottom_38) {
            x = FT_FRAME_PART(FT_FRAME_VIEWED)->viewport_left_2c;
            while (x < FT_FRAME_PART(FT_FRAME_VIEWED)->viewport_right_34) {
                FT_FRAME_PIXEL_BUFFER[y * FT_FRAME_WIDTH + x] = FT_FRAME_FILL_COLOUR;
                x++;
            }
            y++;
        }
        if (FT_FRAME_VARIANT == 1 && FT_FRAME_SINGLE == 0) {
            y = FT_FRAME_PART(1)->viewport_top_30;
            while (y < FT_FRAME_PART(1)->viewport_bottom_38) {
                x = FT_FRAME_PART(1)->viewport_left_2c;
                while (x < FT_FRAME_PART(1)->viewport_right_34) {
                    FT_FRAME_PIXEL_BUFFER[y * FT_FRAME_WIDTH + x] = FT_FRAME_FILL_COLOUR;
                    x++;
                }
                y++;
            }
        }
    }

    car = FT_FRAME_CAR(FT_FRAME_VIEWED);
    auxiliary = FT_FRAME_AUX(FT_FRAME_VIEWED);
    if (FT_FRAME_LONG(car, 0x5a4) == 0) {
        camera_x = FT_FRAME_DOUBLE(auxiliary, 0x78);
        camera_y = FT_FRAME_DOUBLE(auxiliary, 0x38) + FT_FRAME_DOUBLE(auxiliary, 0);
        camera_z = FT_FRAME_DOUBLE(auxiliary, 0x88);
        camera_pitch = FT_FRAME_DOUBLE(auxiliary, 0x48) + FT_FRAME_DOUBLE(auxiliary, 0x40) + FT_FRAME_DOUBLE(auxiliary, 0x30);
        camera_yaw = FT_FRAME_DOUBLE(auxiliary, 0x68);
    } else {
        camera_x = FT_FRAME_DOUBLE(auxiliary, 0x90);
        camera_y = FT_FRAME_DOUBLE(auxiliary, 0x38) + FT_FRAME_DOUBLE(auxiliary, 0);
        camera_z = FT_FRAME_DOUBLE(auxiliary, 0xa0);
        camera_pitch = FT_FRAME_DOUBLE(auxiliary, 0x48) + FT_FRAME_DOUBLE(auxiliary, 0x40) + FT_FRAME_DOUBLE(auxiliary, 0x30);
        camera_yaw = FT_FRAME_DOUBLE(auxiliary, 0x70);
    }
    if (FT_FRAME_CHEAT_OVERHEAD == 1) {
        camera_x = cos(FT_FRAME_DOUBLE(car, 0xf8)) * (-150.0) + FT_FRAME_DOUBLE(car, 0);
        camera_y = FT_FRAME_DOUBLE(car, 8) + 100.0;
        camera_z = sin(FT_FRAME_DOUBLE(car, 0xf8)) * (-150.0) + FT_FRAME_DOUBLE(car, 0x10);
        camera_pitch = 150.0;
        camera_yaw = FT_FRAME_DOUBLE(car, 0xf8) * (-572.957795130822) + 900.0;
        while (!(camera_yaw >= 0.0)) camera_yaw += 3600.0;
        while (camera_yaw > 3599.0) camera_yaw -= 3600.0;
    }
    if (FT_FRAME_VARIANT == 1 && FT_FRAME_SINGLE == 0) {
        auxiliary = FT_FRAME_AUX(1);
        if (FT_FRAME_LONG(FT_FRAME_CAR(1), 0x5a4) == 0) {
            secondary_y = FT_FRAME_DOUBLE(auxiliary, 0) + FT_FRAME_DOUBLE(auxiliary, 0x38);
            secondary_x = FT_FRAME_DOUBLE(auxiliary, 0x78);
            secondary_z = FT_FRAME_DOUBLE(auxiliary, 0x88);
            secondary_pitch = FT_FRAME_DOUBLE(auxiliary, 0x48) + FT_FRAME_DOUBLE(auxiliary, 0x30) + FT_FRAME_DOUBLE(auxiliary, 0x40);
            secondary_yaw = FT_FRAME_DOUBLE(auxiliary, 0x68);
        } else {
            secondary_y = FT_FRAME_DOUBLE(auxiliary, 0) + FT_FRAME_DOUBLE(auxiliary, 0x38);
            secondary_x = FT_FRAME_DOUBLE(auxiliary, 0x90);
            secondary_z = FT_FRAME_DOUBLE(auxiliary, 0xa0);
            secondary_pitch = FT_FRAME_DOUBLE(auxiliary, 0x48) + FT_FRAME_DOUBLE(auxiliary, 0x30) + FT_FRAME_DOUBLE(auxiliary, 0x40);
            secondary_yaw = FT_FRAME_DOUBLE(auxiliary, 0x70);
        }
        if (FT_FRAME_CHEAT_OVERHEAD == 1) {
            secondary_x = cos(FT_FRAME_DOUBLE(FT_FRAME_CAR(1), 0xf8)) * (-150.0) + FT_FRAME_DOUBLE(FT_FRAME_CAR(1), 0);
            secondary_y = FT_FRAME_DOUBLE(FT_FRAME_CAR(1), 8) + 100.0;
            secondary_z = sin(FT_FRAME_DOUBLE(FT_FRAME_CAR(1), 0xf8)) * (-150.0) + FT_FRAME_DOUBLE(FT_FRAME_CAR(1), 0x10);
            secondary_pitch = 150.0;
            secondary_yaw = FT_FRAME_DOUBLE(FT_FRAME_CAR(1), 0xf8) * (-572.957795130822) + 900.0;
            while (!(secondary_yaw >= 0.0)) secondary_yaw += 3600.0;
            while (secondary_yaw > 3599.0) secondary_yaw -= 3600.0;
        }
    }
    if (FT_FRAME_ELIM(0) >= 0 && FT_FRAME_ELIM(0) < 120) FT_FRAME_ELIM(0) = (long)((double)FT_FRAME_ELIM(0) + delta);
    if (FT_FRAME_ELIM(1) >= 0 && FT_FRAME_ELIM(1) < 120) FT_FRAME_ELIM(1) = (long)((double)FT_FRAME_ELIM(1) + delta);

    if ((!(0.0 > FT_FRAME_TIMER) && !(FT_FRAME_TIMER >= 120.0)) || g_FtRaceSetupStateByOffset5530A8 == 7) {
        FT_FRAME_TIMER += delta;
        car = FT_FRAME_CAR(0);
        if (FT_FRAME_LONG(car, 0x528) == 1 && FT_FRAME_LONG(car, 0x5d4) < 25)
            FT_FRAME_LONG(car, 0x5d4) = (long)((double)FT_FRAME_LONG(car, 0x5d4) + delta);
        car = FT_FRAME_CAR(1);
        if (FT_FRAME_LONG(car, 0x528) == 1 && FT_FRAME_LONG(car, 0x5d4) < 25)
            FT_FRAME_LONG(car, 0x5d4) = (long)((double)FT_FRAME_LONG(car, 0x5d4) + delta);
    } else if (FT_FRAME_TIMER >= 120.0 &&
               ((FT_FRAME_VARIANT == 0 && FT_FRAME_LONG(FT_FRAME_CAR(0), 0x528) == 1) ||
                (FT_FRAME_VARIANT == 1 && FT_FRAME_LONG(FT_FRAME_CAR(0), 0x528) == 1 && FT_FRAME_LONG(FT_FRAME_CAR(1), 0x528) == 1))) {
        if (FT_FRAME_CYCLE != 3) {
            record = FT_FRAME_TRACK * 3 + FT_FRAME_CYCLE;
            camera_x = FT_FRAME_CAMERA(record).position_00;
            bob = sin(g_ghost_frame_time * 0.05) * 8.0;
            camera_z = FT_FRAME_CAMERA(record).position_08;
            camera_pitch = FT_FRAME_CAMERA(record).field_0c * 1.8e+02f * 3.1830988618379;
            camera_y = bob + FT_FRAME_CAMERA(record).field_04;
            camera_yaw = FT_FRAME_CAMERA(record).field_10 * 1.8e+02f * 3.1830988618379;
            if (FT_FRAME_VARIANT == 1 && FT_FRAME_SINGLE == 0) {
                record = FT_FRAME_TRACK * 3;
                secondary_x = FT_FRAME_CAMERA(record).position_00;
                secondary_y = FT_FRAME_CAMERA(record).field_04 + bob;
                secondary_z = FT_FRAME_CAMERA(record).position_08;
                secondary_pitch = FT_FRAME_CAMERA(record).field_0c * 1.8e+02f * 3.1830988618379;
                secondary_yaw = FT_FRAME_CAMERA(record).field_10 * 1.8e+02f * 3.1830988618379;
            }
        } else {
            FT_FRAME_SELECTION = ft_app_update_observed_car_selection();
            if (g_sim_active_car_count - FT_FRAME_SELECTION == -1) {
                FT_FRAME_CYCLE = 0;
                FT_FRAME_VIEWED = 0;
                record = FT_FRAME_TRACK * 3;
                scratch_x = FT_FRAME_CAMERA(record).position_00;
                camera_x = scratch_x;
                scratch_y = sin(g_ghost_frame_time * 0.05) * 8.0 + FT_FRAME_CAMERA(record).field_04;
                scratch_z = FT_FRAME_CAMERA(record).position_08;
                camera_y = scratch_y;
                camera_z = scratch_z;
                scratch_pitch = FT_FRAME_CAMERA(record).field_0c * 1.8e+02f * 3.1830988618379;
                camera_pitch = scratch_pitch;
                scratch_yaw = FT_FRAME_CAMERA(record).field_10 * 1.8e+02f * 3.1830988618379;
                camera_yaw = scratch_yaw;
                if (FT_FRAME_VARIANT == 1 && FT_FRAME_SINGLE == 0) {
                    secondary_x = scratch_x; secondary_y = scratch_y; secondary_z = scratch_z;
                    secondary_pitch = scratch_pitch; secondary_yaw = scratch_yaw;
                }
            } else {
                auxiliary = FT_FRAME_AUX(FT_FRAME_VIEWED);
                camera_y = FT_FRAME_DOUBLE(auxiliary, 0x38) + FT_FRAME_DOUBLE(auxiliary, 0);
                camera_x = FT_FRAME_DOUBLE(auxiliary, 0x90);
                camera_z = FT_FRAME_DOUBLE(auxiliary, 0xa0);
                camera_pitch = FT_FRAME_DOUBLE(auxiliary, 0x48) + FT_FRAME_DOUBLE(auxiliary, 0x40) + FT_FRAME_DOUBLE(auxiliary, 0x30);
                camera_yaw = FT_FRAME_DOUBLE(auxiliary, 0x70);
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
    FT_FRAME_LONG(FT_FRAME_RENDERER, 0x38) = 0;
    FT_FRAME_DOUBLE(FT_FRAME_RENDERER, 0) = camera_x;
    FT_FRAME_DOUBLE(FT_FRAME_RENDERER, 8) = camera_y;
    FT_FRAME_DOUBLE(FT_FRAME_RENDERER, 0x10) = camera_z;
    FT_FRAME_DOUBLE(FT_FRAME_RENDERER, 0x18) = camera_pitch;
    FT_FRAME_DOUBLE(FT_FRAME_RENDERER, 0x20) = camera_yaw;
    FT_FRAME_DOUBLE(FT_FRAME_RENDERER, 0x28) = 0.0;
    FT_FRAME_LONG(FT_FRAME_RENDERER, 0x7c) = 0;
    FT_FRAME_LONG(FT_FRAME_RENDERER, 0x80) = FT_FRAME_LONG(FT_FRAME_AUX(FT_FRAME_VIEWED), 0x58);
    FT_FRAME_LONG(FT_FRAME_RENDERER, 0x84) = FT_FRAME_LONG(FT_FRAME_AUX(FT_FRAME_VIEWED), 0x5c);
    FT_FRAME_LONG(FT_FRAME_RENDERER, 0x88) = (long)FT_FRAME_DOUBLE(FT_FRAME_AUX(FT_FRAME_VIEWED), 0x60);
    if (FT_FRAME_VARIANT == 0)
        FT_FRAME_LONG(FT_FRAME_RENDERER, 0x9c) = FT_FRAME_WIDTH / (FT_FRAME_VARIANT * 2 + 2);
    else if (FT_FRAME_VARIANT == 1)
        FT_FRAME_LONG(FT_FRAME_RENDERER, 0x9c) = (FT_FRAME_WIDTH / 4) * 3;
    if (FT_FRAME_SINGLE == 1) FT_FRAME_LONG(FT_FRAME_RENDERER, 0x9c) = FT_FRAME_WIDTH / 2;
    if (FT_FRAME_EDITOR == 1) {
        FT_FRAME_LONG(FT_FRAME_RENDERER, 0x7c) = FT_FRAME_LONG(g_FtObservedAbsoluteData_00563BEC, 0);
        if (FT_FRAME_EDITOR_MODE == 1) {
            FT_FRAME_LONG(FT_FRAME_RENDERER, 0x38) = 1;
            FT_FRAME_LONG(FT_FRAME_RENDERER, 0x70) = (long)FT_FRAME_DOUBLE(FT_FRAME_CAR(FT_FRAME_EDITOR_CAR), 0);
            FT_FRAME_LONG(FT_FRAME_RENDERER, 0x74) = (long)FT_FRAME_DOUBLE(FT_FRAME_CAR(FT_FRAME_EDITOR_CAR), 8);
            FT_FRAME_LONG(FT_FRAME_RENDERER, 0x78) = (long)FT_FRAME_DOUBLE(FT_FRAME_CAR(FT_FRAME_EDITOR_CAR), 0x10);
        }
        if (FT_FRAME_EDITOR_MODE == 2) {
            car = FT_FRAME_CAR(FT_FRAME_EDITOR_CAR);
            if (FT_FRAME_LONG(car, 0x354) == 0 && FT_FRAME_LONG(car, 0x358) == 0 && FT_FRAME_LONG(car, 0x35c) == 0) {
                FT_FRAME_LONG(FT_FRAME_RENDERER, 0x38) = 1;
                FT_FRAME_DOUBLE(FT_FRAME_RENDERER, 0) = FT_FRAME_DOUBLE(FT_FRAME_CAR(FT_FRAME_EDITOR_CAR), 0) + FT_FRAME_DOUBLE(g_FtObservedAbsoluteData_00563C48, 0);
                g_dynamic_world_reference_position2 = FT_FRAME_DOUBLE(FT_FRAME_RENDERER, 0);
                FT_FRAME_DOUBLE(FT_FRAME_RENDERER, 8) = FT_FRAME_DOUBLE(FT_FRAME_CAR(FT_FRAME_EDITOR_CAR), 8) + FT_FRAME_DOUBLE(g_FtObservedAbsoluteData_00563C40, 0);
                g_dynamic_world_reference_position1 = FT_FRAME_DOUBLE(FT_FRAME_RENDERER, 8);
                FT_FRAME_DOUBLE(FT_FRAME_RENDERER, 0x10) = FT_FRAME_DOUBLE(FT_FRAME_CAR(FT_FRAME_EDITOR_CAR), 0x10) + FT_FRAME_DOUBLE(g_FtObservedAbsoluteData_00563C50, 0);
                g_dynamic_world_reference_position0 = FT_FRAME_DOUBLE(FT_FRAME_RENDERER, 0x10);
                FT_FRAME_LONG(FT_FRAME_RENDERER, 0x70) = (long)FT_FRAME_DOUBLE(FT_FRAME_CAR(FT_FRAME_EDITOR_CAR), 0);
                FT_FRAME_LONG(FT_FRAME_RENDERER, 0x74) = (long)FT_FRAME_DOUBLE(FT_FRAME_CAR(FT_FRAME_EDITOR_CAR), 8);
                FT_FRAME_LONG(FT_FRAME_RENDERER, 0x78) = (long)FT_FRAME_DOUBLE(FT_FRAME_CAR(FT_FRAME_EDITOR_CAR), 0x10);
                FT_FRAME_LONG(g_FtObservedAbsoluteData_0054F9D8, 0) = (long)FT_FRAME_DOUBLE(FT_FRAME_RENDERER, 0);
                FT_FRAME_LONG(g_FtObservedAbsoluteData_0054F9D8, 4) = (long)FT_FRAME_DOUBLE(FT_FRAME_RENDERER, 8);
                FT_FRAME_LONG(g_FtObservedAbsoluteData_0054F9D8, 8) = (long)FT_FRAME_DOUBLE(FT_FRAME_RENDERER, 0x10);
                /* The original stores renderer70 in all three cached words. */
                FT_FRAME_LONG(g_FtObservedAbsoluteData_00553098, 0) = FT_FRAME_LONG(FT_FRAME_RENDERER, 0x70);
                FT_FRAME_LONG(g_FtObservedAbsoluteData_00553098, 8) = FT_FRAME_LONG(FT_FRAME_RENDERER, 0x70);
                FT_FRAME_LONG(g_FtObservedAbsoluteData_00553098, 4) = FT_FRAME_LONG(FT_FRAME_RENDERER, 0x70);
            } else {
                FT_FRAME_LONG(FT_FRAME_RENDERER, 0x38) = 1;
                /* All three doubles use cached X in the original fallback. */
                FT_FRAME_DOUBLE(FT_FRAME_RENDERER, 0) = (double)FT_FRAME_LONG(g_FtObservedAbsoluteData_0054F9D8, 0);
                FT_FRAME_DOUBLE(FT_FRAME_RENDERER, 8) = (double)FT_FRAME_LONG(g_FtObservedAbsoluteData_0054F9D8, 0);
                FT_FRAME_DOUBLE(FT_FRAME_RENDERER, 0x10) = (double)FT_FRAME_LONG(g_FtObservedAbsoluteData_0054F9D8, 0);
                FT_FRAME_LONG(FT_FRAME_RENDERER, 0x70) = FT_FRAME_LONG(g_FtObservedAbsoluteData_00553098, 0);
                FT_FRAME_LONG(FT_FRAME_RENDERER, 0x74) = FT_FRAME_LONG(g_FtObservedAbsoluteData_00553098, 8);
                FT_FRAME_LONG(FT_FRAME_RENDERER, 0x78) = FT_FRAME_LONG(g_FtObservedAbsoluteData_00553098, 4);
            }
        }
    }

    if (FT_FRAME_CONTROL_TIME >= 60.0 && !(FT_FRAME_CONTROL_TIME >= 130.0) &&
        (long)(FT_FRAME_CONTROL_TIME * 0.125) % 2 == 0) {
        object = FT_FRAME_EXTRA_OBJECT(g_sim_active_car_count);
        if (FT_FRAME_LONG(object, 0x1c) == 0) ft_scene_insert_world_spatial_object(object);
    }
    g_software_render_parameters.world_record_pool_base = g_world_record_pool_base;
    g_software_render_parameters.level_shadow_data = g_level_shadow_data;
    g_software_render_parameters.workspace_b = g_frame_buffer;
    g_software_render_parameters.workspace_a = g_frame_buffer;
    g_software_render_parameters.viewport_left = FT_FRAME_PART(FT_FRAME_VIEWED)->viewport_left_2c;
    g_software_render_parameters.viewport_top = FT_FRAME_PART(FT_FRAME_VIEWED)->viewport_top_30;
    g_software_render_parameters.viewport_right = FT_FRAME_PART(FT_FRAME_VIEWED)->viewport_right_34 - 1;
    g_software_render_parameters.viewport_bottom = FT_FRAME_PART(FT_FRAME_VIEWED)->viewport_bottom_38 - 1;
    state = FT_FRAME_LONG(FT_FRAME_CAR(FT_FRAME_VIEWED), 0x364);
    if (state >= 0) record = FT_FRAME_LONG(FT_FRAME_PTR((*(FtAddress32 *)(g_track_region_name + 0x20))) + state * 24, 0);
    else record = FT_FRAME_LONG(FT_FRAME_PTR((*(FtAddress32 *)(g_track_region_name + 0x20))) + abs(state) * 24, 0x0c);
    if (!(FT_FRAME_TIMER >= 120.0))
        FT_FRAME_FILTER = FT_FRAME_LONG(FT_FRAME_PTR(g_world_object_component_table) + record * 12, 0);
    else FT_FRAME_FILTER = 0;
    ft_scene_render_current_world_scene();
    ft_app_process_software_render_command_stream(&g_software_render_parameters.world_record_pool_base);
    object = FT_FRAME_EXTRA_OBJECT(g_sim_active_car_count);
    if (FT_FRAME_LONG(object, 0x1c) == 1) ft_scene_remove_world_spatial_object(object);
    if ((FT_FRAME_LONG(FT_FRAME_CAR(0), 0x528) == 0 || !(FT_FRAME_TIMER > 120.0)) && FT_FRAME_EDITOR == 0)
        ft_app_render_race_hud_status(FT_FRAME_VIEWED, 0);

    if (FT_FRAME_VARIANT == 1 && FT_FRAME_SINGLE == 0) {
        FT_FRAME_LONG(FT_FRAME_RENDERER, 0x38) = 0;
        FT_FRAME_DOUBLE(FT_FRAME_RENDERER, 0) = secondary_x;
        FT_FRAME_DOUBLE(FT_FRAME_RENDERER, 8) = secondary_y;
        FT_FRAME_DOUBLE(FT_FRAME_RENDERER, 0x10) = secondary_z;
        FT_FRAME_DOUBLE(FT_FRAME_RENDERER, 0x18) = secondary_pitch;
        FT_FRAME_DOUBLE(FT_FRAME_RENDERER, 0x20) = secondary_yaw;
        FT_FRAME_DOUBLE(FT_FRAME_RENDERER, 0x28) = 0.0;
        FT_FRAME_LONG(FT_FRAME_RENDERER, 0x7c) = 0;
        FT_FRAME_LONG(FT_FRAME_RENDERER, 0x80) = FT_FRAME_LONG(FT_FRAME_AUX(1), 0x58);
        FT_FRAME_LONG(FT_FRAME_RENDERER, 0x84) = FT_FRAME_LONG(FT_FRAME_AUX(1), 0x5c);
        FT_FRAME_LONG(FT_FRAME_RENDERER, 0x88) = (long)FT_FRAME_DOUBLE(FT_FRAME_AUX(1), 0x60);
        FT_FRAME_LONG(FT_FRAME_RENDERER, 0x9c) = FT_FRAME_WIDTH / (FT_FRAME_VARIANT * 2 + 2);
        g_software_render_parameters.world_record_pool_base = g_world_record_pool_base;
        g_software_render_parameters.level_shadow_data = g_level_shadow_data;
        g_software_render_parameters.workspace_a = g_frame_buffer;
        g_software_render_parameters.workspace_b = g_frame_buffer;
        g_software_render_parameters.viewport_left = FT_FRAME_PART(1)->viewport_left_2c;
        g_software_render_parameters.viewport_top = FT_FRAME_PART(1)->viewport_top_30;
        g_software_render_parameters.viewport_right = FT_FRAME_PART(1)->viewport_right_34 - 1;
        g_software_render_parameters.viewport_bottom = FT_FRAME_PART(1)->viewport_bottom_38 - 1;
        if (FT_FRAME_CONTROL_TIME >= 60.0 && !(FT_FRAME_CONTROL_TIME >= 130.0) &&
            (long)(FT_FRAME_CONTROL_TIME * 0.125) % 2 == 0) {
            object = FT_FRAME_EXTRA_OBJECT(g_sim_active_car_count + 1);
            if (FT_FRAME_LONG(object, 0x1c) == 0) ft_scene_insert_world_spatial_object(object);
        }
        state = FT_FRAME_LONG(FT_FRAME_CAR(1), 0x364);
        if (state >= 0) record = FT_FRAME_LONG(FT_FRAME_PTR((*(FtAddress32 *)(g_track_region_name + 0x20))) + state * 24, 0);
        else record = FT_FRAME_LONG(FT_FRAME_PTR((*(FtAddress32 *)(g_track_region_name + 0x20))) + abs(state) * 24, 0x0c);
        FT_FRAME_FILTER = FT_FRAME_LONG(FT_FRAME_PTR(g_world_object_component_table) + record * 12, 0);
        ft_scene_render_current_world_scene();
        ft_app_process_software_render_command_stream(&g_software_render_parameters.world_record_pool_base);
        object = FT_FRAME_EXTRA_OBJECT(g_sim_active_car_count + 1);
        if (FT_FRAME_LONG(object, 0x1c) == 1) ft_scene_remove_world_spatial_object(object);
        if (FT_FRAME_LONG(FT_FRAME_CAR(1), 0x528) == 0 || !(FT_FRAME_TIMER > 120.0))
            ft_app_render_race_hud_status(1, (void *)1);
    }
    ft_app_draw_car_coordinate_debug_overlay();
    if (!(0.0 > FT_FRAME_CONTROL_TIME) && !(FT_FRAME_CONTROL_TIME >= 100.0))
        ft_app_apply_framebuffer_warp_blend((long)FT_FRAME_CONTROL_TIME);
    if (((FT_FRAME_VARIANT == 0 && FT_FRAME_LONG(FT_FRAME_CAR(0), 0x528) == 1) ||
         (FT_FRAME_VARIANT == 1 && FT_FRAME_LONG(FT_FRAME_CAR(0), 0x528) == 1 && FT_FRAME_LONG(FT_FRAME_CAR(1), 0x528) == 1)) &&
        FT_FRAME_TIMER >= 120.0 && g_app_simulation_threshold_reached == 0 && FT_FRAME_EDITOR == 0)
        ft_app_update_race_results_presentation();
    bottom = FT_FRAME_PART(0)->viewport_bottom_38;
    right = FT_FRAME_PART(0)->viewport_right_34;
    if (g_race_render_configuration_group == 0 && (FT_FRAME_VARIANT == 0 || FT_FRAME_SINGLE == 1)) {
        position[0] = 0;
        position[1] = 0;
        ft_render_software_renderer_dispatch1c(g_app_shutdown_renderer_handles[0], position, 0);
        position[0] = (right - FT_FRAME_LONG(FT_FRAME_MARKER_DESCRIPTOR, 8)) << 8;
        position[1] = 0;
        ft_render_software_renderer_dispatch1c(g_app_shutdown_renderer_handles[1], position, 0);
        position[0] = 0;
        position[1] = (bottom - FT_FRAME_LONG(FT_FRAME_MARKER_DESCRIPTOR, 0x0c)) << 8;
        ft_render_software_renderer_dispatch1c(g_app_shutdown_renderer_handles[2], position, 0);
        position[0] = (right - FT_FRAME_LONG(FT_FRAME_MARKER_DESCRIPTOR, 8)) << 8;
        position[1] = (bottom - FT_FRAME_LONG(FT_FRAME_MARKER_DESCRIPTOR, 0x0c)) << 8;
        ft_render_software_renderer_dispatch1c(g_app_shutdown_renderer_handles[3], position, 0);
    }
    if (g_app_simulation_threshold_reached == 1) {
        FT_FRAME_COUNTDOWN = (long)((double)FT_FRAME_COUNTDOWN - delta);
        if (FT_FRAME_COUNTDOWN <= 0) {
            ft_app_save_ghost_car_recording();
            FT_FRAME_LONG(g_FtObservedAbsoluteData_00563D8C, 0) = 2;
        }
        ft_app_apply_framebuffer_warp_blend(FT_FRAME_COUNTDOWN);
    }
    if (FT_FRAME_VARIANT == 1 && FT_FRAME_SINGLE == 0) {
        x = FT_FRAME_WIDTH / 2 - 1;
        while (x < FT_FRAME_WIDTH / 2 + 1) {
            y = 0;
            while (y < FT_FRAME_HEIGHT) {
                FT_FRAME_PIXEL_BUFFER[y * FT_FRAME_WIDTH + x] = 0;
                y++;
            }
            x++;
        }
    }
}

extern int FtSoftwareRenderDispatcherEntry44F219(void);

/* Origine : 0x004380D0 ProcessSoftwareRenderCommandStream. */
/* Run a software-render command stream through the rasterizer dispatcher,
 * which takes the state in ESI and returns its result in EAX. A C function
 * with an __asm block, like 0x0040C5F0 (no FPO record in the original). */
int ft_app_process_software_render_command_stream(void *state)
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

/* Origine : 0x004380F0 UpdateObservedCarSelection. */
long ft_app_update_observed_car_selection(void)
{
    long selected_index;
    long best_order;
    FtCarStatePartial *cars;
    long car_index;

    /* The original leaves selected_index untouched when no car qualifies. */
    if (g_FtCdTrackSelectionByOffset527F6C != 3) {
        best_order = g_sim_active_car_count + 1;
        cars = (FtCarStatePartial *)(uintptr_t)g_car_state_base;
        for (car_index = 0; car_index < g_sim_active_car_count; car_index++) {
            if (cars[car_index].state_flag_528 == 0 && cars[car_index].race_order_39c < best_order) {
                best_order = cars[car_index].race_order_39c;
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
    cars = (FtCarStatePartial *)(uintptr_t)g_car_state_base;
    for (car_index = 0; car_index < g_sim_active_car_count; car_index++) {
        if (cars[car_index].state_flag_528 == 0 && cars[car_index].race_order_39c > best_order) {
            best_order = cars[car_index].race_order_39c;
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

/* Origine : 0x00438220 MirrorRaceParticipantFramebufferRegion. */
/* Mirror the participant's framebuffer region horizontally.
 * Parameters: participant_index selects a 76-byte render-region record.
 * Returns: nothing. Right and bottom bounds are exclusive.
 */
void ft_app_mirror_race_participant_framebuffer_region(long participant_index)
{
    long participant_offset;
    long row;
    long bottom;

    participant_offset =
        participant_index * (long)sizeof(FtRaceParticipantRenderRegion);
    row = FT_MIRROR_RACE_PARTICIPANT_AT(participant_offset).top_30;
    bottom = FT_MIRROR_RACE_PARTICIPANT_AT(participant_offset).bottom_38;
    while (row < bottom) {
        long offset;
        long left;
        long right;
        long half_width;

        offset = 0;
        right = FT_MIRROR_RACE_PARTICIPANT_AT(participant_offset).right_34;
        left = FT_MIRROR_RACE_PARTICIPANT_AT(participant_offset).left_2c;
        half_width = (right - left) / 2;
        while (offset < half_width) {
            /* Integer temporary preserves the original zero extension. */
            long saved_pixel;
            unsigned char *pixel;

            left = FT_MIRROR_RACE_PARTICIPANT_AT(participant_offset).left_2c + offset;
            right = FT_MIRROR_RACE_PARTICIPANT_AT(participant_offset).right_34 - offset;
            /* Keep the byte-pointer addition here: casting the whole sum
             * exchanges two ADD operands under MSVC 4.2. The existing frame
             * aliases preserve its global-load order (same storage). */
            pixel = (unsigned char *)left + g_frame_buffer + row * (*(long *)(unsigned char *)&g_frame_width);
            saved_pixel = *pixel;
            *pixel = *(unsigned char *)(right + g_frame_buffer + row * (*(long *)(unsigned char *)&g_frame_width) - 1);
            *(unsigned char *)(
                g_frame_buffer + row * (*(long *)(unsigned char *)&g_frame_width) +
                FT_MIRROR_RACE_PARTICIPANT_AT(participant_offset).right_34 -
                offset - 1) = saved_pixel;
            ++offset;
            right = FT_MIRROR_RACE_PARTICIPANT_AT(participant_offset).right_34;
            left = FT_MIRROR_RACE_PARTICIPANT_AT(participant_offset).left_2c;
            half_width = (right - left) / 2;
        }
        ++row;
        bottom = FT_MIRROR_RACE_PARTICIPANT_AT(participant_offset).bottom_38;
    }
}

/* framebuffer warp blend. */
#define FT_WARP_HVAL (((FtHeightBox *)&g_frame_height)->value)


/* Keep the isolated pointer/height-box declarations for the proven O2 profile.
 * The CU refers to the same existing 32-bit storage through narrow views. */
#define g_frame_width (*(long *)&g_frame_width)
#define HVAL (((FtHeightBox *)&g_frame_height)->value)
/* Origine : 0x004382F0 ApplyFramebufferWarpBlend. */
void ft_app_apply_framebuffer_warp_blend(int32_t amount)
{
    int32_t y;
    double scale_y;
    double end_y;
    double normalized;

    scale_y = (double)(g_frame_width / 320);
    amount = (int32_t)((double)(amount * 4) * scale_y);
    y = (int32_t)(-100.0 * scale_y);
    end_y = 300.0 * scale_y;

    while ((double)y < end_y) {
        int32_t x, inset;
        int32_t source_x;

        if (y > HVAL / 2 - amount && y < HVAL / 2 + amount) {
            normalized = ((double)(y - HVAL / 2 + amount) / ((double)amount * 2.0) - 0.5) * 2.0;
            inset = (int32_t)((double)amount * (double)g_frame_width * cos(asin(normalized)) / (double)HVAL * 0.75);
        } else {
            inset = 0;
        }
        if (inset < 0) inset = 0;

        if (inset <= g_frame_width / 2 + 4 && y >= 0 && y < HVAL) {
            x = 0;
            if (g_frame_width > x) {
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
                    *dst = (*(uint8_t * *)(unsigned char *)&g_FtRendererStateByOffset568C34)[((uint32_t)source << 8) + current];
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
    unsigned long *temporary;
    long i;
    long normal_restart_font_index;
    long selected_restart_font_index;
    long text_width;
    long cd_label_width;
    /* L original stocke la largeur puis la recharge avant ft_gfx_append_region_node. */
    long cd_value_width;
    long race_mode;
    long position[3];
    char cd_value[12];

    temporary = (unsigned long *)(unsigned long)(FT_PAUSE_RACE_WORK_BUFFER + 153600u);
    ft_render_configure_software_render_target((FtAddress32)temporary, 320, 320, 480, 8);
    FT_PAUSE_ACTIVE_COLOR_LOOKUP = FT_PAUSE_COLOR_LOOKUP;
    for (i = 0; i < 8000; ++i) {
        temporary[i] = 0;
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
        FT_PAUSE_LOCALIZED(FT_PAUSE_CONTINUE_BASE), FT_PAUSE_PROMPT_FONT);
    ft_gfx_append_region_node(57, 0, text_width, 0, 0);
    text_width = ft_render_measure_lft_text_width(
        FT_PAUSE_LOCALIZED(FT_PAUSE_RESTART_BASE), FT_PAUSE_PROMPT_FONT);
    ft_gfx_append_region_node(57, 1, text_width, 0, 0);
    text_width = ft_render_measure_lft_text_width(
        FT_PAUSE_LOCALIZED(FT_PAUSE_QUIT_BASE), FT_PAUSE_PROMPT_FONT);
    ft_gfx_append_region_node(57, 2, text_width, 0, 0);
    cd_label_width = ft_render_measure_lft_text_width(
        FT_PAUSE_LOCALIZED(FT_PAUSE_CD_TRACK_BASE), FT_PAUSE_PROMPT_FONT);
    ft_gfx_append_region_node(57, 3, cd_label_width, 0, 0);
    ft_gfx_render_region_node_chain_to_buffer((FtAddress32)temporary, 320);
    ft_gfx_reset_region_node_chain();

    /* Les appels restent dans les branches pour conserver les pushes ASM. */
    cd_value_width = FT_PAUSE_CD_TRACK_CHOICE == 0 ?
        ft_render_measure_lft_text_width(FT_PAUSE_LOCALIZED(FT_PAUSE_DEFAULT_BASE), FT_PAUSE_BLUE_LIGHT_FONT) :
        FT_PAUSE_CD_TRACK_CHOICE == -1 ?
        ft_render_measure_lft_text_width(FT_PAUSE_LOCALIZED(FT_PAUSE_RANDOM_BASE), FT_PAUSE_BLUE_LIGHT_FONT) :
        ft_render_measure_lft_text_width(FT_PAUSE_TWO_DIGIT_PLACEHOLDER, FT_PAUSE_BLUE_LIGHT_FONT);
    ft_gfx_append_region_node(cd_label_width + 87, 3, cd_value_width, 0, 1);
    ft_gfx_render_region_node_chain_to_buffer((FtAddress32)temporary, 320);
    ft_gfx_reset_region_node_chain();

    if (FT_PAUSE_PAUSE_MENU_SELECTION == 0) {
        ft_render_lft_text(
            FT_PAUSE_LOCALIZED(FT_PAUSE_CONTINUE_BASE), FT_PAUSE_PROMPT_FONT, 70, 12);
    } else {
        ft_render_lft_text(FT_PAUSE_LOCALIZED(FT_PAUSE_CONTINUE_BASE),
            FT_PAUSE_SYSTEM_FONT_HANDLES[0], 70, 12);
    }
    if (FT_PAUSE_PAUSE_MENU_SELECTION == 1) {
        ft_render_lft_text(FT_PAUSE_LOCALIZED(FT_PAUSE_RESTART_BASE),
            FT_PAUSE_SYSTEM_FONT_HANDLES[selected_restart_font_index], 70, 31);
    } else {
        ft_render_lft_text(FT_PAUSE_LOCALIZED(FT_PAUSE_RESTART_BASE),
            FT_PAUSE_SYSTEM_FONT_HANDLES[normal_restart_font_index], 70, 31);
    }
    if (FT_PAUSE_PAUSE_MENU_SELECTION == 2) {
        ft_render_lft_text(
            /* Same proven QUIT base, kept distinct from the normal-font path
             * so MSVC 4.2 preserves both original localization blocks. */
            FT_PAUSE_LOCALIZED(g_app_localized_pause_menu_texts[0][2]), FT_PAUSE_PROMPT_FONT, 70, 50);
    } else {
        ft_render_lft_text(FT_PAUSE_LOCALIZED(FT_PAUSE_QUIT_BASE),
            FT_PAUSE_SYSTEM_FONT_HANDLES[0], 70, 50);
    }
    if (FT_PAUSE_PAUSE_MENU_SELECTION == 3) {
        ft_render_lft_text(
            FT_PAUSE_LOCALIZED(FT_PAUSE_CD_TRACK_BASE), FT_PAUSE_PROMPT_FONT, 70, 69);
    } else {
        ft_render_lft_text(FT_PAUSE_LOCALIZED(FT_PAUSE_CD_TRACK_BASE),
            FT_PAUSE_SYSTEM_FONT_HANDLES[0], 70, 69);
    }

    if (FT_PAUSE_CD_TRACK_CHOICE == 0) {
        /* DEFAULT is four 30-byte slots after RESTART in each seven-slot row.
         * Keep this slot index in the x86 address expression: a pointer
         * addition makes MSVC prepare sprintf's destination too early. */
        sprintf(cd_value, FT_PAUSE_PERCENT_STRING_FORMAT,
                 (const char *)((unsigned long)FT_PAUSE_RESTART_BASE +
                     (FT_PAUSE_LANGUAGE_INDEX * 7 + 4) * 30));
    } else if (FT_PAUSE_CD_TRACK_CHOICE == -1) {
        sprintf(cd_value, FT_PAUSE_PERCENT_STRING_FORMAT,
                 FT_PAUSE_LOCALIZED(FT_PAUSE_RANDOM_BASE));
    } else {
        sprintf(cd_value, FT_PAUSE_DECIMAL_INTEGER_FORMAT,
                 FT_PAUSE_SELECTED_CD_TRACK_NUMBER);
    }
    *(long *)((unsigned char *)&FT_PAUSE_FONT_ALIGNMENT_BASE + FT_PAUSE_BLUE_LIGHT_FONT * 1600) = 1;
    ft_render_lft_text(cd_value, FT_PAUSE_BLUE_LIGHT_FONT,
                 cd_value_width / 2 + cd_label_width + 100, 69);
    *(long *)((unsigned char *)&FT_PAUSE_FONT_ALIGNMENT_BASE + FT_PAUSE_BLUE_LIGHT_FONT * 1600) = 0;

    if (FT_PAUSE_CD_TRACK_SELECTION == 0) {
        long marker_x;

        marker_x = ft_render_measure_lft_text_width(
            FT_PAUSE_LOCALIZED(FT_PAUSE_RESTART_BASE), FT_PAUSE_PROMPT_FONT);
        if (FT_PAUSE_RACE_PARTICIPANT_COUNT > 0) {
            marker_x = (marker_x + 103) << 8;
            /* Reuse the finished clear-loop counter: a separate local changes
             * MSVC 4.2's allocation in the following routines. */
            i = 0;
            do {
                position[0] = marker_x;
                position[1] = 6912;
                ft_render_software_renderer_dispatch1c(FT_PAUSE_MARKER_RESOURCE, position, 0);
                marker_x += 6656;
                ++i;
            } while (i < FT_PAUSE_RACE_PARTICIPANT_COUNT);
        }
    }

    /* Same width at 0x00553000: the existing alias preserves the original
     * independent reads for the destination stride and centered X. */
    ft_gfx_composite_indexed_rect_with_lookup((FtAddress32)temporary, 0, 0, 320, 100, g_frame_buffer,
                 (long)g_frame_width / 2 - 160,
                 (long)g_frame_height / 2 - 50,
                 FT_PAUSE_RENDERER_STATE, 320, (*(long *)(unsigned char *)&g_frame_width));
    ft_render_configure_software_render_target(
        g_frame_buffer,
        (long)g_frame_width,
        (long)g_frame_width,
        (long)g_frame_height,
        8);
    FT_PAUSE_ACTIVE_COLOR_LOOKUP = FT_PAUSE_RENDERER_STATE;
}

/* Origine : 0x00438950 RenderConfirmationPromptOverlay. */
/* Draw the localized restart/quit prompt over the race framebuffer.
 * Parameters: none. Returns: nothing. */
void ft_app_render_confirmation_prompt_overlay(void)
{
    FtAddress32 overlay_buffer;
    long prompt_width;
    long font_slot;
    long prompt_mode;

    overlay_buffer = (FtAddress32)(
        FT_PROMPT_RACE_LARGE_WORK_BUFFER + FT_PROMPT_OVERLAY_BUFFER_OFFSET);
    ft_render_configure_software_render_target(
        (FtAddress32)(uintptr_t)overlay_buffer,
        FT_PROMPT_OVERLAY_WIDTH,
        FT_PROMPT_OVERLAY_WIDTH,
        480,
        8);

    FT_PROMPT_ACTIVE_COLOR_LOOKUP_TABLE = FT_PROMPT_COLOR_LOOKUP_TABLE;
    memset((void *)(unsigned long)overlay_buffer, 0, FT_PROMPT_OVERLAY_WIDTH * FT_PROMPT_OVERLAY_HEIGHT);

    prompt_mode = FT_PROMPT_CONFIRMATION_PROMPT_MODE;
    if (prompt_mode == FT_PROMPT_PROMPT_RESTART) {
        prompt_width = ft_render_measure_lft_text_width(
            FT_PROMPT_LOCALIZED_TEXT(FT_PROMPT_RESTART_PROMPT_TEXTS),
            FT_PROMPT_PROMPT_FONT_SLOT);
    } else {
        if (FT_PROMPT_PROMPT_MODE_READ == FT_PROMPT_PROMPT_QUIT) {
            prompt_width = ft_render_measure_lft_text_width(
                FT_PROMPT_LOCALIZED_TEXT(FT_PROMPT_QUIT_PROMPT_TEXTS),
                FT_PROMPT_PROMPT_FONT_SLOT);
        }
    }

    ft_gfx_append_region_node(148 - prompt_width / 2, 0, prompt_width, 0, 0);
    ft_gfx_render_region_node_chain_to_buffer(
        (FtAddress32)(uintptr_t)overlay_buffer,
        FT_PROMPT_OVERLAY_WIDTH);
    ft_gfx_reset_region_node_chain();

    font_slot = FT_PROMPT_PROMPT_FONT_SLOT;
    /* Keep this read before the alignment write. The consumed width local
     * carries the font byte offset; its evaluated capture retains EAX. */
    prompt_mode = FT_PROMPT_PROMPT_MODE_READ;
    prompt_width = FT_PROMPT_PROMPT_FONT_SLOT_READ * FT_PROMPT_FONT_SLOT_STRIDE;
    *(long *)(FT_PROMPT_FONT_ALIGNMENT_BASE + prompt_width) = 1;
    if (prompt_mode == FT_PROMPT_PROMPT_RESTART) {
        ft_render_lft_text(
            FT_PROMPT_LOCALIZED_TEXT(FT_PROMPT_RESTART_PROMPT_TEXTS),
            font_slot,
            160,
            12);
    } else {
        if (FT_PROMPT_PROMPT_MODE_READ == FT_PROMPT_PROMPT_QUIT) {
            ft_render_lft_text(
                FT_PROMPT_LOCALIZED_TEXT(FT_PROMPT_QUIT_PROMPT_TEXTS),
                FT_PROMPT_PROMPT_FONT_SLOT,
                160,
                12);
        }
    }

    font_slot = FT_PROMPT_PROMPT_FONT_SLOT;
    FT_PROMPT_FONT_HORIZONTAL_ALIGNMENT(font_slot) = 0;
    ft_gfx_composite_indexed_rect_with_lookup(
        (FtAddress32)(uintptr_t)overlay_buffer,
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
/* Update race result panels, records, prompts and post-race rendering.
 * Parameters: none. Returns: none.
 * Stack/codegen reconciliation and the complete ASM audit remain in progress.
 */
long ft_app_update_race_results_presentation(void)
{
    /* Local widths and independent store order retain the measured MSVC schedule. */
    long i;
    int frame_pad;
    int car_index;
    FtResultsLocals local;
    long tail_y;
    long other_car;
    /* Not reset between the two state-8 lookups: an unmatched car keeps
     * the previous position, as in the original. */
    long order_pos;

    if (g_race_render_configuration_group != 0) {
        g_race_render_configuration_group = 0;
        ft_gfx_configure_race_graphics_mode();
    }

    car_index = 0;
    if (g_sim_active_car_count > car_index) {
        unsigned char *car_flag = (unsigned char *)(unsigned int)g_car_state_base + 0x528;
        unsigned char *participant_field = (unsigned char *)(unsigned long)g_race_participant_base + 4;
        do {
            if (*(long *)car_flag == 0 && *(long *)participant_field == 0)
                return 0;
            participant_field += 0x4c;
            car_flag += 0x484c;
            ++car_index;
        } while (g_sim_active_car_count > car_index);
    }

    for (i = 0; i < 8; ++i)
        local.car_map[i] = 100;

    ft_render_software_renderer_dispatch14(0, 0, (unsigned long)(*(long *)(unsigned char *)&g_frame_width), (unsigned long)(*(long *)(unsigned char *)&g_frame_height));

    if (g_FtRaceSetupStateByOffset5530A8 == 0) {
        long text_width;
        long row;
        long marker_y;
        long marker_x;
        long marker_resource_index;

        g_FtRaceSetupStateByOffset5530A8 = 1;

        /* Build participant -> car mapping by car field +0x3A0 matching row+1. */
        row = 0;
        while (g_FtRaceParticipantProcessingCountByOffset553280 > row) {
            for (car_index = 0; car_index < g_sim_active_car_count; ++car_index) {
                long value = *(long *)((unsigned char *)(unsigned long)g_car_state_base +
                    car_index * 0x484c + 0x3a0);
                if (value - row == 1)
                    break;
            }
            if (car_index < g_sim_active_car_count)
                local.car_map[row] = car_index;
            ++row;
        }

        text_width = ft_render_measure_lft_text_width(FT_RESULTS_LOCALIZED30(g_FtString00495450), g_app_system_font_handles[1]);

        for (i = 0; i < 0x25800; ++i)
            ((unsigned char *)(unsigned long)g_FtRaceLargeWorkBufferByOffset563D40)[i] = 0;

        ft_render_configure_software_render_target(g_FtRaceLargeWorkBufferByOffset563D40, 0x140, 0x140, 0x1e0, 8);
        g_FtActiveColorLookupTableByOffset5C80A8 = g_FtColorLookupTableByOffset525E64;

        ft_gfx_append_region_node(147 - text_width / 2, 0, text_width, 1, 0);
        ft_gfx_render_region_node_chain_to_buffer(g_FtRaceLargeWorkBufferByOffset563D40, 0x140);
        ft_gfx_reset_region_node_chain();
        FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
        ft_render_lft_text(FT_RESULTS_LOCALIZED30(g_FtString00495450), g_app_system_font_handles[1], 160, 13);
        FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;

        if (g_FtRaceModeByOffset552F10 == 4) {
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 1;
            ft_render_lft_text(FT_RESULTS_LOCALIZED30(g_FtString00495788), g_app_system_font_handles[6], 160, 412);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 0;
            ft_render_configure_software_render_target(g_FtRaceLargeWorkBufferByOffset563D40, 0x280, 0x280, 0xf0, 8);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 1;
            ft_render_lft_text(FT_RESULTS_LOCALIZED30(g_FtString00495788), g_app_system_font_handles[7], 320, 211);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 0;
            ft_render_configure_software_render_target(g_FtRaceLargeWorkBufferByOffset563D40, 0x140, 0x140, 0x1e0, 8);
        } else if (g_FtCdTrackSelectionByOffset527F6C != 0) {
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 1;
            ft_render_lft_text(FT_RESULTS_LOCALIZED50(g_FtString00495678), g_app_system_font_handles[6], 160, 412);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 0;
            ft_render_configure_software_render_target(g_FtRaceLargeWorkBufferByOffset563D40, 0x280, 0x280, 0xf0, 8);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 1;
            ft_render_lft_text(FT_RESULTS_LOCALIZED50(g_FtString00495678), g_app_system_font_handles[7], 320, 211);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 0;
            ft_render_configure_software_render_target(g_FtRaceLargeWorkBufferByOffset563D40, 0x140, 0x140, 0x1e0, 8);
            (*(long *)(g_FtObservedAbsoluteData_005285C4 + 0x4)) = 1;
        } else {
            text_width = ft_render_measure_lft_text_width(FT_RESULTS_LOCALIZED50(g_app_press_return_to_continue_text[0]), g_app_system_font_handles[6]);
            (void)text_width;
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 1;
            ft_render_lft_text(FT_RESULTS_LOCALIZED50(g_app_press_return_to_continue_text[0]), g_app_system_font_handles[6], 160, 412);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 0;
            ft_render_configure_software_render_target(g_FtRaceLargeWorkBufferByOffset563D40, 0x280, 0x280, 0xf0, 8);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 1;
            ft_render_lft_text(FT_RESULTS_LOCALIZED50(g_app_press_return_to_continue_text[0]), g_app_system_font_handles[7], 320, 211);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 0;
            ft_render_configure_software_render_target(g_FtRaceLargeWorkBufferByOffset563D40, 0x140, 0x140, 0x1e0, 8);
        }

        marker_resource_index = 0;
        marker_x = 0x3400;
        marker_y = 0x3000;
        for (car_index = 0; car_index < g_sim_active_car_count; ++car_index) {
            long region_y;
            region_y = 40 + car_index * 60;

            /* Mode 3 is the second arm: its region tail is shared by MSVC. */
            if (g_FtCdTrackSelectionByOffset527F6C != 3) {
                local.position_x = marker_x;
                local.position_y = marker_y;
                ft_render_software_renderer_dispatch1c(
                    ((unsigned long *)(g_FtObservedAbsoluteData_005285E0 + 276))[marker_resource_index],
                    &local.position_x, 0);

                ft_gfx_append_region_node(79, 0, 40, region_y, 0);
                ft_gfx_render_region_node_chain_to_buffer(g_FtRaceLargeWorkBufferByOffset563D40, 0x140);
                ft_gfx_reset_region_node_chain();
                ft_gfx_append_region_node(146, 0, 95, region_y, 0);
                ft_gfx_render_region_node_chain_to_buffer(g_FtRaceLargeWorkBufferByOffset563D40, 0x140);
                ft_gfx_reset_region_node_chain();

                if ((*(long *)g_FtObservedAbsoluteData_00553068) == 1) {
                    local.position_x = 0x3400;
                    local.position_y = marker_y + 0x3c00;
                    ft_render_software_renderer_dispatch1c(
                        ((unsigned long *)(g_FtObservedAbsoluteData_005285E0 + 276))[marker_resource_index + 1],
                        &local.position_x, 0);
                    ft_gfx_append_region_node(79, 0, 40, region_y + 60, 0);
                    ft_gfx_render_region_node_chain_to_buffer(g_FtRaceLargeWorkBufferByOffset563D40, 0x140);
                    ft_gfx_reset_region_node_chain();
                    ft_gfx_append_region_node(146, 0, 95, region_y + 60, 0);
                    ft_gfx_render_region_node_chain_to_buffer(g_FtRaceLargeWorkBufferByOffset563D40, 0x140);
                    ft_gfx_reset_region_node_chain();
                }
            } else {
                local.position_x = 0x7000;
                local.position_y = marker_y;
                ft_render_software_renderer_dispatch1c(
                    ((unsigned long *)(g_FtObservedAbsoluteData_005285E0 + 276))[marker_resource_index],
                    &local.position_x, 0);
                ft_gfx_append_region_node(139, 0, 40, region_y, 0);
                ft_gfx_render_region_node_chain_to_buffer(g_FtRaceLargeWorkBufferByOffset563D40, 0x140);
                ft_gfx_reset_region_node_chain();
            }

            marker_y += 0x3c00;
            marker_resource_index++;
        }

        ft_render_configure_software_render_target(g_frame_buffer, (*(long *)(unsigned char *)&g_frame_width), (*(long *)(unsigned char *)&g_frame_width), (*(long *)(unsigned char *)&g_frame_height), 8);
        g_FtActiveColorLookupTableByOffset5C80A8 = g_FtRendererStateByOffset568C34;
    }
    if (g_FtRaceSetupStateByOffset5530A8 == 2) {
        int text_width;
        long row;
        long marker_x;
        int marker_y;
        long marker_resource_index;

        g_FtRaceSetupStateByOffset5530A8 = 3;
        row = 0;
        while (row < g_FtRaceParticipantProcessingCountByOffset553280) {
            for (car_index = 0; car_index < g_sim_active_car_count; ++car_index) {
                long value = *(long *)((unsigned char *)(unsigned long)g_car_state_base +
                    car_index * 0x484c + 0x3a0);
                if (value - row == 1)
                    break;
            }
            if (car_index < g_sim_active_car_count)
                local.car_map[row] = car_index;
            row += 1;
        }

        text_width = ft_render_measure_lft_text_width(FT_RESULTS_LOCALIZED30(g_FtString00495508), g_app_system_font_handles[1]);
        for (i = 0; i < 0x25800; ++i)
            ((unsigned char *)(unsigned long)g_FtRaceLargeWorkBufferByOffset563D40)[i] = 0;

        ft_render_configure_software_render_target(g_FtRaceLargeWorkBufferByOffset563D40, 0x140, 0x140, 0x1e0, 8);
        g_FtActiveColorLookupTableByOffset5C80A8 = g_FtColorLookupTableByOffset525E64;
        ft_gfx_append_region_node(147 - text_width / 2, 0, text_width, 1, 0);
        ft_gfx_render_region_node_chain_to_buffer(g_FtRaceLargeWorkBufferByOffset563D40, 0x140);
        ft_gfx_reset_region_node_chain();
        FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
        ft_render_lft_text(FT_RESULTS_LOCALIZED30(g_FtString00495508), g_app_system_font_handles[1], 160, 13);
        FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;

        (void)ft_render_measure_lft_text_width(FT_RESULTS_LOCALIZED50(g_app_press_return_to_continue_text[0]), g_app_system_font_handles[6]);
        FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 1;
        ft_render_lft_text(FT_RESULTS_LOCALIZED50(g_app_press_return_to_continue_text[0]), g_app_system_font_handles[6], 160, 412);
        FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 0;
        ft_render_configure_software_render_target(g_FtRaceLargeWorkBufferByOffset563D40, 0x280, 0x280, 0xf0, 8);
        FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 1;
        ft_render_lft_text(FT_RESULTS_LOCALIZED50(g_app_press_return_to_continue_text[0]), g_app_system_font_handles[7], 320, 211);
        FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 0;
        ft_render_configure_software_render_target(g_FtRaceLargeWorkBufferByOffset563D40, 0x140, 0x140, 0x1e0, 8);

        marker_resource_index = 0;
        marker_x = 0x5600;
        marker_y = 0x3000;
        for (car_index = 0; car_index < g_sim_active_car_count; ++car_index) {
            local.position_x = marker_x;
            local.position_y = marker_y;
            ft_render_software_renderer_dispatch1c(((unsigned long *)(g_FtObservedAbsoluteData_005285E0 + 276))[marker_resource_index], &local.position_x, 0);
            ++marker_resource_index;
            marker_y += 0x3c00;

            ft_gfx_append_region_node(115, 0, 40, 40 + car_index * 60, 0);
            ft_gfx_render_region_node_chain_to_buffer(g_FtRaceLargeWorkBufferByOffset563D40, 0x140);
            ft_gfx_reset_region_node_chain();
            ft_gfx_append_region_node(183, 0, 22, 40 + car_index * 60, 0);
            ft_gfx_render_region_node_chain_to_buffer(g_FtRaceLargeWorkBufferByOffset563D40, 0x140);
            ft_gfx_reset_region_node_chain();
        }

        ft_render_configure_software_render_target(g_frame_buffer, (*(long *)(unsigned char *)&g_frame_width), (*(long *)(unsigned char *)&g_frame_width), (*(long *)(unsigned char *)&g_frame_height), 8);
        g_FtActiveColorLookupTableByOffset5C80A8 = g_FtRendererStateByOffset568C34;
    }
    if (4 == g_FtRaceSetupStateByOffset5530A8) {
        long row;
        long text_width;
        long marker_y;
        long marker_resource_index;
        long qualifies;

        g_FtRaceSetupStateByOffset5530A8 = 5;
        row = 0;
        while (row < g_FtRaceParticipantProcessingCountByOffset553280) {
            for (car_index = 0; car_index < g_sim_active_car_count; ++car_index) {
                long value = *(long *)((unsigned char *)(unsigned long)g_car_state_base +
                    car_index * 0x484c + 0x3a0);
                if (value - row == 1)
                    break;
            }
            if (car_index < g_sim_active_car_count)
                local.car_map[row] = car_index;
            ++row;
        }

        text_width = ft_render_measure_lft_text_width(FT_RESULTS_LOCALIZED30(g_FtString004955C0), g_app_system_font_handles[1]);
        for (i = 0; i < 0x25800; ++i)
            ((unsigned char *)(unsigned long)g_FtRaceLargeWorkBufferByOffset563D40)[i] = 0;
        ft_render_configure_software_render_target(g_FtRaceLargeWorkBufferByOffset563D40, 0x140, 0x140, 0x1e0, 8);
        g_FtActiveColorLookupTableByOffset5C80A8 = g_FtColorLookupTableByOffset525E64;
        ft_gfx_append_region_node(147 - text_width / 2, 0, text_width, 1, 0);
        ft_gfx_render_region_node_chain_to_buffer(g_FtRaceLargeWorkBufferByOffset563D40, 0x140);
        ft_gfx_reset_region_node_chain();
        FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
        ft_render_lft_text(FT_RESULTS_LOCALIZED30(g_FtString004955C0), g_app_system_font_handles[1], 160, 13);
        FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;

        qualifies = 0;
        if (g_sim_active_car_count > 0) {
            long repeat = g_sim_active_car_count;
            long first_rank = *(long *)((unsigned char *)(unsigned long)g_car_state_base + 0x3a0);
            do {
                if (first_rank < 4 ||
                    (*(long *)((unsigned char *)(unsigned long)g_car_state_base + 0x4bec) < 4 &&
                     g_FtRaceModeByOffset55306C == 1)) {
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
                ft_render_lft_text(FT_RESULTS_LOCALIZED100(g_FtString00495F50),
                    g_app_system_font_handles[6], 160, 412);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 0;
                ft_render_configure_software_render_target(
                    g_FtRaceLargeWorkBufferByOffset563D40, 0x280, 0x280, 0xf0, 8);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 1;
                ft_render_lft_text(FT_RESULTS_LOCALIZED100(g_FtString00495F50),
                    g_app_system_font_handles[7], 320, 211);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 0;
                ft_render_configure_software_render_target(
                    g_FtRaceLargeWorkBufferByOffset563D40, 0x140, 0x140, 0x1e0, 8);
                g_game_mode7_confirm_enabled = 0;
            } else {
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 1;
                ft_render_lft_text(FT_RESULTS_LOCALIZED100(g_FtString004961A8),
                    g_app_system_font_handles[6], 160, 412);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 0;
                ft_render_configure_software_render_target(
                    g_FtRaceLargeWorkBufferByOffset563D40, 0x280, 0x280, 0xf0, 8);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 1;
                ft_render_lft_text(FT_RESULTS_LOCALIZED100(g_FtString004961A8),
                    g_app_system_font_handles[7], 320, 211);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 0;
                ft_render_configure_software_render_target(
                    g_FtRaceLargeWorkBufferByOffset563D40, 0x140, 0x140, 0x1e0, 8);
                (*(long *)g_FtObservedAbsoluteData_005A20E0) = g_app_selected_track_index + 1;
                g_game_mode7_confirm_enabled = 1;
            }
        } else {
            sprintf(local.message, FT_RESULTS_LOCALIZED50(g_app_press_return_to_continue_text[0]));
            (void)ft_render_measure_lft_text_width(local.message, g_app_system_font_handles[6]);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 1;
            ft_render_lft_text(local.message, g_app_system_font_handles[6], 160, 412);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 0;
            ft_render_configure_software_render_target(g_FtRaceLargeWorkBufferByOffset563D40, 0x280, 0x280, 0xf0, 8);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 1;
            ft_render_lft_text(local.message, g_app_system_font_handles[7], 320, 211);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 0;
            ft_render_configure_software_render_target(g_FtRaceLargeWorkBufferByOffset563D40, 0x140, 0x140, 0x1e0, 8);
            (*(long *)(g_FtObservedAbsoluteData_005285C4 + 0x4)) = 0;
            g_game_mode7_confirm_enabled = 0;
        }

        marker_y = 0x3000;
        marker_resource_index = 0;
        for (car_index = 0; car_index < g_sim_active_car_count; ++car_index) {
            local.position_x = 0x5600;
            local.position_y = marker_y;
            ft_render_software_renderer_dispatch1c(((unsigned long *)(g_FtObservedAbsoluteData_005285E0 + 276))[marker_resource_index], &local.position_x, 0);
            marker_resource_index++;
            marker_y += 0x3c00;
            ft_gfx_append_region_node(115, 0, 40, 40 + car_index * 60, 0);
            ft_gfx_render_region_node_chain_to_buffer(g_FtRaceLargeWorkBufferByOffset563D40, 0x140);
            ft_gfx_reset_region_node_chain();
            ft_gfx_append_region_node(183, 0, 22, 40 + car_index * 60, 0);
            ft_gfx_render_region_node_chain_to_buffer(g_FtRaceLargeWorkBufferByOffset563D40, 0x140);
            ft_gfx_reset_region_node_chain();
        }
        ft_render_configure_software_render_target(g_frame_buffer, (*(long *)(unsigned char *)&g_frame_width), (*(long *)(unsigned char *)&g_frame_width), (*(long *)(unsigned char *)&g_frame_height), 8);
        g_FtActiveColorLookupTableByOffset5C80A8 = g_FtRendererStateByOffset568C34;
    }
    if (g_FtRaceSetupStateByOffset5530A8 == 6) {
        long qualifies;
        long score_index;
        long pass;

        for (i = 0; i < 0x25800; ++i)
            ((unsigned char *)(unsigned long)g_FtRaceLargeWorkBufferByOffset563D40)[i] = 0;

        g_FtRaceSetupStateByOffset5530A8 = 7;
        g_game_mode7_confirm_enabled = 1;

        qualifies = 0;
        if (g_sim_active_car_count > 0) {
            long repeat = g_sim_active_car_count;
            long first_rank = *(long *)((unsigned char *)(unsigned long)g_car_state_base + 0x3a0);
            do {
                if (first_rank < 4 ||
                    (*(long *)((unsigned char *)(unsigned long)g_car_state_base + 0x4bec) < 4 &&
                     g_FtRaceModeByOffset55306C == 1)) {
                    qualifies = 1;
                }
            } while (--repeat != 0);
        }

        if (qualifies == 1) {
            *(long *)((unsigned char *)(unsigned long)g_car_state_base + 0x5d4) = 0;
            *(long *)((unsigned char *)(unsigned long)g_car_state_base + 0x4e20) = 0;
            g_game_mode7_confirm_enabled = 0;
            (*(long *)g_FtObservedAbsoluteData_0058A434) = 0;
            g_app_observed_car_index = 0;
            *(long *)((unsigned char *)(unsigned long)g_car_state_base + 0x604) = qualifies;
            if (g_FtRaceModeByOffset55306C == qualifies)
                *(long *)((unsigned char *)(unsigned long)g_car_state_base + 0x4e50) = qualifies;

            /* Reset the first six thresholds of both tiers; the original
             * walks the [2][10] table with one pointer and a pointer test. */
            {
                long *threshold;
                threshold = ((long (*)[10])g_FtOpaqueZeroFillRegion_005A2070)[0];
                do {
                    threshold[0] = 100;
                    threshold[10] = 100;
                    threshold++;
                } while (threshold < ((long (*)[10])g_FtOpaqueZeroFillRegion_005A2070)[0] + 6);
            }

            /* Original stores scores one DWORD after the nominal base. */
            for (score_index = 0; score_index < g_sim_active_car_count; ++score_index) {
                int rank = *(long *)((unsigned char *)(unsigned long)g_car_state_base + score_index * 0x484c + 0x3a0);
                ((long *)(g_FtObservedAbsoluteData_00525E68 + 0x4))[score_index + 1] = score_index;
                ((long *)g_FtObservedAbsoluteData_0055303C)[score_index + 1] =
                    ((long *)(g_FtObservedInitializedBlock_004929F8 + 0x1c))[rank] + ((long *)g_FtObservedAbsoluteData_00563D00)[score_index];
            }

            /* Stable bubble sort in descending score order, swapping order indices. */
            pass = g_sim_active_car_count;
            while (pass >= 0) {
                if (g_sim_active_car_count > 1) {
                    long j;
                    for (j = 1; g_sim_active_car_count > j; ++j) {
                        if (((long *)g_FtObservedAbsoluteData_0055303C)[j] < ((long *)g_FtObservedAbsoluteData_0055303C)[j + 1]) {
                            int tmp_score = ((long *)g_FtObservedAbsoluteData_0055303C)[j];
                            long tmp_order = ((long *)(g_FtObservedAbsoluteData_00525E68 + 0x4))[j + 1];
                            ((long *)g_FtObservedAbsoluteData_0055303C)[j] = ((long *)g_FtObservedAbsoluteData_0055303C)[j + 1];
                            ((long *)g_FtObservedAbsoluteData_0055303C)[j + 1] = tmp_score;
                            ((long *)(g_FtObservedAbsoluteData_00525E68 + 0x4))[j + 1] = ((long *)(g_FtObservedAbsoluteData_00525E68 + 0x4))[j];
                            ((long *)(g_FtObservedAbsoluteData_00525E68 + 0x4))[j] = tmp_order;
                        }
                    }
                }
                --pass;
            }

            if (((long *)(g_FtObservedAbsoluteData_00525E68 + 0x4))[1] == 0 && g_FtRaceModeByOffset55306C == 0) {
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
    if (g_FtRaceSetupStateByOffset5530A8 > 0 && g_FtRaceParticipantProcessingCountByOffset553280 > (*(long *)g_FtObservedAbsoluteData_00553070)) {
        long row;
        long score_index;

        /* Build local score/order arrays. */
        for (score_index = 0; score_index < g_sim_active_car_count; ++score_index) {
            long rank = *(long *)((unsigned char *)(unsigned long)g_car_state_base +
                score_index * 0x484c + 0x3a0);
            local.scores[score_index] =
                ((long *)(g_FtObservedInitializedBlock_004929F8 + 0x1c))[rank] + ((long *)g_FtObservedAbsoluteData_00563D00)[score_index];
            local.car_map[score_index] = score_index;
        }

        if (g_FtRaceParticipantProcessingCountByOffset553280 > (*(long *)g_FtObservedAbsoluteData_00553070) && g_FtRaceSetupStateByOffset5530A8 == 5) {
            long pass;
            pass = g_sim_active_car_count;
            while (pass >= 0) {
                if (g_sim_active_car_count > 1) {
                    long byte_offset;
                    long inner;
                    byte_offset = 4;
                    inner = g_sim_active_car_count - 1;
                    do {
                        if (*(long *)((unsigned char *)local.scores + byte_offset - 4) <
                            *(long *)((unsigned char *)local.scores + byte_offset)) {
                            int score_tmp;
                            long car_tmp;
                            score_tmp = *(long *)((unsigned char *)local.scores + byte_offset - 4);
                            car_tmp = *(long *)((unsigned char *)local.car_map + byte_offset);
                            *(long *)((unsigned char *)local.scores + byte_offset - 4) =
                                *(long *)((unsigned char *)local.scores + byte_offset);
                            *(long *)((unsigned char *)local.scores + byte_offset) = score_tmp;
                            *(long *)((unsigned char *)local.car_map + byte_offset) =
                                *(long *)((unsigned char *)local.car_map + byte_offset - 4);
                            *(long *)((unsigned char *)local.car_map + byte_offset - 4) = car_tmp;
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
            long participant_offset;
            long selected_car;

            /* A failed search leaves selected_car == g_sim_active_car_count. */
            if (g_FtCdTrackSelectionByOffset527F6C != 3) {
                for (selected_car = 0; selected_car < g_sim_active_car_count; ++selected_car) {
                    long order = *(long *)((unsigned char *)(unsigned long)g_car_state_base +
                        selected_car * 0x484c + 0x3a0);
                    if (order - row == 1)
                        break;
                }
                if (g_sim_active_car_count <= selected_car && (*(long *)g_FtObservedAbsoluteData_00553068) != 1) {
                    ++row;
                    continue;
                }

                ft_render_configure_software_render_target(
                    g_FtRaceLargeWorkBufferByOffset563D40, 0x140, 0x140, 0x1e0, 8);
                g_FtActiveColorLookupTableByOffset5C80A8 = g_FtColorLookupTableByOffset525E64;
            if (g_FtRaceSetupStateByOffset5530A8 == 1) {
                if ((*(long *)g_FtObservedAbsoluteData_00553068) == 0) {
                    participant_offset = selected_car * 0x4c;
                    /* The marker consumes this X word; frame_pad is unrelated. */
                    local.position_x = 256;
                    if (row & 1) local.position_x = 68864;
                    local.position_y = row * 0x3c00 + 0x2500;
                    ft_render_software_renderer_dispatch1c(
                        ((unsigned long *)(g_FtObservedAbsoluteData_005285E0 + 300))[*(long *)((unsigned char *)(unsigned long)
                            g_race_participant_base + participant_offset)],
                        &local.position_x, 0);
                    sprintf(local.message, "%s",
                        (char *)(unsigned long)g_race_participant_base +
                        participant_offset + 0x3c);
                    FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
                    y = row * 60 + 52;
                    ft_render_lft_text(local.message, g_app_system_font_handles[1], 113, y);
                    FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;
                    sprintf(local.message, "%s",
                        ft_app_format_race_time(*(double *)((unsigned char *)(unsigned long)
                            g_car_state_base + selected_car * 0x484c + 0x3a4)));
                    FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
                    ft_render_lft_text(local.message, g_app_system_font_handles[1], 206, y);
                } else {
                    /* Ghost/reference comparison path.  The original reuses
                     * the row itself as the 0/1 ordering decision. */
                    row = 0;
                    if ((double)(*(long *)g_FtObservedAbsoluteData_00525E44) * 0.01 <=
                        *(double *)((unsigned char *)(unsigned long)g_car_state_base + 0x3a4))
                        row = 1;

                    local.position_x = 0x100;
                    if (row & 1)
                        local.position_x = 0x10d00;
                    local.position_y = row * 0x3c00 + 0x2500;
                    ft_render_software_renderer_dispatch1c(
                        ((unsigned long *)(g_FtObservedAbsoluteData_005285E0 + 300))[*(long *)(unsigned long)
                            g_race_participant_base], &local.position_x, 0);
                    sprintf(local.message, "%s",
                        (char *)(unsigned long)g_race_participant_base + 0x3c);
                    y = row * 60 + 52;
                    FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
                    ft_render_lft_text(local.message, g_app_system_font_handles[1], 113, y);
                    FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;
                    sprintf(local.message, "%s",
                        ft_app_format_race_time(*(double *)((unsigned char *)(unsigned long)
                            g_car_state_base + 0x3a4)));
                    FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
                    ft_render_lft_text(local.message, g_app_system_font_handles[1], 206, y);
                    FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;

                    row ^= 1;
                    local.position_x = 0x100;
                    if (row & 1)
                        local.position_x = 0x10d00;
                    local.position_y = row * 0x3c00 + 0x2500;
                    ft_render_software_renderer_dispatch1c(
                        (*(unsigned long *)(g_FtObservedAbsoluteData_005285E0 + 344)), &local.position_x, 0);
                    sprintf(local.message, "%s",
                        ((char *)g_FtObservedAbsoluteData_0058A450));
                    FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
                    y = row * 60 + 52;
                    ft_render_lft_text(local.message, g_app_system_font_handles[1], 113, y);
                    FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;
                    sprintf(local.message, "%s",
                        ft_app_format_race_time((double)(*(long *)g_FtObservedAbsoluteData_00525E44) *
                            0.01));
                    FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
                    ft_render_lft_text(local.message, g_app_system_font_handles[1], 206, y);
                }
                /* Each state branch restores the frame target itself; a
                 * state outside 1/3/5 leaves the work buffer selected, as in
                 * the original.  The shared align reset after the inner
                 * if/else keeps this ft_render_lft_text call distinct from the
                 * one shared by states 3/5 and the selection path. */
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;
                ft_render_configure_software_render_target(g_frame_buffer, (*(long *)(unsigned char *)&g_frame_width),
                    (*(long *)(unsigned char *)&g_frame_width), (*(long *)(unsigned char *)&g_frame_height), 8);
                g_FtActiveColorLookupTableByOffset5C80A8 = g_FtRendererStateByOffset568C34;
            } else if (g_FtRaceSetupStateByOffset5530A8 == 3) {
                long rank;
                local.position_x = 0x2200;
                if (row & 1)
                    local.position_x = 0xeb00;
                local.position_y = row * 0x3c00 + 0x2500;
                participant_offset = 0x4c * selected_car;
                ft_render_software_renderer_dispatch1c(
                    ((unsigned long *)(g_FtObservedAbsoluteData_005285E0 + 300))[*(long *)((unsigned char *)(unsigned long)g_race_participant_base + participant_offset)],
                    &local.position_x, 0);
                sprintf(local.message, "%s",
                    (char *)(unsigned long)g_race_participant_base + participant_offset + 0x3c);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
                y = row * 60 + 52;
                ft_render_lft_text(local.message, g_app_system_font_handles[1], 147, y);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;
                rank = *(long *)((unsigned char *)(unsigned long)g_car_state_base +
                    selected_car * 0x484c + 0x3a0);
                sprintf(local.message, "%d", ((long *)(g_FtObservedInitializedBlock_004929F8 + 0x1c))[rank]);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
                ft_render_lft_text(local.message, g_app_system_font_handles[1], 207, y);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;
                ft_render_configure_software_render_target(g_frame_buffer, (*(long *)(unsigned char *)&g_frame_width),
                    (*(long *)(unsigned char *)&g_frame_width), (*(long *)(unsigned char *)&g_frame_height), 8);
                g_FtActiveColorLookupTableByOffset5C80A8 = g_FtRendererStateByOffset568C34;
            } else if (g_FtRaceSetupStateByOffset5530A8 == 5) {
                long mapped_car;
                local.position_x = 0x2200;
                if (row & 1)
                    local.position_x = 0xeb00;
                local.position_y = row * 0x3c00 + 0x2500;
                mapped_car = local.car_map[row];
                participant_offset = mapped_car * 0x4c;
                ft_render_software_renderer_dispatch1c(
                    ((unsigned long *)(g_FtObservedAbsoluteData_005285E0 + 300))[*(long *)((unsigned char *)(unsigned long)g_race_participant_base + participant_offset)],
                    &local.position_x, 0);
                sprintf(local.message, "%s",
                    (char *)(unsigned long)g_race_participant_base + participant_offset + 0x3c);
                y = row * 60 + 52;
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
                ft_render_lft_text(local.message, g_app_system_font_handles[1], 147, y);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;
                sprintf(local.message, "%d", local.scores[row]);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
                ft_render_lft_text(local.message, g_app_system_font_handles[1], 207, y);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;
                ft_render_configure_software_render_target(g_frame_buffer, (*(long *)(unsigned char *)&g_frame_width),
                    (*(long *)(unsigned char *)&g_frame_width), (*(long *)(unsigned char *)&g_frame_height), 8);
                g_FtActiveColorLookupTableByOffset5C80A8 = g_FtRendererStateByOffset568C34;
            }
            } else {
                for (selected_car = 0; selected_car < g_sim_active_car_count; ++selected_car) {
                    long order = *(long *)((unsigned char *)(unsigned long)g_car_state_base +
                        selected_car * 0x484c + 0x3a0);
                    if (order + row == 6)
                        break;
                }
                if (g_sim_active_car_count <= selected_car) {
                    ++row;
                    continue;
                }

                ft_render_configure_software_render_target(
                    g_FtRaceLargeWorkBufferByOffset563D40, 0x140, 0x140, 0x1e0, 8);
                g_FtActiveColorLookupTableByOffset5C80A8 = g_FtColorLookupTableByOffset525E64;
                local.position_x = 0x3b00;
                if ((row & 1) == 0)
                    local.position_x = 0xd300;
                local.position_y = 0x15100 - row * 0x3c00;
                participant_offset = selected_car * 0x4c;
                ft_render_software_renderer_dispatch1c(
                    ((unsigned long *)(g_FtObservedAbsoluteData_005285E0 + 300))[*(long *)((unsigned char *)(unsigned long)
                        g_race_participant_base + participant_offset)],
                    &local.position_x, 0);
                sprintf(local.message, "%s",
                    (char *)(unsigned long)g_race_participant_base +
                    participant_offset + 0x3c);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
                ft_render_lft_text(local.message, g_app_system_font_handles[1],
                    0xad, 0x160 - row * 60);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;
                ft_render_configure_software_render_target(g_frame_buffer, (*(long *)(unsigned char *)&g_frame_width),
                    (*(long *)(unsigned char *)&g_frame_width), (*(long *)(unsigned char *)&g_frame_height), 8);
                g_FtActiveColorLookupTableByOffset5C80A8 = g_FtRendererStateByOffset568C34;
            }

            ++row;
        }
        (*(long *)g_FtObservedAbsoluteData_00553070) = g_FtRaceParticipantProcessingCountByOffset553280;
    }


    /* Maintain per-track race/lap record tables for eligible local cars. */
    local.scores[0] = 0;
    i = 0; /* car byte offset, held in a in the original */
    while (local.scores[0] < g_sim_active_car_count) {
        long record_car = local.scores[0];
        if (*(long *)((unsigned char *)(unsigned long)g_car_state_base + i + 0x528) == 1 &&
            0 == g_PerCarRecordProcessed[record_car] &&
            *(long *)((unsigned char *)(unsigned long)g_race_participant_base + 4) == 0 &&
            (record_car == 0 || (record_car == 1 && g_FtRaceModeByOffset55306C == 1))) {
            char *record_name = ((char *)&g_settings_race.participant_names[0][0]) + record_car * 15;
            g_PerCarRecordProcessed[record_car] = 1;
            FT_RESULTS_INSERT_RECORD_DIRECT(
                *(double *)((unsigned char *)(unsigned long)g_car_state_base + i + 0x3a4),
                &g_settings_race.track_records[g_app_selected_track_index].race, record_name);
            FT_RESULTS_INSERT_RECORD_DIRECT(
                *(double *)((unsigned char *)(unsigned long)g_car_state_base + i + 0x3bc),
                &g_settings_race.track_records[g_app_selected_track_index].lap, record_name);
            FT_RESULTS_INSERT_RECORD_DIRECT(
                *(double *)((unsigned char *)(unsigned long)g_car_state_base + i + 0x3c4),
                &g_settings_race.track_records[g_app_selected_track_index].lap, record_name);
            FT_RESULTS_INSERT_RECORD_DIRECT(
                *(double *)((unsigned char *)(unsigned long)g_car_state_base + i + 0x3cc),
                &g_settings_race.track_records[g_app_selected_track_index].lap, record_name);
        }
        ++local.scores[0];
        i += 0x484c;
    }

    /* Original pre-tail layout selection.  These values remain live through
     * states 7/8 and feed the common card compositor at the end. */
    if (g_graphics_mode_selection == 0) {
        local.scores[0] = 25;
        tail_y = 45;
    } else {
        local.scores[0] = 40;
        tail_y = 80;
    }

    if (g_FtRaceSetupStateByOffset5530A8 > 0 && g_FtRaceSetupStateByOffset5530A8 < 6 &&
        (*(long *)(g_FtObservedAbsoluteData_0054F974 + 0x4)) == 1) {
        ft_gfx_composite_indexed_rect_with_lookup(
            g_FtRaceLargeWorkBufferByOffset563D40, 0, 8, 320, 37,
            g_frame_buffer, (*(long *)(unsigned char *)&g_frame_width) / 2 - 160, 0,
            g_FtRendererStateByOffset568C34, 320, (*(long *)(unsigned char *)&g_frame_width));

        if (g_graphics_mode_selection == 0) {
            ft_gfx_composite_indexed_rect_with_lookup(
                g_FtRaceLargeWorkBufferByOffset563D40, 0, 412, 320, 420,
                g_frame_buffer, (*(long *)(unsigned char *)&g_frame_width) / 2 - 160,
                (*(long *)(unsigned char *)&g_frame_height) - 8,
                g_FtRendererStateByOffset568C34, 320, (*(long *)(unsigned char *)&g_frame_width));
        } else {
            ft_gfx_composite_indexed_rect_with_lookup(
                g_FtRaceLargeWorkBufferByOffset563D40, 0, 211, 640, 227,
                g_frame_buffer, (*(long *)(unsigned char *)&g_frame_width) / 2 - 320,
                (*(long *)(unsigned char *)&g_frame_height) - 16,
                g_FtRendererStateByOffset568C34, 640, (*(long *)(unsigned char *)&g_frame_width));
        }
    }

    if (g_FtRaceSetupStateByOffset5530A8 > 5 && g_FtRaceSetupStateByOffset5530A8 < 8) {
        /* State 7: qualification/championship transition.  A rank >= 4 takes
         * the retry/quit path; a top-three result continues into the
         * championship celebration path. */
        long top_three;

        top_three = 0;
        if (*(long *)((unsigned char *)(unsigned long)g_car_state_base + 0x3a0) < 4)
            top_three = 1;
        if (top_three == 0) {
            if (0 >= g_FtRaceParticipantCountByOffset552F28 &&
                g_app_simulation_threshold_reached == 0 && g_FtRaceStateFlagByOffset563DA8 == 0) {
                local.position_x = ((*(long *)(unsigned char *)&g_frame_width) / 2 - 76) << 8;
                local.position_y = (long)(
                    (sin((*(double *)(g_track_region_name + 0x28))) * (double)(*(long *)(unsigned char *)&g_frame_height) * 0.6 - 51.0) *
                    256.0);
                ft_render_software_renderer_dispatch1c(
                    (*(unsigned long *)(g_FtObservedAbsoluteData_005285E0 + 436)), &local.position_x, 0);
            } else {
                char *quit_buffer;
                char *retry_buffer;

                /* The original clears only the central 320x110 strip. */
                i = 0x2580;
                while (i < 0xaf00) {
                    car_index = 0;
                    while (car_index < 0x140) {
                        ((unsigned char *)(unsigned long)g_FtRaceLargeWorkBufferByOffset563D40)[i + car_index] = 0;
                        ++car_index;
                    }
                    i += 0x140;
                }

                ft_render_configure_software_render_target(
                    g_FtRaceLargeWorkBufferByOffset563D40, 0x140, 0x140, (*(long *)(unsigned char *)&g_frame_height), 8);
                g_FtActiveColorLookupTableByOffset5C80A8 = g_FtColorLookupTableByOffset525E64;

                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 1;
                sprintf(local.message, FT_RESULTS_LOCALIZED100(g_FtString00496400[0][0]));
                ft_render_lft_text(local.message, g_app_system_font_handles[7], 160, 40);
                sprintf(local.message, FT_RESULTS_LOCALIZED100(g_FtString00496400[0][1]));
                ft_render_lft_text(local.message, g_app_system_font_handles[7], 160, 55);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 0;

                retry_buffer = local.retry_text;
                quit_buffer = local.quit_text;
                sprintf(retry_buffer, FT_RESULTS_LOCALIZED210(g_app_localized_pause_menu_texts[0][4]));
                i = ft_render_measure_lft_text_width(retry_buffer, g_app_system_font_handles[1]);
                ft_gfx_append_region_node(50, 0, i, 80, 0);
                sprintf(quit_buffer, FT_RESULTS_LOCALIZED210(g_app_localized_pause_menu_texts[0][2]));
                i = ft_render_measure_lft_text_width(quit_buffer, g_app_system_font_handles[1]);
                ft_gfx_append_region_node(50, 1, i, 80, 0);
                ft_gfx_render_region_node_chain_to_buffer(g_FtRaceLargeWorkBufferByOffset563D40, 0x140);
                ft_gfx_reset_region_node_chain();

                ft_render_lft_text(retry_buffer,
                    (*(long *)g_FtObservedAbsoluteData_0054F988) == 0 ? g_app_system_font_handles[1] : g_app_system_font_handles[0],
                    64, 92);
                ft_render_lft_text(quit_buffer,
                    (*(long *)g_FtObservedAbsoluteData_0054F988) == 1 ? g_app_system_font_handles[1] : g_app_system_font_handles[0],
                    64, 111);

                /* Participant choice markers follow the retry-label width. */
                i = ft_render_measure_lft_text_width(retry_buffer, g_app_system_font_handles[1]);
                car_index = 0;
                while (car_index < g_FtRaceParticipantCountByOffset552F28) {
                    local.position_x = (i + 90 + car_index * 25) << 8;
                    local.position_y = 0x5800;
                    ft_render_software_renderer_dispatch1c(
                        (*(unsigned long *)(g_FtObservedAbsoluteData_005285E0 + 0x208)), &local.position_x, 0);
                    ++car_index;
                }

                ft_render_configure_software_render_target(
                    g_frame_buffer, (*(long *)(unsigned char *)&g_frame_width), (*(long *)(unsigned char *)&g_frame_width), (*(long *)(unsigned char *)&g_frame_height), 8);
                g_FtActiveColorLookupTableByOffset5C80A8 = g_FtRendererStateByOffset568C34;
                ft_gfx_composite_indexed_rect_with_lookup(
                    g_FtRaceLargeWorkBufferByOffset563D40, 0, 30, 319, 140,
                    g_frame_buffer,
                    (*(long *)(unsigned char *)&g_frame_width) / 2 - 160,
                    (*(long *)(unsigned char *)&g_frame_height) / 2 - 70,
                    g_FtRendererStateByOffset568C34, 0x140, (*(long *)(unsigned char *)&g_frame_width));
            }
        } else if (top_three == 1) {
            /* Top-three qualification / championship celebration. */
            local.position_x = ((*(long *)(unsigned char *)&g_frame_width) / 2 - 108) << 8;
            local.position_y = (long)((double)(*(long *)(unsigned char *)&g_frame_height) * 102.4);
            (*(float *)g_FtObservedAbsoluteData_00563D70) = (float)(
                *(long *)((unsigned char *)(unsigned long)g_car_state_base + 0x5d4) * 0.04);
            (*(float *)(g_FtObservedAbsoluteData_00563D70 + 0x4)) = 0.0f;

            if (g_race_render_configuration_index_table[24] == 0) {
                ft_audio_play_cd_audio_track(8);
                g_race_render_configuration_index_table[24] = 1;
            }

            if (((long *)(g_FtObservedAbsoluteData_00525E68 + 0x4))[1] == 0 ||
                (((long *)(g_FtObservedAbsoluteData_00525E68 + 0x4))[1] == 1 && g_FtRaceModeByOffset55306C == 1)) {
                if (*(long *)((unsigned char *)(unsigned long)g_car_state_base + 0x5d4) < 25) {
                    ft_render_software_renderer_dispatch1c(
                        ((unsigned long *)(g_FtObservedAbsoluteData_005285E0 + 472))[g_sim_opponent_configuration_index * 3 + 0],
                        &local.position_x, &(*(float *)g_FtObservedAbsoluteData_00563D70));
                } else {
                    ft_render_software_renderer_dispatch1c(
                        ((unsigned long *)(g_FtObservedAbsoluteData_005285E0 + 472))[g_sim_opponent_configuration_index * 3 + 0],
                        &local.position_x, 0);
                }
            } else if (((long *)(g_FtObservedAbsoluteData_00525E68 + 0x4))[2] == 0 ||
                (((long *)(g_FtObservedAbsoluteData_00525E68 + 0x4))[2] == 1 && g_FtRaceModeByOffset55306C == 1)) {
                if (*(long *)((unsigned char *)(unsigned long)g_car_state_base + 0x5d4) < 25) {
                    ft_render_software_renderer_dispatch1c(
                        ((unsigned long *)(g_FtObservedAbsoluteData_005285E0 + 472))[g_sim_opponent_configuration_index * 3 + 1],
                        &local.position_x, &(*(float *)g_FtObservedAbsoluteData_00563D70));
                } else {
                    ft_render_software_renderer_dispatch1c(
                        ((unsigned long *)(g_FtObservedAbsoluteData_005285E0 + 472))[g_sim_opponent_configuration_index * 3 + 1],
                        &local.position_x, 0);
                }
            } else if (((long *)(g_FtObservedAbsoluteData_00525E68 + 0x4))[3] == 0 ||
                (((long *)(g_FtObservedAbsoluteData_00525E68 + 0x4))[3] == 1 && g_FtRaceModeByOffset55306C == 1)) {
                if (*(long *)((unsigned char *)(unsigned long)g_car_state_base + 0x5d4) < 25) {
                    ft_render_software_renderer_dispatch1c(
                        ((unsigned long *)(g_FtObservedAbsoluteData_005285E0 + 472))[g_sim_opponent_configuration_index * 3 + 2],
                        &local.position_x, &(*(float *)g_FtObservedAbsoluteData_00563D70));
                } else {
                    ft_render_software_renderer_dispatch1c(
                        ((unsigned long *)(g_FtObservedAbsoluteData_005285E0 + 472))[g_sim_opponent_configuration_index * 3 + 2],
                        &local.position_x, 0);
                }
            }

            sprintf(local.message, FT_RESULTS_LOCALIZED245(g_FtString00496988[0][0]));
            ft_render_lft_text(local.message, g_app_system_font_handles[7],
                (*(long *)(unsigned char *)&g_frame_width) / 2 - 68,
                (long)((double)(*(long *)(unsigned char *)&g_frame_height) * 0.4 - 45.0));

            sprintf(local.message, FT_RESULTS_LOCALIZED245(g_FtString00496988[0][1]));
            ft_render_lft_text(local.message, g_app_system_font_handles[7],
                (*(long *)(unsigned char *)&g_frame_width) / 2 - 68,
                (long)((double)(*(long *)(unsigned char *)&g_frame_height) * 0.4 - 22.0));

            sprintf(local.message,
                FT_RESULTS_LOCALIZED245(g_FtString00496988[0][2]),
                FT_RESULTS_LEAGUE_NAME(g_FtString00496658[0][0], g_sim_opponent_configuration_index));
            ft_render_lft_text(local.message, g_app_system_font_handles[7],
                (*(long *)(unsigned char *)&g_frame_width) / 2 - 68,
                (long)((double)(*(long *)(unsigned char *)&g_frame_height) * 0.4 - 5.0));

            i = ((long *)(g_FtObservedInitializedBlock_004929F8 + 0x1c))[
                *(long *)((unsigned char *)(unsigned long)g_car_state_base + 0x3a0)] +
                ((long *)g_FtObservedAbsoluteData_00563D00)[0];
            if (((long *)(g_FtObservedAbsoluteData_00525E68 + 0x4))[1] == 0)
                sprintf(local.message, FT_RESULTS_LOCALIZED245(g_FtString00496988[0][3]), i);
            else if (((long *)(g_FtObservedAbsoluteData_00525E68 + 0x4))[2] == 0)
                sprintf(local.message, FT_RESULTS_LOCALIZED245(g_FtString00496988[0][4]), i);
            else if (((long *)(g_FtObservedAbsoluteData_00525E68 + 0x4))[3] == 0)
                sprintf(local.message, FT_RESULTS_LOCALIZED245(g_FtString00496988[0][5]), i);
            ft_render_lft_text(local.message, g_app_system_font_handles[7],
                (*(long *)(unsigned char *)&g_frame_width) / 2 - 68,
                (long)((double)(*(long *)(unsigned char *)&g_frame_height) * 0.4 + 15.0));

            sprintf(local.message, FT_RESULTS_LOCALIZED245(g_FtString00496988[0][6]), i);
            ft_render_lft_text(local.message, g_app_system_font_handles[7],
                (*(long *)(unsigned char *)&g_frame_width) / 2 - 68,
                (long)((double)(*(long *)(unsigned char *)&g_frame_height) * 0.4 + 35.0));

            if (g_FtRaceModeByOffset55306C == 0) {
                if (((long *)(g_FtObservedAbsoluteData_00525E68 + 0x4))[1] != 0 &&
                    !(((long *)(g_FtObservedAbsoluteData_00525E68 + 0x4))[1] == 1 && g_FtRaceModeByOffset55306C == 1)) {
                    FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 1;
                    sprintf(local.message, FT_RESULTS_LOCALIZED70(g_app_gold_statue_requirement_line1[0][0]));
                    ft_render_lft_text(local.message, g_app_system_font_handles[7],
                        (*(long *)(unsigned char *)&g_frame_width) / 2,
                        (long)((double)(*(long *)(unsigned char *)&g_frame_height) * 0.4 + 65.0));
                    sprintf(local.message, FT_RESULTS_LOCALIZED70(g_app_gold_statue_requirement_line1[0][1]));
                    ft_render_lft_text(local.message, g_app_system_font_handles[7],
                        (*(long *)(unsigned char *)&g_frame_width) / 2,
                        (long)((double)(*(long *)(unsigned char *)&g_frame_height) * 0.4 + 80.0));
                    FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 0;
                } else if (g_sim_opponent_configuration_index < 3) {
                    FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 1;
                    sprintf(local.message,
                        FT_RESULTS_LOCALIZED40(g_app_try_league_message_format),
                        FT_RESULTS_LEAGUE_NAME(g_FtString00496658[0][1], g_sim_opponent_configuration_index));
                    ft_render_lft_text(local.message, g_app_system_font_handles[7],
                        (*(long *)(unsigned char *)&g_frame_width) / 2,
                        (long)((double)(*(long *)(unsigned char *)&g_frame_height) * 0.4 + 75.0));
                    FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 0;
                }
            }

            if (g_graphics_mode_selection == 0) {
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 1;
                ft_render_lft_text(FT_RESULTS_LOCALIZED50(g_app_press_return_to_continue_text[0]), g_app_system_font_handles[6],
                    (*(long *)(unsigned char *)&g_frame_width) / 2, (*(long *)(unsigned char *)&g_frame_height) - 10);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 0;
            } else {
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 1;
                ft_render_lft_text(FT_RESULTS_LOCALIZED50(g_app_press_return_to_continue_text[0]), g_app_system_font_handles[7],
                    (*(long *)(unsigned char *)&g_frame_width) / 2, (*(long *)(unsigned char *)&g_frame_height) - 20);
                FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 0;
            }

            /* Six celebration-particle slots.  The original updates their state
             * here but does not dispatch a draw call in this loop. */
            i = 0;
            while (i < 6) {
                if (12 < ((long *)g_FtOpaqueZeroFillRegion_005A2070)[i] &&
                    *(long *)((unsigned char *)(unsigned long)g_car_state_base + 0x5d4) < 20) {
                    local.car_map[0] =
                        (*(long *)((unsigned char *)(unsigned long)g_race_participant_base + 0x34) -
                         *(long *)((unsigned char *)(unsigned long)g_race_participant_base + 0x2c)) / 2 +
                        *(long *)((unsigned char *)(unsigned long)g_race_participant_base + 0x2c);
                    ((long *)g_FtOpaqueZeroFillRegion_00552D90)[i] = (long)(
                        (ft_math_draw_random_unit() * 90.0 - 45.0) *
                        (*(float *)g_FtObservedAbsoluteData_00563D70) + (double)local.car_map[0]);

                    local.car_map[0] =
                        (*(long *)((unsigned char *)(unsigned long)g_race_participant_base + 0x38) -
                         *(long *)((unsigned char *)(unsigned long)g_race_participant_base + 0x30)) / 2;
                    ((long *)(g_FtOpaqueZeroFillRegion_00552D90 + 0x60))[i] = (long)(
                        (ft_math_draw_random_unit() * 90.0 - 45.0) *
                        (*(float *)g_FtObservedAbsoluteData_00563D70) + (double)local.car_map[0]);

                    if (((long *)g_FtOpaqueZeroFillRegion_005A2070)[i] >= 100)
                        ((long *)g_FtOpaqueZeroFillRegion_005A2070)[i] =
                            (long)(ft_math_draw_random_unit() * 12.0);
                    else
                        ((long *)g_FtOpaqueZeroFillRegion_005A2070)[i] = 0;
                }

                if (13 > ((long *)g_FtOpaqueZeroFillRegion_005A2070)[i]) {
                    (*(float *)(g_FtObservedAbsoluteData_00563D70 + 0x4)) = 0.0f;
                    local.position_x = ((long *)g_FtOpaqueZeroFillRegion_00552D90)[i] << 8;
                    (*(float *)g_FtObservedAbsoluteData_00563D70) = 0.5f;
                    local.position_y = ((long *)(g_FtOpaqueZeroFillRegion_00552D90 + 0x60))[i] << 8;
                }
                i++;
            }
        }
    }

    if (g_FtRaceSetupStateByOffset5530A8 == 8) {
        /* Alternate TOTAL SCORE presentation used by the two-player/result
         * path.  The original reuses the preinitialised car_map DWORDs as
         * scratch constants and geometry temporaries. */
        for (i = 0; i < 0x25800; ++i)
            ((unsigned char *)(unsigned long)g_FtRaceLargeWorkBufferByOffset563D40)[i] = 0;

        ft_render_configure_software_render_target(g_FtRaceLargeWorkBufferByOffset563D40, 0x140, 0x140, 0x1e0, 8);
        g_FtActiveColorLookupTableByOffset5C80A8 = g_FtColorLookupTableByOffset525E64;

        i = ft_render_measure_lft_text_width(FT_RESULTS_LOCALIZED30(g_FtString004955C0), g_app_system_font_handles[1]);
        ft_gfx_append_region_node(147 - i / 2, 0, i, 1, 0);
        ft_gfx_render_region_node_chain_to_buffer(g_FtRaceLargeWorkBufferByOffset563D40, 0x140);
        ft_gfx_reset_region_node_chain();
        FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
        ft_render_lft_text(FT_RESULTS_LOCALIZED30(g_FtString004955C0), g_app_system_font_handles[1], 160, 13);
        FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;

        /* Build a score array and a parallel car-order array. */
        car_index = 0;
        while (car_index < g_sim_active_car_count) {
            long rank;
            rank = *(long *)((unsigned char *)(unsigned long)g_car_state_base +
                car_index * 0x484c + 0x3a0);
            ((long *)(g_FtObservedAbsoluteData_00525E68 + 0x8))[car_index] = car_index;
            ((long *)(g_FtObservedAbsoluteData_0055303C + 0x4))[car_index] =
                ((long *)(g_FtObservedInitializedBlock_004929F8 + 0x1c))[rank] + ((long *)g_FtObservedAbsoluteData_00563D00)[car_index];
            ++car_index;
        }

        /* Stable descending bubble sort, exactly matching the two parallel
         * arrays manipulated by the original state-8 block. */
        i = g_sim_active_car_count;
        while (i >= 0) {
            car_index = g_sim_active_car_count;
            if (car_index > 1) {
                long byte_offset;
                byte_offset = 4;
                --car_index;
                do {
                    if (*(long *)((unsigned char *)((long *)(g_FtObservedAbsoluteData_0055303C + 0x4)) + byte_offset - 4) <
                        *(long *)((unsigned char *)((long *)(g_FtObservedAbsoluteData_0055303C + 0x4)) + byte_offset)) {
                        long score_tmp;
                        long order_tmp;
                        order_tmp = *(long *)((unsigned char *)((long *)(g_FtObservedAbsoluteData_00525E68 + 0x8)) + byte_offset);
                        score_tmp = *(long *)((unsigned char *)((long *)(g_FtObservedAbsoluteData_0055303C + 0x4)) + byte_offset - 4);
                        *(long *)((unsigned char *)((long *)(g_FtObservedAbsoluteData_0055303C + 0x4)) + byte_offset - 4) =
                            *(long *)((unsigned char *)((long *)(g_FtObservedAbsoluteData_0055303C + 0x4)) + byte_offset);
                        *(long *)((unsigned char *)((long *)(g_FtObservedAbsoluteData_0055303C + 0x4)) + byte_offset) = score_tmp;
                        *(long *)((unsigned char *)((long *)(g_FtObservedAbsoluteData_00525E68 + 0x8)) + byte_offset) =
                            *(long *)((unsigned char *)((long *)(g_FtObservedAbsoluteData_00525E68 + 0x8)) + byte_offset - 4);
                        *(long *)((unsigned char *)((long *)(g_FtObservedAbsoluteData_00525E68 + 0x8)) + byte_offset - 4) = order_tmp;
                    }
                    byte_offset += 4;
                    --car_index;
                } while (car_index != 0);
            }
            --i;
        }

        /* Height-derived anchors are stored in the same scratch DWORDs used
         * by the original FPO frame. */
        *(long *)&local.unknown04[4] = (*(long *)(unsigned char *)&g_frame_height) / 2;
        *(long *)&local.swap_name[4] = (*(long *)(unsigned char *)&g_frame_height) / 8;

        /* Choose which of cars 0/1 is displayed first from their current
         * score contribution; the other one is displayed second. */
        {
            long rank0;
            long rank1;
            rank0 = *(long *)((unsigned char *)(unsigned long)g_car_state_base + 0x3a0);
            rank1 = *(long *)((unsigned char *)(unsigned long)g_car_state_base + 0x484c + 0x3a0);
            if (((long *)(g_FtObservedInitializedBlock_004929F8 + 0x1c))[rank0] + ((long *)g_FtObservedAbsoluteData_00563D00)[0] >=
                ((long *)(g_FtObservedInitializedBlock_004929F8 + 0x1c))[rank1] + ((long *)g_FtObservedAbsoluteData_00563D00)[1]) {
                car_index = 0;
                other_car = 1;
            } else {
                car_index = 1;
                other_car = 0;
            }
        }

        /* Original code contains two physical copies of this presentation
         * path; keep them separate to preserve branch/scheduling. */
        {
            long display_car;
            long participant_offset;
            long text_width;
            int y_anchor;

            display_car = car_index;
            if (((long *)(g_FtObservedAbsoluteData_00525E68 + 0x8))[0] == display_car) order_pos = 0;
            else if (((long *)(g_FtObservedAbsoluteData_00525E68 + 0x8))[1] == display_car) order_pos = 1;
            else if (((long *)(g_FtObservedAbsoluteData_00525E68 + 0x8))[2] == display_car) order_pos = 2;
            else if (((long *)(g_FtObservedAbsoluteData_00525E68 + 0x8))[3] == display_car) order_pos = 3;
            else if (((long *)(g_FtObservedAbsoluteData_00525E68 + 0x8))[4] == display_car) order_pos = 4;
            else if (((long *)(g_FtObservedAbsoluteData_00525E68 + 0x8))[5] == display_car) order_pos = 5;

            y_anchor = *(long *)&local.unknown04[4] - *(long *)&local.swap_name[4];
            local.position_x = 0x2800;
            local.position_y = (y_anchor - 13) << 8;
            (*(float *)g_FtObservedAbsoluteData_00563D70) = (g_graphics_mode_selection == 0) ? 0.5f : 1.0f;
            (*(float *)(g_FtObservedAbsoluteData_00563D70 + 0x4)) = 0.0f;
            if (3 > order_pos) {
                ft_render_software_renderer_dispatch1c(
                    ((unsigned long *)(g_FtObservedAbsoluteData_005285E0 + 472))[g_sim_opponent_configuration_index * 3 + order_pos],
                    &local.position_x, &(*(float *)g_FtObservedAbsoluteData_00563D70));
            }
            /* The car marker sits right of the place marker, two pixels up. */
            local.position_x = 0x4600;
            local.position_y = (y_anchor - 15) << 8;
            ft_render_software_renderer_dispatch1c(
                ((unsigned long *)(g_FtObservedAbsoluteData_005285E0 + 276))[order_pos], &local.position_x, 0);

            ft_gfx_append_region_node(100, 0, 45, y_anchor - 23, 0);
            ft_gfx_render_region_node_chain_to_buffer(g_FtRaceLargeWorkBufferByOffset563D40, 0x140);
            ft_gfx_reset_region_node_chain();

            participant_offset = display_car * 0x4c;
            sprintf(local.message, "%s",
                (char *)(unsigned long)g_race_participant_base + participant_offset + 0x3c);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
            ft_render_lft_text(local.message, g_app_system_font_handles[1], 135, y_anchor - 11);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;

            sprintf(local.message, g_FtString00496928,
                ((long *)(g_FtObservedInitializedBlock_004929F8 + 0x1c))[*(long *)((unsigned char *)(unsigned long)g_car_state_base +
                    display_car * 0x484c + 0x3a0)] + ((long *)g_FtObservedAbsoluteData_00563D00)[display_car]);
            text_width = ft_render_measure_lft_text_width(local.message, g_app_system_font_handles[1]);
            ft_gfx_append_region_node(175, 0, text_width, y_anchor - 23, 0);
            ft_gfx_render_region_node_chain_to_buffer(g_FtRaceLargeWorkBufferByOffset563D40, 0x140);
            ft_gfx_reset_region_node_chain();
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
            ft_render_lft_text(local.message, g_app_system_font_handles[1],
                188 + text_width / 2, y_anchor - 11);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;
        }

        {
            int display_car;
            long participant_offset;
            long text_width;

            display_car = other_car;
            if (((long *)(g_FtObservedAbsoluteData_00525E68 + 0x8))[0] == display_car) order_pos = 0;
            else if (((long *)(g_FtObservedAbsoluteData_00525E68 + 0x8))[1] == display_car) order_pos = 1;
            else if (((long *)(g_FtObservedAbsoluteData_00525E68 + 0x8))[2] == display_car) order_pos = 2;
            else if (((long *)(g_FtObservedAbsoluteData_00525E68 + 0x8))[3] == display_car) order_pos = 3;
            else if (((long *)(g_FtObservedAbsoluteData_00525E68 + 0x8))[4] == display_car) order_pos = 4;
            else if (((long *)(g_FtObservedAbsoluteData_00525E68 + 0x8))[5] == display_car) order_pos = 5;

            local.position_x = 0x2800;
            local.position_y = (*(long *)&local.unknown04[4] + *(long *)&local.swap_name[4] + 25) << 8;
            (*(float *)g_FtObservedAbsoluteData_00563D70) = (g_graphics_mode_selection == 0) ? 0.5f : 1.0f;
            (*(float *)(g_FtObservedAbsoluteData_00563D70 + 0x4)) = 0.0f;
            if (order_pos < 3) {
                ft_render_software_renderer_dispatch1c(
                    ((unsigned long *)(g_FtObservedAbsoluteData_005285E0 + 472))[g_sim_opponent_configuration_index * 3 + order_pos],
                    &local.position_x, &(*(float *)g_FtObservedAbsoluteData_00563D70));
            }
            local.position_x = 0x4600;
            local.position_y = (*(long *)&local.unknown04[4] + *(long *)&local.swap_name[4] + 15) << 8;
            ft_render_software_renderer_dispatch1c(
                ((unsigned long *)(g_FtObservedAbsoluteData_005285E0 + 276))[order_pos], &local.position_x, 0);

            ft_gfx_append_region_node(100, 0, 45, *(long *)&local.unknown04[4] + *(long *)&local.swap_name[4] + 7, 0);
            ft_gfx_render_region_node_chain_to_buffer(g_FtRaceLargeWorkBufferByOffset563D40, 0x140);
            ft_gfx_reset_region_node_chain();

            participant_offset = 0x4c * display_car;
            sprintf(local.message, "%s",
                (char *)(unsigned long)g_race_participant_base + participant_offset + 0x3c);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
            ft_render_lft_text(local.message, g_app_system_font_handles[1], 135, *(long *)&local.unknown04[4] + *(long *)&local.swap_name[4] + 19);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;

            sprintf(local.message, g_FtString00496928,
                ((long *)g_FtObservedAbsoluteData_00563D00)[display_car] + ((long *)(g_FtObservedInitializedBlock_004929F8 + 0x1c))[*(long *)((unsigned char *)(unsigned long)g_car_state_base +
                    display_car * 0x484c + 0x3a0)]);
            text_width = ft_render_measure_lft_text_width(local.message, g_app_system_font_handles[1]);
            ft_gfx_append_region_node(175, 0, text_width, *(long *)&local.unknown04[4] + *(long *)&local.swap_name[4] + 7, 0);
            ft_gfx_render_region_node_chain_to_buffer(g_FtRaceLargeWorkBufferByOffset563D40, 0x140);
            ft_gfx_reset_region_node_chain();
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 1;
            ft_render_lft_text(local.message, g_app_system_font_handles[1],
                188 + text_width / 2, *(long *)&local.unknown04[4] + *(long *)&local.swap_name[4] + 19);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[1]) = 0;
        }

        ft_render_configure_software_render_target(g_frame_buffer, (*(long *)(unsigned char *)&g_frame_width),
            (*(long *)(unsigned char *)&g_frame_width), (*(long *)(unsigned char *)&g_frame_height), 8);
        g_FtActiveColorLookupTableByOffset5C80A8 = g_FtRendererStateByOffset568C34;
        ft_gfx_composite_indexed_rect_with_lookup(
            g_FtRaceLargeWorkBufferByOffset563D40, 0, 0, 0x140, (*(long *)(unsigned char *)&g_frame_height),
            g_frame_buffer, (*(long *)(unsigned char *)&g_frame_width) / 2 - 0xa0, 0,
            g_FtRendererStateByOffset568C34, 0x140, (*(long *)(unsigned char *)&g_frame_width));

        if (g_graphics_mode_selection == 0) {
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 1;
            ft_render_lft_text(FT_RESULTS_LOCALIZED50(g_app_press_return_to_continue_text[0]), g_app_system_font_handles[6],
                160, (*(long *)(unsigned char *)&g_frame_height) - 10);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[6]) = 0;
        } else {
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 1;
            ft_render_lft_text(FT_RESULTS_LOCALIZED50(g_app_press_return_to_continue_text[0]), g_app_system_font_handles[7],
                (*(long *)(unsigned char *)&g_frame_width) / 2, (*(long *)(unsigned char *)&g_frame_height) - 16);
            FT_RESULTS_FONT_ALIGN(g_app_system_font_handles[7]) = 0;
        }
    }


    /* COMMON FINAL TAIL Ã¢â‚¬â€ result-card compositor shared by states 1/3/5.
     * The original uses ESI as destination Y, EDI as source bottom and EBX as
     * the displayed row index.  Existing frame slots are deliberately reused
     * here instead of introducing new long-lived locals. */
    local.car_map[1] = g_sim_active_car_count;
    if ((*(long *)g_FtObservedAbsoluteData_00553068) == 1) {
        local.car_map[0] = (*(long *)g_FtObservedAbsoluteData_00525E44) / 100;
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
                if (*(long *)((unsigned char *)(unsigned long)g_car_state_base +
                        local.car_map[0] * 0x484c + 0x3a0) - car_index == 1)
                    break;
                ++local.car_map[0];
            }

            if ((*(long *)g_FtObservedAbsoluteData_00553068) == 1 &&
                local.car_map[0] == g_sim_active_car_count)
                local.car_map[0] = 0;

            if (local.car_map[0] < g_sim_active_car_count &&
                g_FtRaceSetupStateByOffset5530A8 > 0 && g_FtRaceSetupStateByOffset5530A8 < 6 &&
                (*(long *)(g_FtObservedAbsoluteData_0054F974 + 0x4)) == 1) {
                if (g_FtCdTrackSelectionByOffset527F6C != 3) {
                    if ((*(long *)g_FtObservedAbsoluteData_0054F9D0) == car_index) {
                        ft_gfx_composite_indexed_rect_with_lookup(
                            g_FtRaceLargeWorkBufferByOffset563D40,
                            0,
                            frame_pad - 54,
                            (*(long *)g_FtObservedAbsoluteData_00563E08),
                            frame_pad,
                            g_frame_buffer,
                            (*(long *)(unsigned char *)&g_frame_width) / 2 - 160,
                            tail_y,
                            g_FtRendererStateByOffset568C34,
                            320,
                            (*(long *)(unsigned char *)&g_frame_width));
                    } else if ((*(long *)g_FtObservedAbsoluteData_0054F9D0) > car_index) {
                        if (g_FtRaceSetupStateByOffset5530A8 == 1) {
                            if ((car_index & 1) == 0) {
                                ft_gfx_composite_indexed_rect_with_lookup(
                                    g_FtRaceLargeWorkBufferByOffset563D40, 0,
                                    frame_pad - 54, 50,
                                    frame_pad, g_frame_buffer,
                                    (*(long *)(unsigned char *)&g_frame_width) / 2 - 160, tail_y,
                                    g_FtRendererStateByOffset568C34, 320, (*(long *)(unsigned char *)&g_frame_width));
                            } else {
                                ft_gfx_composite_indexed_rect_with_lookup(
                                    g_FtRaceLargeWorkBufferByOffset563D40, 270,
                                    frame_pad - 54, 320,
                                    frame_pad, g_frame_buffer,
                                    (*(long *)(unsigned char *)&g_frame_width) / 2 + 110, tail_y,
                                    g_FtRendererStateByOffset568C34, 320, (*(long *)(unsigned char *)&g_frame_width));
                            }
                            ft_gfx_composite_indexed_rect_with_lookup(
                                g_FtRaceLargeWorkBufferByOffset563D40, 50,
                                frame_pad - 39, 270,
                                frame_pad - 15, g_frame_buffer,
                                (*(long *)(unsigned char *)&g_frame_width) / 2 - 110, tail_y + 15,
                                g_FtRendererStateByOffset568C34, 320, (*(long *)(unsigned char *)&g_frame_width));
                        } else if (3 == g_FtRaceSetupStateByOffset5530A8 ||
                                   g_FtRaceSetupStateByOffset5530A8 == 5) {
                            if ((car_index & 1) == 0) {
                                ft_gfx_composite_indexed_rect_with_lookup(
                                    g_FtRaceLargeWorkBufferByOffset563D40, 30,
                                    frame_pad - 54, 80,
                                    frame_pad, g_frame_buffer,
                                    (*(long *)(unsigned char *)&g_frame_width) / 2 - 130, tail_y,
                                    g_FtRendererStateByOffset568C34, 320, (*(long *)(unsigned char *)&g_frame_width));
                            } else {
                                ft_gfx_composite_indexed_rect_with_lookup(
                                    g_FtRaceLargeWorkBufferByOffset563D40, 237,
                                    frame_pad - 54, 290,
                                    frame_pad, g_frame_buffer,
                                    (*(long *)(unsigned char *)&g_frame_width) / 2 + 77, tail_y,
                                    g_FtRendererStateByOffset568C34, 320, (*(long *)(unsigned char *)&g_frame_width));
                            }
                            ft_gfx_composite_indexed_rect_with_lookup(
                                g_FtRaceLargeWorkBufferByOffset563D40, 80,
                                frame_pad - 39, 237,
                                frame_pad - 15, g_frame_buffer,
                                (*(long *)(unsigned char *)&g_frame_width) / 2 - 80, tail_y + 15,
                                g_FtRendererStateByOffset568C34, 320, (*(long *)(unsigned char *)&g_frame_width));
                        }
                    }
                } else {
                    if ((*(long *)g_FtObservedAbsoluteData_0054F9D0) == car_index) {
                        ft_gfx_composite_indexed_rect_with_lookup(
                            g_FtRaceLargeWorkBufferByOffset563D40, 0,
                            frame_pad - 54,
                            (*(long *)g_FtObservedAbsoluteData_00563E08),
                            frame_pad, g_frame_buffer,
                            (*(long *)(unsigned char *)&g_frame_width) / 2 - 160, tail_y,
                            g_FtRendererStateByOffset568C34, 320, (*(long *)(unsigned char *)&g_frame_width));
                    } else if ((*(long *)g_FtObservedAbsoluteData_0054F9D0) < car_index) {
                        if ((car_index & 1) == 0) {
                            ft_gfx_composite_indexed_rect_with_lookup(
                                g_FtRaceLargeWorkBufferByOffset563D40, 55,
                                frame_pad - 54, 115,
                                frame_pad, g_frame_buffer,
                                (*(long *)(unsigned char *)&g_frame_width) / 2 - 105, tail_y,
                                g_FtRendererStateByOffset568C34, 320, (*(long *)(unsigned char *)&g_frame_width));
                        } else {
                            ft_gfx_composite_indexed_rect_with_lookup(
                                g_FtRaceLargeWorkBufferByOffset563D40, 205,
                                frame_pad - 54, 265,
                                frame_pad, g_frame_buffer,
                                (*(long *)(unsigned char *)&g_frame_width) / 2 + 45, tail_y,
                                g_FtRendererStateByOffset568C34, 320, (*(long *)(unsigned char *)&g_frame_width));
                        }
                        ft_gfx_composite_indexed_rect_with_lookup(
                            g_FtRaceLargeWorkBufferByOffset563D40, 105,
                            frame_pad - 39, 215,
                            frame_pad - 15, g_frame_buffer,
                            (*(long *)(unsigned char *)&g_frame_width) / 2 - 55, tail_y + 15,
                            g_FtRendererStateByOffset568C34, 320, (*(long *)(unsigned char *)&g_frame_width));
                    }
                }
            }

            frame_pad += 60;
            tail_y += local.scores[0];
            ++car_index;
        } while (car_index < local.car_map[1]);
    }

    if (g_FtRaceModeByOffset552F10 != 2)
        ft_app_render_race_results_screen();

    /* Restore the renderer/world context consumed by the next frame. */
    g_software_render_parameters.world_record_pool_base = g_world_record_pool_base;
    g_software_render_parameters.level_shadow_data = g_level_shadow_data;
    g_software_render_parameters.workspace_a = g_frame_buffer;
    g_software_render_parameters.workspace_b = g_frame_buffer;
    g_software_render_parameters.viewport_left = 0;
    g_software_render_parameters.viewport_right = (*(long *)(unsigned char *)&g_frame_width) - 1;
    g_software_render_parameters.viewport_top = 0;
    g_software_render_parameters.viewport_bottom = (*(long *)(unsigned char *)&g_frame_height) - 1;

}

/* Origine : 0x0043C4D0 RenderRaceResultsScreen. */
/* Draw localized race result labels and participant images in the offscreen
 * buffer, then restore the frame render target and lookup state.
 * Parameters: none. Returns: nothing. */
void __cdecl ft_app_render_race_results_screen(void)
{
    I32 order[8];
    I32 position[3];
    I32 j, i;
    /* Build the original local rank-to-car map (not consumed later here). */
    for (i = 0; g_FtRaceParticipantProcessingCountByOffset553280 > i; ++i) {
        for (j = 0; j < g_sim_active_car_count; ++j) {
            if ((*(Car * *)(unsigned char *)&g_car_state_base)[j].rank - i == 1) break;
        }
        if (j < g_sim_active_car_count) order[i] = j;
    }
    /* The measured value is intentionally discarded, as in the ASM. */
    ft_render_measure_lft_text_width(((const char (*)[30])g_FtString00495450)[g_settings_race.language], g_app_system_font_handles[1]);
    ft_render_configure_software_render_target(g_FtRaceLargeWorkBufferByOffset563D40, 320, 320, 480, 8);
    g_FtActiveColorLookupTableByOffset5C80A8 = g_FtColorLookupTableByOffset525E64;
    if (g_FtRaceModeByOffset552F10 == 4) {
        ((Font *)(unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0)[g_app_system_font_handles[6]].alignment = 1;
        ft_render_lft_text(((const char (*)[30])g_FtString00495788)[g_settings_race.language], g_app_system_font_handles[6], 160, 412);
        ((Font *)(unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0)[g_app_system_font_handles[6]].alignment = 0;
        ft_render_configure_software_render_target(g_FtRaceLargeWorkBufferByOffset563D40, 640, 640, 240, 8);
        ((Font *)(unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0)[g_app_system_font_handles[7]].alignment = 1;
        ft_render_lft_text(((const char (*)[30])g_FtString00495788)[g_settings_race.language], g_app_system_font_handles[7], 320, 211);
        ((Font *)(unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0)[g_app_system_font_handles[7]].alignment = 0;
        ft_render_configure_software_render_target(g_FtRaceLargeWorkBufferByOffset563D40, 320, 320, 480, 8);
    } else {
        if (g_FtCdTrackSelectionByOffset527F6C != 0) {
            ((Font *)(unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0)[g_app_system_font_handles[6]].alignment = 1;
            ft_render_lft_text(((const char (*)[45])g_FtString00495678)[g_settings_race.language], g_app_system_font_handles[6], 160, 412);
            ((Font *)(unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0)[g_app_system_font_handles[6]].alignment = 0;
            ft_render_configure_software_render_target(g_FtRaceLargeWorkBufferByOffset563D40, 640, 640, 240, 8);
            ((Font *)(unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0)[g_app_system_font_handles[7]].alignment = 1;
            ft_render_lft_text(((const char (*)[45])g_FtString00495678)[g_settings_race.language], g_app_system_font_handles[7], 320, 211);
            ((Font *)(unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0)[g_app_system_font_handles[7]].alignment = 0;
            ft_render_configure_software_render_target(g_FtRaceLargeWorkBufferByOffset563D40, 320, 320, 480, 8);
            (*(I32 *)(g_FtObservedAbsoluteData_005285C4 + 0x4)) = 1;

        } else {
            I32 one, zero;
            ft_render_measure_lft_text_width(g_app_press_return_to_continue_text[g_settings_race.language], g_app_system_font_handles[6]);
            one = 1;
            ((Font *)(unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0)[g_app_system_font_handles[6]].alignment = one;
            ft_render_lft_text(g_app_press_return_to_continue_text[g_settings_race.language], g_app_system_font_handles[6], 160, 412);
            zero = 0;
            ((Font *)(unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0)[g_app_system_font_handles[6]].alignment = zero;
            ft_render_configure_software_render_target(g_FtRaceLargeWorkBufferByOffset563D40, 640, 640, 240, 8);
            ((Font *)(unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0)[g_app_system_font_handles[7]].alignment = one;
            ft_render_lft_text(g_app_press_return_to_continue_text[g_settings_race.language], g_app_system_font_handles[7], 320, 211);
            ((Font *)(unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0)[g_app_system_font_handles[7]].alignment = zero;
            ft_render_configure_software_render_target(g_FtRaceLargeWorkBufferByOffset563D40, 320, 320, 480, 8);
        }
    }

    /* Draw the image list and composite each region immediately. */
    for (i = 0; i < g_sim_active_car_count; ++i) {
        if (g_FtCdTrackSelectionByOffset527F6C != 3) {
            position[0] = 0x3400;
            position[1] = (48 + i*60)*256;
            ft_render_software_renderer_dispatch1c(((U32 *)(g_FtObservedAbsoluteData_005285E0 + 276))[i], position, 0);
            ft_gfx_append_region_node(79, 0, 40, 40+i*60, 0);
            ft_gfx_render_region_node_chain_to_buffer(g_FtRaceLargeWorkBufferByOffset563D40, 320);
            ft_gfx_reset_region_node_chain();
            ft_gfx_append_region_node(146, 0, 95, 40+i*60, 0);
            ft_gfx_render_region_node_chain_to_buffer(g_FtRaceLargeWorkBufferByOffset563D40, 320);
            ft_gfx_reset_region_node_chain();
            if ((*(I32 *)g_FtObservedAbsoluteData_00553068) == 1) {
                position[0] = 0x3400;
                position[1] = (108+i*60)*256;
                ft_render_software_renderer_dispatch1c(((U32 *)(g_FtObservedAbsoluteData_005285E0 + 276))[i+1], position, 0);
                ft_gfx_append_region_node(79, 0, 40, 100+i*60, 0);
                ft_gfx_render_region_node_chain_to_buffer(g_FtRaceLargeWorkBufferByOffset563D40, 320);
                ft_gfx_reset_region_node_chain();
                ft_gfx_append_region_node(146, 0, 95, 100+i*60, 0);
                ft_gfx_render_region_node_chain_to_buffer(g_FtRaceLargeWorkBufferByOffset563D40, 320);
                ft_gfx_reset_region_node_chain();
            }
        } else {
            position[0] = 0x7000;
            position[1] = (48+i*60)*256;
            ft_render_software_renderer_dispatch1c(((U32 *)(g_FtObservedAbsoluteData_005285E0 + 276))[i], position, 0);
            ft_gfx_append_region_node(139, 0, 40, 40+i*60, 0);
            ft_gfx_render_region_node_chain_to_buffer(g_FtRaceLargeWorkBufferByOffset563D40, 320);
            ft_gfx_reset_region_node_chain();
        }
    }
    ft_render_configure_software_render_target(g_frame_buffer, g_frame_width, g_frame_width, g_frame_height, 8);
    g_FtActiveColorLookupTableByOffset5C80A8 = g_FtRendererStateByOffset568C34;
}
