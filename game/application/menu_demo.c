/**
 * @file menu_demo.c
 * @brief Recomp (docs/MENU_DEMO_PLAN.md) : course de démo en fond des menus (voir menu_demo.h).
 */
#include <stdlib.h>
#include <string.h>

#include "game/application/menu_canvas.h"
#include "game/application/menu_demo.h"
#include "game/application/race_load_profile.h"
#include "game/application/menu_demo_director.h"
#include "game/application/application_main_window.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/level_mesh_processing.h"
#include "game/application/menu_text_tables.h"
#include "game/application/race_loading.h"
#include "game/application/race_session.h"
#include "game/application/race_session_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/world_asset_loading.h"
#include "game/data/global_data_links.h"
#include "game/renderer/empty_render_submission.h"
#include "game/renderer/renderer_byte_lookup.h"
#include "game/simulation/active_car_auxiliary_position.h"
#include "game/simulation/active_car_ghost_recording.h"
#include "game/simulation/animated_object.h"
#include "game/simulation/car.h"
#include "game/simulation/dynamic_world_object.h"
#include "game/simulation/dynamic_world_simulation.h"
#include "game/simulation/eligible_car_race_times.h"
#include "game/simulation/race_timing_reset.h"
#include "game/simulation/race_world_initialization.h"
#include "game/simulation/update_car_and_wheel_objects.h"
#include "game/simulation/update_car_heading_alignment_counter.h"
#include "game/simulation/update_car_mesh_state.h"
#include "game/simulation/update_car_track_collision_state.h"
#include "game/world/track_geometry_loading.h"
#include "game/world/world_geometry_pipeline.h"
#include "platform/engine/memory_resource_management.h"
#include "render/ft_render.h"
#include "render/ft_render_resources.h"
#include "render/ft_render_scene.h"
#include "render/software/graphics_dispatch.h"
#include "render/software/raster/software_rasterizer_command_list.h"
#include "render/software/software_render_parameters.h"
#include "render/software/software_renderer.h"
#include "render/world/world_context.h"
#include "render/world/world_scene.h"
#include "platform/ft_settings.h"


/** Circuit de la démo d'origine : le Canada (Moosejaw Falls). */
#define FT_MENU_DEMO_TRACK 0
/** Voitures en course. */
#define FT_MENU_DEMO_CAR_COUNT 6
/** Cellules de 256 unités autour de la caméra où le monde cherche les objets visibles : les
 *  caméras de la démo regardent dans toutes les directions. */
#define FT_MENU_DEMO_VIEW_CELLS 40
/** Fond de la scène, vu au-delà du décor (les caméras ne montrent jamais l'horizon) : couleur 85 de
 *  la palette du Canada (37, 62, 60), proche de ses forêts. */
#define FT_MENU_DEMO_GROUND_COLOUR 85

/** Non nul quand la course de démo est chargée. */
static int s_is_running;
/** Monde de dessin de la course de démo, et celui des menus pendant qu'elle est active. */
static FtWorldContext s_demo_world;
static FtWorldContext s_menu_world;
/** État de dessin des menus, gardé pendant que la course de démo est active. */
static FtSoftwareRenderParameters s_menu_render_parameters;
static uint8_t *s_menu_color_lookup_table;
/** Palette de la scène de la démo : celle du circuit, que la pluie et les éclairs changent. */
static uint8_t s_scene_palette[768];

/**
 * @brief Réglages de la course de démo, appliqués aux réglages des menus à son chargement : course
 *        unique sur le Canada, six voitures de l'IA, sans son ni fantôme.
 * @param settings Réglages de la course (g_settings_race).
 */
static void configure_settings(FtSettings *settings)
{
    int32_t index;

    settings->is_two_players = 0;
    settings->game_mode = 1;
    settings->difficulty = 2;
    settings->is_ghost_car_enabled = 0;
    settings->has_obstacles = 1;
    settings->track_index = FT_MENU_DEMO_TRACK;
    settings->cd_track = 0;
    settings->is_cd_music_enabled = 0;
    settings->sfx_volume = 0;
    settings->screen_size = 3;
    settings->view_size_index = 0;
    settings->resolution = 0;
    settings->has_skid_marks = 1;
    settings->has_smoke = 1;
    settings->participant_count = FT_MENU_DEMO_CAR_COUNT;
    settings->is_mip_mapping_enabled = 0;
    settings->network_mode = 2;
    for (index = 0; index < FT_SETTINGS_PARTICIPANT_COUNT_MAX; ++index) {
        settings->participant_controls[index] = 1;
        settings->participant_order[index] = index;
    }
}

/** @brief Dit si le fond des menus doit être la course de démo (voir menu_demo.h). */
int ft_menu_demo_is_wanted(void)
{
    /* Outil d'essai : FT_MENU_DEMO=0 garde le fond d'origine en 3D (aperçu des voitures comparé
     * avec et sans la course de démo, docs/MENU_DEMO_PLAN.md). */
    const char *setting = getenv("FT_MENU_DEMO");

    return ft_render_is_scene_3d() && ft_menu_demo_is_enabled() && (setting == NULL || strcmp(setting, "0") != 0);
}

/** Réglage « demo » : 1 oui, 0 non, -1 pas encore lu. */
static int s_is_enabled = -1;

/** @brief Réglage « demo » (voir menu_demo.h). */
int ft_menu_demo_is_enabled(void)
{
    if (s_is_enabled < 0) {
        s_is_enabled = strcmp(ft_settings_get("menu_demo", "yes"), "no") != 0;
    }
    return s_is_enabled;
}

/** @brief Change le réglage « demo » (voir menu_demo.h). */
void ft_menu_demo_set_enabled(int is_enabled)
{
    s_is_enabled = is_enabled != 0;
    ft_settings_set("menu_demo", s_is_enabled ? "yes" : "no");
}

/** @brief Dit si la course de démo est chargée (voir menu_demo.h). */
int ft_menu_demo_is_running(void)
{
    return s_is_running;
}

/** Chargement de la course de démo : ni écran de chargement, ni son, ni HUD, ni fantôme, ni CD ;
 *  l'affichage des menus est gardé. */
static const FtRaceLoadProfile k_demo_profile = { 0, 0, 0, 0, 0, 0, configure_settings, FT_RENDER_OWNER_DEMO };

/** @brief Le monde de la course de démo devient le monde actif ; celui des menus est rangé. */
static void enter_demo_world(void)
{
    s_menu_render_parameters = g_software_render_parameters;
    s_menu_color_lookup_table = g_render_active_color_lookup_table;
    ft_world_context_store(&s_menu_world);
    ft_world_context_restore(&s_demo_world);
    ft_render_redirect_graphics_palette(s_scene_palette);
    ft_race_set_load_profile(&k_demo_profile);
}

/** @brief Le monde des menus redevient le monde actif ; celui de la course de démo est rangé. */
static void leave_demo_world(void)
{
    ft_race_set_load_profile(NULL);
    ft_render_redirect_graphics_palette(NULL);
    ft_world_context_store(&s_demo_world);
    ft_world_context_restore(&s_menu_world);
    g_software_render_parameters = s_menu_render_parameters;
    g_render_active_color_lookup_table = s_menu_color_lookup_table;
}

/** @brief Charge la course de démo (voir menu_demo.h). */
void ft_menu_demo_start(void)
{
    const FtDisplayDimensions *display = &g_display_dimensions[g_gfx_display_mode_index];

    if (s_is_running) {
        return;
    }
    /* Le monde de la démo naît vide ; le code des courses le crée comme pour une course. */
    memset(&s_demo_world, 0, sizeof(s_demo_world));
    s_demo_world.memory_sample_frame = 1;
    enter_demo_world();
    ft_app_initialize_race_session_memory_and_load_level();
    ft_app_initialize_world_assets_with_progress();
    ft_app_load_level_surface();
    /* Palette du circuit pour les vues de la démo ; les menus gardent la leur. */
    memcpy(s_scene_palette, (const uint8_t *)g_level_color_file_buffer + 8, sizeof(s_scene_palette));
    g_world_scene_palette = s_scene_palette;
    ft_menu_demo_director_reset();
    leave_demo_world();
    /* Le chargement dessine les noms des voitures dans leur texture, puis vise l'image de la course :
     * les menus retrouvent leur cible de dessin. */
    ft_render_configure_software_render_target(g_gfx_software_framebuffer, ft_menu_canvas_pitch(), display->width,
                                               display->height + ft_menu_canvas_margin(), 8);
    s_is_running = 1;
}

/** @brief Libère la course de démo (voir menu_demo.h). Comme ft_app_reload_session_resources,
 *  sans ce que la démo n'a pas chargé (son, HUD, polices, image de chargement). */
void ft_menu_demo_stop(void)
{
    if (!s_is_running) {
        return;
    }
    enter_demo_world();
    ft_track_release_loaded_srf_buffer();
    ft_track_release_opponent_track_data();
    ft_scene_shutdown_world_memory_pools();
    ft_app_release_session_resource_collection();
    /* Le rendu oublie les zones de la démo avant que leur mémoire ne soit rendue. */
    ft_render_resource_release_owner(FT_RENDER_OWNER_DEMO);
    ft_platform_release_named_memory_arena(g_race_memory_arena);
    /* Plus de voitures en mémoire : rien ne doit lire celles de la démo, libérées. */
    g_car_state_base = 0;
    g_sim_active_car_count = 0;
    leave_demo_world();
    memset(&s_demo_world, 0, sizeof(s_demo_world));
    s_is_running = 0;
}

/**
 * @brief Un pas de la course, comme ft_app_run_game_frame (game_lifecycle_graphics.c) sans ce qui
 *        ne sert qu'au joueur : entrées, réseau, son, fantôme, présentation de l'image.
 * @param since_step Reçoit le temps écoulé depuis le dernier pas, en pas du jeu (0 après un pas).
 * @return 1 si un pas a eu lieu, 0 si la course attend le suivant.
 */
static int step_race(double *since_step)
{
    double frame_delta = ft_app_compute_frame_delta();
    int32_t car_index;

    if (frame_delta < 1.0) {
        *since_step = frame_delta;
        return 0;
    }
    *since_step = 0.0;
    g_app_simulation_frame_delta = frame_delta;
    g_ghost_frame_time += frame_delta;
    ft_app_update_frame_and_race_timers();
    for (car_index = 0; car_index < g_sim_active_car_count; ++car_index) {
        ft_sim_update_car_pair_averages(car_index);
    }
    ft_app_update_race_cars(g_app_simulation_frame_delta);
    for (g_app_active_race_participant_index = 0; g_app_active_race_participant_index < g_sim_active_car_count;
         ++g_app_active_race_participant_index) {
        FtSimCar *car = &((FtSimCar *)g_car_state_base)[g_app_active_race_participant_index];

        if (car->position_y > 1800.0) {
            ft_sim_update_car_mesh_state();
        }
        if (car->is_recovering_fall == 0 && car->is_recovering_crash == 0) {
            ft_sim_update_car_and_wheel_objects(g_app_active_race_participant_index);
        } else {
            car->speed_kmh = 0.0;
        }
        ft_sim_update_car_camera();
        ft_sim_process_active_car_effects_if_unblocked();
        if (g_app_active_race_participant_index == 0) {
            ft_app_update_participant_speed_range_flags();
            ft_sim_update_car_heading_alignment_counter(g_app_active_race_participant_index, frame_delta);
        }
    }
    g_race_simulation_step_accumulator += frame_delta;
    while (g_race_simulation_step_accumulator > 1.0) {
        ft_sim_update_weather_system();
        for (g_app_active_race_participant_index = 0; g_app_active_race_participant_index < g_sim_active_car_count;
             ++g_app_active_race_participant_index) {
            if (((FtSimCar *)g_car_state_base)[g_app_active_race_participant_index].is_just_recovered == 1) {
                ft_sim_update_car_mesh_state();
            }
        }
        ft_sim_update_dynamic_world_objects();
        g_race_simulation_step_accumulator -= 1.0;
    }
    g_race_animated_object_step_accumulator +=
        (double)(g_application_clock_milliseconds - g_race_clock_baseline_milliseconds) * 0.036 -
        g_race_animated_object_clock;
    while (g_race_animated_object_step_accumulator >= 1.0) {
        ft_sim_update_animated_object();
        g_race_animated_object_step_accumulator -= 1.0;
    }
    g_race_animated_object_clock = (double)(g_application_clock_milliseconds - g_race_clock_baseline_milliseconds) * 0.036;
    return 1;
}

/**
 * @brief Course finie : toutes les voitures arrivées, ou la première depuis plus de dix secondes.
 * @return Non nul si la course est finie.
 */
static int is_race_over(void)
{
    const FtSimCar *cars = (const FtSimCar *)g_car_state_base;
    double first_finish = -1.0;
    int32_t finished = 0;
    int32_t index;

    for (index = 0; index < g_sim_active_car_count; ++index) {
        if (cars[index].has_finished == 1) {
            ++finished;
            if (first_finish < 0.0 || cars[index].race_time_s < first_finish) {
                first_finish = cars[index].race_time_s;
            }
        }
    }
    return finished == g_sim_active_car_count || (finished > 0 && g_race_elapsed_seconds > first_finish + 10.0);
}

/** @brief Fond des menus : la course de démo (voir menu_demo.h). */
void ft_menu_demo_draw_background(uint8_t *framebuffer, int32_t width, int32_t height)
{
    FtMenuDemoCamera camera;
    const FtSimCarCamera *car_camera;
    double since_step;
    int is_new_step;

    if (!s_is_running) {
        return;
    }
    /* Course finie : les voitures s'arrêtent après l'arrivée ; la démo repart de la grille. */
    if (is_race_over()) {
        ft_menu_demo_stop();
        ft_menu_demo_start();
    }
    enter_demo_world();
    is_new_step = step_race(&since_step);
    ft_menu_demo_director_update(&camera);

    /* Caméra du réalisateur, avec la projection des caméras des voitures (image de 320 × 200). */
    car_camera = FT_SIM_CAR_CAMERA(camera.observed_car);
    g_world_renderer_state->stage_enabled[FT_WORLD_STAGE_ORIENTATION] = 0;
    g_world_renderer_state->position[0] = camera.position[0];
    g_world_renderer_state->position[1] = camera.position[1];
    g_world_renderer_state->position[2] = camera.position[2];
    g_world_renderer_state->angles[0] = camera.pitch_tenth_degree;
    g_world_renderer_state->angles[1] = camera.yaw_tenth_degree;
    g_world_renderer_state->angles[2] = 0.0;
    g_world_renderer_state->roll = 0;
    /* Grande image des menus en 3D (menu_canvas.h) : la vue de la démo prend toute la zone de l'écran,
     * chaque pixel y est plus petit d'autant ; la projection suit, sinon tout serait écrasé. */
    g_world_renderer_state->scaled_width =
        (int32_t)((double)car_camera->projection_scale_x * (double)width / (double)FT_MENU_CANVAS_BAND_WIDTH);
    g_world_renderer_state->scaled_height =
        (int32_t)((double)car_camera->projection_scale_y * (double)height / (double)FT_MENU_CANVAS_BAND_HEIGHT);
    g_world_renderer_state->combined_dimension_scale = (int32_t)car_camera->depth_bias;
    g_world_renderer_state->half_width = width / 2;
    g_world_renderer_state->half_height = height / 2;
    g_world_renderer_state->view_cell_span = FT_MENU_DEMO_VIEW_CELLS;
    /* Toutes les familles d'objets : en course, le jeu cache celles que sa caméra de poursuite ne
     * peut pas voir depuis la partie du circuit où roule la voiture ; les caméras de la démo, plus
     * hautes, les voient toutes. */
    g_render_world_object_filter = 0;

    g_software_render_parameters.command_list = g_world_record_pool_base;
    g_software_render_parameters.level_shadow_data = g_level_shadow_data;
    g_software_render_parameters.workspace_a = framebuffer;
    g_software_render_parameters.workspace_b = framebuffer;
    g_software_render_parameters.viewport_left = 0;
    g_software_render_parameters.viewport_top = 0;
    g_software_render_parameters.viewport_right = width - 1;
    g_software_render_parameters.viewport_bottom = height - 1;
    ft_render_scene_begin_race_views();
    ft_scene_render_current_world_scene();
    ft_render_scene_end_race_views();
    /* Images fluides (docs/SMOOTH_FRAMES_PLAN.md) : les menus suivent le rythme de l'écran, la course
     * avance par pas ; entre deux pas, caméra et voitures entre leurs positions des deux derniers pas,
     * et les effets du moteur 3D avancent du temps de jeu de l'image. */
    ft_render_smooth_race_views(is_new_step, since_step, g_app_simulation_frame_delta);
    ft_render_set_frame_time(g_frame_delta_time, is_new_step);
    /* Le moteur 3D trace la scène ; seul le fond est tracé ici : là où le décor du circuit s'arrête
     * (au-delà des falaises), une couleur de forêt lointaine, puis les commandes de remplissage. */
    memset(framebuffer, FT_MENU_DEMO_GROUND_COLOUR, (size_t)width * (size_t)height);
    ft_raster_draw_command_list(&g_software_render_parameters, 1);
    leave_demo_world();
    ft_render_mark_world_image(framebuffer, width, 0, 0, width - 1, height - 1);
}
