#ifndef FUNTRACKS_RACE_SESSION_H
#define FUNTRACKS_RACE_SESSION_H

#include "game/base_types.h"
#include "game/simulation/dynamic_world_object.h"
#include "game/world/world.h"
#include "render/software/sprite_descriptor.h"
#include "game/simulation/track_collision_geometry.h"
#include "game/simulation/emit_car_impact_sound_and_particles.h"
#include "game/simulation/car_planar_motion.h"
#include "game/simulation/update_car_planar_response.h"
#include "game/simulation/update_car_race_state.h"
#include "game/simulation/change_car_mesh_for_state.h"
#include "game/simulation/emit_car_dynamic_particle_effects.h"
#include "game/renderer/race_render_runtime.h"
#include "game/world/track_geometry_loading.h"
#include "game/world/world_geometry_pipeline.h"
#include "game/application/level_mesh_processing.h"
#include "render/software/lft_font.h"
#include "game/audio/sound_resource_bank.h"
#include "game/simulation/dynamic_world_simulation.h"
#include "game/simulation/update_car_track_interaction.h"
#include "game/simulation/update_active_car_simulation.h"
#include "game/application/race_session_state.h"
#include "render/world/world_scene.h"
#include "game/application/race_render_and_audio_setup.h"
#include "game/renderer/configure_race_viewports_and_rasterizer.h"
#include "platform/engine/directinput_backend.h"
#include "game/audio/sound_runtime.h"
#include "game/renderer/configure_race_graphics_mode.h"
#include "game/audio/positional_sound.h"
#include "game/application/fatal_error.h"
#include "game/audio/cd_audio.h"
#include "platform/engine/memory_resource_management.h"
#include "platform/engine/file_utility.h"
#include "render/software/graphics_dispatch.h"
#include "platform/engine/application_diagnostics.h"
#include "game/application/race_participant.h"
#include "game/data/global_data_links.h"
#include "game/math/game_math.h"
#include "game/simulation/car.h"
#include "game/audio/audio.h"
#include "game/settings/settings_file.h"

void ft_app_load_ghost_car_recording(void);
void ft_app_reload_session_resources(void);
void ft_app_release_renderer_session_resources(void);



extern int32_t g_race_frame_counter;
extern int32_t g_race_timing_state;
extern int32_t g_app_simulation_threshold_reached;
#include "platform/engine/joystick_devices.h"
extern int sprintf(char *destination, const char *format, ...);
#include <stdlib.h>
extern int sprintf(char *buffer, const char *format, ...);
/** Maillages des quatre roues du fantôme (2 080 octets chacun, à partir de l'octet 8). Bizarrerie
 *  d'origine : le code les adresse depuis 32 octets avant chaque maillage, donc avant le début du
 *  tableau pour le premier. */
extern unsigned char g_race_ghost_wheel_meshes[8328];
extern void ft_app_save_fun_win_btz_state(void);
extern unsigned char g_graphics_backend_config_block[768];
/** Image source suivie par la session de course (libérée avec elle). */
extern uint8_t *g_race_source_picture_buffer;


/* Session control, persistence and simulation views. */
enum FtRaceSessionConstant {
    FT_TRACK_RECORD_STRIDE = 0x78,
    FT_CAR_TRACK_RECORD_OFFSET = 0x3A4,
    FT_CAR_LAP_RECORD_OFFSET = 0x3B4,
    FT_CAR_LAP_ONE_OFFSET = 0x3BC,
    FT_CAR_LAP_TWO_OFFSET = 0x3C4,
    FT_CAR_LAP_THREE_OFFSET = 0x3CC
};






extern FtSoftwareRendererResourceHandle *g_app_shutdown_renderer_handles[4];

extern FtSoftwareRendererResourceHandle *g_app_additional_shutdown_renderer_handle;



extern double g_app_previous_scaled_frame_clock;



extern double ft_app_compute_frame_delta(void);


extern void ft_app_update_eligible_car_race_times(void);




#pragma pack(push, 4)
#pragma pack(pop)




























extern void ft_app_update_race_participant_rankings(void);










enum FtGhostRecordingConstant {
    FT_GHOST_FRAME_COUNT = 0x5460,
    FT_GHOST_FRAME_SIZE = 0x0E
    /* FT_CAR_STATE_STRIDE : simulation/car.h. */
};

/* FtGhostCarFrame : simulation/car.h. */





extern int _ftol(void);














extern void ft_app_emit_car_recovery_sound_and_particles(int32_t car_index);



/**
 * Élimine la voiture la plus en retard : celle, seule encore en course, dont les tours terminés
 * sont inférieurs à ceux du meilleur concurrent encore en course (ou le participant réseau
 * signalé par l'événement 3). La voiture explose, est arrêtée et prend sa place courante comme
 * place d'arrivée ; s'il ne reste qu'un concurrent, toutes les voitures encore en course sont
 * arrêtées.
 */
extern void ft_app_handle_race_elimination(void);










extern void ft_app_record_active_car_ghost_frame(void);









extern int32_t ft_app_add_timed_message(const char *text, int32_t lifetime, int32_t display_parameter, int32_t target_index);

void ft_app_shutdown_game_core(void);
void ft_app_update_frame_and_race_timers(void);
void ft_app_update_active_participant_controls(void);
void ft_app_process_race_frame_input_and_state(void);
void ft_app_process_active_car_keyboard_controls(void);
void ft_app_save_ghost_car_recording(void);
void ft_app_update_race_cars(double delta);


/* Deferred in the canonical C to preserve the existing compiler context. */
extern double g_race_car_update_accumulator;
/** Recomp (étape 8.3) : polices des cases 17 à 28 de g_race_resource_handles. */
extern FtRaceFontHandles g_race_font_handles;
/** Éclair de l'orage visible (1 pendant le flash). */
extern int32_t g_race_is_lightning_flash;
/** Question oui/non affichée en course (rejouer, quitter) : les touches y répondent. */
extern int32_t g_race_is_prompt_active;
/** Demi-pas en cours de la mise à jour des voitures (0 ou 1, alterné à chaque demi-pas). */
extern int32_t g_race_is_second_half_step;
/** Pas des ressources du tableau de bord (123, 227 ou 256 selon la configuration de rendu). */
extern int32_t g_race_panel_resource_pitch;
/** Ressources du moteur de rendu de la course : sprites du tableau de bord et icônes (indices
 *  fixés par ft_app_apply_race_renderer_resource_set). Les cases 17 à 28 de l'original gardaient les
 *  polices : elles sont dans g_race_font_handles. */
extern FtSoftwareRendererResourceHandle *g_race_resource_handles[134];
/** Configuration passée à ft_audio_initialize_sound_system au chargement des sons de course
 *  (0x0041F9A0) : 10, g_race_sound_mixer_second_word et g_race_sound_mixer_scale_row_count.
 *  Définie avec la session de course (race_session.c). */
extern FtAudioSystemConfig g_race_sound_initialization_config;
/** Largeur d'une vue en course à deux joueurs (pixels), fixée à la configuration des vues. */
extern int32_t g_race_split_view_width;
/** Copie de la course : relue depuis fun_win.btz au départ de chaque course. Origine : 0x005C2170. */
extern FtSettings g_settings_race;

#endif

#if !defined(FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS) && !defined(FUNTRACKS_RACE_SESSION_TRACKING_H)
#define FUNTRACKS_RACE_SESSION_TRACKING_H

/* Raw words preserve the original MOV copies, including NaN payloads. */
typedef union FtRaceRankingDoubleWords {
    double value;
    struct FtRaceDoubleWordPair { uint32_t low; uint32_t high; } words;
} FtRaceRankingDoubleWords;

typedef struct FtRaceRankingLocalFramePartial {
    int32_t key_stack[8];        /* final esp +0x24 */
    int32_t index_stack[8];      /* final esp +0x44 */
    FtRaceRankingDoubleWords group_value_stack[8];    /* final esp +0x64 */
} FtRaceRankingLocalFramePartial;


/* Phase 4: participant speed rules, ranking and ghost recording. */
void ft_app_update_participant_speed_range_flags(void);

#endif
