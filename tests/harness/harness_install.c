/**
 * @file harness_install.c
 * @brief Recomp (docs/RECOMP_LAYER_PLAN.md, étape 5) : branchement du harnais au démarrage du jeu.
 *
 * La plateforme et le rendu ignorent le harnais : quand un scénario est donné (FT_HARNESS_SCRIPT),
 * c'est ici, et seulement ici, que ses sources remplacent celles du système : horloge, touches,
 * sortie son, lecteur de CD, observateurs d'images, réglages, présentation et captures d'écran.
 *
 * Origine : aucune ; ajout de la recomp.
 */
#include "tests/harness/ft_harness.h"

#include "platform/engine/graphics_backend.h"
#include "platform/ft_audio.h"
#include "platform/ft_input.h"
#include "platform/ft_music.h"
#include "platform/ft_net.h"
#include "platform/ft_settings.h"
#include "platform/ft_time.h"
#include "render/ft_render.h"
#include "render/ft_render_options.h"
#include "render/ft_render_texture_pack.h"
#include "render/ft_render_webgpu.h"

#include "game/players/local_players.h"
#include "platform/input/ft_input_devices.h"

#include <SDL3/SDL.h>

/**
 * @brief Source des captures WebGPU : l'image en cours est-elle demandée par le scénario ?
 * @return Non nul pour une image de la commande « image ».
 */
static int is_capture_frame(void)
{
    return ft_harness_is_image_frame();
}

/**
 * @brief Source des manettes simulées : les commandes « pad » du scénario dues à ce tick.
 * @param gamepad Reçoit le rang de la manette simulée.
 * @param control Reçoit la commande.
 * @param value Reçoit sa valeur.
 * @return 1 si une commande est due, 0 sinon.
 */
static int pop_pad_event(int *gamepad, FtInputControl *control, float *value)
{
    char name[24];

    while (ft_harness_pop_pad_event(gamepad, name, sizeof(name), value)) {
        if (ft_input_control_parse(name, control)) {
            return 1;
        }
        SDL_Log("harnais : commande de manette inconnue %s", name);
    }
    return 0;
}

/** @brief Branche le harnais, si un scénario est donné (voir ft_harness.h). */
void ft_harness_install(void)
{
    int index;
    FtHarnessNetSession net_session;
    const char *net_address;
    const char *net_name;
    int net_delay_ms;
    int net_loss_percent;

    if (!ft_harness_is_active()) {
        return;
    }
    ft_time_set_clock(ft_harness_read_clock_ms);
    ft_input_set_key_source(ft_harness_pop_key_event);
    /* Manettes simulées à la place des vraies (commandes « pad »). */
    ft_input_devices_use_simulation();
    ft_input_devices_set_simulation_source(pop_pad_event);
    /* Joueurs du poste (commande « players »). */
    if (ft_harness_player_count() > 0) {
        ft_local_players_set_count(ft_harness_player_count());
    }
    /* Partie en réseau (commandes « host » et « join »). */
    net_session = ft_harness_net_session(&net_address, &net_name);
    if (net_session != FT_HARNESS_NET_NONE) {
        FtNetSessionRequest request;

        SDL_zero(request);
        request.kind = net_session == FT_HARNESS_NET_HOST ? FT_NET_REQUEST_HOST : FT_NET_REQUEST_JOIN;
        SDL_strlcpy(request.address, net_address, sizeof(request.address));
        SDL_strlcpy(request.player_name, net_name, sizeof(request.player_name));
        ft_net_set_session_request(&request);
    }
    /* Liaison simulée (commandes « net_delay » et « net_loss »). */
    ft_harness_net_link(&net_delay_ms, &net_loss_percent);
    ft_net_set_link_simulation(net_delay_ms, net_loss_percent);
    ft_audio_set_virtual_output(ft_harness_peek_clock_ms);
    ft_music_set_drive_empty();
    ft_platform_set_frame_observers(ft_harness_capture_frame, ft_harness_record_palette);
    /* Ni les réglages du joueur ni leur écriture : moteur logiciel, sauf FT_RENDER_ENGINE. */
    ft_settings_detach();
    ft_render_set_waits_for_vblank(0);
    ft_render_webgpu_set_capture_source(is_capture_frame, ft_harness_peek_clock_ms);
    /* Réglages du rendu du scénario (commande « option »), après le détachement des réglages : les
     * améliorations du rendu, et le format de l'image 3D (aspect_ratio : wide ou 4:3). */
    for (index = 0; index < ft_harness_option_count(); ++index) {
        const char *key;
        const char *value;

        ft_harness_option_at(index, &key, &value);
        if (SDL_strcasecmp(ft_settings_canonical_name(key), "aspect_ratio") == 0) {
            ft_render_set_wide_format(SDL_strcmp(value, "4:3") != 0);
        } else if (SDL_strcasecmp(ft_settings_canonical_name(key), "texture_pack") == 0) {
            /* Pack de textures du dossier packs (docs/TEXTURE_PACKS_PLAN.md), par son nom. */
            if (ft_render_texture_pack_find(value) < 0) {
                SDL_Log("harnais : pack de textures absent %s", value);
            }
            ft_render_texture_pack_select(ft_render_texture_pack_find(value));
        } else if (!ft_render_option_set_by_name(key, value)) {
            SDL_Log("harnais : réglage inconnu %s = %s", key, value);
        }
    }
}
