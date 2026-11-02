/**
 * @file race_humans.c
 * @brief Recomp (docs/MULTIPLAYER_PLAN.md, étape 3) : les voitures conduites par les joueurs du poste
 *        dans la course en cours (voir race_humans.h).
 *
 * Origine : aucune ; ajout de la recomp.
 */
#include "game/players/race_humans.h"

#include "game/application/world_asset_loading.h"
#include "game/players/local_players.h"
#include "game/simulation/car.h"
#include "game/simulation/race_timing_reset.h"
#include "render/ft_render_scene.h"

/** @brief Nombre de joueurs du poste dans la course (voir race_humans.h). */
int32_t ft_race_human_count(void)
{
    int32_t count = 0;
    int player;

    for (player = 0; player < FT_LOCAL_PLAYER_MAX; ++player) {
        if (ft_local_player(player)->race_car >= 0) {
            ++count;
        }
    }
    return count > 0 ? count : 1;
}

/** @brief Dit si une voiture est conduite par un joueur du poste (voir race_humans.h). */
int32_t ft_race_is_human_car(int32_t car)
{
    return car >= 0 && car < ft_race_human_count();
}

/** @brief Cible d'un message minuté (voir race_humans.h). */
int32_t ft_race_message_target(int32_t car)
{
    return ft_race_human_count() == 1 ? -1 : car;
}

/** @brief Phares des voitures des joueurs (voir race_humans.h). */
void ft_race_humans_update_headlights(void)
{
    /* Action tenue à l'image précédente : seul l'appui compte, pas la touche tenue. */
    static int s_was_held[FT_LOCAL_PLAYER_MAX];
    int player;

    for (player = 0; player < FT_LOCAL_PLAYER_MAX; ++player) {
        int car = ft_local_player(player)->race_car;
        int is_held = car >= 0 && ft_local_player_action_held(player, FT_PLAYER_ACTION_HEADLIGHTS);

        if (is_held && !s_was_held[player]) {
            ft_render_scene_toggle_car_headlights(car);
        }
        s_was_held[player] = is_held;
    }
}

/** @brief Dit si toutes les voitures des joueurs ont fini (voir race_humans.h). */
int32_t ft_race_humans_finished(void)
{
    int32_t car;

    for (car = 0; car < ft_race_human_count() && car < g_sim_active_car_count; ++car) {
        if (g_car_state_base[car].has_finished != 1) {
            return 0;
        }
    }
    return 1;
}
