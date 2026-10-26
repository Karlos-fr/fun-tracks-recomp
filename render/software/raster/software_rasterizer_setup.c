#include "game/data/absolute_symbols.h"
#include "game/data/kernel_workspaces.h"
#include "game/application/race_session_loading.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/world_asset_loading.h"
#include "game/simulation/active_car_auxiliary_position.h"

/*
 * Données seules. Le noyau d'initialisation qui remplit ces tables (ft_raster_initialize_kernels,
 * 0x0044F1A0) est en assembleur, dans le même module que le répartiteur de commandes
 * (software_rasterizer_command_dispatcher_asm.asm). Le fichier d'origine de ces données n'est pas
 * établi : elles sont dans le bloc de données assembleur 0x0049C9DC-0x004BA650.
 */

/** Hauteur du tampon d'image du rasteriseur, en lignes (600 au plus). Origine : 0x0049CA38. */
extern int32_t g_raster_framebuffer_height;

/** Décalage en octets du début de chaque ligne (ligne * pas). Origine : 0x0049CA3C. */
extern uint32_t g_raster_scanline_offsets[600];

/** Inverses : l'entrée i (à partir de 1) vaut floor(65536 / i) - 1 ; l'entrée 0 vaut 65535. Origine : 0x0049D3A0. */
extern uint32_t g_raster_reciprocal_table[15002];
